#ifndef OWL_PARSER_H
#define OWL_PARSER_H

#include "owl-lexer.h"

typedef enum {
  ADD,
  MULT,
} Operator;

typedef enum {
  // blocks
  DO_BLOCK,

  // ident
  IDENT,

  // literals
  INT,

  // operations
  BINOP,
  UNOP,
  CALL,
} ASTNodeType;

typedef struct {
  ASTNodeType type;
  union 
  {
    struct Binop { Operator op; ASTNode left; ASTNode right; };
    struct Unop { Operator op; ASTNode right; };
    struct Call { ASTNode fn; ASTNode args[]; };
    struct DoBlock { ASTNode * sequence; };
    struct Ident { char * name; };
  };
} ASTNode;

typedef struct {
  ASTNode * root;
} ASTWrapper;

void parser(TokenBuffer * token_buffer, ASTWrapper * ast_wrapper);

#endif