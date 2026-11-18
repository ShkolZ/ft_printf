*This project has been created as part of the 42 curriculum by vbertych.*

# ft_printf

## Description

`ft_printf` is a recreation of the C standard library function `printf()`.
The goal of the project is to learn how variadic functions work in C
(`<stdarg.h>`: `va_start`, `va_arg`, `va_end`) and to build a small,
reusable formatted-output function that can be added to `libft` and used in
later projects.

The function has the same prototype as the original:

```c
int ft_printf(const char *format, ...);
```

It writes the formatted output to the standard output and returns the number
of characters printed.

### Supported conversions

| Conversion | Prints |
|------------|--------|
| `%c` | a single character |
| `%s` | a string (`(null)` for a `NULL` pointer) |
| `%p` | a `void *` pointer in hexadecimal, prefixed with `0x` (`(nil)` for `NULL`) |
| `%d` | a signed decimal integer |
| `%i` | a signed decimal integer |
| `%u` | an unsigned decimal integer |
| `%x` | an unsigned integer in lowercase hexadecimal |
| `%X` | an unsigned integer in uppercase hexadecimal |
| `%%` | a literal percent sign |

An unknown conversion character is printed as-is together with its `%`
(for example `%k` prints `%k`).

## Instructions

### Compilation

The project is built as a static library, `libftprintf.a`:

```sh
make        # build libftprintf.a
make clean  # remove the object files
make fclean # remove the object files and libftprintf.a
make re     # rebuild from scratch
```

Everything is compiled with `cc -Wall -Wextra -Werror`.

### Usage

Include the header and link the library:

```c
#include "ft_printf.h"

int main(void)
{
	int	len;

	len = ft_printf("%s is %d years old, hex: %x, ptr: %p\n",
			"Bob", 42, 255, (void *)&len);
	ft_printf("printed %i characters %c\n", len, '!');
	return (0);
}
```

```sh
cc -Wall -Wextra -Werror main.c libftprintf.a -o program
./program
```

## Algorithm and data structure

### How it works

1. **Single pass over the format string.** `ft_printf` walks `format` one
   character at a time with an index. Ordinary characters are written
   immediately. When a `%` is found, the next character is the conversion
   specifier.
2. **Dispatch.** `choose_operation()` receives the specifier and the
   `va_list` and calls the matching printing function. Each call takes the
   next argument with `va_arg`, using the type the conversion requires
   (`int` for `%c %d %i`, `unsigned int` for `%u %x %X`, `char *` for `%s`,
   `void *` for `%p`).
3. **Printing numbers.** All integers go through one recursive routine that
   converts a number into any base, given as a string of digits:
   - `"0123456789"` for `%d %i %u`
   - `"0123456789abcdef"` / `"0123456789ABCDEF"` for `%x` / `%X` / `%p`

   The function first recurses on `nb / base` and then writes
   `base_str[nb % base]`, so the digits come out from most significant to
   least significant without needing a temporary buffer to reverse them.
   Signed values are handled as `long`, so `INT_MIN` can be negated safely.
   `%p` casts the pointer to `uintptr_t`, writes `0x` and prints it with the
   unsigned hexadecimal routine.
4. **Counting.** Every printing function returns (or adds to a counter) the
   number of bytes it wrote. `ft_printf` sums these values and returns the
   total, just like `printf`.

### Data structures

- **`va_list`** holds the variadic arguments and is passed to the dispatcher,
  so each conversion takes exactly one argument in order.
- **Base strings used as lookup tables.** The digit for a remainder `r` is
  `base_str[r]`, so one function handles decimal, lowercase hex and
  uppercase hex. The base string is validated once (`check_valid`: at least
  two characters, no duplicates, no `+`/`-`).
- **An `int` counter** passed by pointer through the recursion keeps the
  number of written characters.

### Why this approach

- **No memory allocation.** Output goes straight to `write(1, ...)`, so
  there is nothing to `malloc` or `free` and no risk of leaks.
- **Simple and readable.** A linear scan plus a dispatch function is the
  most direct mapping of the `printf` specification. Adding a new
  conversion means adding one branch.
- **One number routine for every base.** Generic base conversion avoids
  duplicating code for decimal and hexadecimal output.
- **Recursion is cheap here.** The depth is at most the number of digits
  (at most 16 levels for a 64-bit pointer in hex, about 20 in decimal), so
  there is no stack-size concern, and it removes the need to reverse a
  buffer.
- **Trade-off:** writing character by character calls `write` more often
  than a buffered implementation would. For the scope of this project,
  simplicity and correctness were preferred over raw speed.

## Resources

- `man 3 printf`: behaviour of the format specifiers and the return value
- `man 3 stdarg`: `va_start`, `va_arg`, `va_copy`, `va_end`
- `man 2 write`
- [cppreference: printf](https://en.cppreference.com/w/c/io/fprintf)
- [cppreference: variadic arguments](https://en.cppreference.com/w/c/variadic)
- The ISO C standard (C99, section 7.19.6.1, *The fprintf function*)

### AI usage

AI (Claude) was used to help write and structure this README: the
description of the algorithm and the formatting of the sections. It was also
used to compare `ft_printf`'s output and return values against the real
`printf` with a test `main`. The source code of the library was written
without AI.
