#include "parsing.h"

int	ft_separate_with_char_help(t_others **others, char *text)
{
	size_t	n;

	n = 0;
	if ((*others)->first == -1 || (*others)->i == 0)
		(*others)->first = (*others)->i;
	(*others)->c = ft_get_qout(text[(*others)->i++]);
	(*others)->position = ft_get_position(&text[(*others)->i],
			(*others)->c, 0, 0);
	if ((*others)->position == -1)
		return (ft_print_errors(&text[(*others)->i], 1),
			ft_get_all(0, 0, 1), -1);
	if ((*others)->position > 0
		|| ((*others)->c == '\''
			|| (*others)->c == '\"' || (*others)->c == ')'))
	{
		while (text[(*others)->i] && (*others)->position > 0)
		{
			(*others)->i++;
			(*others)->position--;
		}
		(*others)->i++;
		if ((*others)->c == ')')
		{
			while (text[(*others)->i + n])
			{
				if (!ft_space(text[(*others)->i + n]))
					return (ft_print_errors(&text[(*others)->i], 1), ft_get_all(0, 0, 1), -1);
				n++;
			}
		}
	}
	return (1);
}

int	ft_get_s(char *text, t_others **others, char *rtn, int n)
{
	char	*s;

	s = ft_strdup(&text[(*others)->first], ((*others)->i - (*others)->first));
	if (!s)
		return (0);
	if ((*others)->c == '"' || (*others)->c == '\''
		|| (*others)->c == ')' || ft_is_it_in(s, '$'))
	{
		(*others)->init->c = (*others)->c;
		if (ft_is_it_in(s, '$'))
		{
			n = ft_get_env(s, others, &rtn);
			if (n == 0)
				return (0);
			else if (n == -1)
				return (ft_get_all(0, 0, 1), ft_print_errors("2", 1), -1);
			(*others)->str = ft_strdup_e(rtn, ft_strlen(rtn), (*others)->c);
		}
		else
			(*others)->str = ft_strdup_e(s, ft_strlen(s), (*others)->c);
		n = 4;
	}
	if (!(*others)->str)
		return (0);
	return (n);
}

int	ft_get_chr(char chr, t_others **others, char *text, int n)
{
	if ((chr != 0 && (*others)->c && chr != (*others)->c))
	{
		n = ft_get_s(text, others, 0, 1);
		if (n != 1 && n != 4)
			return (n);
		(*others)->string = ft_strjoin_pars(&(*others)->string,
				(*others)->str, 0, 0);
		if (!(*others)->string)
			return (0);
		return (2);
	}
	else if (chr && (*others)->c && chr == (*others)->c)
	{
		(*others)->position = ft_get_position(&text[++(*others)->i],
				(*others)->c, 0, 0);
		if ((*others)->position == -1)
			return (ft_print_errors("3", 1), ft_get_all(0, 0, 1), -1);
		if ((*others)->position > 0 || ((*others)->c == '\'' || chr == '\"'))
			while ((*others)->position > 0 && text[(*others)->i++])
				(*others)->position--;
	}
	return (1);
}

char	ft_check_chr(char *text, t_others **others, char chr)
{
	int	j;

	j = 0;
	chr = 0;
	while (text[(*others)->i + j]
		&& !ft_space(text[(*others)->i + j]) && chr == 0)
	{
		chr = ft_get_qout(text[(*others)->i + j]);
		j++;
	}
	return (chr);
}
