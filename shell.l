/* shell.l - scanner (lexer) for minishell
 * splits the input line into tokens for the parser */
%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "shell.h"
#include "shell.tab.h"
%}

%option noyywrap nounput noinput

%%

[ \t]+          { /* ignore spaces and tabs */ }
#.*             { /* ignore comments */ }
\n              { return NEWLINE; }
">>"            { return APPEND; }
">"             { return GREAT; }
"<"             { return LESS; }
"|"             { return PIPE; }
"&"             { return AMP; }
"="             { return ASSIGN; }

\$[A-Za-z_][A-Za-z0-9_]*  {
                    /* $VAR -> replace it with its value (empty if not defined) */
                    char *value = getenv(yytext + 1);
                    yylval.str = strdup(value ? value : "");
                    return WORD;
                }

[^ \t\n|<>&=#$]+ {
                    /* normal word: command name, argument or file name */
                    yylval.str = strdup(yytext);
                    return WORD;
                }

.               { /* any other character (like a lone $) */
                    yylval.str = strdup(yytext);
                    return WORD;
                }

%%

/* scan and parse one line, returns 0 if OK and 1 if syntax error */
int parse_line(char *text)
{
    YY_BUFFER_STATE buf = yy_scan_string(text);
    int result = yyparse();
    yy_delete_buffer(buf);
    return result != 0 || syntax_error;
}
