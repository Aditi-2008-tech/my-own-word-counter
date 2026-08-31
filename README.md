# ccwc

A small command-line word counting utility written in C, inspired by the Unix `wc` command.

This project was built as part of the **Build Your Own wc** coding challenge.

## Features

- Count lines with `-l`
- Count words with `-w`
- Count bytes with `-c`
- Count UTF-8 characters with `-m`
- Process multiple files
- Display totals when processing multiple files
- Read input from standard input (`stdin`)
- Support Unix-style pipes
- Handle missing files and unknown options

## Usage

    ./ccwc [options] <filename>

### Options

| Option | Description |
|--------|-------------|
| `-c` | Count bytes |
| `-l` | Count lines |
| `-w` | Count words |
| `-m` | Count characters |

If no option is provided, `-l`, `-w`, and `-c` are enabled by default.

## Examples

### Count lines

    ./ccwc -l test.txt

### Count words

    ./ccwc -w test.txt

### Count bytes

    ./ccwc -c test.txt

### Count characters

    ./ccwc -m test.txt

### Use multiple options

    ./ccwc -l -w -c test.txt

### Process multiple files

    ./ccwc -l test.txt empty.txt

When multiple files are provided, a total is displayed.

### Read from stdin

    cat test.txt | ./ccwc

You can also combine this with options:

    cat test.txt | ./ccwc -w

## How It Works

The program is divided into three main parts.

### `parse_arguments()`

Processes command-line arguments and identifies:

- Supported options
- Filenames
- Number of files
- Invalid options

### `count_file()`

Reads the input one byte at a time using `fgetc()` and calculates:

- Byte count
- Line count
- Word count
- Character count

The function is used for both regular files and `stdin`.

### `print_results()`

Prints the requested counts in the same general order as the `wc` command:

    lines words bytes filename

## UTF-8 Character Counting

The `-m` option counts UTF-8 characters rather than raw bytes.

UTF-8 characters can occupy between one and four bytes. Continuation bytes have the form:

    10xxxxxx

The program uses a bitwise AND operation to identify continuation bytes:

    if ((ch & 0xC0) != 0x80)

A byte that is not a UTF-8 continuation byte is treated as the beginning of a character.

## Concepts Practiced

This project helped practice:

- C programming
- File handling
- `FILE *`
- `fopen()` and `fclose()`
- `fgetc()` and `EOF`
- Command-line arguments
- Pointers
- Functions
- Standard input
- Unix pipes
- `ctype.h`
- String comparison
- Bitwise operators
- UTF-8 byte patterns
- Multiple-file processing
- Error handling

## Testing

The output of `ccwc` was compared against the system `wc` command using different combinations of:

- `-l`
- `-w`
- `-c`
- `-m`
- Multiple files
- Standard input
- UTF-8 text

The test cases used during development matched the corresponding `wc` results.

## Limitations

This implementation assumes valid UTF-8 input when calculating character counts with `-m`.

It is intended as a learning project and is not intended to reproduce every feature or platform-specific behavior of the original `wc` utility.

## Build

Compile using GCC:

    gcc -Wall -Wextra -std=c11 main.c -o ccwc

Then run:

    ./ccwc test.txt

## Project Structure

    ccwc/
    ├── main.c
    ├── test.txt
    ├── empty.txt
    ├── msgs1.txt
    ├── msgs2.txt
    ├── msgs3.txt
    ├── README.md
    └── .gitignore

## What I Learned

Building `ccwc` provided hands-on practice with C file I/O, command-line argument parsing, pointers, modular functions, standard input, Unix pipes, and UTF-8 byte-level processing.

The project also helped me understand how a seemingly simple command-line utility can be broken down into smaller, testable components.