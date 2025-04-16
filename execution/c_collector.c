#include "execution.h"

t_collector	*ft_get_collector(void)
{
	static t_collector	collector;

	return (&collector);
}

void	ft_clean_collector(int degree)
{
	t_collector *c;
	c = ft_get_collector();
	if (degree - 4 >= 0)
	{
		ft_free_int();
		degree -= 4;
	}
	if (degree - 2 >= 0)
	{
		ft_destroychildren(&c->child_processes);
		degree -= 2;
	}
	if (degree - 1 >= 0)
		ft_destroy_chunks(&c->chunks);
}
