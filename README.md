# Minishell

A small Unix shell written in C.

This project is part of the 42/1337 Minishell assignment. It reads commands,
parses them, expands variables, handles redirections and pipes, and runs both
builtins and external programs.

## Build

```sh
make
```

Run it with:

```sh
./minishell
```

Clean the build files:

```sh
make fclean
```

## Project Layout

```text
include/        Main header
src/core/       Entry point and shell loop
src/lexer/      Token creation
src/parser/     Syntax checks and command building
src/expansion/  Variable expansion
src/execution/  Pipes, redirections, PATH lookup, execution
src/builtins/   cd, echo, env, exit, export, pwd, unset
src/env/        Environment storage
src/heredoc/    Here-document handling
src/signals/    Signal setup
src/state/      Shell state helpers
src/memory/     Simple tracked allocation
src/sys/        System call wrappers
src/utils/      Small string and character helpers
docs/           Project notes
```

## Supported

- Interactive prompt with history.
- External commands through `PATH`.
- Relative and absolute paths.
- Pipes.
- Redirections: `<`, `>`, `>>`, `<<`.
- Ambiguous redirect checks after expansion.
- Single and double quotes.
- `$VAR` and `$?` expansion.
- Builtins: `echo`, `cd`, `pwd`, `export`, `unset`, `env`, `exit`.
- Basic signal handling for interactive mode, children, and heredoc.

## Not Supported

This is not a full Bash clone. These are left out on purpose:

- `&&` and `||`
- subshells
- wildcards
- command substitution
- job control
- aliases

More notes are in [docs/reference.md](docs/reference.md) and
[docs/pipeline.md](docs/pipeline.md).
