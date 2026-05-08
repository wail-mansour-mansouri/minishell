/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   static_variables_2.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 11:58:50 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/10 00:57:31 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Public Functions
t_int	*fds(void)
{
	static t_int	temp[4096];

	return (temp);
}

t_envp	**f_envp(void)
{
	static t_envp	*f_envp_ = NULL;

	return (&f_envp_);
}

t_char	**my_pwd(void)
{
	static t_char	*pwd_ = NULL;

	return (&pwd_);
}

t_int	*newline(void)
{
	static t_int	newline_ = TRUE;

	return (&newline_);
}
