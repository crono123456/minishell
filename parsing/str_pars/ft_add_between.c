#include "../expanding/expanding.h"

int	ft_add_between(t_data *befor, t_data *after, t_data *ndata, t_data **data)
{
	t_data	*last;

	last = ft_get_last(ndata);
	if (befor != 0)
		befor->next = ndata;
	else
		*data = ndata;
	last->next = after;
	return (1);
}

int	ft_true_f(char *str)
{
	int		i;
	char	c;

	i = 0;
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
	return (0);
}

int	ft_mstru(t_data **ndata, t_others **nothers, char **content)
{
	*ndata = 0;
	*nothers = 0;
	if (!ft_get_all((void **)ndata, sizeof(t_data), 0))
		return (0);
	if (!ft_get_all((void **)nothers, sizeof(t_others), 0))
		return (0);
	if (!ft_init(nothers, ft_envirement()))
		return (0);
	if (ft_is_it_in(*content, '$'))
	{
		if (!ft_get_env(*content, nothers, content, 0))
			return (0);
	}
	return (1);
}

int	ft_apply_remove(char **content, t_data **data, t_data *befor)
{
	*content = ft_strdup_str_env(*content, ft_strlen(*content), 0, 0);
	if (!content)
		return (0);
	if (befor)
		befor->next->content = *content;
	else
		(*data)->content = *content;
	return (1);
}

int	ft_apply_parsing(char *content , t_data *befor, t_data *after, t_data **data)
{
	t_others	*nothers;
	t_data		*ndata;

	if (!ft_mstru(&ndata, &nothers, &content))
		return (0);
	if (ft_is_it_in(content, '$') && ft_get_env(content, &nothers, &content, 0))
		return (0);
	printf("---->%s\n", content);
	if (ft_true_f(content))
	{
		if (ft_is_it_in(content, '\'') || ft_is_it_in(content, '"'))
			content = ft_strdup_str_env(content, ft_strlen(content), 0, 0);
		// printf("----------->%s\n", content);
		if (!content)
			return (0);
		if (ft_get_wildcard(0, content, &content) == 0)
			return (0);
		if (!content)
			return (1);
		if (!ft_separate_env(content, &ndata, &nothers, 0))
			return (0);
		ft_add_between(befor, after, ndata, data);
	}
	else
	{
		if (!ft_apply_remove(&content, data, befor))
			return (0);
	}
	return (1);
}
