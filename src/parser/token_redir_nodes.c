/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_add_utils_1.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/16 17:06:24 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/09 23:22:45 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Public Functions
t_redir	*add_redir(t_redir *redir, t_redir *new_redir)
{
	t_redir	*temp;

	if (!redir)
		return (new_redir);
	temp = redir;
	while (temp->next)
		temp = temp->next;
	temp->next = new_redir;
	return (redir);
}

t_token	*add_token(t_token *token, t_token *new_token)
{
	t_token	*temp;

	if (!token)
		return (new_token);
	temp = token;
	while (temp->next)
		temp = temp->next;
	temp->next = new_token;
	return (token);
}

t_redir	*create_redir(t_char *file, t_int type, t_int is_expandable)
{
	t_redir	*temp;

	temp = ft_malloc(sizeof(t_redir));
	*temp = (t_redir){type, file, 0, is_expandable, NULL};
	return (temp);
}

t_token	*create_token(t_int type, t_char *value, t_int is_expandable)
{
	t_token	*temp;

	temp = ft_malloc(sizeof(t_token));
	*temp = (t_token){type, value, is_expandable, NULL};
	return (temp);
}
