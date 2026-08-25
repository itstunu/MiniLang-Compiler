#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SYMBOLS 100
#define MAX_IDENT_LEN 50

typedef enum {
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_UNDEFINED
} DataType;

typedef struct {
    char name[MAX_IDENT_LEN];
    DataType type;
    bool initialized;
    int address;
} Symbol;

typedef struct {
    Symbol symbols[MAX_SYMBOLS];
    int count;
} SymbolTable;

void initSymbolTable(SymbolTable *table);
void insertSymbol(SymbolTable *table, const char *name, DataType type);
Symbol* lookupSymbol(SymbolTable *table, const char *name);
bool symbolExists(SymbolTable *table, const char *name);
void markSymbolInitialized(SymbolTable *table, const char *name);
void printSymbolTable(SymbolTable *table);

#endif