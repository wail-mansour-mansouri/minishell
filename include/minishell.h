/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wmansour <wmmansouri@insea.ac.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/01 11:08:31 by wmansour          #+#    #+#             */
/*   Updated: 2025/09/10 11:29:53 by wmansour         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

// Header Files
# include <fcntl.h>
# include <stdio.h>
# include <limits.h>
# include <signal.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/stat.h>
# include <sys/wait.h>
# include <readline/history.h>
# include <readline/readline.h>

// Defines
# define R 0
# define W 1

// Common Data Types
typedef unsigned int	t_ui;
typedef unsigned char	t_uc;
typedef unsigned long	t_ul;
typedef int				t_int;
typedef char			t_char;
typedef long			t_long;

// Enums
enum
{
	FALSE,
	TRUE
};

enum
{
	IGNORE,
	DEFAULT,
	INTERACTIVE,
	HEREDOC_MODE
};

enum
{
	WRITE,
	PERROR
};

enum
{
	CLOSED,
	OPENED
};

enum
{
	PIPE,
	WORD,
	INPUT,
	APPEND,
	OUTPUT,
	HEREDOC,
	AMBIGUOUS
};

// Typedefs
typedef struct s_envp
{
	t_char			*key;
	t_char			*value;
	struct s_envp	*next;
}	t_envp;

typedef struct s_pair
{
	t_int	first;
	t_int	second;
}	t_pair;

typedef struct s_word
{
	t_char			*value;
	t_int			is_quoted;
	t_int			should_split;
	struct s_word	*next;
}	t_word;

typedef struct s_block
{
	void			*ptr;
	struct s_block	*next;
}	t_block;

typedef struct s_redir
{
	t_int			type;
	t_char			*file;
	t_int			heredoc_fd;
	t_int			is_expandable;
	struct s_redir	*next;
}	t_redir;

typedef struct s_token
{
	t_int			type;
	t_char			*value;
	t_int			is_expandable;
	struct s_token	*next;
}	t_token;

typedef struct s_cmd
{
	t_char			**args;
	t_redir			*redir;
	struct s_cmd	*next;
}	t_cmd;

// built_in
void	builtin_cd(t_char **argv);
void	builtin_env(t_char **argv);
void	builtin_pwd(t_char **argv);
t_int	in_envp(t_char *key);
void	builtin_echo(t_char **argv);
void	builtin_exit(t_char **argv);
void	builtin_unset(t_char **argv);
t_char	**convert_envp_2(void);
void	builtin_export(t_char **argv);
t_int	count_argv(t_char **argv);
t_int	size_envp(t_int skip_null);
t_int	str_compare_raw(t_char *s1, t_char *s2);

// char
t_int	alnum(t_char c);
t_int	alpha(t_char c);
t_int	digit(t_char c);
t_int	char_in_set(t_char c, t_char *str);
void	skip_chars(t_char *str, t_int *i, t_char *in_set, t_char *out_set);

// envp
void	remove_envp(t_char	*key);
void	setup_envp(t_char **old_envp);
void	add_envp(t_char *key, t_char *value);
void	set_envp(t_char *key, t_char *value);
t_char	*get_envp(t_char *key, t_int real_value);

// executor
void	executor_run(t_cmd *cmd);
void	executor_run_pipeline(t_cmd *cmd);
t_char	*path_resolve_command(t_char *str);
t_int	is_builtin(t_char *str);
void	execute_builtin(t_cmd *cmd);
t_int	redirs_apply(t_redir *redir);
void	*is_a_directory_error(t_char *str);
void	*command_not_found_error(t_char *str);
void	*permission_denied_error(t_char *str);
void	*no_such_file_or_directory(t_char *str);
void	executor_child_process(t_cmd *cmd, t_int prev_pipe, t_int fd[2]);

// expander
t_char	*expand_string(t_char *str, t_int expand);

// file_descriptors
void	init_fds(void);
void	close_fds(void);
void	save_file_descriptors(void);
void	restore_file_descriptors(void);

// heap_manager
void	gc_clear(void);
void	gc_track(void *ptr);
void	*ft_malloc(t_ul size);
void	ft_exit(t_uc exit_code, t_char *msg, t_int type, t_int close);

// heredoc
t_char	*ultoa(t_int n);
t_int	heredoc_prepare_all(t_cmd *cmd);
t_int	heredoc_process_redir(t_redir *redir, t_int *processed,
			t_int *ctrl_c, t_int *index);

// signals
void	change_signal_handlers(t_int type);

// static_variables
t_int	*fds(void);
t_envp	**f_envp(void);
t_char	**my_pwd(void);
t_int	*newline(void);
t_block	**f_block(void);
t_uc	*exit_code(void);
t_uc	*last_signal(void);
t_int	*saved_stdin(void);
t_int	*saved_stdout(void);

// string
t_char	*uctoa(t_uc c);
t_int	str_len(t_char *str);
t_char	**convert_envp(void);
t_char	*str_dup(t_char *str);
t_char	*str_find(t_char *str, t_char c);
t_char	*str_join(t_char *s1, t_char *s2);
t_long	str_to_long(t_char *str, t_int *error);
t_char	*str_sub(t_char *str, t_int i, t_int j);
t_int	str_cmp(t_char *s1, t_char l1, t_char *s2, t_char l2);
t_char	**str_split(t_char *str, t_int *user_count, t_char *set);

// syscalls
t_int	ft_fork(void);
t_int	ft_dup(t_int fd);
t_char	*ft_getcwd(void);
void	ft_pipe(t_int *fd);
void	ft_close(t_int fd);
void	ft_write(t_int fd, void *buf);
void	ft_dup2(t_int old_fd, t_int new_fd);

// tokenizer
t_cmd	*parser_build_commands(t_token *token);
t_token	*lexer_tokenize(t_char *input);
t_int	parser_validate_syntax(t_token *token);
t_cmd	*add_cmd(t_cmd *cmd, t_cmd *new_cmd);
t_word	*add_word(t_word *word, t_word *new_word);
t_cmd	*create_cmd(t_char **args, t_redir *redir);
t_redir	*add_redir(t_redir *redir, t_redir *new_redir);
t_token	*add_token(t_token *token, t_token *new_token);
t_token	*word_(t_char *input, t_token *token, t_int *i);
t_token	*split_word(t_token *token, t_word *word, t_char **str);
t_redir	*create_redir(t_char *file, t_int type, t_int is_expandable);
t_token	*create_token(t_int type, t_char *value, t_int is_expandable);
t_word	*create_word(t_char *value, t_int is_quoted, t_int should_split);

#endif
