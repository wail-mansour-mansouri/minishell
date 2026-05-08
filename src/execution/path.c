/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:11:42 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/10 11:13:15 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Static Functions
static t_int	is_directory(t_char *path)
{
	struct stat	st;

	return (stat(path, &st) == 0 && S_ISDIR(st.st_mode));
}

static t_char	*check_absolute_or_relative_path(t_char *cmd)
{
	if (access(cmd, F_OK) != 0)
		return (no_such_file_or_directory(cmd));
	if (is_directory(cmd))
		return (is_a_directory_error(cmd));
	if (access(cmd, X_OK) != 0)
		return (permission_denied_error(cmd));
	return (str_dup(cmd));
}

static t_char	*check_path_candidate(t_char *full_path, t_int *error,
		t_char **first_bad)
{
	if (access(full_path, F_OK) == 0)
	{
		if (is_directory(full_path) && !*error)
		{
			*error = 1;
			*first_bad = full_path;
		}
		else if (access(full_path, X_OK) == 0)
			return (full_path);
		else if (!*error)
		{
			*error = 2;
			*first_bad = full_path;
		}
	}
	return (NULL);
}

static t_char	*search_in_path_dirs(t_char *cmd, t_char **path_dirs)
{
	t_int	i;
	t_char	*resolved_path;
	t_char	*full_path;
	t_char	*first_bad;
	t_int	first_error;

	i = 0;
	first_error = 0;
	full_path = NULL;
	first_bad = NULL;
	while (path_dirs[i])
	{
		full_path = str_join(path_dirs[i], "/");
		full_path = str_join(full_path, cmd);
		resolved_path = check_path_candidate(full_path, &first_error,
				&first_bad);
		if (resolved_path)
			return (resolved_path);
		i += 1;
	}
	if (first_error == 1)
		return (is_a_directory_error(first_bad));
	if (first_error == 2)
		return (permission_denied_error(first_bad));
	return (command_not_found_error(cmd));
}

// Public Functions
t_char	*path_resolve_command(t_char *cmd)
{
	t_int	count;
	t_char	*path_env;
	t_char	**path_dirs;

	count = 0;
	if (!cmd || !*cmd)
		return (command_not_found_error(""));
	if (str_find(cmd, '/'))
		return (check_absolute_or_relative_path(cmd));
	path_env = get_envp("PATH", FALSE);
	if (!path_env || !*path_env)
		return (command_not_found_error(cmd));
	path_dirs = str_split(path_env, &count, ":");
	return (search_in_path_dirs(cmd, path_dirs));
}
