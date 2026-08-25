#include "lexer.h"

// Initialize lexer with source code
void initLexer(Lexer *lexer, const char *source) {
    strcpy(lexer->source, source);
    lexer->position = 0;
    lexer->line = 1;
    lexer->current_token.type = TOKEN_INVALID;
    strcpy(lexer->current_token.lexeme, "");
    lexer->current_token.line = 1;
}

// Skip whitespace and comments
void skipWhitespaceAndComments(Lexer *lexer) {
    while (lexer->source[lexer->position] != '\0') {
        char c = lexer->source[lexer->position];
        
        // Skip whitespace
        if (c == ' ' || c == '\t' || c == '\r') {
            lexer->position++;
            continue;
        }
        
        // Handle newline
        if (c == '\n') {
            lexer->line++;
            lexer->position++;
            continue;
        }
        
        // Handle comments (#)
        if (c == '#') {
            while (lexer->source[lexer->position] != '\n' && lexer->source[lexer->position] != '\0') {
                lexer->position++;
            }
            continue;
        }
        
        break;
    }
}

// Check if character is a letter or underscore
bool isLetter(char c) {
    return isalpha(c) || c == '_';
}

// Check if character is a digit
bool isDigit(char c) {
    return isdigit(c);
}

// Check if character is alphanumeric
bool isAlphaNumeric(char c) {
    return isLetter(c) || isDigit(c);
}

// Check if string is a keyword
TokenType checkKeyword(const char *str) {
    if (strcmp(str, "BEGIN") == 0) return TOKEN_BEGIN;
    if (strcmp(str, "END") == 0) return TOKEN_END;
    if (strcmp(str, "INT") == 0) return TOKEN_INT;
    if (strcmp(str, "FLOAT") == 0) return TOKEN_FLOAT;
    if (strcmp(str, "IF") == 0) return TOKEN_IF;
    if (strcmp(str, "ELSE") == 0) return TOKEN_ELSE;
    if (strcmp(str, "ENDIF") == 0) return TOKEN_ENDIF;
    if (strcmp(str, "WHILE") == 0) return TOKEN_WHILE;
    if (strcmp(str, "ENDWHILE") == 0) return TOKEN_ENDWHILE;
    if (strcmp(str, "THEN") == 0) return TOKEN_THEN;
    if (strcmp(str, "PRINT") == 0) return TOKEN_PRINT;
    if (strcmp(str, "READ") == 0) return TOKEN_READ;
    return TOKEN_IDENTIFIER;
}

// Get next token from source
Token getNextToken(Lexer *lexer) {
    Token token;
    token.line = lexer->line;
    strcpy(token.lexeme, "");
    token.type = TOKEN_INVALID;
    
    // Skip whitespace and comments
    skipWhitespaceAndComments(lexer);
    
    // Check for end of file
    if (lexer->source[lexer->position] == '\0') {
        token.type = TOKEN_EOF;
        strcpy(token.lexeme, "EOF");
        return token;
    }
    
    char c = lexer->source[lexer->position];
    
    // Handle identifiers and keywords
    if (isLetter(c)) {
        int start = lexer->position;
        while (isAlphaNumeric(lexer->source[lexer->position])) {
            lexer->position++;
        }
        int length = lexer->position - start;
        char ident[MAX_LEXEME_LEN];
        strncpy(ident, &lexer->source[start], length);
        ident[length] = '\0';
        
        token.type = checkKeyword(ident);
        strcpy(token.lexeme, ident);
        return token;
    }
    
    // Handle numbers (integer and float)
    if (isDigit(c)) {
        int start = lexer->position;
        bool isFloat = false;
        
        while (isDigit(lexer->source[lexer->position])) {
            lexer->position++;
        }
        
        if (lexer->source[lexer->position] == '.') {
            isFloat = true;
            lexer->position++;
            while (isDigit(lexer->source[lexer->position])) {
                lexer->position++;
            }
        }
        
        int length = lexer->position - start;
        char num[MAX_LEXEME_LEN];
        strncpy(num, &lexer->source[start], length);
        num[length] = '\0';
        
        token.type = isFloat ? TOKEN_FLOAT_NUMBER : TOKEN_NUMBER;
        strcpy(token.lexeme, num);
        return token;
    }
    
    // Handle string literals
    if (c == '"') {
        lexer->position++;
        int start = lexer->position;
        while (lexer->source[lexer->position] != '"' && lexer->source[lexer->position] != '\0') {
            if (lexer->source[lexer->position] == '\n') {
                lexer->line++;
            }
            lexer->position++;
        }
        
        if (lexer->source[lexer->position] == '"') {
            int length = lexer->position - start;
            char str[MAX_LEXEME_LEN];
            strncpy(str, &lexer->source[start], length);
            str[length] = '\0';
            lexer->position++;
            
            token.type = TOKEN_STRING;
            strcpy(token.lexeme, str);
            return token;
        } else {
            token.type = TOKEN_INVALID;
            strcpy(token.lexeme, "Unterminated string");
            return token;
        }
    }
    
    // Handle operators and special symbols
    lexer->position++;
    
    switch (c) {
        case '+':
            token.type = TOKEN_PLUS;
            strcpy(token.lexeme, "+");
            break;
        case '-':
            token.type = TOKEN_MINUS;
            strcpy(token.lexeme, "-");
            break;
        case '*':
            token.type = TOKEN_MULTIPLY;
            strcpy(token.lexeme, "*");
            break;
        case '/':
            token.type = TOKEN_DIVIDE;
            strcpy(token.lexeme, "/");
            break;
        case '=':
            if (lexer->source[lexer->position] == '=') {
                lexer->position++;
                token.type = TOKEN_EQUAL;
                strcpy(token.lexeme, "==");
            } else {
                token.type = TOKEN_ASSIGN;
                strcpy(token.lexeme, "=");
            }
            break;
        case '!':
            if (lexer->source[lexer->position] == '=') {
                lexer->position++;
                token.type = TOKEN_NOT_EQUAL;
                strcpy(token.lexeme, "!=");
            } else {
                token.type = TOKEN_INVALID;
                strcpy(token.lexeme, "!");
            }
            break;
        case '>':
            if (lexer->source[lexer->position] == '=') {
                lexer->position++;
                token.type = TOKEN_GREATER_EQUAL;
                strcpy(token.lexeme, ">=");
            } else {
                token.type = TOKEN_GREATER;
                strcpy(token.lexeme, ">");
            }
            break;
        case '<':
            if (lexer->source[lexer->position] == '=') {
                lexer->position++;
                token.type = TOKEN_LESS_EQUAL;
                strcpy(token.lexeme, "<=");
            } else {
                token.type = TOKEN_LESS;
                strcpy(token.lexeme, "<");
            }
            break;
        case '(':
            token.type = TOKEN_LEFT_PAREN;
            strcpy(token.lexeme, "(");
            break;
        case ')':
            token.type = TOKEN_RIGHT_PAREN;
            strcpy(token.lexeme, ")");
            break;
        case ';':
            token.type = TOKEN_SEMICOLON;
            strcpy(token.lexeme, ";");
            break;
        case ',':
            token.type = TOKEN_COMMA;
            strcpy(token.lexeme, ",");
            break;
        default:
            token.type = TOKEN_INVALID;
            sprintf(token.lexeme, "Invalid character: %c", c);
            break;
    }
    
    return token;
}

// Convert token type to string
const char* tokenTypeToString(TokenType type) {
    switch (type) {
        case TOKEN_BEGIN: return "BEGIN";
        case TOKEN_END: return "END";
        case TOKEN_INT: return "INT";
        case TOKEN_FLOAT: return "FLOAT";
        case TOKEN_IF: return "IF";
        case TOKEN_ELSE: return "ELSE";
        case TOKEN_ENDIF: return "ENDIF";
        case TOKEN_WHILE: return "WHILE";
        case TOKEN_ENDWHILE: return "ENDWHILE";
        case TOKEN_THEN: return "THEN";
        case TOKEN_PRINT: return "PRINT";
        case TOKEN_READ: return "READ";
        case TOKEN_IDENTIFIER: return "IDENTIFIER";
        case TOKEN_NUMBER: return "NUMBER";
        case TOKEN_FLOAT_NUMBER: return "FLOAT_NUMBER";
        case TOKEN_STRING: return "STRING";
        case TOKEN_PLUS: return "PLUS";
        case TOKEN_MINUS: return "MINUS";
        case TOKEN_MULTIPLY: return "MULTIPLY";
        case TOKEN_DIVIDE: return "DIVIDE";
        case TOKEN_ASSIGN: return "ASSIGN";
        case TOKEN_EQUAL: return "EQUAL";
        case TOKEN_NOT_EQUAL: return "NOT_EQUAL";
        case TOKEN_GREATER: return "GREATER";
        case TOKEN_LESS: return "LESS";
        case TOKEN_GREATER_EQUAL: return "GREATER_EQUAL";
        case TOKEN_LESS_EQUAL: return "LESS_EQUAL";
        case TOKEN_LEFT_PAREN: return "LEFT_PAREN";
        case TOKEN_RIGHT_PAREN: return "RIGHT_PAREN";
        case TOKEN_SEMICOLON: return "SEMICOLON";
        case TOKEN_COMMA: return "COMMA";
        case TOKEN_EOF: return "EOF";
        case TOKEN_INVALID: return "INVALID";
        default: return "UNKNOWN";
    }
}

// Print token information
void printToken(Token token) {
    printf("Line %d: %s", token.line, tokenTypeToString(token.type));
    if (token.type == TOKEN_IDENTIFIER || token.type == TOKEN_NUMBER || 
        token.type == TOKEN_FLOAT_NUMBER || token.type == TOKEN_STRING) {
        printf("(%s)", token.lexeme);
    }
    printf("\n");
}