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
