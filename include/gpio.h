#ifndef GPIO_H
#define GPIO_H

#include <stdbool.h>
#include <stdint.h>
#include "gpio_regs.h"

#define GPIO_PIN_COUNT 16U

typedef enum {
    GPIO_OK = 0,
    GPIO_ERR_NULL,     /* NULL port */
    GPIO_ERR_PIN       /* pin number out of range (0..15) */
} gpio_status_t;

gpio_status_t gpio_init_output(gpio_regs_t *port, uint32_t pin);
gpio_status_t gpio_init_input(gpio_regs_t *port, uint32_t pin);
gpio_status_t gpio_write(gpio_regs_t *port, uint32_t pin, bool level);
gpio_status_t gpio_toggle(gpio_regs_t *port, uint32_t pin);
gpio_status_t gpio_read(const gpio_regs_t *port, uint32_t pin, bool *level);

#endif /* GPIO_H */