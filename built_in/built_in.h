#ifndef BUILT_IN_H
# define BUILT_IN_H

# include <linux/limits.h>
# include "../execution/execution.h"
# include "../parsing/parsing.h"
# include "../envirement/envirement.h"
# include <linux/limits.h>

int		ft_check_flag(char flag, char **argv, char ***setargv);
int		ft_env(char **argv);
int		ft_echo(char **arv);
int		ft_pwd(void);
int		ft_exit(char *name, char **argv, char **env, int in_child);
int		ft_cd(char **arv);
int		ft_export(char **argv);
int		ft_unset(char **argv);
int		ft_execute_built_in(char *name, char **argv, char **env, int in_child);
int		ft_treat_prompt(char *str);
int		ft_parenthesis(char *name);
int		ft_execve_built_in_child(const char *name,
			char *const *argv, char *const *env);

#endif