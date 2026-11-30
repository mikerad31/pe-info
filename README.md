# pe-info

A command-line tool written in C for inspecting Windows Portable Executable (PE) files.

Currently implements a hex dump modeled after `xxd`'s default output. PE header parsing is in development.

This project is a follow-up to [BinaryScope](https://github.com/mikerad31/BinaryScope), my Python PE analyzer, with a focus on binary file parsing, memory management, and low-level programming in C.

## Build

Developed and tested on Ubuntu in WSL.

```bash
gcc -std=c17 -Wall -Wextra -Werror -g -o pe-info pe-info.c
```

## Usage

```
$ printf 'Hello, World!' > hello.txt
$ ./pe-info hello.txt
00000000: 4865 6c6c 6f2c 2057 6f72 6c64 21         Hello, World!
```

## Testing

Output is compared directly against `xxd` using `diff`:

```bash
diff <(./pe-info file) <(xxd file)
```

Tested successfully against:

- A 39 KB Windows executable
- A 360 KB copy of `notepad.exe`
- A 13-byte text file to verify partial line formatting
