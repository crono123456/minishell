#include "minishell.h"

int	ft_checkcmd(char	*cmd, char **path, char **result)
{
	int		i;
	char	*tmp;

	if (!ft_strcmp(cmd, "./", 2))
	{
		tmp = ft_strdup(cmd, ft_strlen(cmd, 0));
		if (!tmp)
			return (0);
		if (access(tmp, X_OK) == -1)
			return (free(tmp), *result = NULL, 1);
		return (*result = tmp, 1);
	}
	i = 0;
	while (path[i])
	{
		tmp = ft_strjoin(path[i], cmd, ft_strlen(cmd, 0));
		if (!tmp)
			return (0);
		if (access(tmp, X_OK) == 0)
			return (*result = tmp, 1);
		free(tmp);
		i++;
	}
	*result = cmd;
	return (1);
}
