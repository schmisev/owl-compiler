#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "owl-spec.h"
#include "owl-lexer.h"

// number helper
bool is_number(char c) {
  return (c >= '0' && c <= '9');
}

// ident helper
bool is_ident(char c, bool at_start) {
  if (c >= 'A' && c <= 'Z') return true;
  if (c >= 'a' && c <= 'z') return true;
  
  if (at_start) return false;

  switch (c) {
    case '_':
    case '$':
      return true;
  }
  return false;
}

// create token
void push_token(TokenBuffer * buffer, TokenType type, int start, int end, char content[]) {
  // allocate more memory if token buffer is full
  if (buffer->at >= buffer->max) {
    int new_max = buffer->max * TOKEN_BUFFER_SCALE + TOKEN_BUFFER_GROWTH;

    Token * ext_tokens = realloc(buffer->tokens, sizeof(Token) * (new_max));
    if (ext_tokens == NULL) exit(LEXER_ERROR);

    memset(
      ext_tokens + buffer->max, 
      0,
      sizeof(Token) * (new_max - buffer->max)
    );

    buffer->tokens = ext_tokens;
    buffer->max = new_max;
  }
  
  Token * curr_token = buffer->tokens + buffer->at;
  curr_token->type = type;
  curr_token->start = start;
  curr_token->end = end;

  ++(buffer->at);

  printf(" * %d\t/ %d tokens \t@ %d-%d \ttype: %d \t %s\n", buffer->at, buffer->max, start, end, type, content);
}

// lexing logic
void lexer(FILE *src, TokenBuffer * token_buff) {
  // setting up the token buffer
  Token * new_tokens = calloc(TOKEN_BUFFER_INIT_SIZE, sizeof(Token));
  if (new_tokens == NULL) exit(LEXER_ERROR);

  token_buff->at = 0;
  token_buff->max = 2;
  token_buff->tokens = new_tokens;

  int snippet_length = 0;
  char snippet_buffer[MAX_IDENT_LENGTH] = "";

  printf("START lexer\n");

  char current = fgetc(src);
  int start = 0;
  int end = 1;

  while (current != EOF) {
    switch (current) {
      case ' ':
      case '\n':
      case '\t':
        // characters are ignored
        break;
      case '+': push_token(token_buff, PLUS, start, end, "+"); break;
      case '*': push_token(token_buff, TIMES, start, end, "*"); break;
      case '(': push_token(token_buff, LPAREN, start, end, "("); break;
      case ')': push_token(token_buff, RPAREN, start, end, ")"); break;
      case ';': push_token(token_buff, SEMI, start, end, ";"); break;
      case ':': push_token(token_buff, COLON, start, end, ":"); break;
      default: {
        *snippet_buffer = '\0';
        snippet_length = 0;
        
        if (is_number(current)) {
          // numbers
          while (is_number(current)) {
            if (snippet_length + 1 >= MAX_IDENT_LENGTH) {
              printf("ERROR: Number too long, '%s_%c'. ", snippet_buffer, current);
              printf("Must be < %d chars.\n", MAX_IDENT_LENGTH);
              exit(LEXER_ERROR);
            }

            snippet_buffer[snippet_length] = current;
            snippet_buffer[++snippet_length] = '\0';

            end ++; // widen position
            current = fgetc(src);
          }

          // since the last char was not consumed
          ungetc(current, src); 

          push_token(token_buff, INT, start, end, snippet_buffer);
        }
        else if (is_ident(current, true)) {
          // ident
          while (is_ident(current, false)) {
            if (snippet_length + 1 >= MAX_IDENT_LENGTH) {
              printf("ERROR: Name too long, '%s_%c'. ", snippet_buffer, current);
              printf("Must be < %d chars.\n", MAX_IDENT_LENGTH);
              exit(LEXER_ERROR);
            }

            snippet_buffer[snippet_length] = current;
            snippet_buffer[++snippet_length] = '\0';
            
            end ++; // widen position
            current = fgetc(src);
          }

          // since the last char was not consumed
          ungetc(current, src); 

          // check if ident is keyword
          if (!strcmp(snippet_buffer, KW_END)) {
            push_token(token_buff, END, start, end, snippet_buffer);
          } else if (!strcmp(snippet_buffer, KW_DO)) {
            push_token(token_buff, DO, start, end, snippet_buffer);
          } else push_token(token_buff, IDENT, start, end, snippet_buffer);
        }
        break;
      }
    }
    
    // next position
    start = end;

    // widen position
    end ++;

    // get next character
    current = fgetc(src);
  }

  push_token(token_buff, SRC_EOF, start, end, "EOF");

  printf("\nTOKEN BUFFER\n");

  // validating created tokens
  for (int i = 0; i < token_buff->max; i++) {
    Token t = *(token_buff->tokens+i);

    if (t.type == NO_TOKEN) printf("-");
    else printf("#");
  }

  printf("\nSTOP lexer\n");
}