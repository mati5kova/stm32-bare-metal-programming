#include "bm_usart.h"
#include "bm_rcc.h"

#define BM_DESIRED_BAUDRATE ((uint32_t)115200U)

/*
 * glej: Character transmission procedure, Character reception procedure (RM0433)
 */

// ISR - r

// ICR (interrupt flag clear register) - w

// RDR - r

// TDR - r/w
// lahko pises notri samo ko je TXE/TXFNF(<-fifo enabled)=1

void bm_usart3_vcp_init(void)
{
    bm_rcc_usart3_clk_enable();

    uint32_t cr1, cr2, brr, presc;

    cr1 = BM_USART3_CR1;
    cr1 &= ~(1U << 0U); // UE=0
    BM_USART3_CR1 = cr1;

    cr1 = BM_USART3_CR1;
    cr1 &= ~((1U << 28U) /*M1*/ | (0b11111U << 21U) /*clear DEAT*/ | (0b11111U << 16U) /*clear DEDT*/ |
             (1U << 15U) /*OVER8*/ | (1U << 12U) /*M0*/ | (1U << 10U) /*PCE*/);
    cr1 |= ((0b00110U << 21U) /*DEAT*/ | (0b00110U << 16U) /*DEDT*/ | (1U << 2U) /*RE*/);
    BM_USART3_CR1 = cr1;

    cr2 = BM_USART3_CR2;
    cr2 &= ~(0b11U << 12U); /*STOP*/
    BM_USART3_CR2 = cr2;

    // presc je treba pred brr
    presc = BM_USART3_PRESC;
    presc &= ~(0b1111U); // presc = 0000 -> input clock not devided
    BM_USART3_PRESC = presc;

    brr = BM_USART3_BRR;
    brr = ((uint32_t)(HAL_RCC_GetPCLK1Freq() / BM_DESIRED_BAUDRATE));
    BM_USART3_BRR = brr;

    // enable usart
    cr1 = BM_USART3_CR1;
    cr1 |= (1U << 0U); // UE=1
    BM_USART3_CR1 = cr1;

    // send idle frame as first transmition
    cr1 = BM_USART3_CR1;
    cr1 |= ((1U << 3U) /*TE*/);
    BM_USART3_CR1 = cr1;
}