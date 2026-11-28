#include "commands.h"
#include "device.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Forward declarations: the table below refers to these functions */
static int cmd_help(size_t argc, char *argv[]);
static int cmd_version(size_t argc, char *argv[]);
static int cmd_led(size_t argc, char *argv[]);
static int cmd_set(size_t argc, char *argv[]);
static int cmd_status(size_t argc, char *argv[]);

static const cli_command_t table[] = {
    { "help",    cmd_help,    "list available commands"    },
    { "version", cmd_version, "show firmware version"      },
    { "led",     cmd_led,     "led on|off"                 },
    { "set",     cmd_set,     "set blink <ms>"             },
    { "status",  cmd_status,  "show device state"          },
};

#define TABLE_SIZE (sizeof(table) / sizeof(table[0]))

cli_status_t commands_run(size_t argc, char *argv[])
{
    return cli_dispatch(table, TABLE_SIZE, argc, argv);
}

/* Parse a non-negative decimal number. Returns false on any bad input. */
static bool parse_uint(const char *s, uint32_t *out)
{
    char *end;
    long  value;

    if (s == NULL || *s == '\0') {
        return false;
    }

    errno = 0;
    value = strtol(s, &end, 10);

    if (errno != 0 || *end != '\0' || value < 0 || value > 1000000L) {
        return false;
    }

    *out = (uint32_t)value;
    return true;
}

static int cmd_help(size_t argc, char *argv[])
{
    size_t i;

    (void)argc;
    (void)argv;

    printf("Available commands:\n");
    for (i = 0; i < TABLE_SIZE; i++) {
        printf("  %-8s %s\n", table[i].name, table[i].help);
    }
    return 0;
}

static int cmd_version(size_t argc, char *argv[])
{
    (void)argc;
    (void)argv;

    printf("embedded-cli-c v0.1.0\n");
    return 0;
}

static int cmd_led(size_t argc, char *argv[])
{
    if (argc != 2) {
        printf("Usage: led on|off\n");
        return 1;
    }

    if (strcmp(argv[1], "on") == 0) {
        device_set_led(true);
        printf("OK: LED is ON\n");
        return 0;
    }
    if (strcmp(argv[1], "off") == 0) {
        device_set_led(false);
        printf("OK: LED is OFF\n");
        return 0;
    }

    printf("Usage: led on|off\n");
    return 1;
}

static int cmd_set(size_t argc, char *argv[])
{
    uint32_t ms;

    if (argc != 3 || strcmp(argv[1], "blink") != 0) {
        printf("Usage: set blink <ms>\n");
        return 1;
    }

    if (!parse_uint(argv[2], &ms)) {
        printf("ERROR: '%s' is not a valid number\n", argv[2]);
        return 1;
    }

    if (!device_set_blink(ms)) {
        printf("ERROR: blink must be %d..%d ms\n", BLINK_MIN_MS, BLINK_MAX_MS);
        return 1;
    }

    printf("OK: blink period = %lu ms\n", (unsigned long)ms);
    return 0;
}

static int cmd_status(size_t argc, char *argv[])
{
    const device_state_t *s = device_get();

    (void)argc;
    (void)argv;

    printf("LED: %s, blink: %lu ms\n",
           s->led_on ? "on" : "off",
           (unsigned long)s->blink_ms);
    return 0;
}