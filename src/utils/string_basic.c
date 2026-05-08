/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string_1.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 14:00:09 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/09 23:35:25 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Public Functions
t_int	str_len(t_char *str)
{
	t_int	i;

	i = 0;
	while (str[i])
		i += 1;
	return (i);
}

t_char	*str_dup(t_char *str)
{
	t_int	i;
	t_char	*result;

	if (!str)
		return (str_dup(""));
	result = ft_malloc(str_len(str) + 1);
	i = 0;
	while (str[i])
	{
		result[i] = str[i];
		i += 1;
	}
	result[i] = 0;
	return (result);
}

t_char	*str_find(t_char *str, t_char c)
{
	t_int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == c)
			return (str + i);
		i += 1;
	}
	if (c == 0)
		return (str + i);
	return (NULL);
}

t_char	*str_sub(t_char *str, t_int i, t_int j)
{
	t_int	k;
	t_int	len;
	t_char	*result;

	if (i > j || j >= str_len(str))
		return (str_dup(""));
	len = j - i + 1;
	result = ft_malloc(len + 1);
	k = 0;
	while (k < len)
	{
		result[k] = str[i + k];
		k += 1;
	}
	result[k] = 0;
	return (result);
}

t_int	str_cmp(t_char *s1, t_char l1, t_char *s2, t_char l2)
{
	t_int	i;
	t_int	len1;
	t_int	len2;

	len1 = 0;
	while (s1[len1] && s1[len1] != l1)
		len1 += 1;
	len2 = 0;
	while (s2[len2] && s2[len2] != l2)
		len2 += 1;
	if (len1 != len2)
		return (FALSE);
	i = 0;
	while (i < len1)
	{
		if (s1[i] != s2[i])
			return (FALSE);
		i += 1;
	}
	return (TRUE);
}
