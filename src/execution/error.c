/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/31 14:27:19 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/04 10:32:11 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Public Functions
void	*is_a_directory_error(t_char *str)
{
	*exit_code() = 126;
	ft_write(2, "minishell: ");
	ft_write(2, str);
	ft_write(2, ": Is a directory\n");
	return (NULL);
}

void	*command_not_found_error(t_char *str)
{
	*exit_code() = 127;
	ft_write(2, "minishell: ");
	ft_write(2, str);
	ft_write(2, ": command not found\n");
	return (NULL);
}

void	*permission_denied_error(t_char *str)
{
	*exit_code() = 126;
	ft_write(2, "minishell: ");
	ft_write(2, str);
	ft_write(2, ": Permission denied\n");
	return (NULL);
}

void	*no_such_file_or_directory(t_char *str)
{
	*exit_code() = 127;
	ft_write(2, "minishell: ");
	ft_write(2, str);
	ft_write(2, ": No such file or directory\n");
	return (NULL);
}
