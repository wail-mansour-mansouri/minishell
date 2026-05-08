/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 13:23:38 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/09 23:27:18 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Public Functions
void	builtin_exit(t_char **argv)
{
	t_char	*str;
	t_int	count;
	t_int	error;
	t_long	b_exit_code;

	argv += 1;
	error = FALSE;
	count = count_argv(argv);
	if (count == 0)
		ft_exit(*exit_code(), NULL, 0, TRUE);
	b_exit_code = str_to_long(argv[0], &error);
	if (error)
	{
		str = str_join("minishell: exit: ", argv[0]);
		str = str_join(str, ": numeric argument required\n");
		ft_exit(2, str, WRITE, TRUE);
	}
	if (count > 1)
	{
		*exit_code() = 1;
		ft_write(2, "minishell: exit: too many arguments\n");
		return ;
	}
	ft_exit((t_uc)(b_exit_code), NULL, 0, TRUE);
}

t_char	**convert_envp_2(void)
{
	t_int	i;
	t_envp	*temp;
	t_char	**envp;

	envp = ft_malloc(sizeof(t_char *) * (size_envp(FALSE) + 1));
	i = 0;
	temp = *f_envp();
	while (temp)
	{
		envp[i] = temp->key;
		if (temp->value)
		{
			envp[i] = str_join(envp[i], "=\"");
			envp[i] = str_join(envp[i], temp->value);
			envp[i] = str_join(envp[i], "\"");
		}
		i += 1;
		temp = temp->next;
	}
	envp[i] = NULL;
	return (envp);
}

t_int	count_argv(t_char **argv)
{
	t_int	i;

	i = 0;
	while (argv[i])
		i += 1;
	return (i);
}

t_int	size_envp(t_int skip_null)
{
	t_int	size;
	t_envp	*temp;

	size = 0;
	temp = *f_envp();
	while (temp)
	{
		if (skip_null && !temp->value)
		{
			temp = temp->next;
			continue ;
		}
		size += 1;
		temp = temp->next;
	}
	return (size);
}

t_int	str_compare_raw(t_char *s1, t_char *s2)
{
	t_int	i;

	i = 0;
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i += 1;
	return (s1[i] - s2[i]);
}
