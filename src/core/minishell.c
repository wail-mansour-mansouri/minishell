/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 11:08:29 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/10 11:27:52 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// Static Functions
static t_char	*get_input(void)
{
	t_char	*input;

	input = readline("[minishell] ");
	if (!input)
	{
		ft_write(1, "exit\n");
		ft_exit(*exit_code(), NULL, 0, TRUE);
	}
	gc_track(input);
	*newline() = TRUE;
	if (*input)
		add_history(input);
	return (input);
}

static void	unclosed_quotes_error(void)
{
	t_char	*msg;

	*exit_code() = 2;
	msg = "minishell: syntax error: unclosed quotes\n";
	ft_write(2, msg);
}

static t_int	verify_quotes(t_char *input)
{
	t_int	i;
	t_char	quote;

	i = 0;
	while (input[i])
	{
		if (char_in_set(input[i], "'\""))
		{
			quote = input[i];
			i += 1;
			while (input[i] && !char_in_set(input[i], (t_char []){quote, 0}))
				i += 1;
			if (!input[i])
			{
				unclosed_quotes_error();
				return (FALSE);
			}
		}
		i += 1;
	}
	return (TRUE);
}

static void	shell_loop(void)
{
	t_cmd	*cmd;
	t_char	*input;
	t_token	*token;

	while (1337)
	{
		input = get_input();
		if (!*input)
			continue ;
		if (!verify_quotes(input))
			continue ;
		token = lexer_tokenize(input);
		if (!token)
			continue ;
		if (!parser_validate_syntax(token))
			continue ;
		cmd = parser_build_commands(token);
		if (!cmd)
			continue ;
		if (!heredoc_prepare_all(cmd))
			continue ;
		restore_file_descriptors();
		executor_run(cmd);
		restore_file_descriptors();
	}
}

// Main Function
t_int	main(t_int argc, t_char **argv, t_char **envp)
{
	change_signal_handlers(INTERACTIVE);
	init_fds();
	setup_envp(envp);
	save_file_descriptors();
	shell_loop();
	(void)argc;
	(void)argv;
	ft_exit(*exit_code(), NULL, 0, TRUE);
}
