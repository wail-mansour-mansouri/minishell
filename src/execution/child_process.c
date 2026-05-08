/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child_process.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 17:29:52 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/04 16:58:57 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Static Functions
static void	exec_cmd(t_cmd *cmd)
{
	t_char	*path;
	t_char	**envp;

	if (is_builtin(cmd->args[0]))
	{
		execute_builtin(cmd);
		ft_exit(*exit_code(), NULL, 0, TRUE);
	}
	path = path_resolve_command(cmd->args[0]);
	if (!path)
		return ;
	envp = convert_envp();
	if (execve(path, cmd->args, envp) == -1)
		ft_exit(1, "minishell: execve", PERROR, TRUE);
}

// Public Functions
void	executor_child_process(t_cmd *cmd, t_int prev_pipe, t_int fd[2])
{
	*exit_code() = 0;
	change_signal_handlers(DEFAULT);
	if (prev_pipe != -1)
	{
		ft_dup2(prev_pipe, 0);
		ft_close(prev_pipe);
	}
	if (cmd->next)
	{
		ft_close(fd[R]);
		ft_dup2(fd[W], 1);
		ft_close(fd[W]);
	}
	if (!redirs_apply(cmd->redir))
		ft_exit(*exit_code(), NULL, 0, TRUE);
	if (cmd->args && cmd->args[0])
		exec_cmd(cmd);
	ft_exit(*exit_code(), NULL, 0, TRUE);
}
