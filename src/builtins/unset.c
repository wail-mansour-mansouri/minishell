/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 15:31:42 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/09 23:27:58 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Static Functions
static t_int	valid_identifier(t_char *str)
{
	t_int	i;

	i = 1;
	if (!str || (!alpha(str[0]) && str[0] != '_'))
		return (FALSE);
	while (str[i])
	{
		if (!alnum(str[i]) && str[i] != '_')
			return (FALSE);
		i += 1;
	}
	return (TRUE);
}

static void	identifier_error(t_char *str)
{
	*exit_code() = 1;
	ft_write(2, "minishell: unset: `");
	ft_write(2, str);
	ft_write(2, "': not a valid identifier\n");
}

// Public Functions
t_int	in_envp(t_char *key)
{
	t_envp	*temp;

	temp = *f_envp();
	while (temp)
	{
		if (str_cmp(temp->key, 0, key, 0))
			return (TRUE);
		temp = temp->next;
	}
	return (FALSE);
}

void	builtin_unset(t_char **argv)
{
	t_int	i;

	i = 1;
	*exit_code() = 0;
	while (argv[i])
	{
		if (valid_identifier(argv[i]))
			remove_envp(argv[i]);
		else
			identifier_error(argv[i]);
		i += 1;
	}
}
