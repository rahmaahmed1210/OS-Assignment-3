/* shell.y - parser for minishell
 * grammar:
 *   line     : command NEWLINE
 *            | command PIPE command NEWLINE
 *            | ... with & at the end for background
 *            | WORD = WORD NEWLINE          (variable assignment)
 *   command  : WORD args and redirections
 * the parser only fills the "line" structure, it does not run anything */
%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "shell.h"

int yylex(void);
void yyerror(const char *s);

struct cmdline line;      /* result of parsing */
int syntax_error = 0;

/* index of the command we are filling now (0 or 1) */
static int cur = 0;

static void add_arg(char *word)
{
    struct command *c = &line.cmds[cur];
    if (c->argc < MAX_ARGS - 1) {
        c->args[c->argc++] = word;
        c->args[c->argc] = NULL;
    } else {
        free(word);
    }
}
%}

%union {
    char *str;
}

%token <str> WORD
%token PIPE LESS GREAT APPEND AMP ASSIGN NEWLINE

%%

line
    : NEWLINE
    | pipeline NEWLINE
    | pipeline AMP NEWLINE          { line.background = 1; }
    | WORD ASSIGN WORD NEWLINE      { line.var_name = $1; line.var_value = $3; }
    | WORD ASSIGN NEWLINE           { line.var_name = $1; line.var_value = strdup(""); }
    ;

pipeline
    : command                       { line.ncmds = 1; }
    | command PIPE { cur = 1; } command   { line.ncmds = 2; }
    ;

command
    : WORD                          { add_arg($1); }
    | command WORD                  { add_arg($2); }
    | command LESS WORD             { line.cmds[cur].infile = $3; }
    | command GREAT WORD            { line.cmds[cur].outfile = $3; line.cmds[cur].append = 0; }
    | command APPEND WORD           { line.cmds[cur].outfile = $3; line.cmds[cur].append = 1; }
    ;

%%

void yyerror(const char *s)
{
    fprintf(stderr, "minishell: syntax error\n");
    syntax_error = 1;
}

/* called before parsing every new line */
void reset_parser(void)
{
    memset(&line, 0, sizeof(line));
    cur = 0;
    syntax_error = 0;
}
