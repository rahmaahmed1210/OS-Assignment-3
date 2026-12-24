# minishell

A small shell written in C using Flex (lexer) and Bison (parser).

## How to build and run

    make
    ./minishell

Exit with `exit` or Ctrl-D.

## Files

- `shell.l`   : Flex scanner, splits the line into tokens (WORD, |, <, >, >>, &, =, NEWLINE) and replaces $VAR with its value
- `shell.y`   : Bison grammar, fills the `cmdline` structure (does not run anything)
- `shell.h`   : the structures `command` and `cmdline`
- `main.c`    : main loop (prompt, read line, parse, run)
- `executor.c`: runs commands with fork, execvp, pipe, dup2, waitpid
- `builtins.c`: cd, pwd, exit
- `Makefile`

## Features

- Prompt `minishell> `, empty lines and lines with only spaces are ignored
- Ctrl-D exits the shell, Ctrl-C does not close it
- Run programs with arguments (execvp uses PATH)
- Error message if a command is not found
- Built-ins: `cd [dir]` (no dir = go to HOME), `pwd`, `exit`
- `$VAR` is replaced with its value (empty if not defined)
- `NAME=value` sets a variable
- Redirection: `<`, `>`, `>>`
- One pipe: `cmd1 | cmd2`
- `&` runs the command in the background
- Comments starting with `#`
- Syntax errors print a message and the shell continues

## Known limitations

- Only one pipe (cmd1 | cmd2)
- No quotes ("..." or '...')
- `$VAR` must be a separate word (e.g. `echo $HOME` works, `echo a$HOME` does not)
- Words cannot contain `=` (only `NAME=value` alone on a line)
- Max 64 arguments and 1024 characters per line

## Example test commands

    echo hello world
    ls -l
    pwd
    cd /tmp
    cd /no/such/dir
    echo $HOME
    NAME=test
    echo $NAME
    echo first > out.txt
    echo second >> out.txt
    cat out.txt
    wc -l < out.txt
    ls / | wc -l
    nosuchcommand
    ls |
    sleep 2 &
    exit
