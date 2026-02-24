#pragma once
#include "bm_compiler.h"
#include "stm32h750xx.h"
#include <stdint.h>

typedef enum
{
    BM_GPIO_MODE_INPUT = 0b00U,
    BM_GPIO_MODE_OUTPUT = 0b01U,
    BM_GPIO_MODE_AF = 0b10U,
    BM_GPIO_MODE_ANALOG = 0b11U,
} bm_gpio_mode_t;

typedef enum
{
    BM_GPIO_OTYPE_PP = 0b0U,
    BM_GPIO_OTYPE_OD = 0b1U,
} bm_gpio_otype_t;

typedef enum
{
    BM_GPIO_SPEED_LOW = 0b00U,
    BM_GPIO_SPEED_MED = 0b01U,
    BM_GPIO_SPEED_HIGH = 0b10U,
    BM_GPIO_SPEED_VHIGH = 0b11U,
} bm_gpio_speed_t;

typedef enum
{
    BM_GPIO_NOPULL = 0b00U,
    BM_GPIO_PULLUP = 0b01U,
    BM_GPIO_PULLDOWN = 0b10U,
} bm_gpio_pull_t;

typedef struct
{
    uint8_t pin;
    bm_gpio_mode_t mode;
    bm_gpio_otype_t otype; // samo za output/AF
    bm_gpio_speed_t speed; // samo za output/AF
    bm_gpio_pull_t pull;
    uint8_t af; // 0..15 samo za AF
} bm_gpio_cfg_t;

typedef struct
{
    volatile uint32_t MODER;
    volatile uint32_t OTYPER;
    volatile uint32_t OSPEEDR;
    volatile uint32_t PUPDR;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t LCKR;
    volatile uint32_t AFR[2];
} bm_gpio_t;

// AHB4 BUS
#define BM_GPIOA ((bm_gpio_t*)0x58020000U)
#define BM_GPIOB ((bm_gpio_t*)0x58020400U)
#define BM_GPIOC ((bm_gpio_t*)0x58020800U)
#define BM_GPIOD ((bm_gpio_t*)0x58020C00U)
#define BM_GPIOE ((bm_gpio_t*)0x58021000U)
#define BM_GPIOF ((bm_gpio_t*)0x58021400U)
#define BM_GPIOG ((bm_gpio_t*)0x58021800U)
#define BM_GPIOH ((bm_gpio_t*)0x58021C00U)
#define BM_GPIOI ((bm_gpio_t*)0x58022000U)
#define BM_GPIOJ ((bm_gpio_t*)0x58022400U)
#define BM_GPIOK ((bm_gpio_t*)0x58022800U)

void bm_gpio_init(bm_gpio_t* GPIOx, const bm_gpio_cfg_t* cfg);

BM_INLINE uint8_t bm_gpio_read_pin(bm_gpio_t* GPIOx, uint8_t pin) { return ((GPIOx->IDR >> pin) & 1U); }

BM_INLINE void bm_gpio_write_pin(bm_gpio_t* GPIOx, uint8_t pin, uint8_t value)
{
    GPIOx->BSRR |= value == 1 ? (1U << pin) : ((1U << 16U) << pin);
}

BM_INLINE void bm_gpio_toggle_pin(bm_gpio_t* GPIOx, uint8_t pin)
{
    bm_gpio_write_pin(GPIOx, pin, (uint8_t)(1U ^ bm_gpio_read_pin(GPIOx, pin)));
}