#ifndef GPIO_REGS_H
#define GPIO_REGS_H

#include <stddef.h>
#include <stdint.h>

/* STM32F4/L4-style GPIO register block.
 * Members are in hardware order; every one is 32 bits wide, so the
 * compiler places them 4 bytes apart without padding. */
typedef struct {
    volatile uint32_t MODER;    /* 0x00 */
    volatile uint32_t OTYPER;   /* 0x04 */
    volatile uint32_t OSPEEDR;  /* 0x08 */
    volatile uint32_t PUPDR;    /* 0x0C */
    volatile uint32_t IDR;      /* 0x10 */
    volatile uint32_t ODR;      /* 0x14 */
    volatile uint32_t BSRR;     /* 0x18 */
    volatile uint32_t LCKR;     /* 0x1C */
    volatile uint32_t AFR[2];   /* 0x20, 0x24 */
} gpio_regs_t;

/* Compile-time proof that the layout matches the datasheet.
 * If someone reorders the members, the build fails. */
_Static_assert(offsetof(gpio_regs_t, MODER) == 0x00U, "MODER offset");
_Static_assert(offsetof(gpio_regs_t, IDR)   == 0x10U, "IDR offset");
_Static_assert(offsetof(gpio_regs_t, ODR)   == 0x14U, "ODR offset");
_Static_assert(offsetof(gpio_regs_t, BSRR)  == 0x18U, "BSRR offset");
_Static_assert(offsetof(gpio_regs_t, AFR)   == 0x20U, "AFR offset");
_Static_assert(sizeof(gpio_regs_t)          == 0x28U, "struct size");

#ifdef GPIO_SIM
/* Simulation: the "ports" are ordinary variables in RAM. */
extern gpio_regs_t sim_gpioa;
extern gpio_regs_t sim_gpiob;
void sim_gpio_reset(void);
void sim_gpio_apply(gpio_regs_t *port);

#define GPIOA (&sim_gpioa)
#define GPIOB (&sim_gpiob)
#else
/* Real hardware: fixed addresses from the reference manual.
 * These example values are for STM32L476 (Nucleo-L476RG). Other chips
 * use other addresses, e.g. GPIOA is 0x40020000 on STM32F446. */
#define GPIOA ((gpio_regs_t *)0x48000000UL)
#define GPIOB ((gpio_regs_t *)0x48000400UL)
#endif

#endif /* GPIO_REGS_H */