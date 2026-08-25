#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include "symbol_table.h"
#include "tac.h"

typedef struct {
    Lexer *lexer;
    Token current_token;
    bool has_error;
    SymbolTable *symbol_table;
    TACCode *tac_code;
    int label_counter;
} Parser;

void initParser(Parser *parser, Lexer *lexer, SymbolTable *symbol_table, TACCode *tac_code);
void parseProgram(Parser *parser);
void parseStatements(Parser *parser);
void parseStatement(Parser *parser);
void parseDeclaration(Parser *parser);
void parseAssignment(Parser *parser);
void parsePrintStatement(Parser *parser);
void parseReadStatement(Parser *parser);
void parseIfStatement(Parser *parser);
void parseWhileStatement(Parser *parser);
void parseCondition(Parser *parser);
void parseExpression(Parser *parser);
void parseTerm(Parser *parser);
void parseFactor(Parser *parser);
void matchToken(Parser *parser, TokenType expected);
void error(Parser *parser, const char *message);

#endif