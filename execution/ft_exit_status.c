#include "execution.h"

int	ft_exit_status(int status)
{
	char	sts[4];

	ft_itoa(status, sts, ft_nbrlen(status));
	if (!ft_addcopy_to_env("?", sts, 0))
		return (0);
	return (1);
}