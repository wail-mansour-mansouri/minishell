/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_manager.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 11:48:51 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/03 14:15:26 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Public Functions
void	gc_clear(void)
{
	t_block	*temp;

	while (*f_block())
	{
		temp = *f_block();
		*f_block() = (*f_block())->next;
		free(temp->ptr);
		free(temp);
	}
	*f_block() = NULL;
}

void	gc_track(void *ptr)
{
	t_block	*temp;
	t_block	*n_block;

	n_block = malloc(sizeof(t_block));
	if (!n_block)
	{
		free(ptr);
		ft_exit(1, "minishell: malloc", PERROR, TRUE);
	}
	*n_block = (t_block){ptr, NULL};
	if (!*f_block())
		*f_block() = n_block;
	else
	{
		temp = *f_block();
		while (temp->next)
			temp = temp->next;
		temp->next = n_block;
	}
}

void	*ft_malloc(t_ul size)
{
	void	*ptr;

	ptr = malloc(size);
	if (!ptr)
		ft_exit(1, "minishell: malloc", PERROR, TRUE);
	gc_track(ptr);
	return (ptr);
}

void	ft_exit(t_uc exit_code, t_char *msg, t_int type, t_int close)
{
	rl_clear_history();
	if (msg)
	{
		if (type == WRITE)
			ft_write(2, msg);
		else if (type == PERROR)
			perror(msg);
	}
	if (close)
		close_fds();
	gc_clear();
	exit(exit_code);
}
