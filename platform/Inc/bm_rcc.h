#pragma once
#include "bm_compiler.h"
#include <stdint.h>

#define BM_RCC_BASE 0x58024400U
// RCC AHB4 clock register
#define BM_RCC_AHB4ENR REG32(BM_RCC_BASE + 0x0E0U)
// RCC APB1 clock register
#define BM_RCC_APB1LENR REG32(BM_RCC_BASE + 0x0E8U)

/*AHB4*/

BM_INLINE void bm_rcc_gpioa_clk_enable(void)
{
    BM_RCC_AHB4ENR |= (1U << 0U);
    BM_UNUSED(BM_RCC_AHB4ENR);
}

BM_INLINE void bm_rcc_gpiob_clk_enable(void)
{
    BM_RCC_AHB4ENR |= (1U << 1U);
    BM_UNUSED(BM_RCC_AHB4ENR);
}

BM_INLINE void bm_rcc_gpioc_clk_enable(void)
{
    BM_RCC_AHB4ENR |= (1U << 2U);
    BM_UNUSED(BM_RCC_AHB4ENR);
}

BM_INLINE void bm_rcc_gpiod_clk_enable(void)
{
    BM_RCC_AHB4ENR |= (1U << 3U);
    BM_UNUSED(BM_RCC_AHB4ENR);
}

BM_INLINE void bm_rcc_gpioe_clk_enable(void)
{
    BM_RCC_AHB4ENR |= (1U << 4U);
    BM_UNUSED(BM_RCC_AHB4ENR);
}

BM_INLINE void bm_rcc_gpiof_clk_enable(void)
{
    BM_RCC_AHB4ENR |= (1U << 5U);
    BM_UNUSED(BM_RCC_AHB4ENR);
}

BM_INLINE void bm_rcc_gpiog_clk_enable(void)
{
    BM_RCC_AHB4ENR |= (1U << 6U);
    BM_UNUSED(BM_RCC_AHB4ENR);
}

BM_INLINE void bm_rcc_gpioh_clk_enable(void)
{
    BM_RCC_AHB4ENR |= (1U << 7U);
    BM_UNUSED(BM_RCC_AHB4ENR);
}

BM_INLINE void bm_rcc_gpioi_clk_enable(void)
{
    BM_RCC_AHB4ENR |= (1U << 8U);
    BM_UNUSED(BM_RCC_AHB4ENR);
}

BM_INLINE void bm_rcc_gpioj_clk_enable(void)
{
    BM_RCC_AHB4ENR |= (1U << 9U);
    BM_UNUSED(BM_RCC_AHB4ENR);
}

BM_INLINE void bm_rcc_gpiok_clk_enable(void)
{
    BM_RCC_AHB4ENR |= (1U << 10U);
    BM_UNUSED(BM_RCC_AHB4ENR);
}

BM_INLINE void bm_rcc_adc3_clk_enable(void)
{
    BM_RCC_AHB4ENR |= (1U << 24U);
    BM_UNUSED(BM_RCC_AHB4ENR);
}

/*APB1*/

BM_INLINE void bm_rcc_usart3_clk_enable(void)
{
    BM_RCC_APB1LENR |= (1U << 18U);
    (void)BM_RCC_APB1LENR;
}