/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/02 15:45:15 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/10 10:30:21 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Static Functions
static void	error_not_set(t_char *str)
{
	*exit_code() = 1;
	ft_write(2, "minishell: cd: ");
	ft_write(2, str);
	ft_write(2, " not set\n");
}

static void	error_too_many_arguments(void)
{
	*exit_code() = 1;
	ft_write(2, "minishell: cd: too many arguments\n");
}

static void	update_pwd_env(t_char *oldpwd, t_char *pwd)
{
	*my_pwd() = pwd;
	set_envp("PWD", pwd);
	set_envp("OLDPWD", oldpwd);
}

static void	change_directory(t_char *path, t_char *oldpwd)
{
	t_char	*str;
	t_char	*current_dir;

	if (chdir(path) == -1)
	{
		str = str_join("minishell: cd: ", path);
		perror(str);
		*exit_code() = 1;
		return ;
	}
	current_dir = getcwd(NULL, 0);
	if (!current_dir)
	{
		perror("minishell: cd: getcwd");
		*exit_code() = 1;
		return ;
	}
	gc_track(current_dir);
	update_pwd_env(oldpwd, current_dir);
	*exit_code() = 0;
}

// Public Functions
void	builtin_cd(t_char **argv)
{
	t_char	*path;
	t_char	*oldpwd;

	argv += 1;
	if (count_argv(argv) > 1)
		return (error_too_many_arguments());
	if (!argv[0])
	{
		if (!in_envp("HOME") || !get_envp("HOME", TRUE))
			return (error_not_set("HOME"));
		path = get_envp("HOME", FALSE);
	}
	else
		path = argv[0];
	oldpwd = *my_pwd();
	change_directory(path, oldpwd);
}
