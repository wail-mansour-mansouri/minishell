/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   static_variables_1.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 11:17:14 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/01 17:23:57 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Public Functions
t_block	**f_block(void)
{
	static t_block	*f_block_ = NULL;

	return (&f_block_);
}

t_uc	*exit_code(void)
{
	static t_uc	exit_code_ = 0;

	return (&exit_code_);
}

t_uc	*last_signal(void)
{
	static t_uc	last_signal_ = 0;

	return (&last_signal_);
}

t_int	*saved_stdin(void)
{
	static t_int	saved_stdin_ = -1;

	return (&saved_stdin_);
}

t_int	*saved_stdout(void)
{
	static t_int	saved_stdout_ = -1;

	return (&saved_stdout_);
}
