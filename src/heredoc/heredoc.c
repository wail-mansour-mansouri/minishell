/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 17:03:29 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/10 00:10:40 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Static Functions
static void	init_heredoc_state(t_int *index, t_int *ctrl_c)
{
	*index = 0;
	*ctrl_c = FALSE;
	change_signal_handlers(HEREDOC_MODE);
}

// Public Functions
t_int	heredoc_prepare_all(t_cmd *cmd)
{
	t_int	index;
	t_int	success;
	t_int	ctrl_c;
	t_redir	*redir;
	t_int	processed;

	init_heredoc_state(&index, &ctrl_c);
	processed = FALSE;
	while (cmd)
	{
		redir = cmd->redir;
		while (redir)
		{
			success = heredoc_process_redir(redir, &processed, &ctrl_c,
					&index);
			if (!success)
				return (FALSE);
			redir = redir->next;
		}
		cmd = cmd->next;
	}
	if (processed)
		*exit_code() = 0;
	return (change_signal_handlers(INTERACTIVE), TRUE);
}
