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
	degree--;
	if (degree > 1 || degree == 0)
		ft_destroy_chunks(&c->chunks);
	degree--;
	if (degree > 2 || degree == 0)
		ft_destroychildren(&c->child_processes);
}
