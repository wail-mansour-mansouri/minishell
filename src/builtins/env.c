/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 14:34:49 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/09 23:25:10 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Public Functions
void	builtin_env(t_char **argv)
{
	t_envp	*temp;

	argv += 1;
	if (count_argv(argv) > 0)
	{
		*exit_code() = 1;
		ft_write(2, "minishell: env: too many arguments\n");
		return ;
	}
	temp = *f_envp();
	while (temp)
	{
		if (temp->key && temp->value)
		{
			ft_write(1, temp->key);
			ft_write(1, "=");
			ft_write(1, temp->value);
			ft_write(1, "\n");
		}
		temp = temp->next;
	}
	*exit_code() = 0;
}
