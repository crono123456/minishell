#include "parsing.h"

int	main(int arc, char **arv, char **env)
{
	char	*string;
    // char    *name;
	t_data	*data;
	t_table	*item;
    t_others	*others;

    data = 0;
    item = 0;
    others = 0;
    (void)arc;
	if (!ft_get_envirement(env, &item) || !ft_adddefault(&item, arv[0]))
        return (1);
	while (1)
	{
        // name = ft_name(ft_get_item_value(item, "PWD"), ": ✗➜ ", 0 ,0);
		string = readline(GREEN"Minishell: ✗➜ "RESET);
        if (!string)
            return (write(1,"exit\n", 5),ft_destroytable(item) , ft_get_all(0, 0, 1),0);
		add_history(string);
		ft_get_comands(string, &data, &item, &others);
        free(string);
        ft_get_all(0, 0, 1);
    }
    ft_get_all(0, 0, 1);
    ft_destroytable(item);
	return (0);
}
