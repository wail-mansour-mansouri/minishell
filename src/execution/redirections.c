/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   setup_redirections.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 18:25:34 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/03 11:22:39 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Static Functions
static t_int	handle_input_redirection(t_redir *redir)
{
	t_int	fd;

	fd = open(redir->file, O_RDONLY);
	if (fd == -1)
	{
		*exit_code() = 1;
		perror("minishell: open");
		return (FALSE);
	}
	fds()[fd] = OPENED;
	ft_dup2(fd, 0);
	ft_close(fd);
	return (TRUE);
}

static t_int	handle_append_redirection(t_redir *redir)
{
	t_int	fd;

	fd = open(redir->file, O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (fd == -1)
	{
		*exit_code() = 1;
		perror("minishell: open");
		return (FALSE);
	}
	fds()[fd] = OPENED;
	ft_dup2(fd, 1);
	ft_close(fd);
	return (TRUE);
}

static t_int	handle_output_redirection(t_redir *redir)
{
	t_int	fd;

	fd = open(redir->file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd == -1)
	{
		*exit_code() = 1;
		perror("minishell: open");
		return (FALSE);
	}
	fds()[fd] = OPENED;
	ft_dup2(fd, 1);
	ft_close(fd);
	return (TRUE);
}

static t_int	handle_heredoc_redirection(t_redir *redir)
{
	t_int	fd;

	fd = redir->heredoc_fd;
	ft_dup2(fd, 0);
	ft_close(fd);
	return (TRUE);
}

// Public Functions
t_int	redirs_apply(t_redir *redir)
{
	while (redir)
	{
		if (redir->type == INPUT)
		{
			if (!handle_input_redirection(redir))
				return (FALSE);
		}
		else if (redir->type == APPEND)
		{
			if (!handle_append_redirection(redir))
				return (FALSE);
		}
		else if (redir->type == OUTPUT)
		{
			if (!handle_output_redirection(redir))
				return (FALSE);
		}
		else if (redir->type == HEREDOC)
		{
			if (!handle_heredoc_redirection(redir))
				return (FALSE);
		}
		redir = redir->next;
	}
	return (TRUE);
}
