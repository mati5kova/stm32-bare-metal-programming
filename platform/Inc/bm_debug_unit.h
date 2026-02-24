#pragma once
#include "bm_compiler.h"
#include <stdint.h>

typedef struct
{
    volatile uint32_t IDC;
    volatile uint32_t CR;

} bm_dbgmcu_t;

#define BM_DBGMCU_BASE 0x5C001000U
#define BM_DBGMCU ((volatile bm_dbgmcu_t*)BM_DBGMCU_BASE)

/*
 * STM32H750B-DK (šolski)
 * 0d537067520
 * 0b0010000000000011_0000000000000000
 * upper 16b = 0x2003 -> REVISION Y
 */
BM_INLINE uint32_t bm_dbg_get_revision(void) { return (BM_DBGMCU->IDC & (0xFFFFU << 16U)); }

BM_INLINE uint32_t bm_dbg_get_deviceID(void) { return (BM_DBGMCU->IDC & (0xFFFU)); }