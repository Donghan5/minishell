# minishell

A small interactive shell written in C. 42 Common Core team project with [pzinurov](https://github.com/pzinurov).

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

The build uses `-Werror`, which GCC 15 rejects in the bundled libft. If that happens, try
`make CFLAGS="-Wall -Wextra"`.

Sources are in `srcs/` (mandatory) and `bonus/`.
