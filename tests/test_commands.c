#include <stdio.h>
#include <stdlib.h>
#include "commands.h"
#include "device.h"
#include "bits.h"
#include "gpio.h"

static int checks = 0;

#define CHECK(cond)                                                  \
    do {                                                             \
        checks++;                                                    \
        if (!(cond)) {                                               \
            printf("FAIL: %s (line %d)\n", #cond, __LINE__);         \
            exit(1);                                                 \
        }                                                            \
    } while (0)

#define ARGC(a) (sizeof(a) / sizeof((a)[0]))

static void test_led(void)
{
    char *on[]  = { "led", "on" };
    char *off[] = { "led", "off" };
    char *bad[] = { "led", "blue" };
    char *none[] = { "led" };

    device_reset();

    CHECK(commands_run(ARGC(on), on) == CLI_OK);
    CHECK(device_get()->led_on == true);
    CHECK(READ_BIT(GPIOA->ODR, 5) == 1U);          /* the real register changed */

    CHECK(commands_run(ARGC(off), off) == CLI_OK);
    CHECK(device_get()->led_on == false);
    CHECK(READ_BIT(GPIOA->ODR, 5) == 0U);

    CHECK(commands_run(ARGC(bad), bad) == CLI_ERR_HANDLER);
    CHECK(device_get()->led_on == false);          /* state unchanged */

    CHECK(commands_run(ARGC(none), none) == CLI_ERR_HANDLER);
}

static void test_set_blink_ok(void)
{
    char *cmd[] = { "set", "blink", "250" };

    device_reset();
    CHECK(commands_run(ARGC(cmd), cmd) == CLI_OK);
    CHECK(device_get()->blink_ms == 250);
}

static void test_set_blink_rejects_bad_input(void)
{
    char *not_number[] = { "set", "blink", "abc" };
    char *trailing[]   = { "set", "blink", "12abc" };
    char *negative[]   = { "set", "blink", "-5" };
    char *too_small[]  = { "set", "blink", "5" };
    char *too_big[]    = { "set", "blink", "20000" };
    char *missing[]    = { "set", "blink" };
    char *wrong_name[] = { "set", "speed", "100" };
    char *extra[]      = { "set", "blink", "100", "200" };

    device_reset();
    CHECK(device_get()->blink_ms == 500);

    CHECK(commands_run(ARGC(not_number), not_number) == CLI_ERR_HANDLER);
    CHECK(commands_run(ARGC(trailing), trailing)     == CLI_ERR_HANDLER);
    CHECK(commands_run(ARGC(negative), negative)     == CLI_ERR_HANDLER);
    CHECK(commands_run(ARGC(too_small), too_small)   == CLI_ERR_HANDLER);
    CHECK(commands_run(ARGC(too_big), too_big)       == CLI_ERR_HANDLER);
    CHECK(commands_run(ARGC(missing), missing)       == CLI_ERR_HANDLER);
    CHECK(commands_run(ARGC(wrong_name), wrong_name) == CLI_ERR_HANDLER);
    CHECK(commands_run(ARGC(extra), extra)           == CLI_ERR_HANDLER);

    CHECK(device_get()->blink_ms == 500);          /* never changed */
}

static void test_info_commands(void)
{
    char *help[]    = { "help" };
    char *version[] = { "version" };
    char *status[]  = { "status" };

    device_reset();
    CHECK(commands_run(ARGC(help), help)       == CLI_OK);
    CHECK(commands_run(ARGC(version), version) == CLI_OK);
    CHECK(commands_run(ARGC(status), status)   == CLI_OK);
}

static void test_unknown(void)
{
    char *cmd[] = { "reboot" };

    CHECK(commands_run(ARGC(cmd), cmd) == CLI_ERR_UNKNOWN);
}

int main(void)
{
    test_led();
    test_set_blink_ok();
    test_set_blink_rejects_bad_input();
    test_info_commands();
    test_unknown();

    printf("Commands: all tests passed (%d checks)\n", checks);
    return 0;
}