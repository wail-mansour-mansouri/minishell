/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_add_utils_2.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 22:19:14 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/09 23:19:36 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Public Functions
t_cmd	*add_cmd(t_cmd *cmd, t_cmd *new_cmd)
{
	t_cmd	*temp;

	if (!cmd)
		return (new_cmd);
	temp = cmd;
	while (temp->next)
		temp = temp->next;
	temp->next = new_cmd;
	return (cmd);
}

t_word	*add_word(t_word *word, t_word *new_word)
{
	t_word	*temp;

	if (!word)
		return (new_word);
	temp = word;
	while (temp->next)
		temp = temp->next;
	temp->next = new_word;
	return (word);
}

t_cmd	*create_cmd(t_char **args, t_redir *redir)
{
	t_cmd	*temp;

	temp = ft_malloc(sizeof(t_cmd));
	*temp = (t_cmd){args, redir, NULL};
	return (temp);
}

t_word	*create_word(t_char *value, t_int is_quoted, t_int should_split)
{
	t_word	*temp;

	temp = ft_malloc(sizeof(t_word));
	*temp = (t_word){value, is_quoted, should_split, NULL};
	return (temp);
}
