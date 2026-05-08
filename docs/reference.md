# Minishell Reference

Short notes about what the shell supports and which C functions are used.

## Shell Behavior

- Empty lines are ignored.
- Quotes must be closed.
- Pipes cannot be at the start or end of a command.
- Redirections need a target.
- Missing variables expand to an empty string.
- Unquoted expansion can split into several words.
- Empty or multi-word redirection targets become `ambiguous redirect`.

## Quotes and Expansion

- Single quotes keep text unchanged.
- Double quotes allow `$VAR` and `$?` expansion.
- `$?` expands to the last exit status.
- `$VAR` expands from the shell environment list.

## Redirections

- `< file` reads from a file.
- `> file` writes and truncates.
- `>> file` appends.
- `<< DELIM` reads a heredoc.
- Quoted heredoc delimiters disable expansion in the heredoc body.

## Execution

- A single builtin can run in the parent process.
- External commands run in child processes.
- Pipelines connect children with `pipe` and `dup2`.
- The pipeline status comes from the last command.
- Commands with `/` are checked directly.
- Other commands are searched through `PATH`.

## Builtins

- `echo`
- `cd`
- `pwd`
- `export`
- `unset`
- `env`
- `exit`

## Main C Functions

- `readline`, `add_history`: prompt input and history.
- `malloc`, `free`: allocation and cleanup.
- `open`, `close`, `write`: files and output.
- `dup`, `dup2`, `pipe`: file descriptor work.
- `fork`, `execve`, `wait`, `waitpid`: process execution.
- `getcwd`, `chdir`, `stat`, `access`: paths and directories.
- `signal`: interactive, heredoc, and child signal modes.
