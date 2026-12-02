#ifdef GPIO_SIM

#include "gpio_regs.h"

gpio_regs_t sim_gpioa;
gpio_regs_t sim_gpiob;

void sim_gpio_reset(void)
{
    size_t i;

    sim_gpioa.MODER = 0; sim_gpioa.OTYPER = 0; sim_gpioa.OSPEEDR = 0;
    sim_gpioa.PUPDR = 0; sim_gpioa.IDR = 0;    sim_gpioa.ODR = 0;
    sim_gpioa.BSRR = 0;  sim_gpioa.LCKR = 0;

    sim_gpiob.MODER = 0; sim_gpiob.OTYPER = 0; sim_gpiob.OSPEEDR = 0;
    sim_gpiob.PUPDR = 0; sim_gpiob.IDR = 0;    sim_gpiob.ODR = 0;
    sim_gpiob.BSRR = 0;  sim_gpiob.LCKR = 0;

    for (i = 0; i < 2; i++) {
        sim_gpioa.AFR[i] = 0;
        sim_gpiob.AFR[i] = 0;
    }
}

void sim_gpio_apply(gpio_regs_t *port)
{
    uint32_t bsrr = port->BSRR;
    uint32_t odr  = port->ODR;

    odr |=  (bsrr & 0x0000FFFFU);           /* lower half sets */
    odr &= ~((bsrr >> 16) & 0x0000FFFFU);   /* upper half resets */

    port->ODR  = odr;
    port->BSRR = 0U;
}
#endif /* GPIO_SIM */