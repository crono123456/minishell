#include "ft_str.h"

void	ft_printf(int fd, char *str, ...)
{
	va_list	l;
	char	*tmp;

	va_start(l, str);
	while (*str)
	{
		if (*str == '%' && *(str + 1) == 's')
		{
			str++;
			tmp = va_arg(l, char *);
			write (fd, tmp, ft_strlen_str(tmp, 0));
		}
		else
			write(fd, str, 1);
		str++;
	}
}
