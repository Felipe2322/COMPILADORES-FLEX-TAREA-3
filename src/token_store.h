#ifndef TOKEN_STORE_H
#define TOKEN_STORE_H

typedef struct {
  char type[32];
  char lexeme[256];
  int line;
} Token;

void tokens_clear(void);
void tokens_add(const char* type, const char* lexeme, int line);
int tokens_count(void);
const Token* tokens_get(int i);

#endif
