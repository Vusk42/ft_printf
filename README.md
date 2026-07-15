*This project has been created as part of the 42 curriculum by marudlof*

<a id="top"></a>

# ft_printf — a rewrite of printf(3)

- [ft\_printf — a rewrite of printf(3)](#ft_printf--a-rewrite-of-printf3)
	- [Description](#description)
	- [Features](#features)
		- [Supported conversions](#supported-conversions)
	- [Architecture](#architecture)
	- [Instructions](#instructions)
		- [Compilation](#compilation)
		- [Usage](#usage)
		- [Examples](#examples)
		- [Cleaning](#cleaning)
		- [Testing](#testing)
	- [Project Structure](#project-structure)
	- [Technical Choices](#technical-choices)
	- [Limitations](#limitations)
	- [Resources](#resources)
		- [Official Documentation](#official-documentation)
		- [Useful References](#useful-references)
		- [Tools](#tools)
	- [Development](#development)
		- [Branch strategy](#branch-strategy)
		- [Bonus (deferred)](#bonus-deferred)
	- [AI Usage](#ai-usage)
	- [Authors](#authors)

-----

## Description

**ft_printf** is a reimplementation of the C standard library function `printf(3)`, written from scratch as part of the 42 curriculum. It is delivered as a static library, `libftprintf.a`, exposing a single public function that takes a format string and a variable number of arguments, writes the formatted output to the standard output, and returns the number of characters printed.

This project is the first real contact with several core C concepts:

- Variadic functions (`stdarg.h`: `va_list`, `va_start`, `va_arg`, `va_end`)
- Number-to-string conversion in arbitrary bases (decimal, hexadecimal)
- Unsigned arithmetic and pointer representation
- Writing directly to a file descriptor with `write(2)`, without any buffering
- Building and linking a static library

-----

## Features

- **Single entry point** — `int ft_printf(const char *format, ...)`
- **Return value** — the number of characters written, like the real `printf`
- **No buffering** — every conversion writes straight to fd `1` via `write(2)`
- **Edge cases handled** — `NULL` strings print `(null)`, `NULL` pointers print `(nil)`, and `INT_MIN` is printed correctly
- **Unknown conversions** — a `%` followed by an unsupported character is printed literally, as-is

### Supported conversions

| Conversion | Argument type    | Output                                       |
|------------|------------------|----------------------------------------------|
| `%c`       | `int`            | A single character                           |
| `%s`       | `char *`         | A string, or `(null)` if the pointer is NULL |
| `%p`       | `void *`         | A pointer as `0x` + lowercase hex, or `(nil)` |
| `%d`       | `int`            | A signed decimal number                      |
| `%i`       | `int`            | A signed decimal number                      |
| `%u`       | `unsigned int`   | An unsigned decimal number                   |
| `%x`       | `unsigned int`   | Lowercase hexadecimal                        |
| `%X`       | `unsigned int`   | Uppercase hexadecimal                        |
| `%%`       | —                | A literal `%`                                |

-----

## Architecture

```
"Hello %s, you are %d"  +  va_list
      ↓
   ft_printf        →  walks the format string character by character
      ↓
   is it '%' + a known conversion?
      ├── no   →  ft_putchar_fd()          (literal character)
      └── yes  →  ft_handleprint()         (dispatch on the conversion)
                        ↓
                  libft writers  →  ft_putstr_fd / ft_putnbr_fd
                                    ft_putunbr_base_fd / ft_putuhexa_fd
                        ↓
                     write(1, ...)
      ↓
   return: total characters written
```

-----

## Instructions

### Compilation

```bash
git clone <repo_url> ft_printf
cd ft_printf
make
```

This builds `libftprintf.a` at the root of the project. The `libft` submodule is compiled first and archived into the same library, so `libftprintf.a` is self-contained — nothing else needs to be linked.

### Usage

Include the header and link the library:

```c
#include "ft_printf.h"

int	main(void)
{
	int	len;

	len = ft_printf("Hello %s!\n", "world");
	ft_printf("printed %d characters\n", len);
	return (0);
}
```

```bash
cc main.c -L. -lftprintf -I. -o test
./test
```

### Examples

```c
ft_printf("%c", 'A');                 // A
ft_printf("%s", "42");                // 42
ft_printf("%s", NULL);                // (null)
ft_printf("%p", &var);                // 0x7ffee3b4a8
ft_printf("%p", NULL);                // (nil)
ft_printf("%d", -2147483648);         // -2147483648
ft_printf("%u", 4294967295);          // 4294967295
ft_printf("%x", 255);                 // ff
ft_printf("%X", 255);                 // FF
ft_printf("%%");                      // %
```

### Cleaning

```bash
make clean   # Remove object files (project + libft)
make fclean  # Remove everything (libftprintf.a + libft.a + objects)
make re      # Recompile the entire project
```

### Testing

The output and the return value should match the real `printf` exactly. The quickest check is to print both side by side and compare:

```c
int	a = printf("[%s] [%d] [%x]\n", "test", -42, 255);
int	b = ft_printf("[%s] [%d] [%x]\n", "test", -42, 255);
printf("%d / %d\n", a, b);   // both counts must be identical
```

> **Note:** `printf` is line-buffered while `ft_printf` writes immediately, so mixing both in one program can interleave the output out of order. Call `fflush(stdout)` between them when comparing.

Memory-wise, `ft_printf` allocates nothing — it only calls `write`. A leak check should therefore come back completely clean:

```bash
valgrind --leak-check=full --show-leak-kinds=all ./test
```

[back to top](#top)

-----

## Project Structure

```
ft_printf/
├── ft_printf.c        # ft_printf and its conversion dispatcher
├── ft_printf.h        # Public header
├── main.c             # Scratch file for manual testing (not part of the library)
├── libft/             # Custom C library (writers, string and conversion utilities)
├── printf_push/       # Flat copy used for the 42 submission repository
└── Makefile
```

The `printf_push/` directory holds the version submitted to the school's repository: since the subject requires a flat structure, the `libft` functions actually used are copied next to the sources instead of living in their own folder.

[back to top](#top)

-----

## Technical Choices

`ft_printf` walks the format string with a single index. On each character it checks whether it is a `%` immediately followed by one of the supported conversions (`ft_strchr("cspdiuxX%", format[i + 1])`); if so, the conversion is handed to `ft_handleprint` and the index skips both characters. Anything else — including a `%` followed by an unsupported character — is printed literally. This keeps the whole function within the 25-line limit of the 42 norm, with no state machine and no lookahead beyond one character.

Every writer returns the number of characters it wrote, so the total is simply accumulated as the format string is consumed, and `ft_printf` never needs to compute a length twice.

Number conversion is centralized in `ft_putunbr_base_fd`, which takes the base as a string (`"0123456789"`, `"0123456789abcdef"`, `"0123456789ABCDEF"`) and recurses on `n / base_len` and `n % base_len`. Decimal, lowercase hex and uppercase hex are then just three calls with a different base — `%u`, `%x`, `%X` and `%p` all share the same code path. `ft_putuhexa_fd` builds on it by prefixing `0x` for `%p` and selecting the alphabet from the conversion character.

Pointers are read as `unsigned long` so that the full 64-bit address survives on this architecture, and `%p` is special-cased for `NULL` since the address `0` must print `(nil)` rather than `0x0`.

`%d` is handled by `ft_putnbr_fd`, where `INT_MIN` is special-cased: negating it overflows, so the string is written directly.

[back to top](#top)

-----

## Limitations

- No flags (`-`, `0`, `.`, `#`, `+`, ` `) — this is the mandatory part only
- No field width or precision
- No length modifiers (`%ld`, `%lld`, `%zu`, ...)
- No float conversions (`%f`, `%e`, `%g`)
- Output is hardcoded to fd `1`; there is no `ft_dprintf`-style variant
- Write errors are not reported — a failing `write` is not propagated, whereas the real `printf` returns a negative value

[back to top](#top)

-----

## Resources

### Official Documentation

- [printf(3) — Linux man page](https://man7.org/linux/man-pages/man3/printf.3.html)
- [stdarg(3) — variadic function macros](https://man7.org/linux/man-pages/man3/stdarg.3.html)
- [write(2) — Linux man page](https://man7.org/linux/man-pages/man2/write.2.html)
- [ar(1) — static library archiver](https://man7.org/linux/man-pages/man1/ar.1.html)

### Useful References

- [C variadic functions — cppreference](https://en.cppreference.com/w/c/variadic)
- [Static libraries in C](https://www.geeksforgeeks.org/static-vs-dynamic-libraries/)
- [42 Norm](https://github.com/42School/norminette)

### Tools

- [norminette](https://github.com/42School/norminette) — 42 coding style checker
- [Valgrind](https://valgrind.org/) — memory leak detection
- [printfTester](https://github.com/Tripouille/printfTester) / [ft_printf_tester](https://github.com/paulo-santana/ft_printf_tester) — community test suites
- `lldb` / `gdb` — debugging

[back to top](#top)

-----

## Development

### Branch strategy

| Prefix      | Usage               |
|-------------|---------------------|
| `feat/`     | New feature         |
| `fix/`      | Bug fix             |
| `refactor/` | Code refactoring    |
| `test/`     | Tests and debugging |
| `docs/`     | Documentation       |

### Bonus (deferred)

- [ ] Flags `-`, `0`, `.` for all conversions
- [ ] Flags `#`, `+` and space
- [ ] Field width and precision

[back to top](#top)

-----

## AI Usage

AI tools were used responsibly as a learning assistant:

- Explaining complex concepts (variadic functions, base conversion, pointer representation)
- Code review and refactoring suggestions
- Debugging support
- Writing commit messages and documentation structure

All AI-generated content was reviewed, understood, and adapted before use. No code was copy-pasted without full comprehension.

[back to top](#top)

-----

## Authors

- [marudlof](https://codeberg.org/Vusk)

*Built as part of the [42](https://42angouleme.fr/) curriculum.*
