#include "execution.h"

void	ft_destroy_chuncs(t_data_chunc *chuncs)
{
	t_data_chunc	*tmp;

	while (chuncs)
	{
		tmp = chuncs->next;
		free(chuncs);
		chuncs = tmp;
	}
}

t_data_chunc	*ft_init_chunc(t_data *start, t_data *finish, int type)
{
	t_data_chunc	*chunc;

	chunc = malloc(sizeof(t_data_chunc));
	if (!chunc)
		return (NULL);
	chunc->chunc = start;
	finish->next = NULL;
	chunc->next = NULL;
	chunc->type = type;
	return (chunc);
}

int	ft_addchunc(t_data_chunc **chuncs, t_data *start, t_data *finish, int type)
{
	t_data_chunc	*chunc;
	t_data_chunc	*tmp;

	chunc = ft_init_chunc(start, finish, type);
	if (!chunc)
		return (0);
	if (!*chuncs)
		return (*chuncs = chunc, 1);
	tmp = *chuncs;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = chunc;
	return (1);
}
