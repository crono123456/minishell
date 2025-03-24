#ifndef ENVIREMENT_H
# define ENVIREMENT_H

# include <stdlib.h>
# include <linux/limits.h>
# include <stdio.h>
# include <unistd.h>
# include "../str/ft_str.h"

typedef struct s_table
{
	struct s_table	*next;
	char			*key;
	char			*value;
	int				visibility;
}					t_table;

int		ft_addrow(t_table **table, char *key, char *value, int visibility);
t_table	*ft_getrow(t_table *table, char *key);
char	*ft_get_value(t_table *env, char *key);
void	ft_destroytable(t_table *table);

long	ft_atol(char *str);
void	ft_itoa(int nbr, char *out);

int		ft_update_shell_lvl(t_table **env);
int		ft_addcopy_to_env(t_table **table, char *key,
			char *value, int visbility);

int		ft_get_envirement(char *v[], t_table **envirement);
int		ft_adddefault(t_table **env, char *name);
void	ft_printenv(t_table *env);
void	ft_printexport(t_table *env);
char	**ft_get_argenv(t_table *env);

#endif