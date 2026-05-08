/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   api.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 13:33:18 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/10 10:58:33 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Public Functions
void	executor_run(t_cmd *cmd)
{
	if (!cmd->next && cmd->args[0] && is_builtin(cmd->args[0]))
	{
		if (!redirs_apply(cmd->redir))
			return ;
		execute_builtin(cmd);
	}
	else
		executor_run_pipeline(cmd);
}

t_int	is_builtin(t_char *str)
{
	return (str_cmp(str, 0, "cd", 0)
		|| str_cmp(str, 0, "env", 0)
		|| str_cmp(str, 0, "pwd", 0)
		|| str_cmp(str, 0, "echo", 0)
		|| str_cmp(str, 0, "exit", 0)
		|| str_cmp(str, 0, "unset", 0)
		|| str_cmp(str, 0, "export", 0));
}

void	execute_builtin(t_cmd *cmd)
{
	if (str_cmp(cmd->args[0], 0, "cd", 0))
		builtin_cd(cmd->args);
	else if (str_cmp(cmd->args[0], 0, "env", 0))
		builtin_env(cmd->args);
	else if (str_cmp(cmd->args[0], 0, "pwd", 0))
		builtin_pwd(cmd->args);
	else if (str_cmp(cmd->args[0], 0, "echo", 0))
		builtin_echo(cmd->args);
	else if (str_cmp(cmd->args[0], 0, "exit", 0))
		builtin_exit(cmd->args);
	else if (str_cmp(cmd->args[0], 0, "unset", 0))
		builtin_unset(cmd->args);
	else if (str_cmp(cmd->args[0], 0, "export", 0))
		builtin_export(cmd->args);
}
