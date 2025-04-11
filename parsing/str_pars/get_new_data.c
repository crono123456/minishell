#include "str_pars.h"

int	ft_add_between(t_data **befor, t_data *after, t_data *ndata, t_data **data)
{
	t_data	*last;

	last = ft_get_last(ndata);
	if (*befor != 0)
		(*befor)->next = ndata;
	else
		*data = ndata;
	last->next = after;
	*befor = last;
	return (1);
}

int	ft_true_f(char *str, int i)
{
	char	c;

	if (!ft_is_it_in(str, '*'))
		return (0);
	while (str[i])
	{
		c = ft_get_qout(str[i]);
		if (c != 0 && c != '(' && c != ')')
		{
			while (str[i] && str[i] != c)
			{
				if (str[i] == '*')
					return (0);
				i++;
			}
			if (str[i] == c)
				i++;
			if (!str[i])
				return (0);
			c = 0;
		}
		i++;
	}
	return (1);
}

int	ft_mstru(t_data **ndata, t_others **nothers, t_data **l)
{
	int	n;

	*ndata = 0;
	*nothers = 0;
	if (!ft_get_all((void **)nothers, sizeof(t_others), 0))
		return (0);
	if (!ft_init(nothers, ft_envirement()))
		return (0);
	if (ft_is_it_in((*l)->content, '$'))
	{
		n = ft_get_env((*l)->content, nothers, &(*l)->content, 1);
		if (!n)
			return (0);
		else if (n == 5)
			(*l)->content = NULL;
	}
	return (1);
}

int	ft_apply_remove(t_data *l, t_data **befor)
{
	char	*content;

	if (!ft_strdup_str_env(l->content, ft_strlen(l->content), 0, &content))
		return (0);
	l->content = content;
	*befor = l;
	return (1);
}

int	ft_apply_expanding(t_data *l, t_data **befor, t_data *after, t_data **data)
{
	t_others	*nothers;
	t_data		*ndata;
	char		*content;

	if (!ft_mstru(&ndata, &nothers, &l))
		return (0);
	content = l->content;
	if (ft_space_in(content, 0, 0))
	{
		if (!ft_separate_env(content, ndata, &nothers, 0))
			return (0);
		if (!ft_add_between(befor, after, ndata, data))
			return (0);
	}
	return (1);
}

int	ft_get_new_data(t_data **data)
{
	t_data	*after;
	t_data	*befor;
	t_data	*old;

	old = *data;
	befor = NULL;
	while (old)
	{
		after = old->next;
		ft_apply_expanding(old, befor, after, data);
		old = old->next;
	}
	return (1);
}