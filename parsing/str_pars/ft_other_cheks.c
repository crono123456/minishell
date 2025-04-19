#include "../parsing.h"

int	ft_special(int type, int w)
{
	if (w == 1)
		return (type == 5 || type == 3 || type == 4 || type == 6);
	return (type == 7 || type == 8 || type == 10);
}
