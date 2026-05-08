/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_descriptors.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 11:39:29 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/09 23:30:36 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Public Functions
void	init_fds(void)
{
	t_int	i;

	fds()[0] = OPENED;
	fds()[1] = OPENED;
	fds()[2] = OPENED;
	i = 3;
	while (i < 4096)
	{
		fds()[i] = CLOSED;
		i += 1;
	}
}

void	close_fds(void)
{
	t_int	i;

	i = 3;
	while (i < 4096)
	{
		if (fds()[i] == OPENED)
			ft_close(i);
		i += 1;
	}
}

void	save_file_descriptors(void)
{
	*saved_stdin() = ft_dup(0);
	*saved_stdout() = ft_dup(1);
}

void	restore_file_descriptors(void)
{
	ft_dup2(*saved_stdin(), 0);
	ft_dup2(*saved_stdout(), 1);
}
