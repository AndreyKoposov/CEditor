#ifndef LEXER_H
#define LEXER_H

#include <stddef.h>

#include "cell.h"
#include "cstructsv2/structs/vector.h"


typedef enum token_type {
    T_KEYWORD, T_TYPE, T_IDENT, T_NUMBER, T_STRING, T_CHAR, 
    T_COMMENT_LINE, T_COMMENT_BLOCK, T_PREPROC, T_OPERATOR,
    T_PUNCT, T_WHITESPACE, T_ERROR, T_FUNC
} TokenType;

typedef struct token {
    TokenType type;
    size_t start;
    size_t end;
} Token;

Color lexer_get_color(TokenType type);
Vector* lexer_parse_line(Vector* cells);
void lexer_reset();


#endif