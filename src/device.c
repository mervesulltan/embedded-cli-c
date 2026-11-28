#include "device.h"

static device_state_t state;

void device_reset(void)
{
    state.led_on   = false;
    state.blink_ms = 500;
}

const device_state_t *device_get(void)
{
    return &state;
}

void device_set_led(bool on)
{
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