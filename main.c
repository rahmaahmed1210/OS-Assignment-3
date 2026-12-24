/* main.c - the main loop of minishell
 * print prompt -> read line -> parse (lex/yacc) -> execute -> repeat */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <signal.h>
#include <sys/wait.h>
#include "shell.h"

void reset_parser(void);

/* returns 1 if the line has only spaces/tabs */
static int is_empty(char *s)
{
    while (*s) {
        if (!isspace((unsigned char)*s))
            return 0;
        s++;
    }
    return 1;
}

int main(void)
{
    char buffer[1024];

    signal(SIGINT, SIG_IGN);   /* Ctrl-C should not close the shell */

    while (1) {
        /* clean finished background processes (no zombies) */
        while (waitpid(-1, NULL, WNOHANG) > 0)
            ;

        printf("minishell> ");
        fflush(stdout);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("\n");          /* Ctrl-D */
            break;
        }

        if (is_empty(buffer))
            continue;

        /* make sure the line ends with \n (the grammar needs NEWLINE) */
        int len = strlen(buffer);
        if (buffer[len - 1] != '\n' && len < (int)sizeof(buffer) - 1) {
            buffer[len] = '\n';
            buffer[len + 1] = '\0';
        }

        reset_parser();
        if (parse_line(buffer) == 0)
            run_line(&line);
        free_line(&line);
    }
    return 0;
}
