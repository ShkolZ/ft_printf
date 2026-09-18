#include <stdio.h>
#include "ft_printf.h"

int main()
{
	char c;

	printf("%p\n", &c);
	ft_printf("%p\n", &c);
	printf("%s\n", "z");
	ft_printf("%s\n", "za");
	printf("%c\n", 'z');
	ft_printf("%c\n", 'z');
	printf("%i\n", 100);
	ft_printf("%i\n", 100);
	printf("%X\n", -100000);
	ft_printf("%X\n", -100000);
	printf("%u\n", -123);
	ft_printf("%u\n", -123);
}