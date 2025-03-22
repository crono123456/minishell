#include "parsing.h"

t_data	*ft_get_last(t_data *data)
{
	if (!data)
		return (0);
	while (data)
	{
		if (!data->next)
			break ;
		data = data->next;
	}
	return (data);
}

void	ft_add_list_back(t_data **head, t_data *new)
{
	t_data	*last;

	if (!new || !head)
		return ;
	last = *head;
	if (last)
	{
		last = ft_get_last(*head);
		last->next = new;
	}
	else
		*head = new;
}
