#include "minishell.h"

int main(void)
{
	char *result;
	if (!ft_get_wildcard(NULL, "../../../*/*/*/*/*", &result))
		return (1);
	printf("%s \n", result);
	free(result);
}