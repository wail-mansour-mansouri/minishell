/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   envp.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 13:41:40 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/10 10:22:46 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Public Functions
t_char	*get_envp(t_char *key, t_int real_value)
{
	t_envp	*temp;

	temp = *f_envp();
	while (temp)
	{
		if (str_cmp(temp->key, 0, key, 0))
		{
			if (temp->value)
				return (temp->value);
			if (real_value)
				return (NULL);
			return (str_dup(""));
		}
		temp = temp->next;
	}
	return (str_dup(""));
}

void	remove_envp(t_char *key)
{
	t_envp	*prev;
	t_envp	*temp;

	prev = NULL;
	temp = *f_envp();
	while (temp)
	{
		if (str_cmp(temp->key, 0, key, 0))
		{
			if (prev)
				prev->next = temp->next;
			else
				*f_envp() = temp->next;
			return ;
		}
		prev = temp;
		temp = temp->next;
	}
}

void	setup_envp(t_char **old_envp)
{
	t_int	i;
	t_char	*key;
	t_char	*temp;

	i = 0;
	while (old_envp[i])
	{
		temp = str_find(old_envp[i], '=');
		key = str_sub(old_envp[i], 0, temp - old_envp[i] - 1);
		add_envp(key, str_dup(temp + 1));
		i += 1;
	}
	temp = ft_getcwd();
	*my_pwd() = temp;
	set_envp("PWD", temp);
	set_envp("OLDPWD", NULL);
}

void	add_envp(t_char *key, t_char *value)
{
	t_envp	*temp;
	t_envp	*n_envp;

	n_envp = ft_malloc(sizeof(t_envp));
	*n_envp = (t_envp){key, value, NULL};
	if (!*f_envp())
		*f_envp() = n_envp;
	else
	{
		temp = *f_envp();
		while (temp->next)
			temp = temp->next;
		temp->next = n_envp;
	}
}

void	set_envp(t_char *key, t_char *value)
{
	t_envp	*temp;

	if (!value && !in_envp(key))
	{
		add_envp(key, NULL);
		return ;
	}
	if (!value && in_envp(key))
		return ;
	temp = *f_envp();
	while (temp)
	{
		if (str_cmp(temp->key, 0, key, 0))
		{
			temp->value = value;
			return ;
		}
		temp = temp->next;
	}
	add_envp(key, value);
}
