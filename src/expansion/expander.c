/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 17:49:37 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/10 10:28:30 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Static Functions
static void	handle_exit_code(t_int *i, t_char **result)
{
	*i += 1;
	*result = str_join(*result, uctoa(*exit_code()));
}

static void	env_variable(t_char *str, t_int *i, t_char **result)
{
	t_int	start;

	start = *i;
	while (str[*i] && (alnum(str[*i]) || str[*i] == '_'))
		*i += 1;
	*result = str_join(*result, get_envp(str_sub(str, start, *i - 1), FALSE));
}

// Public Functions
t_char	*expand_string(t_char *str, t_int expand)
{
	t_int	i;
	t_char	*result;

	if (!expand)
		return (str);
	i = 0;
	result = str_dup("");
	while (str[i])
	{
		if (str[i] == '$')
		{
			i += 1;
			if (str[i] == '?')
				handle_exit_code(&i, &result);
			else if (alpha(str[i]) || str[i] == '_')
				env_variable(str, &i, &result);
			else if (!str[i])
				result = str_join(result, "$");
			else
				result = str_join(result, (t_char []){'$', str[i++], 0});
		}
		else
			result = str_join(result, (t_char []){str[i++], 0});
	}
	return (result);
}
