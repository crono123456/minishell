#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdio.h>
# include <unistd.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <stdlib.h>
# include <sys/wait.h>

typedef struct	s_data
{
	char			**para;
	size_t			num;
	struct s_athers	*ather;
}			t_data;

typedef struct	s_athers
{
	char			**para;
	size_t			num;
	struct	s_athers *next;
}	t_athers;


char		*ft_get_command(char *str, t_data **data);
char		ft_get_char(char *str);
int			ft_count_data(char *str, char c);
size_t		ft_strlen(const char *str);
char		*ft_strdup(char *str, size_t size);
char		**ft_split(char const *s, char c);
char		*ft_strjoin(char *s1, char *s2);
t_athers	*ft_new_list(char **param);
int			ft_executecmd(char	*argv[], char *env[]);
char		*ft_get_separate(char *str, char c, int num, int j);
char		**ft_getN1(char *text, int sum);
int			ft_get_numqout(char *str, int i, char c, int k);
int			ft_get_count(char *str, char c, int num, int j);
t_athers	*ft_add_list_back(t_athers **head, t_athers *new);


#endif