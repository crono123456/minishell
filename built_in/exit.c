#include "../parsing/str_pars/str_pars.h"

int ft_exit(t_data *data)
{
    if (!ft_strcmp_str(data->content, "exit", ft_strlen(data->content)))
    {
        ft_get_all(0, 0, 1);
        printf("exit\n");
        exit(0);
    }
    return (1);
}