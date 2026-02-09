%option noyywrap
%option yylineno

%{
#include "token_store.h"
static void addtok(const char* t) { tokens_add(t, yytext, yylineno); }
%}

ID      [a-zA-Z_][a-zA-Z0-9_]*
INT     [0-9]+
FLOAT   [0-9]+"."[0-9]+
WS      [ \t\r]+

%%

{WS}            { }
\n              { }

"//".*          { addtok("COMMENT_LINE"); }

"if"            { addtok("KW_IF"); }
"else"          { addtok("KW_ELSE"); }
"while"         { addtok("KW_WHILE"); }
"for"           { addtok("KW_FOR"); }
"return"        { addtok("KW_RETURN"); }
"int"           { addtok("KW_INT"); }
"float"         { addtok("KW_FLOAT"); }
"void"          { addtok("KW_VOID"); }

\"([^\\\"]|\\.)*\" { addtok("STRING"); }

"=="            { addtok("OP_EQ"); }
"!="            { addtok("OP_NEQ"); }
"<="            { addtok("OP_LE"); }
">="            { addtok("OP_GE"); }

"="             { addtok("OP_ASSIGN"); }
"<"             { addtok("OP_LT"); }
">"             { addtok("OP_GT"); }
"+"             { addtok("OP_PLUS"); }
"-"             { addtok("OP_MINUS"); }
"*"             { addtok("OP_MUL"); }
"/"             { addtok("OP_DIV"); }

";"             { addtok("SEMICOLON"); }
","             { addtok("COMMA"); }
"("             { addtok("LPAREN"); }
")"             { addtok("RPAREN"); }
"{"             { addtok("LBRACE"); }
"}"             { addtok("RBRACE"); }

{FLOAT}         { addtok("FLOAT"); }
{INT}           { addtok("INT"); }

{ID}            { addtok("ID"); }

.               { addtok("UNKNOWN"); }

%%
