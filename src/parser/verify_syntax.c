/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   verify_syntax.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 16:09:51 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/09 23:19:36 by wmansour         ###   ########.fr       */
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

static t_int	validate_redirection(t_token *next)
{
	t_char	*str;

	str = "minishell : syntax error near unexpected token";
	if (next && next->type == AMBIGUOUS)
	{
		ft_write(2, "minishell: ambiguous redirect\n");
		*exit_code() = 1;
		return (FALSE);
	}
	if (!next || next->type != WORD)
	{
		ft_write(2, str);
		if (!next)
			ft_write(2, " `newline'\n");
		else
		{
			ft_write(2, " `");
			ft_write(2, next->value);
			ft_write(2, "'\n");
		}
		*exit_code() = 2;
		return (FALSE);
	}
	return (TRUE);
}

static t_int	validate_pipe(t_token *next, t_token *prev)
{
	t_char	*s;

	s = "minishell : syntax error near unexpected token";
	if (!next || !prev)
	{
		ft_write(2, s);
		ft_write(2, " `|'\n");
		*exit_code() = 2;
		return (FALSE);
	}
	else if (next->type == PIPE || prev->type == PIPE
		|| is_redirection(prev->type))
	{
		ft_write(2, s);
		ft_write(2, " `|'\n");
		*exit_code() = 2;
		return (FALSE);
	}
	return (TRUE);
}

// Public Functions
t_int	parser_validate_syntax(t_token *token)
{
	t_token	*current;
	t_token	*prev;
	t_int	check;

	current = token;
	prev = NULL;
	check = TRUE;
	while (current && check)
	{
		if (current->type == PIPE)
			check = validate_pipe(current->next, prev);
		else if (is_redirection(current->type))
			check = validate_redirection(current->next);
		prev = current;
		current = current->next;
	}
	if (!check)
		return (FALSE);
	return (TRUE);
}
