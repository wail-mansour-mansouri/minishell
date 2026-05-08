# Execution Pipeline

This is the path a command takes inside Minishell.

## 1. Read Input

The shell waits on `readline`.

If the user sends EOF, the shell prints `exit` and stops. Non-empty lines are
added to the history.

## 2. Check Quotes

Before parsing, the line is checked for unclosed single or double quotes. If a
quote is missing, the command is rejected and the status becomes `2`.

## 3. Tokenize

The lexer turns the line into tokens:

- words
- pipes
- input and output redirections
- heredoc redirections

Expansion already happens while words are built. Quoted and unquoted parts are kept separate long enough to handle word splitting correctly.

## 4. Validate Syntax

The parser checks simple syntax errors:

- pipe at the start or end
- two pipes in a row
- redirection without a target
- ambiguous redirects after expansion

Invalid commands stop here.

## 5. Build Commands

Tokens are grouped into a linked list of commands. Each command stores:

- `args`: command name and arguments
- `redir`: redirections attached to the command
- `next`: the next command in a pipeline

## 6. Prepare Heredocs

Heredocs are read before execution starts. Each heredoc is written to a temporary file, reopened for reading, then unlinked.

If the heredoc delimiter was quoted, its body is not expanded.

## 7. Execute

If there is one builtin and no pipeline, it runs in the parent process. This lets
commands like `cd`, `export`, and `unset` change the shell state.

Other commands run through the pipeline executor:

1. Create pipes when needed.
2. Fork a child for each command.
3. Apply input/output redirections.
4. Resolve the executable path.
5. Run external commands with `execve`.
6. Wait for children and store the final status.

## 8. Restore State

After each command line, the shell restores standard input and output. The prompt then waits for the next command.
