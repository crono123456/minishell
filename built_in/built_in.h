#ifndef BUILT_IN_H
#define BUILT_IN_H

#include <linux/limits.h>
#include "../execution/execution.h"

int	    ft_check_flag(char flag, char **argv, char ***setargv);
void	ft_env(char *argv[], char *env[]);

#endif