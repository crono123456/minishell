#include "built_in.h"

int	ft_execute(t_data *data)
{
	t_collector	*collector;

	collector = ft_get_collector();
	if (!ft_convert_to_chunks(data, &collector->chunks))
		return (0);
	if (!ft_execute_chunks())
		return (ft_destroy_chunks(collector->chunks), 0);
	ft_destroy_chunks(collector->chunks);
	collector->chunks = NULL;
	return (1);
}

int	ft_treat_prompt(char *str)
{
	t_data		*data;
	t_others 	*o;

	if (!str)
		return (ft_printf(1, "exit\n"), 0);
	if (*str)
		add_history(str);
	if (!ft_get_comands(str, &data, ft_envirement(), &o))
		return (0);
	if (!data)
		return (1);
	if (!ft_execute(data))
		return (0);
	ft_get_all(NULL, 0, 1);
	return (1);
}

int	ft_check_for_double_recursion(char *str)
{
	size_t	i;
	size_t	lvl;
	int		issep;	

	if (!ft_strchr_str(str, ft_strlen_str(str, 0), '('))
		return (1);
	i = 0;
	issep = 0;
	lvl = 0;
	while (str[i])
	{
		if (str[i] == '(')
			lvl++;
		else if (str[i] == ')')
			lvl--;
		if (!lvl && (str[i] == '|' || (str[i] == '|' && str[i + 1] == '|') || (str[i] == '&' && str[i + 1] == '&')))
			issep = 1;
		i++;
	}
	return (issep);
}

int	ft_parenthesis(char *name)
{
	size_t	size;
	char	*prompt;
	t_collector	*collector;

	ft_get_all(NULL, 0, 1);
	collector = ft_get_collector();
	ft_destroy_chunks(collector->chunks);
	collector->chunks = NULL;
	size = ft_strlen_str(name, 0) - 2;
	prompt = ft_strdup_str(&name[1], size);
	if (!ft_check_for_double_recursion(prompt))
		return (free(prompt), 1);
	if (!prompt)
		return (1);
	if (!ft_treat_prompt(prompt))
		return (free(prompt), 1);
	free(prompt);
	return (0);
}
