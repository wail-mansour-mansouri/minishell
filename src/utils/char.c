/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   char.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 14:01:03 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/09 23:28:21 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Public Functions
t_int	alnum(t_char c)
{
	return (alpha(c) || digit(c));
}

t_int	alpha(t_char c)
{
	return ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'));
}

t_int	digit(t_char c)
{
	return (c >= '0' && c <= '9');
}

t_int	char_in_set(t_char c, t_char *str)
{
	t_int	i;

	if (!c)
		return (FALSE);
	i = 0;
	while (str[i])
	{
		if (c == str[i])
			return (TRUE);
		i += 1;
	}
	return (FALSE);
}

void	skip_chars(t_char *str, t_int *i, t_char *in_set, t_char *out_set)
{
	if (in_set && !out_set)
	{
		while (str[*i] && char_in_set(str[*i], in_set))
			*i += 1;
	}
	else if (!in_set && out_set)
	{
		while (str[*i] && !char_in_set(str[*i], out_set))
			*i += 1;
	}
	else if (in_set && out_set)
	{
		while (str[*i] && char_in_set(str[*i], in_set) && !char_in_set(str[*i], out_set))
			*i += 1;
	}
}
