/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 16:10:36 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/09 23:21:21 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Static Functions
static t_int	is_redirection(t_int type)
{
	return (type == INPUT
		|| type == OUTPUT
		|| type == HEREDOC
		|| type == APPEND);
}

static t_redir	*collect_redirections(t_token *token, t_token *end)
{
	t_redir	*new_redir;
	t_redir	*redir;

	redir = NULL;
	while (token != end)
	{
		if (is_redirection(token->type))
		{
			new_redir = create_redir(token->next->value, token->type,
					token->next->is_expandable);
			redir = add_redir(redir, new_redir);
		}
		token = token->next;
	}
	return (redir);
}

static t_int	count_args(t_token *start, t_token *end)
{
	t_int	i;
	t_token	*prev;

	i = 0;
	prev = NULL;
	while (start != end)
	{
		if (start->type == WORD && (!prev || !is_redirection(prev->type)))
			i += 1;
		prev = start;
		start = start->next;
	}
	return (i);
}

static t_char	**collect_args(t_token *start, t_token *end)
{
	t_int	i;
	t_token	*prev;
	t_char	**args;

	i = 0;
	prev = NULL;
	args = ft_malloc(sizeof(t_char *) * (count_args(start, end) + 1));
	while (start != end)
	{
		if (start->type == WORD && (!prev || !is_redirection(prev->type)))
		{
			args[i] = start->value;
			i += 1;
		}
		prev = start;
		start = start->next;
	}
	args[i] = NULL;
	return (args);
}

// Public Functions
t_cmd	*parser_build_commands(t_token *token)
{
	t_cmd	*cmd;
	t_token	*end;
	t_char	**args;
	t_token	*start;

	cmd = NULL;
	end = NULL;
	start = NULL;
	while (token)
	{
		start = token;
		while (token)
		{
			if (token->type == PIPE)
				break ;
			token = token->next;
		}
		end = token;
		args = collect_args(start, end);
		cmd = add_cmd(cmd, create_cmd(args, collect_redirections(start, end)));
		if (token)
			token = token->next;
	}
	return (cmd);
}
