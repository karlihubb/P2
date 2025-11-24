#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "scanner.h"

Token tokenVector[MAX_TOKENS];
int tokenCount = 0;

// keyword list
const char *keywords[] = {"start", "trats", "while", 
    "var", "exit", "read", "print", "if", "then", "set", "func", "program"};
const int numKeywords = 12;

// opertor list
const char *operators[] = { "**", ">", ">>", "eq", "neq", 
    "<=", "<", ">", ">=", "~", "+", "-", "*", "%"};
const int numOperators = 14;

// delimter/punctuation list
const char delimiters[] = {';', ':', '{', '}', '[', ']', '(', ')', ','};

// check if string is a keyword
int isKeyword(const char *word) {
    for (int i = 0; i < numKeywords; i++) {
        if (strcmp(word, keywords[i]) == 0)
            return 1;
    }
    return 0;
}

// check if string is an operator
int isOperator(const char *src, int *len) {
    // prefer the longest matching operator to avoid matching a
    // short operator when longer one like >= is present
    int bestLen = 0;
    for (int i = 0; i < numOperators; i++) {
        int opLen = strlen(operators[i]);
        if (strncmp(src, operators[i], opLen) == 0) {
            if (opLen > bestLen) {
                bestLen = opLen;
            }
        }
    }
    if (bestLen > 0) {
        *len = bestLen;
        return 1;
    }
    return 0;
}

// check for delimiters/punctuation
int isDelimiter(char c) {
    for (size_t i = 0; i < sizeof(delimiters); i++) { // changed int to size_t
        if (c == delimiters[i])
            return 1;
    }
    return 0;
}

// add token to token vector with instance and line number
void addToken(TokenType type, const char *instance, int lineNumber) {

    if (tokenCount >= MAX_TOKENS) { // error checking for overflow
        fprintf(stderr, "Error: too many tokens.\n");
        exit(1);
    }

    tokenVector[tokenCount].type = type;
    strncpy(tokenVector[tokenCount].instance, instance, MAX_TOKEN_LEN);
    tokenVector[tokenCount].lineNumber = lineNumber;
    tokenCount++;
}

// lexical analyzer
void lexer(FILE *file) {
    int c;
    int line = 1;
    while ((c = fgetc(file)) != EOF) { // process each character
        
        // skip whitespace
        if (isspace(c)) {
            if (c == '\n')
                line++;
            continue;
        }

        // handle comments that are enclosed in #
        if (c == '#') {
            char buffer[MAX_TOKEN_LEN];
            int i = 0;
            while ((c = fgetc(file)) != EOF && c != '#') {
                if (i < MAX_TOKEN_LEN - 1)
                    buffer[i++] = c;
                if (c == '\n')
                    line++;
            }
            buffer[i] = '\0';
            addToken(TK_COMMENT, buffer, line);
            continue;
        }

        // handle identifiers and keywords and operators that are words
        if (isalpha(c) || c == '_') {
            char buffer[MAX_TOKEN_LEN];
            int i = 0;
            buffer[i++] = c;
            while ((c = fgetc(file)) != EOF && (isalnum(c) || c == '_')) {
                if (i < MAX_TOKEN_LEN - 1)
                    buffer[i++] = c;
            }
            buffer[i] = '\0';
            if (c != EOF)
                ungetc(c, file);
            
            // handle operators that are words such as eq and neq
            if (strcmp(buffer, "eq") == 0 || strcmp(buffer, "neq") == 0) {
                addToken(TK_OPERATOR, buffer, line);
                continue;
            }
            
            // check if keyword or identifier
            if (isKeyword(buffer))
                addToken(TK_KEYWORD, buffer, line);
            else
                addToken(TK_IDENTIFIER, buffer, line);
            continue;
        }

        // handle numbers
        if (isdigit(c)) {
            char buffer[MAX_TOKEN_LEN];
            int i = 0;
            buffer[i++] = c;
            while ((c = fgetc(file)) != EOF && isdigit(c)) {
                if (i < MAX_TOKEN_LEN - 1)
                    buffer[i++] = c;
            }
            buffer[i] = '\0';
            if (c != EOF)
                ungetc(c, file);
            addToken(TK_NUMBER, buffer, line);
            continue;
        }
    
        // handle operators with multi char operators handled first
        int opLen = 0;
        int next = fgetc(file);        // look ahead 1 char
        char twoChars[3] = {(char)c, (char)next, '\0'};

        // check for multi char operators only (require opLen > 1)
        if (isOperator(twoChars, &opLen) && opLen > 1) {
            // matched two char operator, both chars consumed
            char opStr[3] = {(char)c, (char)next, '\0'};
            addToken(TK_OPERATOR, opStr, line);
            continue;
        } else {
            // check for single char operator
            char oneChar[2] = {(char)c, '\0'};
            if (isOperator(oneChar, &opLen)) {
                addToken(TK_OPERATOR, oneChar, line);
                // we looked ahead one char for multi char ops, so put it back
                if (next != EOF)
                    ungetc(next, file);
                continue;
            }
            // if not an operator, put back the lookahead char
            if (next != EOF)
                ungetc(next, file);
        }

        // handle delimiters/punctuations
        if (isDelimiter(c)) {
            char buffer[2] = {c, '\0'};
            addToken(TK_DELIMITER, buffer, line);
            continue;
        }

        // unknown
        char buf[2] = {c, '\0'};
        //addToken(TK_UNKNOWN, buf, line);
        fprintf(stderr, "ERROR: Invalid token %s at line %d\n", buf, line);
        printf("\nPROGRAM EXIT FAILURE\n");
        exit(EXIT_FAILURE);
    }

    // add EOF token
    addToken(TK_EOF, "EOF", line);
}

// scanner function
Token scanner() {
    Token token;

    // get next token
    if (tokenCount > 0) {
        token = tokenVector[0];

        // shift remaining tokens left
        for (int i = 1; i < tokenCount; i++) {
            tokenVector[i - 1] = tokenVector[i];
        }
        tokenCount--;
    } 
    else {
        token.type = TK_EOF;
        strcpy(token.instance, "EOF");
        token.lineNumber = -1;
    }

    // print token immediately
    const char *typeName;
    switch (token.type) {
        case TK_KEYWORD:     typeName = "KEYWORD"; break;
        case TK_IDENTIFIER:  typeName = "IDENTIFIER"; break;
        case TK_NUMBER:      typeName = "NUMBER"; break;
        case TK_OPERATOR:    typeName = "OPERATOR"; break;
        case TK_DELIMITER:   typeName = "DELIMITER"; break;
        case TK_COMMENT:     typeName = "COMMENT"; break;
        case TK_EOF:         typeName = "EOF"; break;
        default:             typeName = "UNKNOWN"; break;
    }

    //printf("%-12s  %-10s  (line %d)\n", typeName, token.instance, token.lineNumber);

    return token;
}

// test scanenr function
void runScanner() {
    printf("Group         Instance    Line Number\n");
    Token token;
    do {
        token = scanner();   // prints automatically now
    } while (token.type != TK_EOF);
}