#include "bm_gpio.h"
#include "bm_assert.h"
#include "bm_compiler.h"

void bm_gpio_init(bm_gpio_t* GPIOx, const bm_gpio_cfg_t* cfg)
{
    BM_ASSERT(cfg);
    BM_ASSERT((cfg->pin) < 16);

    GPIOx->MODER = (GPIOx->MODER & ~(3U << ((cfg->pin) << 1U))) | ((uint32_t)(cfg->mode & 3U) << ((cfg->pin) << 1U));

    if (cfg->mode == BM_GPIO_MODE_OUTPUT || cfg->mode == BM_GPIO_MODE_AF)
    {
        GPIOx->OTYPER = (GPIOx->OTYPER & ~(1U << (cfg->pin))) | ((uint32_t)(cfg->otype & 1U) << (cfg->pin));

        GPIOx->OSPEEDR =
            (GPIOx->OSPEEDR & ~(3U << ((cfg->pin) << 1U))) | ((uint32_t)(cfg->speed & 3U) << ((cfg->pin) << 1U));
    }

    GPIOx->PUPDR = (GPIOx->PUPDR & ~(3U << ((cfg->pin) << 1U))) | ((uint32_t)(cfg->pull & 3U) << ((cfg->pin) << 1U));

    if (cfg->mode == BM_GPIO_MODE_AF)
    {
        BM_ASSERT((cfg->af) < 16);
        uint32_t idx = (cfg->pin >> 3U);        // 0 za 0..7, 1 za 8..15
        uint32_t shift = (cfg->pin & 7U) << 2U; // (pin%8)*4
        GPIOx->AFR[idx] = (GPIOx->AFR[idx] & ~(0xFU << shift)) | ((uint32_t)cfg->af << shift);
    }
}
