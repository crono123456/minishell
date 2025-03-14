#include "envirement.h"

void	ft_destroytable(t_table *table)
{
	t_table	*tmp;
	while (table)
	{
		tmp = table->next;
		free(table->key);
		free(table->value);
		table = tmp;
	}
}

t_table   *ft_initrow(char *key, char *value, int visibility)
{
	t_table	*row;

	row = malloc(sizeof(t_table));
	if (!row)
		return (NULL);
	row->key = key;
	row->value = value;
	row->visibility = visibility;
	row->next = NULL;
	return (row);
}

t_table	*ft_getrow(t_table *table, char *key)
{
	while (table)
	{
		if (!ft_strcmp(table->key, key, ft_strlen(key, 0) + 1))
			return (table);
		table = table->next;
	}
	return (NULL);
}

char	*ft_get_value(t_table *env, char *key)
{
	t_table	*row;

	row = ft_getrow(env, key);
	if (!row)
		return (NULL);
	return (row->value);
}

t_table	*ft_getrowbefor(t_table	*table, char *key)
{
	t_table	*befor;

	befor = NULL;
	while (table)
	{
		if (ft_strcmp(table->key, key, ft_strlen(key, 0) + 1) < 0 && (!befor || ft_strcmp(table->key, befor->key, ft_strlen(befor->key, 0) + 1) > 0))
			befor = table;
		table = table->next;
	}
	return (befor);
}

int	ft_addrow(t_table **table, char *key, char *value, int visibility)
{
	t_table	*tmp;
	t_table	*befor;

	tmp = ft_getrow(*table, key);
	if (tmp)
		return (free(tmp->value), tmp->value = value, tmp->visibility = visibility, 1);
	tmp = ft_initrow(key, value, visibility);
	if (!tmp)
		return (0);
	befor = ft_getrowbefor(*table, key);
	if (!befor)
	{
		tmp->next = *table;
		*table = tmp;
	}
	else
	{
		tmp->next = befor->next;
		befor->next = tmp;
	}
	return (1);
}
