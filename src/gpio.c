#include "gpio.h"
#include "bits.h"

static gpio_status_t check(const gpio_regs_t *port, uint32_t pin)
{
    if (port == NULL) {
        return GPIO_ERR_NULL;
    }
    if (pin >= GPIO_PIN_COUNT) {
        return GPIO_ERR_PIN;
    }
    return GPIO_OK;
}

/* Set the 2-bit MODER field of one pin: 00 input, 01 output. */
static void set_mode(gpio_regs_t *port, uint32_t pin, uint32_t mode)
{
    uint32_t shift = pin * 2U;
    uint32_t value = port->MODER;

    value &= ~(3U << shift);      /* 1. clear the old 2-bit field */
    value |= (mode << shift);     /* 2. write the new mode */
    port->MODER = value;          /* one single write to the register */
}

gpio_status_t gpio_init_output(gpio_regs_t *port, uint32_t pin)
{
    gpio_status_t st = check(port, pin);
    if (st != GPIO_OK) {
        return st;
    }
    set_mode(port, pin, 1U);
    return GPIO_OK;
}

gpio_status_t gpio_init_input(gpio_regs_t *port, uint32_t pin)
{
    gpio_status_t st = check(port, pin);
    if (st != GPIO_OK) {
        return st;
    }
    set_mode(port, pin, 0U);
    return GPIO_OK;
}

gpio_status_t gpio_write(gpio_regs_t *port, uint32_t pin, bool level)
{
    gpio_status_t st = check(port, pin);
    if (st != GPIO_OK) {
        return st;
    }

    if (level) {
        port->BSRR = BIT_MASK(pin);              /* lower half: set */
    } else {
        port->BSRR = BIT_MASK(pin + 16U);        /* upper half: reset */
    }
    return GPIO_OK;
}

gpio_status_t gpio_toggle(gpio_regs_t *port, uint32_t pin)
{
    gpio_status_t st = check(port, pin);
    if (st != GPIO_OK) {
        return st;
    }

    /* Read the current output level, then write the opposite via BSRR. */
    return gpio_write(port, pin, READ_BIT(port->ODR, pin) == 0U);
}

gpio_status_t gpio_read(const gpio_regs_t *port, uint32_t pin, bool *level)
{
    gpio_status_t st = check(port, pin);
    if (st != GPIO_OK) {
        return st;
    }
    if (level == NULL) {
        return GPIO_ERR_NULL;
    }

    *level = (READ_BIT(port->IDR, pin) != 0U);
    return GPIO_OK;
}