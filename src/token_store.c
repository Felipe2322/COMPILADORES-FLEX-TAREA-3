#include "token_store.h"
#include <string.h>

#define MAX_TOKENS 50000

static Token g_tokens[MAX_TOKENS];
static int g_count = 0;

void tokens_clear(void) {
  g_count = 0;
}

void tokens_add(const char* type, const char* lexeme, int line) {
  if (g_count >= MAX_TOKENS) return;

  strncpy(g_tokens[g_count].type, type, sizeof(g_tokens[g_count].type) - 1);
  g_tokens[g_count].type[sizeof(g_tokens[g_count].type) - 1] = '\0';

  strncpy(g_tokens[g_count].lexeme, lexeme, sizeof(g_tokens[g_count].lexeme) - 1);
  g_tokens[g_count].lexeme[sizeof(g_tokens[g_count].lexeme) - 1] = '\0';

  g_tokens[g_count].line = line;
  g_count++;
}

int tokens_count(void) {
  return g_count;
}

const Token* tokens_get(int i) {
  if (i < 0 || i >= g_count) return 0;
  return &g_tokens[i];
}
