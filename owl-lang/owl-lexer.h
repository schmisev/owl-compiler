#ifndef OWL_LEXER_H
#define OWL_LEXER_H

#include <stdio.h>

typedef enum {
  SUCCESS,
  LEXER_ERROR,
} CompilerFlags;

typedef enum {
  NO_TOKEN = 0,
  SRC_EOF = 1,

  // seperators
  SEMI,
  COLON,
  LPAREN,
  RPAREN,

  // operators
  PLUS,
  TIMES,

  // keywords
  DO,
  END,

  // literals
  INT,

  // ident
  IDENT
} TokenType;

typedef struct {
  TokenType type;
  int start;
  int end;
} Token;

typedef struct {
  Token * tokens;
  int at;
  int max;
} TokenBuffer;

#define TOKEN_BUFFER_INIT_SIZE 2
#define TOKEN_BUFFER_SCALE 2
#define TOKEN_BUFFER_GROWTH 0
#define MAX_IDENT_LENGTH 64

void lexer(FILE *src, TokenBuffer * token_buff);

#endif