#include "built_in.h"

int	ft_cd(const char *name, char * const *arv, char * const *env)
{
	int	dir;

	dir = chdir(arv);
	return (dir);
}
