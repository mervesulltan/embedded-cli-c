#ifndef COMMANDS_H
#define COMMANDS_H

#include <stddef.h>
#include "cli.h"

/* Run a command from the built-in command table. */
cli_status_t commands_run(size_t argc, char *argv[]);

#endif /* COMMANDS_H */