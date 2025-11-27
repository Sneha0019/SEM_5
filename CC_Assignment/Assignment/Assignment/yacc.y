%{
#include <stdio.h>
#include <stdlib.h>
int yylex();
void yyerror(const char *s);
%}

%token DATATYPE IDENTIFIER ASSIGN NUMBER COMMA SEMICOLON

%%
statement: DATATYPE declaration_list SEMICOLON { printf("Syntax is Correct\n"); }
         ;

declaration_list: declaration
                | declaration_list COMMA declaration
                ;

declaration: IDENTIFIER
           | IDENTIFIER ASSIGN NUMBER
           ;
%%

void yyerror(const char *s) {
    printf("Syntax is not Correct\n");
}

int main() {
    yyparse();
    return 0;
}