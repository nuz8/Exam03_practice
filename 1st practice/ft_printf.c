#include <unistd.h>
#include <stdarg.h>

int	ft_printf(char *str, ...);
int	ptf(char *str, va_list args, int i, int n);
int	putstr(char *str, int i);
int	putnum(long num, int base);

int	ft_printf(char *str, ...)
{
	va_list	args;
	int		printed;

	va_start(args, str);
	printed = ptf(str, args, 0, 0);
	va_end(args);
	return (printed);
}

int	ptf(char *str, va_list args, int i, int n)
{
	if (!str[i])
		return (n);
	if (str[i] == '%' &&  str[i + 1] == 's')
		return ptf(str, args, i + 2, n + putstr(va_arg(args, char *), 0));
	if (str[i] == '%' &&  str[i + 1] == 'd')
		return ptf(str, args, i + 2, n + putnum(va_arg(args, int), 10));
	if (str[i] == '%' &&  str[i + 1] == 'x')
		return ptf(str, args, i + 2, n + putnum(va_arg(args, int), 16));
	write(1, &str[i], 1);
	return ptf(str, args, i + 1, n + 1);
}

int	putstr(char *str, int i)
{
	if (!str)
		return (putstr("(null)", i));
	if (!str[i])
		return (i);
	write(1, &str[i], 1);
	return (putstr(str, i + 1));
}

int	putnum(long num, int base)
{
	char	*b = "0123456789abcdef";

	if (num < 0 && base == 10)
		return (write(1, "-", 1) + putnum(num * -1, base));
	if (num < 0 && base == 16)
		return (putnum((unsigned int)num, base));
	if (num/base == 0)
		write(1, &b[num % base], 1);
	return (putnum(num / base, base) + putnum(num % base, base));
}

int	main(void)
{
	char	*name = "Ram";
	int		role = 255;
	int		marks = 80;

	
	ft_printf("%s with role %x got %d marks.\n", name, role, marks);
	return (0);
}