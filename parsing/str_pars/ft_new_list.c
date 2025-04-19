#include "../parsing.h"

t_data	*ft_new_list(char *param, int type)
{
	t_data	*data;

	if (!param)
		return (0);
	data = 0;
	ft_get_all((void **)&data, sizeof(t_data), 0);
	data->content = param;
	data->next = 0;
	data->type = type;
	return (data);
}
