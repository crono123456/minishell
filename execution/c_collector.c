#include "execution.h"

t_collector	*ft_get_collector(void)
{
	static t_collector	collector;

	return (&collector);
}