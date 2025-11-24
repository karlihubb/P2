#ifndef SCANNER_H
#define SCANNER_H
#include <stdio.h>

#define MAX_TOKEN_LEN 100
#define MAX_TOKENS 1000

typedef enum {
    TK_KEYWORD,
    TK_IDENTIFIER,
    TK_NUMBER,
    TK_OPERATOR,
    TK_DELIMITER,
    TK_COMMENT,
    TK_EOF,
    TK_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    char instance[MAX_TOKEN_LEN];
    int lineNumber;
} Token;
 
void lexer(FILE *fp);

Token scanner();

void runScanner();


#endif