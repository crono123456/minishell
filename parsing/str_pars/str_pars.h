#ifndef STR_PARS_H
# define STR_PARS_H

# include "../parsing.h"
# include "../expanding/expanding.h"

// int 	ft_exit(t_data *data);
// int 	ft_echo(t_data **data);
t_data	*ft_get_last(t_data *data);
int		ft_check(char *text);
int		ft_is_it_in(char *str, char c);
int		ft_get_type(char c, int i);
char	ft_get_qout(char c);
char	ft_get_char_rv(char c);
void	ft_add_list_back(t_data **head, t_data *newnode);
int		ft_get_all(void **str, size_t size, int bo);
int		ft_skip_space(char *text);
int		ft_rm_p(char *text, int l, int n);
int		ft_get_ather_qo(char *text);
int		ft_last_str(char *text, int n);
int		ft_get_p(char *text, int n, int num, int l);
int		ft_separate_with_char_help(t_others **others, char *text, t_data *data);
int		ft_get_s(char *text, t_others **others, int n);
int		ft_get_chr(char chr, t_others **others, char *text, int n);
char	ft_check_chr(char *text, t_others **others, char chr);
int		ft_get_comands(char *text, t_data **data,
			t_table **item, t_others **others);
void	get_start_value(int *i, int *type);
void	ft_re_init(t_init **init);
int		ft_init(t_others **others, t_table **item);
t_data	*ft_new_list(char *param, int type);
int		ft_special(int type, int w);
int		ft_print_errors(char *str, int nbrerr);
int		ft_space_in(char *str, size_t i, char c);
int		ft_get(t_others **others, char *text, t_data **data, int j);
char	*ft_remove_token(char *str, int i, int j);
size_t	ft_strlen(const char *str);
int		ft_strdup_env(char *str, size_t size, size_t i, char **dest);
char	*ft_strdup(char *str, size_t size);
int		ft_get_string(t_data **data, char *text, t_others **others);
char	ft_get_rv(char chr);
int		ft_get_position(char *text, char c, int i);
int		ft_from_env(t_others **others, char *str, char **string);
char	*ft_join_with_char(char *s1, char c);
char	*ft_strjoin(char *s1, char *s2, int i, int j);
int		ft_space(char c);
int		ft_other_token(char c);
int		ft_get_token(char *text, int l, int i, int j);
int		ft_apply_parsing(char *content , t_data *befor, t_data *after, t_data **data);

#endif