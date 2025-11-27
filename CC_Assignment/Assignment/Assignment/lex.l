%{
#include <stdio.h>
#include "yacc.tab.h"
%}

%%
int|float|char|double    { printf("%s Datatype\n", yytext); return DATATYPE; }
[a-zA-Z_][a-zA-Z0-9_]*   { printf("%s Variable name\n", yytext); return IDENTIFIER; }
=                        { printf("= Operator\n"); return ASSIGN; }
,                        { printf(", Special Symbol\n"); return COMMA; }
;                        { printf("; Special Symbol\n"); return SEMICOLON; }
[0-9]+                   { printf("%s Number\n", yytext); return NUMBER; }
[ \t\n]                  { /* Ignore whitespace */ }
.                        { printf("Invalid character: %s\n", yytext); }
%%

int yywrap() {
    return 1;
}