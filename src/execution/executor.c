/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 16:44:17 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/10 11:07:15 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Static Functions
static void	wait_child(t_int last_pid)
{
	t_int	status;

	waitpid(last_pid, &status, 0);
	while (wait(NULL) > 0)
		;
	if (WIFEXITED(status))
		*exit_code() = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
	{
		*exit_code() = 128 + WTERMSIG(status);
		if (*exit_code() == 128 + SIGQUIT)
			ft_write(2, "Quit (core dumped)\n");
		else if (*exit_code() == 128 + SIGINT)
			ft_write(2, "\n");
	}
}

static t_int	run_pipe(t_cmd *cmd)
{
	t_int	pid;
	t_int	fd[2];
	t_int	last_pid;
	t_int	prev_pipe;

	prev_pipe = -1;
	while (cmd)
	{
		if (cmd->next)
			ft_pipe(fd);
		pid = ft_fork();
		if (pid == 0)
			executor_child_process(cmd, prev_pipe, fd);
		if (prev_pipe != -1)
			ft_close(prev_pipe);
		if (cmd->next)
		{
			ft_close(fd[W]);
			prev_pipe = fd[R];
		}
		last_pid = pid;
		cmd = cmd->next;
	}
	return (last_pid);
}

// Public Functions
void	executor_run_pipeline(t_cmd *cmd)
{
	t_int	last_pid;

	change_signal_handlers(IGNORE);
	last_pid = run_pipe(cmd);
	wait_child(last_pid);
	change_signal_handlers(INTERACTIVE);
}
