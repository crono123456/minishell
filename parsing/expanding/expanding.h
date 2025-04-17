#ifndef EXPANDING_H
# define EXPANDING_H

# include "../parsing.h"
# include "../str_pars/str_pars.h"

int		ft_strcmp_pars(char *str);
char	ft_special_chars(char c);
int		check_node_count(int type);
int		ft_get_env(char *str, t_others **others, char **rtn, size_t j);
int		ft_get_size_result(char *text, t_others **others, int boo, int *n);
int		ft_get_str_env(char	*rtn, t_data **data, size_t n, t_others **others);
int		ft_get_rtn(t_others **others, char *str, char **rtn);
int		ft_join_with_string(t_others **others, char *str, char	**rtn, int j);
char	*ft_strdup_e(char *str, size_t size, char c, size_t i);
int		ft_separate_env(char *rtn, t_data **data, t_others **others, size_t i);
int		ft_is_alpha(char c);
int		ft_strdup_str_env(char *str, size_t size, size_t i, char **dest);
int		ft_alpha_num(char c);

#endif