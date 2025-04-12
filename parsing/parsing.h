#ifndef PARSING_H
# define PARSING_H


# include <stdio.h>
# include <unistd.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <stdlib.h>
# include <sys/wait.h>
# include "../envirement/envirement.h"
# include "../wildcard/wildcard.h"
# include "../wildcard/wildcard.h"
# include <fcntl.h>
# include <dirent.h>

# define GREEN   "\x1b[32m"
# define RESET   "\x1b[0m"

typedef struct s_data
{
	char			*content;
	char			c;
	int				first;
	int				type;
	struct s_data	*next;
}	t_data;

typedef struct s_all
{
	void			*str;
	struct s_all	*back;
	struct s_all	*next;
}	t_all;

typedef struct s_others
{
	int				first;
	char			c;
	char			*string;
	int				i;
	int				type;
	int				hd;
	int				position;
	char			*str;
	t_table			*item;
	struct s_init	*init;
}	t_others;

typedef struct s_init
{
	int		i;
	int		end;
	int		first;
	char	c;
	int		boo;
	char	*string;
}	t_init;

#endif
