/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 14:57:13 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/10 10:54:50 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Static Functions
static void	sort(t_char *arr[])
{
	t_int	i;
	t_int	j;
	t_char	*temp;

	i = 0;
	while (arr[i])
	{
		j = i + 1;
		while (arr[j])
		{
			if (str_compare_raw(arr[i], arr[j]) > 0)
			{
				temp = arr[i];
				arr[i] = arr[j];
				arr[j] = temp;
			}
			j += 1;
		}
		i += 1;
	}
}

static void	b_export_empty_argv(void)
{
	t_int	i;
	t_char	*temp;
	t_char	**envp_converted;

	i = 0;
	envp_converted = convert_envp_2();
	sort(envp_converted);
	while (envp_converted[i])
	{
		temp = envp_converted[i];
		ft_write(1, "declare -x ");
		ft_write(1, temp);
		ft_write(1, "\n");
		i += 1;
	}
}

static t_int	valid(t_char *str, t_char *eq)
{
	t_int	i;

	i = 1;
	if (eq == str)
		return (FALSE);
	if (!alpha(str[0]) && str[0] != '_')
		return (FALSE);
	while (str[i] && &str[i] < eq)
	{
		if (!alnum(str[i]) && str[i] != '_')
			return (FALSE);
		i += 1;
	}
	return (TRUE);
}

static void	error_not_a_valid_identifier(t_char *str)
{
	*exit_code() = 1;
	ft_write(2, "minishell: export: `");
	ft_write(2, str);
	ft_write(2, "': not a valid identifier\n");
}

// Public Functions
void	builtin_export(t_char **argv)
{
	t_int	i;
	t_char	*eq;
	t_char	*key;

	i = 1;
	*exit_code() = 0;
	if (!argv[1])
		b_export_empty_argv();
	while (argv[i])
	{
		eq = str_find(argv[i], '=');
		if (eq)
		{
			key = str_sub(argv[i], 0, eq - argv[i] - 1);
			if (valid(argv[i], eq))
				set_envp(key, str_dup(eq + 1));
			else
				error_not_a_valid_identifier(argv[i]);
		}
		else if (valid(argv[i], argv[i] + str_len(argv[i])))
			set_envp(argv[i], NULL);
		else
			error_not_a_valid_identifier(argv[i]);
		i += 1;
	}
}
