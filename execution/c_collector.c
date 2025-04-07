#include "execution.h"

t_collector	*ft_get_collector()
{
	static t_collector	collector;

	return (&collector);
}