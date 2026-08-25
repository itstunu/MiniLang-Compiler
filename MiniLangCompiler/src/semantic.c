#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "symbol_table.h"
#include "lexer.h"

typedef struct {
    SymbolTable *symbol_table;
    bool has_error;
} SemanticAnalyzer;

void initSemanticAnalyzer(SemanticAnalyzer *analyzer, SymbolTable *symbol_table);
void checkDeclaration(SemanticAnalyzer *analyzer, const char *name, DataType type);
void checkAssignment(SemanticAnalyzer *analyzer, const char *name);
void reportSemanticError(SemanticAnalyzer *analyzer, const char *message);

#endif