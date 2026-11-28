#ifndef DEVICE_H
#define DEVICE_H

#include <stdbool.h>
#include <stdint.h>

#define BLINK_MIN_MS 10
#define BLINK_MAX_MS 10000

typedef struct {
    bool     led_on;
    uint32_t blink_ms;
} device_state_t;

void                  device_reset(void);
const device_state_t *device_get(void);
void                  device_set_led(bool on);
bool                  device_set_blink(uint32_t ms);

#endif /* DEVICE_H */