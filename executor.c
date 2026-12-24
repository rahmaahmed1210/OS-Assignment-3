/* executor.c - runs the parsed line using fork, execvp, pipe, dup2, wait */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <errno.h>
#include <sys/wait.h>
#include "shell.h"

/* apply < > >> for a command. returns -1 if a file can't be opened */
static int do_redirections(struct command *c)
{
    if (c->infile != NULL) {
        int fd = open(c->infile, O_RDONLY);
        if (fd < 0) {
            perror(c->infile);
            return -1;
        }
        dup2(fd, 0);       /* stdin now reads from the file */
        close(fd);
    }
    if (c->outfile != NULL) {
        int flags = O_WRONLY | O_CREAT;
        if (c->append)
            flags |= O_APPEND;
        else
            flags |= O_TRUNC;
        int fd = open(c->outfile, flags, 0644);
        if (fd < 0) {
            perror(c->outfile);
            return -1;
        }
        dup2(fd, 1);       /* stdout now writes to the file */
        close(fd);
    }
    return 0;
}

/* runs in the child: redirections then exec the program */
static void child_run(struct command *c)
{
    signal(SIGINT, SIG_DFL);     /* child can be stopped with Ctrl-C */

    if (do_redirections(c) < 0)
        exit(1);

    if (is_builtin(c->args[0])) {   /* e.g. pwd | cat */
        run_builtin(c);
        exit(0);
    }

    execvp(c->args[0], c->args);    /* searches PATH by itself */

    /* we only get here if execvp failed */
    if (errno == ENOENT)
        fprintf(stderr, "minishell: %s: command not found\n", c->args[0]);
    else
        perror(c->args[0]);       /* e.g. Permission denied */
    exit(127);
}

void run_line(struct cmdline *l)
{
    /* NAME=value */
    if (l->var_name != NULL) {
        setenv(l->var_name, l->var_value, 1);
        return;
    }

    if (l->ncmds == 0)
        return;

    /* one builtin command: run it in the shell (needed for cd and exit) */
    if (l->ncmds == 1 && is_builtin(l->cmds[0].args[0])) {
        int saved_in = dup(0);
        int saved_out = dup(1);
        if (do_redirections(&l->cmds[0]) == 0)
            run_builtin(&l->cmds[0]);
        fflush(stdout);
        dup2(saved_in, 0);           /* put stdin/stdout back */
        dup2(saved_out, 1);
        close(saved_in);
        close(saved_out);
        return;
    }

    /* one external command */
    if (l->ncmds == 1) {
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            return;
        }
        if (pid == 0)
            child_run(&l->cmds[0]);

        if (l->background)
            printf("[background] pid %d\n", pid);
        else
            waitpid(pid, NULL, 0);
        return;
    }

    /* two commands with a pipe:  cmd1 | cmd2 */
    int fd[2];
    if (pipe(fd) < 0) {
        perror("pipe");
        return;
    }

    pid_t pid1 = fork();
    if (pid1 == 0) {
        dup2(fd[1], 1);      /* cmd1 writes into the pipe */
        close(fd[0]);
        close(fd[1]);
        child_run(&l->cmds[0]);
    }

    pid_t pid2 = fork();
    if (pid2 == 0) {
        dup2(fd[0], 0);      /* cmd2 reads from the pipe */
        close(fd[0]);
        close(fd[1]);
        child_run(&l->cmds[1]);
    }

    /* parent must close both ends, or cmd2 never gets EOF */
    close(fd[0]);
    close(fd[1]);

    if (!l->background) {
        waitpid(pid1, NULL, 0);
        waitpid(pid2, NULL, 0);
    }
}

/* free all strings made by the scanner */
void free_line(struct cmdline *l)
{
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < l->cmds[i].argc; j++)
            free(l->cmds[i].args[j]);
        free(l->cmds[i].infile);
        free(l->cmds[i].outfile);
    }
    free(l->var_name);
    free(l->var_value);
}
