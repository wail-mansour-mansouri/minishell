/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 14:48:54 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/04 10:22:55 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Public Functions
void	builtin_pwd(t_char **argv)
{
	t_char	*temp;

	(void)argv;
	temp = *my_pwd();
	ft_write(1, temp);
	ft_write(1, "\n");
	*exit_code() = 0;
}
