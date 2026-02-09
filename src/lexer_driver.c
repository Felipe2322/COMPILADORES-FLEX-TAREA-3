#include "lexer_driver.h"
#include "token_store.h"
#include <stdio.h>

typedef struct yy_buffer_state *YY_BUFFER_STATE;
int yylex(void);
extern int yylineno;
YY_BUFFER_STATE yy_scan_string(const char* str);
void yy_delete_buffer(YY_BUFFER_STATE b);
void yyrestart(FILE* f);

int lex_analyze_string(const char* input) {
  tokens_clear();
  yylineno = 1;

  YY_BUFFER_STATE buf = yy_scan_string(input);
  if (!buf) return 0;

  while (yylex() != 0) { }

  yy_delete_buffer(buf);
  yyrestart(NULL);
  return 1;
}
