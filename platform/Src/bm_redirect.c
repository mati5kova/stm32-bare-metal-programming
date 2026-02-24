#include "bm_compiler.h"
#include "bm_usart.h"
#include <stdint.h>

#define BM_USART3_ISR_TXE_FLAG (1U << 7U)
#define BM_USART3_ISR_TC_FLAG (1U << 6U)

int _write(int file, char* ptr, int len)
{
    BM_UNUSED(file);

    for (int32_t i = 0; i < len; i++)
    {
        while (!(BM_USART3_ISR & BM_USART3_ISR_TXE_FLAG)) {}
        BM_USART3_TDR = ptr[i];
    }

    while (!(BM_USART3_ISR & BM_USART3_ISR_TC_FLAG)) {}

    return len;
}