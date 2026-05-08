/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   word.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 17:02:57 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/10 01:01:34 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Static Function
static t_token	*process_word(t_token *token, t_word *word)
{
	t_char	*str;

	str = str_dup("");
	while (word)
	{
		if (word->should_split)
			token = split_word(token, word, &str);
		else if (word->is_quoted)
			str = str_join(str, word->value);
		word = word->next;
	}
	token = add_token(token, create_token(WORD, str_dup(str), FALSE));
	return (token);
}

static t_token	*final_(t_token *token, t_word *word)
{
	if (word)
		token = process_word(token, word);
	return (token);
}

static t_char	*quote_(t_char *input, t_int *i, t_char quote)
{
	t_char	*str;
	t_int	start;

	*i += 1;
	start = *i;
	str = str_dup("");
	while (input[*i] && !char_in_set(input[*i], (char []){quote, 0}))
		*i += 1;
	str = str_join(str, str_sub(input, start, *i - 1));
	str = expand_string(str, quote == '\"');
	*i += 1;
	return (str);
}

static void	init_word_state(t_word **word, t_int *start, t_char **str)
{
	*start = 0;
	*word = NULL;
	*str = str_dup("");
}

// Public Functions
t_token	*word_(t_char *input, t_token *token, t_int *i)
{
	t_char	*str;
	t_word	*segment;
	t_word	*word;
	t_int	start;

	init_word_state(&word, &start, &str);
	while (input[*i] && !char_in_set(input[*i], "<>| \t"))
	{
		if (char_in_set(input[*i], "'\""))
		{
			segment = create_word(quote_(input, i, input[*i]), TRUE, FALSE);
			word = add_word(word, segment);
		}
		else
		{
			start = *i;
			while (input[*i] && !char_in_set(input[*i], "<>| \t'\""))
				*i += 1;
			str = expand_string(str_sub(input, start, *i - 1), TRUE);
			if (*str)
				word = add_word(word, create_word(str, FALSE, TRUE));
		}
	}
	return (final_(token, word));
}
