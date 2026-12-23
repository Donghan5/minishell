# minishell

A small interactive shell written in C. 42 Common Core team project with pzinurov.

## Features

- Pipelines, redirections (`<`, `>`, `>>`) and here-documents (`<<`)
- Environment variable expansion and quoting
- Built-ins: `echo`, `cd`, `pwd`, `export`, `unset`, `env`, `exit`
- Signal handling in interactive mode
- Bonus build: `&&`, `||` and parentheses

## Build

Requires Make, a C compiler and the readline development library.

```bash
make          # ./minishell
make bonus    # ./minishell_bonus
```

The build targets the 42 school `cc`. Newer compilers such as GCC 15 are not supported.

Sources are in `srcs/` (mandatory) and `bonus/`.
