#include "device.h"
#include "gpio.h"

#define LED_PORT GPIOA
#define LED_PIN  5U

static device_state_t state;

void device_reset(void)
{
    sim_gpio_reset();
    gpio_init_output(LED_PORT, LED_PIN);

    state.led_on   = false;
    state.blink_ms = 500;
}

const device_state_t *device_get(void)
{
    return &state;
}

void device_set_led(bool on)
{
    gpio_write(LED_PORT, LED_PIN, on);
    sim_gpio_apply(LED_PORT);      /* simulation only: mimics the hardware */

    state.led_on = on;
}

bool device_set_blink(uint32_t ms)
{
    if (ms < BLINK_MIN_MS || ms > BLINK_MAX_MS) {
        return false;
    }
    state.blink_ms = ms;
    return true;
}