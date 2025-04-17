#include "ft_str.h"

void	ft_printf(int fd, char *str, char **args)
{
	size_t	i;

	i = 0;
	while (*str)
	{
		if (*str == '%' && *(str + 1) == 's')
		{
			str++;
			write (fd, args[i], ft_strlen_str(args[i], 0));
			i++;
		}
		else
			write(fd, str, 1);
		str++;
	}
}
