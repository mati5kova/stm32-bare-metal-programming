#pragma once
#include <stdint.h>

#ifndef BM_ASSERT_ENABLE
#    define BM_ASSERT_ENABLE 1
#endif

#if BM_ASSERT_ENABLE

static inline __attribute__((noreturn)) void bm_assert_fail(const char* expr, const char* file, int line)
{
    (void)expr;
    (void)file;
    (void)line;

    __asm volatile("cpsid i"); // disable interrupts
    __asm volatile("bkpt 0");  // break into debugger

    while (1) {}
}

#    define BM_ASSERT(x)                                                                                               \
        do                                                                                                             \
        {                                                                                                              \
            if (!(x))                                                                                                  \
                bm_assert_fail(#x, __FILE__, __LINE__);                                                                \
        } while (0)

#else

#    define BM_ASSERT(x)                                                                                               \
        do                                                                                                             \
        {                                                                                                              \
            (void)sizeof(x);                                                                                           \
        } while (0)

#endif
