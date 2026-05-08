/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   string_2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 20:59:04 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/09 23:34:58 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Static Functions
static t_char	**empty(void)
{
	t_char	**result;

	result = ft_malloc(sizeof(t_char *));
	result[0] = NULL;
	return (result);
}

static t_int	count(t_char *str, t_char *set)
{
	t_int	i;
	t_int	count;
	t_int	in_word;

	i = 0;
	count = 0;
	in_word = FALSE;
	while (str[i])
	{
		if (!char_in_set(str[i], set))
		{
			if (!in_word)
			{
				count += 1;
				in_word = TRUE;
			}
		}
		else
			in_word = FALSE;
		i += 1;
	}
	return (count);
}

// Public Functions
t_char	**convert_envp(void)
{
	t_int	i;
	t_envp	*temp;
	t_char	**envp;

	envp = ft_malloc(sizeof(t_char *) * (size_envp(TRUE) + 1));
	i = 0;
	temp = *f_envp();
	while (temp)
	{
		if (!temp->value)
		{
			temp = temp->next;
			continue ;
		}
		envp[i] = str_join(temp->key, "=");
		envp[i] = str_join(envp[i], temp->value);
		i += 1;
		temp = temp->next;
	}
	envp[i] = NULL;
	return (envp);
}

t_char	*str_join(t_char *s1, t_char *s2)
{
	t_int	i;
	t_int	j;
	t_char	*result;

	if (!s1)
		s1 = str_dup("");
	if (!s2)
		s2 = str_dup("");
	result = ft_malloc(str_len(s1) + str_len(s2) + 1);
	i = 0;
	while (s1[i])
	{
		result[i] = s1[i];
		i += 1;
	}
	j = 0;
	while (s2[j])
	{
		result[i + j] = s2[j];
		j += 1;
	}
	result[i + j] = 0;
	return (result);
}

t_char	**str_split(t_char *str, t_int *user_count, t_char *set)
{
	t_int	i;
	t_int	j;
	t_int	start;
	t_char	**result;

	*user_count = count(str, set);
	if (*user_count == 0)
		return (empty());
	result = ft_malloc(sizeof(t_char *) * (*user_count + 1));
	i = 0;
	j = 0;
	while (str[i])
	{
		skip_chars(str, &i, set, NULL);
		if (!str[i])
			break ;
		start = i;
		skip_chars(str, &i, NULL, set);
		result[j++] = str_sub(str, start, i - 1);
	}
	result[j] = NULL;
	return (result);
}
