/* builtins.c - commands that run inside the shell itself (no fork)
 * cd must be a builtin because a child process can't change
 * the directory of its parent. exit must stop the shell itself. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "shell.h"

int is_builtin(char *name)
{
    return strcmp(name, "cd") == 0 ||
           strcmp(name, "pwd") == 0 ||
           strcmp(name, "exit") == 0;
}

void run_builtin(struct command *c)
{
    if (strcmp(c->args[0], "cd") == 0) {
        char *dir = c->args[1];
        if (dir == NULL) {                 /* no directory -> go home */
            dir = getenv("HOME");
            if (dir == NULL) {
                fprintf(stderr, "minishell: cd: no directory given\n");
                return;
            }
        }
        if (chdir(dir) != 0)
            perror("minishell: cd");
    }
    else if (strcmp(c->args[0], "pwd") == 0) {
        char path[1024];
        if (getcwd(path, sizeof(path)) != NULL)
            printf("%s\n", path);
        else
            perror("minishell: pwd");
    }
    else if (strcmp(c->args[0], "exit") == 0) {
        free_line(&line);
        exit(0);
    }
}
