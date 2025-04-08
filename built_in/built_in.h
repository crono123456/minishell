#ifndef BUILT_IN_H
#define BUILT_IN_H

# include <linux/limits.h>
# include "../execution/execution.h"
# include "../parsing/str_pars/str_pars.h"
# include <linux/limits.h>

int	    ft_check_flag(char flag, char **argv, char ***setargv);
void	ft_env(const char *name, char * const *argv, char * const *env);

#endif