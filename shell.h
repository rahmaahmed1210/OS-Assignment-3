/* shell.h - structures used by the parser and the executor */
#ifndef SHELL_H
#define SHELL_H

#define MAX_ARGS 64

/* one simple command like:  ls -l > out.txt */
struct command {
    char *args[MAX_ARGS];   /* args[0] is the program name, list ends with NULL */
    int argc;
    char *infile;           /* file after <   (NULL if none) */
    char *outfile;          /* file after > or >> (NULL if none) */
    int append;             /* 1 for >>, 0 for > */
};

/* the whole line: one command, or two commands with a pipe */
struct cmdline {
    struct command cmds[2];
    int ncmds;              /* 1 or 2 */
    int background;         /* 1 if line ends with & */
    char *var_name;         /* for NAME=value lines */
    char *var_value;
};

extern struct cmdline line;   /* filled by the parser (shell.y) */
extern int syntax_error;

/* parser.c side (shell.l / shell.y) */
int parse_line(char *text);

/* executor.c */
void run_line(struct cmdline *l);
void free_line(struct cmdline *l);

/* builtins.c */
int is_builtin(char *name);
void run_builtin(struct command *c);

#endif
