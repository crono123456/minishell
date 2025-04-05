#include "expanding.h"

static int	ft_get_result(char *text, t_others **others
		, char *str, char **result)
{
	int		j;
	int		n;
	int		l;

	l = 0;
	j = ft_get_size_result(text, others);
	if (j == -1)
		return (-1);
	while (str[l] && l < ((*others)->init)->i + 1)
		l++;
	if (!ft_is_alpha(str[((*others)->init)->i])
		&& (!str[l]
			|| !ft_strcmp_pars(&str[l])) && j != 0)
		(*others)->init->i--;
	n = ft_strdup_env(text, j, 0, result);
	if (!n)
		return (0);
	else if (n == -1)
		return (ft_print_errors(&str[((*others)->init)->i], 1), -1);
	if (text[0] == '?' && ((*others)->init->end + 1) % 2 != 0)
		*result = ft_strdup("?", 1);
	return (1);
}

static int	ft_get_text(char *str, t_others **others, char **text, char **dest)
{
	char	b;
	int		l;
	char	*result;

	b = ft_special_chars(str[((*others)->init)->i]);
	if ((((*others)->init->end + 1) % 2 != 0
			&& (!str[((*others)->init)->i] || b != 0))
		|| ((*others)->init->boo % 2 != 0
			&& (*others)->init->boo != 0))
	{
		*dest = ft_join_with_char("$", b);
		if (!*dest)
			return (0);
	}
	l = ft_get_result(&str[(*others)->init->i], others, str, &result);
	if (l == 0)
		return (0);
	else if (l == -1)
		return (ft_print_errors(&str[(*others)->init->i], 1), -1);
	if (((*others)->init->end + 1) % 2 != 0 && (*others)->init->boo % 2 == 0)
		*text = ft_get_value((*others)->item, result);
	else
		*text = result;
	return (1);
}

int	ft_get_rtn(t_others **others, char *str, char **rtn, int n)
{
	char	*dest;
	char	*text;
	int		l;

	dest = 0;
	text = 0;
	l = ft_get_text(str, others, &text, &dest);
	if (l != 1)
		return (l);
	l = 0;
	text = ft_strjoin(dest, text, 0, 0);
	*rtn = ft_strjoin(*rtn, text, 0, 0);
	if ((*others)->init->c == '\'')
	{
		while (text[l])
		{
			if (text[l] == '\'')
				n++;
			l++;
		}
		(*others)->init->boo += n;
	}
	if (!*rtn[0])
		return (0);
	return (1);
}

static int	ft_dont_expand(t_others **others, int l, int j, char **rtn)
{
	int	n;
	int	k;

	n = 0;
	k = 0;
	if ((*others)->init->c == '\'')
	{
		while ((*others)->init->string[0] && (*others)->init->string[l + j])
		{
			if ((*others)->init->string[l + j] == '\'')
				n++;
			l++;
		}
		(*others)->init->boo += n;
	}
	while (((*others)->init)->string[k] != 0 && k < j)
		k++;
	*rtn = ft_strjoin(*rtn, &((*others)->init)->string[k], 0, 0);
	if (!rtn)
		return (0);
	return (1);
}

int	ft_join_with_string(t_others **others
		, char *str, char	**rtn, int j)
{
	int	size;
	int	n;

	size = 0;
	n = (*others)->init->first - 1;
	if (n < 0)
		n = 0;
	size = (((*others)->init->i - 1) - ((*others)->init)->first);
	((*others)->init)->string = ft_strdup(&str[((*others)->init)->first], size);
	if (!((*others)->init)->string)
		return (0);
	if (((str[n]) != '$'
			&& !ft_is_alpha(((*others)->init)->string[0]))
		|| ((((*others)->init)->end + 1) % 2 == 0
			&& !ft_is_alpha(((*others)->init)->string[0]))
		|| (ft_is_alpha(((*others)->init)->string[0])
			&& ((*others)->init)->string[1]
			&& !ft_special_chars(((*others)->init)->string[1])))
		j = 0;
	if (!ft_dont_expand(others, 0, j, rtn))
		return (0);
	return (1);
}
