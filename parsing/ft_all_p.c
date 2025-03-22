#include "parsing.h"

void	ft_free(char **str)
{
	if (*str)
	{
		free(*str);
		*str = 0;
	}
}

void	ft_free_all(t_all **all)
{
	t_all	*tmp;

	while (*all)
	{
		tmp = *all;
		*all = (*all)->next;
		free(tmp->str);
		free(tmp);
	}
	*all = 0;
}

t_all	*ft_last(t_all *all)
{
	while (all && all->next)
		all = all->next;
	return (all);
}

void	ft_add_all(t_all **head, t_all *new)
{
	if (!new || !head)
		return ;
	if (!*head)
		*head = new;
	else
		ft_last(*head)->next = new;
}

int	ft_get_all(void **str, size_t size, int bo)
{
	t_all			*node;
	static t_all	*head;

	head = 0;
	if (bo == 0)
	{
		node = malloc(sizeof(t_all));
		if (!node)
			return (0);
		*str = malloc(size);
		if (!*str)
		{
			free(node);
			return (0);
		}
		node->str = *str;
		node->next = NULL;
		ft_add_all(&head, node);
	}
	else
		ft_free_all(&head);
	return (1);
}
