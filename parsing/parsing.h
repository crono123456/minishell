#ifndef PARSING_H
# define PARSING_H


# include <stdio.h>
# include <unistd.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <stdlib.h>
# include <sys/wait.h>
# include "../envirement/envirement.h"
# include "../str/ft_str.h"

#define GREEN   "\x1b[32m"
#define RESET   "\x1b[0m"

typedef struct s_data
{
	char			*content;
	char			c;
	int				first;
	int				type;
	struct s_data	*next;
}	t_data;

typedef struct	s_others
{
	int			first;
	char		c;
	char		*string;
	int			i;
	int			type;
	int			end;
	int			position;
	char		*str;
	t_table		*item;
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

typedef struct s_all
{
	void			*str;
	struct s_all	*next;
}	t_all;

int			ft_get_str_env(char	*rtn, t_data **data, size_t n);
char		*ft_strdup_e(char *str, size_t size, char c);
int			ft_is_alpha(char c);
int			ft_other_token(char c);
int			ft_space(char c);
char		ft_get_qout(char c);
char		*ft_join_with_char(char *s1, char c);
void		ft_re_init(t_init **init);
char		ft_get_char_rv(char c);
int			ft_space_in(char *str, size_t i, char c);
int			ft_separate_env(char *rtn, t_data **data);
int			ft_get(t_others **others, char *text, t_data **data, int j);
int			ft_get_help(t_others **others, char *text, t_data **data);
size_t		ft_strlen(const char *str);
char		*ft_strdup_pars(char *str, size_t size, size_t i, char c);
t_data		*ft_new_list(char *param, int istoken);
void		ft_add_list_back(t_data **head, t_data *new);
int			ft_get_comands(char *text, t_data **data, t_table **item, t_others **others);
int			ft_get_token(char *text, int l, int i, int j);
int			ft_get_env(char *str, t_others **others, char **rtn);
int			ft_is_it_in(char *str, char token);
char		*ft_remove_token(char *str, int i, int j);
char		*ft_strjoin(char *s1, char *s2, int i, int j);
int			ft_strdup_env(char *str, size_t size, size_t i,char **dest);	
char    	*ft_name(char *str, char *dest, int i, int j);
char		*ft_strjoin_pars(char **s1, char *s2, int i, int j);
int 		ft_init(t_others **others, t_table **item);
char		*ft_strdup(char *str, size_t size);
int			ft_get_type(char c, int i);
int			ft_get_string(t_data **data, char *text, t_others **others);
int			ft_check(char *text);
int			ft_get_position(char *text, char c, int position, int i);
int			ft_print_errors(char *str, int nbrerr);
int			ft_yes(char *str);
char		ft_special_chars(char c);
int			ft_get_result(char *text, t_others **others,
			char *str, char **result);
int			ft_get_text(char *str, t_others **others, char **text, char **dest);
int			ft_get_rtn(t_others **others, char *str, char **rtn, int n);
int			ft_dont_expand(t_others **others, int l, int j, char **rtn);
int			ft_join_with_string(t_others **others
		, char *str, char	**rtn, int j);
int			ft_separate_with_char_help(t_others **others, char *text);
int			ft_get_s(char *text, t_others **others, char *rtn, int n);
int			ft_get_chr(char chr, t_others **others, char *text, int n);
char		ft_check_chr(char *text, t_others **others, char chr);
int			ft_get_all(void **str, size_t size, int bo);

#endif