# minishell

An interactive shell written in C, modelled on Bash. It parses command lines, runs pipelines and built-ins, and handles redirections, variables and signals. 42 Common Core team project with pzinurov.

Score: **116/100**

## Features

| Feature | Details |
|---|---|
| Commands | Lookup through `PATH`, or absolute and relative paths |
| Pipelines | `cmd1 \| cmd2 \| cmd3`, each command in its own process |
| Redirections | `<`, `>`, `>>`, and here-documents with `<<` |
| Quotes | Single quotes keep text as is; double quotes still expand variables |
| Variables | `$NAME` and `$?` for the last exit status |
| Built-ins | `echo` (with `-n`), `cd`, `pwd`, `export`, `unset`, `env`, `exit` |
| Signals | `Ctrl+C` cancels the line or command, `Ctrl+D` exits, `Ctrl+\` is ignored at the prompt |
| History | Command history with readline |
| Bonus | `&&`, `\|\|` and parentheses |

## Build and run

Requires Make, a C compiler and the readline development library (`libreadline-dev` on Debian and Ubuntu).

```bash
make          # ./minishell
make bonus    # ./minishell_bonus
```

The build targets the 42 school `cc`. Newer compilers such as GCC 15 are not supported.

Some commands to try:

```bash
echo "Hello $USER" | tr a-z A-Z > out.txt
cat < out.txt | wc -c
cat << EOF | sort
banana
apple
EOF
ls /nonexistent
echo $?
```

With the bonus version:

```bash
(echo one && echo two) || echo "not printed"
false || echo "fallback"
```

## How it works

```mermaid
flowchart LR
    A[Read line] --> B[Tokenize]
    B --> C[Expand variables and quotes]
    C --> D[Build command list]
    D --> E[Open redirections and pipes]
    E --> F[Run commands]
    F --> A
```

1. **Tokenizing:** the line is split into words and operators, keeping quoted text together. Unclosed quotes are reported as an error.
2. **Expansion:** variables are replaced and quotes removed. Each token remembers whether it was quoted, so that `"|"` is not treated as a pipe.
3. **Parsing:** tokens become a linked list of commands, each with its arguments and the operator that follows it.
4. **Preparation:** files, here-documents and pipes are opened before anything runs.
5. **Execution:** external commands and pipeline members run in child processes. A built-in on its own runs in the shell itself, so that `cd`, `export` and `exit` take effect.

## Limitations

Not supported: `;`, backslash escapes, wildcards, `~` outside `cd`, and command substitution.

Known differences from Bash:

- `unset A B` removes only the first variable.
- Variables are expanded in a here-document even when its delimiter is quoted.
- `./name` is searched in the `PATH` directories before the current directory, so `./ls` runs the system `ls`.
- Here-documents use a temporary file with a fixed name in `/tmp`, so two shells reading one at the same time can conflict.
- Bonus: the output of a group with several commands cannot be piped or redirected as a whole. In `(a && b) | wc`, `wc` waits for keyboard input instead, and in `(a && b) > file` the redirection is ignored.
- Bonus: in `false && a || (b)`, the group after `||` is not run.

## Structure

| Path | Content |
|---|---|
| `main.c` | Main loop |
| `srcs/tokenizer.c`, `srcs/pre_parsing.c`, `srcs/parsing.c` | From input line to command list |
| `srcs/expander/` | Variables and quotes |
| `srcs/prepare_pipeline.c`, `srcs/heredoc.c` | Redirections, pipes and here-documents |
| `srcs/run_global_pipeline.c`, `srcs/run_processes.c`, `srcs/execute.c` | Execution |
| `srcs/builtin/`, `srcs/env/` | Built-ins and environment |
| `bonus/` | Separate version with `&&`, `\|\|` and parentheses |
| `libft/` | Bundled C library |
