#include <stdio.h>
#include "line_reader.h"
#include "tokenizer.h"
#include "commands.h"
#include "device.h"

static void print_prompt(void)
{
    printf("> ");
    fflush(stdout);
}

static void process_line(char *line)
{
    char        *argv[TOK_MAX_ARGS];
    size_t       argc = 0;
    tok_status_t ts;
    cli_status_t cs;

    ts = tok_split(line, argv, TOK_MAX_ARGS, &argc);
    if (ts == TOK_ERR_TOO_MANY) {
        printf("ERROR: too many arguments (max %d)\n", TOK_MAX_ARGS);
        return;
    }
    if (ts != TOK_OK) {
        printf("ERROR: could not parse line\n");
        return;
    }

    cs = commands_run(argc, argv);
    if (cs == CLI_ERR_UNKNOWN) {
        printf("ERROR: unknown command '%s' (try 'help')\n", argv[0]);
    }
    /* CLI_ERR_HANDLER: the handler already printed its own message */
}

int main(void)
{
    line_reader_t lr;
    int           ch;

    lr_init(&lr);
    device_reset();

    printf("embedded-cli-c ready. Type 'help'. Press Ctrl+Z then Enter to quit.\n");
    print_prompt();

    /* Character source: keyboard now, UART interrupt on real hardware */
    while ((ch = getchar()) != EOF) {
        const char *line = NULL;
        lr_status_t st;

        lr_put_char(&lr, (char)ch);

        st = lr_get_line(&lr, &line);
        if (st == LR_LINE_READY) {
            process_line((char *)line);
            print_prompt();
        } else if (st == LR_OVERFLOW) {
            printf("ERROR: line too long (max %d)\n", LR_LINE_MAX);
            print_prompt();
        }
    }

    printf("\nBye.\n");
    return 0;
}