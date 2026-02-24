#pragma once

#define REG32(addr) (*(volatile uint32_t*)(addr))

#if defined(__GNUC__)
#    define BM_INLINE static inline __attribute__((always_inline))
#    define BM_UNUSED(x) (void)(x)
#else
#    define BM_INLINE static inline
#    define BM_UNUSED(x) (void)(x)
#endif
