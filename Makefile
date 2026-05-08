NAME = minishell

CC = cc
CFLAGS = -Wall -Wextra -Werror
CPPFLAGS = -Iinclude
LDFLAGS = -lreadline

SRC_DIR = src
OBJ_DIR = obj

SRCS = \
	$(SRC_DIR)/core/minishell.c \
	$(SRC_DIR)/builtins/cd.c \
	$(SRC_DIR)/builtins/echo.c \
	$(SRC_DIR)/builtins/env.c \
	$(SRC_DIR)/builtins/exit.c \
	$(SRC_DIR)/builtins/export.c \
	$(SRC_DIR)/builtins/pwd.c \
	$(SRC_DIR)/builtins/unset.c \
	$(SRC_DIR)/env/envp.c \
	$(SRC_DIR)/execution/child_process.c \
	$(SRC_DIR)/execution/dispatch.c \
	$(SRC_DIR)/execution/error.c \
	$(SRC_DIR)/execution/executor.c \
	$(SRC_DIR)/execution/path.c \
	$(SRC_DIR)/execution/redirections.c \
	$(SRC_DIR)/expansion/expander.c \
	$(SRC_DIR)/fds/fds.c \
	$(SRC_DIR)/heredoc/heredoc.c \
	$(SRC_DIR)/heredoc/heredoc_utils.c \
	$(SRC_DIR)/lexer/tokenize.c \
	$(SRC_DIR)/lexer/word.c \
	$(SRC_DIR)/lexer/word_utils.c \
	$(SRC_DIR)/memory/gc.c \
	$(SRC_DIR)/parser/cmd_word_nodes.c \
	$(SRC_DIR)/parser/parse.c \
	$(SRC_DIR)/parser/token_redir_nodes.c \
	$(SRC_DIR)/parser/verify_syntax.c \
	$(SRC_DIR)/signals/signals.c \
	$(SRC_DIR)/state/runtime_state.c \
	$(SRC_DIR)/state/shell_state.c \
	$(SRC_DIR)/sys/fd_syscalls.c \
	$(SRC_DIR)/sys/process_syscalls.c \
	$(SRC_DIR)/utils/char.c \
	$(SRC_DIR)/utils/string_basic.c \
	$(SRC_DIR)/utils/string_number.c \
	$(SRC_DIR)/utils/string_split.c

OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c include/minishell.h
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
