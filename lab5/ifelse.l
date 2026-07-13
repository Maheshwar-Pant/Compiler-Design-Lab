%{
#include "ifelse.tab.h"
#include <stdlib.h>
#include <stdio.h>
%}

%%

"if"                    { return IF; }
"else"                  { return ELSE; }
"="                     { return ASSIGN; }
";"                     { return SEMICOLON; }
"("                     { return '('; }
")"                     { return ')'; }
[<>!=]=?                { return RELOP; }
[0-9]+                  { yylval = atoi(yytext); return NUM; }
[a-zA-Z_][a-zA-Z0-9_]*  { return ID; }
[ \t]+                  { /* ignore spaces */ }
\n                      { return '\n'; }
.                       { printf("Unknown symbol: %s\n", yytext); }

%%

int yywrap(void)
{
    return 1;
}