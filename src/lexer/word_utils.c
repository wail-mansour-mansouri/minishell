/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   word_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 22:30:34 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/09 23:39:56 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Static Functions
static t_token	*process_middle_tokens(t_token *token, t_char **words, t_int c)
{
	t_int	i;

	i = 1;
	while (i < c - 1)
	{
		token = add_token(token, create_token(WORD, str_dup(words[i]), FALSE));
		i += 1;
	}
	return (token);
}

// Public Functions
t_token	*split_word(t_token *token, t_word *word, t_char **str)
{
	t_int	c;
	t_char	**words;

	words = str_split(word->value, &c, " \t");
	if (char_in_set(word->value[0], " \t") && str_len(*str) > 0)
	{
		token = add_token(token, create_token(WORD, str_dup(*str), FALSE));
		*str = str_dup("");
	}
	if (c == 0)
		return (token);
	*str = str_join(*str, words[0]);
	if (c == 1 && !char_in_set(word->value[str_len(word->value) - 1], " \t"))
		return (token);
	token = add_token(token, create_token(WORD, str_dup(*str), FALSE));
	*str = str_dup("");
	token = process_middle_tokens(token, words, c);
	if (char_in_set(word->value[str_len(word->value) - 1], " \t"))
	{
		add_token(token, create_token(WORD, words[c - 1], FALSE));
		*str = str_dup("");
	}
	else
		*str = str_dup(words[c - 1]);
	return (token);
}
