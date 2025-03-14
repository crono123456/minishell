#ifndef ENVIREMENT_H
#define ENVIREMENT_H

# include <stdlib.h>
# include <limits.h>
# include <stdio.h>
# include <unistd.h>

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

char	*ft_strjoin(char *s1, char *s2, size_t s2_size);
char	*ft_strdup(char *str, size_t size);
size_t	ft_strlen(char *str, int c);
int		ft_strcmp(char *s1, char *s2, size_t size);
char	*ft_strstr(char *haystack, char *needle, size_t h_size, size_t n_size);
char	*ft_strchar(char *str, int c);
char	**ft_split(char *str, char target, char *addon);
void	ft_free(char **words);

t_table	*ft_get_envirement(char *v[]);
int		ft_adddefault(t_table **env, char *name);
void	ft_printenv(t_table *env);
void	ft_printexport(t_table *env);

#endif