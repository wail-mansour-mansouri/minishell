/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 14:13:38 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/03 13:45:42 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Static Functions
static t_int	is_newline_option(t_char *arg)
{
	t_int	i;

	if (!arg || arg[0] != '-' || arg[1] != 'n')
		return (FALSE);
	i = 1;
	while (arg[i] == 'n')
		i += 1;
	return (!arg[i]);
}

// Public Functions
void	builtin_echo(t_char **argv)
{
	t_int	new_line;

	argv += 1;
	new_line = TRUE;
	while (argv[0] && is_newline_option(argv[0]))
	{
		argv += 1;
		new_line = FALSE;
	}
	while (*argv)
	{
		ft_write(1, *argv);
		argv += 1;
		if (*argv)
			ft_write(1, " ");
	}
	if (new_line)
		ft_write(1, "\n");
	*exit_code() = 0;
}
