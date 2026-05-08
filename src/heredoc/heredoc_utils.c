/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/04 13:19:00 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/10 01:04:10 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Static Functions
static t_int	handle_ctrl_c(void)
{
	*exit_code() = 128 + SIGINT;
	change_signal_handlers(INTERACTIVE);
	return (FALSE);
}

static void	read_heredoc_lines(t_char **input, t_int *ctrl_c,
		t_char *delimiter, t_pair output)
{
	while (1)
	{
		*input = readline("> ");
		if (!*input)
		{
			*newline() = FALSE;
			if (*last_signal() == SIGINT)
			{
				*ctrl_c = TRUE;
				*last_signal() = 0;
				*exit_code() = 128 + SIGINT;
				break ;
			}
			ft_write(2, "minishell: warning: here-document ");
			ft_write(2, "delimited by end-of-file (wanted `");
			ft_write(2, delimiter);
			ft_write(2, "')\n");
			break ;
		}
		gc_track(*input);
		if (str_cmp(*input, 0, delimiter, 0))
			break ;
		ft_write(output.first, expand_string(*input, output.second));
		ft_write(output.first, "\n");
	}
}

static t_int	create_heredoc_fd(t_char *delimiter, t_int index,
		t_int *ctrl_c, t_int expand)
{
	t_int	fd;
	t_char	*input;
	t_char	*file_name;

	file_name = str_join("/tmp/heredoc_", ultoa(index));
	fd = open(file_name, O_RDWR | O_CREAT | O_TRUNC, 0644);
	if (fd == -1)
		ft_exit(1, "minishell: open", PERROR, TRUE);
	fds()[fd] = OPENED;
	read_heredoc_lines(&input, ctrl_c, delimiter, (t_pair){fd, expand});
	restore_file_descriptors();
	ft_close(fd);
	fd = open(file_name, O_RDONLY);
	if (fd == -1)
		ft_exit(1, "minishell: open", PERROR, TRUE);
	unlink(file_name);
	fds()[fd] = OPENED;
	return (fd);
}

// Public Functions
t_char	*ultoa(t_int n)
{
	t_char	*result;

	if (n == 0)
		return (str_dup("0"));
	result = str_dup("");
	while (n > 0)
	{
		result = str_join((t_char []){(n % 10) + '0', 0}, result);
		n /= 10;
	}
	return (result);
}

t_int	heredoc_process_redir(t_redir *redir, t_int *processed,
		t_int *ctrl_c, t_int *index)
{
	if (redir->type == HEREDOC)
	{
		if (*ctrl_c)
			return (handle_ctrl_c());
		redir->heredoc_fd = create_heredoc_fd(redir->file, (*index)++,
				ctrl_c, redir->is_expandable);
		*processed = TRUE;
		if (*ctrl_c)
			return (handle_ctrl_c());
	}
	return (TRUE);
}
