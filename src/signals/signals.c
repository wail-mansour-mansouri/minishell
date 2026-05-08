/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 11:14:35 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/10 01:02:57 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Static Functions
static void	heredoc_handler(t_int signum)
{
	(void)signum;
	ft_write(1, "\n");
	ft_close(0);
	*last_signal() = SIGINT;
	*exit_code() = 128 + SIGINT;
}

static void	interactive_handler(t_int signum)
{
	(void)signum;
	if (*newline())
		ft_write(1, "\n");
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
	*exit_code() = 128 + SIGINT;
}

// Public Functions
void	change_signal_handlers(t_int type)
{
	if (type == IGNORE)
	{
		signal(SIGINT, SIG_IGN);
		signal(SIGQUIT, SIG_IGN);
	}
	else if (type == DEFAULT)
	{
		signal(SIGINT, SIG_DFL);
		signal(SIGQUIT, SIG_DFL);
	}
	else if (type == INTERACTIVE)
	{
		signal(SIGINT, interactive_handler);
		signal(SIGQUIT, SIG_IGN);
	}
	else if (type == HEREDOC_MODE)
	{
		signal(SIGINT, heredoc_handler);
		signal(SIGQUIT, SIG_IGN);
	}
}
