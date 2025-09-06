#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "owl-lang/owl-lexer.h"

// here it goes
int main() {
  FILE *file;
  file = fopen("test-src/1.owl", "r");

  TokenBuffer token_buffer;
  lexer(file, &token_buffer);

  return 0;
}