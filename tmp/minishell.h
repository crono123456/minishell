#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdarg.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <fcntl.h>
# include <readline/readline.h>
# include <sys/stat.h>
# include "envirement/envirement.h"

# define BUFFER_SIZE 1024

typedef struct s_data
{
	char			*content;
	int				type;
	struct s_data	*next;
}					t_data;

int	ft_get_next_line(int fd, char **line);

void	ft_printf(int fd, char *format, ...);

char	*ft_strjoin(char *s1, char *s2, size_t s2_size);
char	*ft_strdup(char *str, size_t size);
int		ft_checkcmd(char	*cmd, char **path, char	**result);
size_t	ft_strlen(char *str, int c);
int		ft_strcmp(char *s1, char *s2, size_t size);
char	*ft_strstr(char *haystack, char *needle, size_t h_size, size_t n_size);
char	*ft_strchar(char *str, int c);
char	**ft_split(char *str, char target, char *addon);
void	ft_free(char **words);

#endif
