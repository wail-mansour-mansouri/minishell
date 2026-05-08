/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenize.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 17:02:57 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/09 22:56:59 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Static Functions
static t_token	*pipe_(t_token *token, t_int *i)
{
	token = add_token(token, create_token(PIPE, str_dup("|"), FALSE));
	*i += 1;
	return (token);
}

static t_token	*redir_(t_char *input, t_token *token, t_int *i)
{
	t_token	*new_token;

	if (input[*i] == '<')
	{
		if (input[*i + 1] == '<')
			new_token = create_token(HEREDOC, str_dup("<<"), FALSE);
		else
			new_token = create_token(INPUT, str_dup("<"), FALSE);
	}
	else
	{
		if (input[*i + 1] == '>')
			new_token = create_token(APPEND, str_dup(">>"), FALSE);
		else
			new_token = create_token(OUTPUT, str_dup(">"), FALSE);
	}
	*i += 1 + (input[*i] == input[*i + 1]);
	return (add_token(token, new_token));
}

static t_char	*get_delimiter_(t_char *input, t_int *flag, t_int *i)
{
	t_char	quote;
	t_int	start;
	t_char	*delimiter;

	delimiter = str_dup("");
	while (input[*i] && !char_in_set(input[*i], "<>| \t"))
	{
		if (char_in_set(input[*i], "'\""))
		{
			start = *i;
			*flag = FALSE;
			quote = input[*i];
			*i += 1;
			while (input[*i] && !char_in_set(input[*i], (t_char []){quote, 0}))
				*i += 1;
			delimiter = str_join(delimiter, str_sub(input, start + 1, *i - 1));
			*i += 1;
		}
		else
			delimiter = str_join(delimiter, (t_char []){input[(*i)++], 0});
	}
	return (delimiter);
}

static t_token	*delimiter_(t_char *input, t_token *token, t_int *i)
{
	t_char	*delimiter;
	t_int	is_expandable;

	is_expandable = TRUE;
	delimiter = get_delimiter_(input, &is_expandable, i);
	token = add_token(token, create_token(WORD, delimiter, is_expandable));
	return (token);
}

static t_int	is_file_redirection(t_int type)
{
	return (type == INPUT || type == OUTPUT || type == APPEND);
}

static t_token	*redir_operand_(t_char *input, t_token *token, t_int *i)
{
	t_token	*word;

	word = word_(input, NULL, i);
	if (!word || word->next)
		return (add_token(token, create_token(AMBIGUOUS,
					str_dup("ambiguous redirect"), FALSE)));
	return (add_token(token, word));
}

// Public Functions
t_token	*lexer_tokenize(t_char *input)
{
	t_int	i;
	t_token	*token;
	t_token	*last_token;

	i = 0;
	token = NULL;
	last_token = NULL;
	while (input[i])
	{
		last_token = token;
		while (last_token && last_token->next)
			last_token = last_token->next;
		while (input[i] && char_in_set(input[i], " \t"))
			i += 1;
		if (!input[i])
			break ;
		if (input[i] == '|')
			token = pipe_(token, &i);
		else if (char_in_set(input[i], "<>"))
			token = redir_(input, token, &i);
		else if (last_token && str_cmp(last_token->value, 0, "<<", 0))
			token = delimiter_(input, token, &i);
		else if (last_token && is_file_redirection(last_token->type))
			token = redir_operand_(input, token, &i);
		else
			token = word_(input, token, &i);
	}
	return (token);
}
