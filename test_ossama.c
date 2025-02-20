#include "minishell.h"

int	main()
{
	char	*string;
	t_data	*data;

	while (1)
	{
		data = malloc(sizeof(data));
		string = readline("➞ minishell> $💡 ");
		// printf("%s\n", ft_get_command(string));
		ft_get_command(string, &data);
		free(data);
	}
	return (0);
}