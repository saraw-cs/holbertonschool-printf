#include <limits.h>
#include <stdio.h>
#include "main.h"

int main(void)
{
	int a, b;

	a = _printf("%c|%s|%d|%i|%%\n", 'H', "hi", -762534, INT_MIN);
	b = printf("%c|%s|%d|%i|%%\n", 'H', "hi", -762534, INT_MIN);
	printf("%d %d\n", a, b);
return (0);
}
