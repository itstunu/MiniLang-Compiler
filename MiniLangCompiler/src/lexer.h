#ifndef LEXER_H
#define LEXER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LEXEME_LEN 100
#define MAX_TOKENS 1000
#define MAX_SOURCE_LEN 10000

// Token types
typedef enum {
    TOKEN_BEGIN,
    TOKEN_END,
    TOKEN_INT,
    TOKEN_FLOAT,
    TOKEN_IF,
    TOKEN_ELSE,
    TOKEN_ENDIF,
    TOKEN_WHILE,
    TOKEN_ENDWHILE,
    TOKEN_THEN,
    TOKEN_PRINT,
    TOKEN_READ,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_FLOAT_NUMBER,
    TOKEN_STRING,
    TOKEN_PLUS,
    TOKEN_MINUS,
    TOKEN_MULTIPLY,
    TOKEN_DIVIDE,
    TOKEN_ASSIGN,
    TOKEN_EQUAL,
    TOKEN_NOT_EQUAL,
    TOKEN_GREATER,
    TOKEN_LESS,
    TOKEN_GREATER_EQUAL,
    TOKEN_LESS_EQUAL,
    TOKEN_LEFT_PAREN,
    TOKEN_RIGHT_PAREN,
    TOKEN_SEMICOLON,
    TOKEN_COMMA,
    TOKEN_EOF,
    TOKEN_INVALID
} TokenType;

// Token structure
typedef struct {
    TokenType type;
    char lexeme[MAX_LEXEME_LEN];
    int line;
} Token;

// Lexer structure
typedef struct {
    char source[MAX_SOURCE_LEN];
    int position;
    int line;
    Token current_token;
} Lexer;

// Function prototypes
void initLexer(Lexer *lexer, const char *source);
Token getNextToken(Lexer *lexer);
const char* tokenTypeToString(TokenType type);
void printToken(Token token);

#endif