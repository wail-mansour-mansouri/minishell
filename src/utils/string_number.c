/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string_3.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 13:19:08 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/09 23:36:13 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Static Functions
static t_long	check_sign(t_int sign, t_ul temp)
{
	if (sign == 1)
		return ((t_long)(temp));
	if (temp == (t_ul)(LONG_MAX) + 1UL)
		return (LONG_MIN);
	return (-(t_long)(temp));
}

// Public Functions
t_char	*uctoa(t_uc c)
{
	t_char	*result;

	if (c == 0)
		return (str_dup("0"));
	result = str_dup("");
	while (c > 0)
	{
		result = str_join((t_char []){(c % 10) + '0', 0}, result);
		c /= 10;
	}
	return (result);
}

t_long	str_to_long(t_char *str, t_int *error)
{
	t_ul	lim;
	t_int	sign;
	t_ul	temp;

	sign = 1;
	temp = 0UL;
	if (*str == '-')
		sign = -1;
	if (*str == '+' || *str == '-')
		str += 1;
	if (!*str)
		return (*error = 1, 0);
	lim = (t_ul)(LONG_MAX);
	if (sign == -1)
		lim = lim + 1UL;
	while (*str)
	{
		if (!digit(*str))
			return (*error = 1, 0);
		if (temp > (lim - (t_ul)(*str - '0')) / 10UL)
			return (*error = 1, 0);
		temp = temp * 10UL + (t_ul)(*str - '0');
		str += 1;
	}
	return (check_sign(sign, temp));
}
