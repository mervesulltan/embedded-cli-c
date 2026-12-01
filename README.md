# embedded-cli-c

![CI](https://github.com/mervesulltan/embedded-cli-c/actions/workflows/ci.yml/badge.svg)

A small, dependency-free command line interpreter for embedded systems, written in C11. It turns characters received one by one (for example from a UART) into commands and runs them through a command table.

It currently runs on a PC and simulates a device with an LED and a blink period. The hardware-independent parts are separated so they can move to a microcontroller unchanged.

## Features

- No dynamic memory allocation (no malloc)
- Line editing with backspace, CR/LF handling and line-overflow protection
- In-place tokenizer (no copies, no heap)
- Table-driven command dispatch using function pointers: adding a command means adding one table row
- Strict number parsing with strtol (rejects "abc", "12abc", negative and out-of-range values)
- Unit tests for every module, built with -Wall -Wextra -Wpedantic -std=c11
- GitHub Actions CI runs all tests on every push

## Example session

    > help
    Available commands:
      help     list available commands
      version  show firmware version
      led      led on|off
      set      set blink <ms>
      status   show device state
    > led on
    OK: LED is ON
    > set blink 250
    OK: blink period = 250 ms
    > set blink abc
    ERROR: 'abc' is not a valid number
    > foo
    ERROR: unknown command 'foo' (try 'help')

## Architecture

    characters -> line_reader -> tokenizer -> cli (dispatcher) -> commands -> device
                  (ring buffer)

- ring_buffer: fixed-size FIFO, storage supplied by the caller
- line_reader: collects characters into complete lines
- tokenizer: splits a line into argc/argv in place
- cli: looks up argv[0] in a command table and calls the handler
- commands: the built-in commands and their table
- device: simulated device state (LED, blink period)
- main: reads characters from the keyboard and wires everything together

## Project structure

- include/ : public headers
- src/ : implementation (main.c is the PC entry point)
- tests/ : unit tests, one per module
- Makefile : build, test and run targets

## Build and run

Requires gcc and make (on Windows with MSYS2: mingw32-make).

    make test    # build and run all unit tests
    make run     # build and start the interpreter
    make clean   # remove build output

## Porting to a microcontroller

Only the character source needs to change. On hardware, a UART receive interrupt would call lr_put_char() for each byte, and the main loop would call lr_get_line(). The tokenizer, dispatcher and commands stay as they are. The device module would be reimplemented with GPIO and timer code.

## Limitations and future work

- lr_put_char() is not interrupt-safe yet; sharing the ring buffer between an ISR and the main loop needs atomic or critical-section handling
- The ring buffer module is copied from the ring-buffer-c repository
- No command history or tab completion

## License

MIT