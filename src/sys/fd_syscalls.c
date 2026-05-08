/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syscalls_1.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 11:44:29 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/08 21:19:56 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Public Functions
t_int	ft_dup(t_int fd)
{
	t_int	new_fd;

	new_fd = dup(fd);
	if (new_fd == -1)
		ft_exit(1, "minishell: dup", PERROR, TRUE);
	fds()[new_fd] = OPENED;
	return (new_fd);
}

void	ft_close(t_int fd)
{
	if (close(fd) == -1)
		ft_exit(1, "minishell: close", PERROR, FALSE);
	fds()[fd] = CLOSED;
}

void	ft_write(t_int fd, void *buf)
{
	if (write(fd, buf, str_len(buf)) == -1)
		ft_exit(1, "minishell: write", PERROR, TRUE);
}

void	ft_dup2(t_int old_fd, t_int new_fd)
{
	if (dup2(old_fd, new_fd) == -1)
		ft_exit(1, "minishell: dup2", PERROR, TRUE);
	fds()[new_fd] = OPENED;
}
