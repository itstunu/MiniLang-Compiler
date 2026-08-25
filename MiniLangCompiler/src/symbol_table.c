#include "symbol_table.h"

void initSymbolTable(SymbolTable *table) {
    table->count = 0;
    for (int i = 0; i < MAX_SYMBOLS; i++) {
        table->symbols[i].name[0] = '\0';
        table->symbols[i].type = TYPE_UNDEFINED;
        table->symbols[i].initialized = false;
        table->symbols[i].address = 1000 + i * 4;
    }
}

void insertSymbol(SymbolTable *table, const char *name, DataType type) {
    if (symbolExists(table, name)) {
        printf("Semantic Error: Variable '%s' already declared.\n", name);
        return;
    }
    if (table->count < MAX_SYMBOLS) {
        strcpy(table->symbols[table->count].name, name);
        table->symbols[table->count].type = type;
        table->symbols[table->count].initialized = false;
        table->symbols[table->count].address = 1000 + table->count * 4;
        table->count++;
    }
}

Symbol* lookupSymbol(SymbolTable *table, const char *name) {
    for (int i = 0; i < table->count; i++) {
        if (strcmp(table->symbols[i].name, name) == 0) {
            return &table->symbols[i];
        }
    }
    return NULL;
}

bool symbolExists(SymbolTable *table, const char *name) {
    return lookupSymbol(table, name) != NULL;
}

void markSymbolInitialized(SymbolTable *table, const char *name) {
    Symbol *sym = lookupSymbol(table, name);
    if (sym != NULL) {
        sym->initialized = true;
    }
}

void printSymbolTable(SymbolTable *table) {
    printf("\n========================================\n");
    printf("SYMBOL TABLE\n");
    printf("========================================\n");
    printf("%-15s %-10s %-12s %-10s\n", "Name", "Type", "Initialized", "Address");
    printf("----------------------------------------\n");
    for (int i = 0; i < table->count; i++) {
        const char *type_str = (table->symbols[i].type == TYPE_INT) ? "INT" : "FLOAT";
        const char *init_str = table->symbols[i].initialized ? "YES" : "NO";
        printf("%-15s %-10s %-12s %-10d\n", 
               table->symbols[i].name, type_str, init_str, table->symbols[i].address);
    }
    printf("========================================\n");
}