#include "wildcard.h"

char	*ft_mix(char *s1, char *s2)
{
	char	*tmp;
	char	*result;

	tmp = NULL;
	if (s1)
	{
		tmp = ft_strjoin(s1, " ", ft_strlen(s1, 0), 1);
		if (!tmp)
			return (NULL);
	}
	result = ft_strjoin(tmp, s2, ft_strlen(tmp, 0), ft_strlen(s2, 0));
	free(tmp);
	if (!result)
		return (NULL);
	return (result);
}

static DIR	*ft_opendir(char *path, char **pattern, char **addon)
{
	DIR			*dir;
	char		*n_path;
	struct stat	s;
	size_t		size;

	if (ft_strchr(*pattern, ft_strlen(*pattern, '*'), '/'))
	{
		size = ft_getlastslash(*pattern, ft_strlen(*pattern, '*'));
		n_path = ft_strdup(*pattern, size);
		if (!n_path)
			return (NULL);
		if (stat(n_path, &s) == -1)
			return (free(n_path), NULL);
		if ((s.st_mode & S_IFMT) != S_IFDIR)
			return (free(n_path), NULL);
		dir = opendir(n_path);
		*addon = n_path;
		*pattern += size;
		return (dir);
	}
	if (!path)
		return (*addon = path, opendir("."));
	else
		return (*addon = ft_strdup(path, ft_strlen(path, 0)), opendir(path));
}

static int	ft_add_to_result(struct dirent *dir,
		char **result, char *pattern, char *addon)
{
	int		inv;
	char	*tmp;
	char	*ishere;
	char	*name[2];

	inv = ft_choose_visibilty(pattern);
	if (!ft_check_for_visibility(dir->d_name, dir->d_type, inv))
		return (1);
	name[0] = ft_strjoin(addon, dir->d_name,
			ft_strlen(addon, 0), ft_strlen(dir->d_name, 0));
	if (!name[0])
		return (free(*result), 0);
	name[1] = ft_get_check_name(name[0]);
	if (!ft_check_pattern(name, pattern, &ishere, dir->d_type))
		return (free(*result), free(name[0]), 0);
	free(name[0]);
	if (ishere)
	{
		tmp = ft_mix(*result, ishere);
		(free(*result), free(ishere));
		if (!tmp)
			return (0);
		*result = tmp;
	}
	return (1);
}

int	ft_get_wildcard(char *path, char *pattern, char **result)
{
	DIR				*dptr;
	struct dirent	*dir;
	char			*addon;

	addon = NULL;
	dptr = ft_opendir(path, &pattern, &addon);
	if (!dptr || (path && !addon))
		return (free(addon), 1);
	dir = readdir(dptr);
	*result = NULL;
	while (dir)
	{
		if (!ft_add_to_result(dir, result, pattern, addon))
			return (free(addon), closedir(dptr), 0);
		dir = readdir(dptr);
	}
	free(addon);
	closedir(dptr);
	return (1);
}
