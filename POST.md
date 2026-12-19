Reviewing My C printf with AI

1. Introduction
This post covers _printf, my simplified version of the C printf function, written for the Holberton printf project. It supports %c, %s, %d, %i and %%. The scope of the analysis is the whole codebase: main.h, _printf.c and README.md.

2. Focus Area
Selected focus area: Error Handling & Edge Cases.

printf receives input that the compiler cannot check at runtime, so bad input can cause undefined behavior or crashes. My code handles NULL in %s, avoids overflow on INT_MIN by using unsigned int, and checks for a % at the end of the format string.

3. AI Prompt
You are acting as a code reviewer for a C project. Below is a complete implementation of printf (_printf) written in C (gnu89). Please review it. Do not rewrite, optimize, or fix the code, and do not provide corrected code. I only want a written review.

Give feedback on each of the following areas:

1. Code structure and readability
2. Logical correctness
3. Memory safety and low-level concerns
4. Edge cases and undefined behavior
5. Efficiency and architectural decisions

For each point you raise, explain your reasoning and state how confident you are.

--- main.h ---
#ifndef MAIN_H
#define MAIN_H

#include <stdarg.h>

int _putchar(char c);
int print_str(char *s);
int print_int(int n);
int _printf(const char *format, ...);

#endif

--- _printf.c ---
#include <unistd.h>
#include "main.h"

/**
 * _putchar - writes a character to stdout
 * @c: the character
 *
 * Return: 1 on success, -1 on error
 */
int _putchar(char c)
{
	return (write(1, &c, 1));
}

/**
 * print_str - prints a string
 * @s: the string
 *
 * Return: number of characters printed
 */
int print_str(char *s)
{
	int count = 0;

	if (s == NULL)
		s = "(null)";
	while (*s)
		count += _putchar(*s++);
	return (count);
}

/**
 * print_num - prints an unsigned number
 * @n: the number
 *
 * Return: number of characters printed
 */
static int print_num(unsigned int n)
{
	int count = 0;

	if (n / 10)
		count += print_num(n / 10);
	count += _putchar('0' + n % 10);
	return (count);
}

/**
 * print_int - prints an int
 * @n: the number
 *
 * Return: number of characters printed
 */
int print_int(int n)
{
	int count = 0;
	unsigned int num;

	if (n < 0)
	{
		count += _putchar('-');
		num = (unsigned int)(-(n + 1)) + 1;
	}
	else
		num = n;
	return (count + print_num(num));
}

/**
 * _printf - produces output according to a format
 * @format: the format string
 *
 * Return: number of characters printed, or -1 on error
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i, count = 0;

	if (format == NULL)
		return (-1);
	va_start(args, format);
	for (i = 0; format[i]; i++)
	{
		if (format[i] != '%')
		{
			count += _putchar(format[i]);
			continue;
		}
		i++;
		if (format[i] == '\0')
		{
			va_end(args);
			return (-1);
		}
		if (format[i] == 'c')
			count += _putchar(va_arg(args, int));
		else if (format[i] == 's')
			count += print_str(va_arg(args, char *));
		else if (format[i] == 'd' || format[i] == 'i')
			count += print_int(va_arg(args, int));
		else if (format[i] == '%')
			count += _putchar('%');
		else
		{
			count += _putchar('%');
			count += _putchar(format[i]);
		}
	}
	va_end(args);
	return (count);
}

--- README.md ---
# holbertonschool-printf

Custom implementation of `printf`.

## Prototype

    int _printf(const char *format, ...);

Returns the number of characters printed, or -1 on error.

## Specifiers

`%c` `%s` `%d` `%i` `%%`

## Compilation

    gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c

## Author

saraw-cs

4. Summary of AI Feedback
The AI said my code is well organized and confirmed that NULL strings, a NULL format, INT_MIN and a trailing % are handled. Its main complaint was that write errors are not handled: _putchar can return -1, and the other functions add it to the character count without checking. It also said the int counter could overflow with very large output.

5. Critical Evaluation
- Correct and useful: NULL strings, a NULL format, INT_MIN and a trailing % are handled, as the AI says. It also correctly found that write errors are not handled: _putchar can return -1, and the other functions add it to the count without checking. The int counter could overflow with very large output.
- Too general: comments about the header, the modular design and the lightweight implementation could fit almost any small C project.
- Overstated: the AI says NULL strings are handled safely, but my code only checks for NULL, not other invalid pointers.
- Focus area: I agree that INT_MIN, NULL and a trailing % are handled. The main weakness I found is that write failures are not propagated.
- Uncertainty: I did not test extremely large output, so the counter overflow is only a potential issue.

6. Reflection on AI as a Reviewer
The AI was useful for finding the write error problem and confirming the edge cases. But some of its comments were general, and it called NULL handling safe when it only covers NULL pointers. In low-level C, a claim like that can make a reviewer stop checking.

7. Conclusion
AI can help as a first review of systems code, but its claims need to be checked before trusting them.
