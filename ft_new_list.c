#include "minishell.h"

t_athers    *ft_new_list(char **param)
{
    t_athers    *ather;

    if (!param)
        return (0);
    ather = malloc(sizeof(t_athers));
    if (!ather)
        return (0);
    ather->para = param;
    ather->num = 0;
    ather->next = 0;
    return(ather);
}