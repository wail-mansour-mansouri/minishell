/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syscalls_2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 16:54:39 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/03 14:33:29 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Public Functions
t_int	ft_fork(void)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
		ft_exit(1, "minishell: fork", PERROR, TRUE);
	return (pid);
}

t_char	*ft_getcwd(void)
{
	t_char	*result;

	result = getcwd(NULL, 0);
	if (!result)
		ft_exit(1, "minishell: getcwd", PERROR, TRUE);
	gc_track(result);
	return (result);
}

void	ft_pipe(t_int *fd)
{
	if (pipe(fd) == -1)
		ft_exit(1, "minishell: pipe", PERROR, TRUE);
	fds()[fd[0]] = OPENED;
	fds()[fd[1]] = OPENED;
}
