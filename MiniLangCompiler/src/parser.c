#include "parser.h"

void initParser(Parser *parser, Lexer *lexer, SymbolTable *symbol_table, TACCode *tac_code) {
    parser->lexer = lexer;
    parser->has_error = false;
    parser->symbol_table = symbol_table;
    parser->tac_code = tac_code;
    parser->label_counter = 0;
    parser->current_token = getNextToken(lexer);
}

int newLabel(Parser *parser) {
    return parser->label_counter++;
}

void matchToken(Parser *parser, TokenType expected) {
    if (parser->current_token.type == expected) {
        parser->current_token = getNextToken(parser->lexer);
    } else {
        error(parser, "Expected token");
    }
}

void error(Parser *parser, const char *message) {
    printf("\nSyntax Error at line %d: %s\n", parser->current_token.line, message);
    parser->has_error = true;
}

void parseProgram(Parser *parser) {
    matchToken(parser, TOKEN_BEGIN);
    parseStatements(parser);
    matchToken(parser, TOKEN_END);
}

void parseStatements(Parser *parser) {
    while (parser->current_token.type != TOKEN_END && 
           parser->current_token.type != TOKEN_ENDIF && 
           parser->current_token.type != TOKEN_ENDWHILE && 
           parser->current_token.type != TOKEN_EOF) {
        parseStatement(parser);
    }
}

void parseStatement(Parser *parser) {
    TokenType type = parser->current_token.type;
    switch (type) {
        case TOKEN_INT:
        case TOKEN_FLOAT:
            parseDeclaration(parser);
            break;
        case TOKEN_IDENTIFIER:
            parseAssignment(parser);
            break;
        case TOKEN_PRINT:
            parsePrintStatement(parser);
            break;
        case TOKEN_READ:
            parseReadStatement(parser);
            break;
        case TOKEN_IF:
            parseIfStatement(parser);
            break;
        case TOKEN_WHILE:
            parseWhileStatement(parser);
            break;
        default:
            error(parser, "Unexpected token in statement");
            parser->current_token = getNextToken(parser->lexer);
            break;
    }
}

void parseDeclaration(Parser *parser) {
    TokenType type = parser->current_token.type;
    bool is_float = (type == TOKEN_FLOAT);
    matchToken(parser, type);
    
    if (parser->current_token.type == TOKEN_IDENTIFIER) {
        char name[MAX_LEXEME_LEN];
        strcpy(name, parser->current_token.lexeme);
        matchToken(parser, TOKEN_IDENTIFIER);
        DataType data_type = is_float ? TYPE_FLOAT : TYPE_INT;
        insertSymbol(parser->symbol_table, name, data_type);
        matchToken(parser, TOKEN_SEMICOLON);
    } else {
        error(parser, "Expected identifier after type");
    }
}

void parseAssignment(Parser *parser) {
    if (parser->current_token.type == TOKEN_IDENTIFIER) {
        char name[MAX_LEXEME_LEN];
        strcpy(name, parser->current_token.lexeme);
        matchToken(parser, TOKEN_IDENTIFIER);
        
        if (!symbolExists(parser->symbol_table, name)) {
            error(parser, "Variable not declared");
            while (parser->current_token.type != TOKEN_SEMICOLON && 
                   parser->current_token.type != TOKEN_EOF) {
                parser->current_token = getNextToken(parser->lexer);
            }
            if (parser->current_token.type == TOKEN_SEMICOLON) {
                matchToken(parser, TOKEN_SEMICOLON);
            }
            return;
        }
        
        matchToken(parser, TOKEN_ASSIGN);
        parseExpression(parser);
        matchToken(parser, TOKEN_SEMICOLON);
        markSymbolInitialized(parser->symbol_table, name);
    } else {
        error(parser, "Expected identifier in assignment");
    }
}

void parsePrintStatement(Parser *parser) {
    matchToken(parser, TOKEN_PRINT);
    if (parser->current_token.type == TOKEN_STRING) {
        char str[MAX_LEXEME_LEN];
        strcpy(str, parser->current_token.lexeme);
        matchToken(parser, TOKEN_STRING);
        addTACPrintString(parser->tac_code, str);
    } else {
        parseExpression(parser);
        addTACPrint(parser->tac_code);
    }
    matchToken(parser, TOKEN_SEMICOLON);
}

void parseReadStatement(Parser *parser) {
    matchToken(parser, TOKEN_READ);
    if (parser->current_token.type == TOKEN_IDENTIFIER) {
        char name[MAX_LEXEME_LEN];
        strcpy(name, parser->current_token.lexeme);
        if (!symbolExists(parser->symbol_table, name)) {
            error(parser, "Variable not declared");
        }
        matchToken(parser, TOKEN_IDENTIFIER);
        addTACRead(parser->tac_code, name);
        matchToken(parser, TOKEN_SEMICOLON);
    } else {
        error(parser, "Expected identifier after READ");
    }
}

void parseIfStatement(Parser *parser) {
    matchToken(parser, TOKEN_IF);
    parseCondition(parser);
    matchToken(parser, TOKEN_THEN);
    
    char label_true[50], label_false[50], label_end[50];
    sprintf(label_true, "L%d", newLabel(parser));
    sprintf(label_false, "L%d", newLabel(parser));
    sprintf(label_end, "L%d", newLabel(parser));
    
    addTACLabel(parser->tac_code, label_true);
    parseStatements(parser);
    
    if (parser->current_token.type == TOKEN_ELSE) {
        matchToken(parser, TOKEN_ELSE);
        addTACGoto(parser->tac_code, label_false);
        addTACLabel(parser->tac_code, label_end);
        parseStatements(parser);
        addTACLabel(parser->tac_code, label_false);
    } else {
        addTACLabel(parser->tac_code, label_false);
    }
    matchToken(parser, TOKEN_ENDIF);
}

void parseWhileStatement(Parser *parser) {
    matchToken(parser, TOKEN_WHILE);
    
    char label_start[50], label_end[50];
    sprintf(label_start, "L%d", newLabel(parser));
    sprintf(label_end, "L%d", newLabel(parser));
    
    addTACLabel(parser->tac_code, label_start);
    parseCondition(parser);
    addTACGoto(parser->tac_code, label_end);
    parseStatements(parser);
    addTACGoto(parser->tac_code, label_start);
    addTACLabel(parser->tac_code, label_end);
    
    matchToken(parser, TOKEN_ENDWHILE);
}

void parseCondition(Parser *parser) {
    parseExpression(parser);
    TokenType op = parser->current_token.type;
    if (op == TOKEN_EQUAL || op == TOKEN_NOT_EQUAL || 
        op == TOKEN_GREATER || op == TOKEN_LESS ||
        op == TOKEN_GREATER_EQUAL || op == TOKEN_LESS_EQUAL) {
        parser->current_token = getNextToken(parser->lexer);
    } else {
        error(parser, "Expected relational operator");
    }
    parseExpression(parser);
}

void parseExpression(Parser *parser) {
    parseTerm(parser);
    while (parser->current_token.type == TOKEN_PLUS || 
           parser->current_token.type == TOKEN_MINUS) {
        TokenType op = parser->current_token.type;
        parser->current_token = getNextToken(parser->lexer);
        parseTerm(parser);
        char temp[MAX_LEXEME_LEN];
        sprintf(temp, "t%d", parser->tac_code->temp_count++);
        addTACArithmetic(parser->tac_code, op == TOKEN_PLUS ? "ADD" : "SUB", 
                        temp, parser->tac_code->last_temp, parser->tac_code->last_temp2);
        strcpy(parser->tac_code->last_temp, temp);
    }
}

void parseTerm(Parser *parser) {
    parseFactor(parser);
    while (parser->current_token.type == TOKEN_MULTIPLY || 
           parser->current_token.type == TOKEN_DIVIDE) {
        TokenType op = parser->current_token.type;
        parser->current_token = getNextToken(parser->lexer);
        parseFactor(parser);
        char temp[MAX_LEXEME_LEN];
        sprintf(temp, "t%d", parser->tac_code->temp_count++);
        addTACArithmetic(parser->tac_code, op == TOKEN_MULTIPLY ? "MUL" : "DIV", 
                        temp, parser->tac_code->last_temp, parser->tac_code->last_temp2);
        strcpy(parser->tac_code->last_temp, temp);
    }
}

void parseFactor(Parser *parser) {
    if (parser->current_token.type == TOKEN_NUMBER || 
        parser->current_token.type == TOKEN_FLOAT_NUMBER ||
        parser->current_token.type == TOKEN_IDENTIFIER) {
        strcpy(parser->tac_code->last_temp, parser->current_token.lexeme);
        strcpy(parser->tac_code->last_temp2, parser->current_token.lexeme);
        parser->current_token = getNextToken(parser->lexer);
    } else if (parser->current_token.type == TOKEN_LEFT_PAREN) {
        parser->current_token = getNextToken(parser->lexer);
        parseExpression(parser);
        matchToken(parser, TOKEN_RIGHT_PAREN);
    } else {
        error(parser, "Unexpected token in expression");
    }
}