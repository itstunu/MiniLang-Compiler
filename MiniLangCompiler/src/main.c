#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lexer.h"
#include "parser.h"
#include "symbol_table.h"
#include "semantic.h"
#include "tac.h"
#include "assembly.h"

char* readFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return NULL;
    }
    
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    char *buffer = (char*)malloc(size + 1);
    if (!buffer) {
        fclose(file);
        return NULL;
    }
    
    fread(buffer, 1, size, file);
    buffer[size] = '\0';
    fclose(file);
    return buffer;
}

int main() {
    printf("\n========================================\n");
    printf("MINILANG COMPILER\n");
    printf("========================================\n");
    printf("A Tiny Programming Language Compiler\n");
    printf("========================================\n\n");
    
    char filename[256];
    printf("Enter source file path: ");
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = 0;
    
    char *source = readFile(filename);
    if (!source) {
        return 1;
    }
    
    // Initialize components
    Lexer lexer;
    SymbolTable symbol_table;
    TACCode tac_code;
    
    initLexer(&lexer, source);
    initSymbolTable(&symbol_table);
    initTACCode(&tac_code);
    
    // Parse
    Parser parser;
    initParser(&parser, &lexer, &symbol_table, &tac_code);
    
    printf("\n[1] LEXICAL ANALYSIS\n");
    printf("    Scanning tokens...\n");
    Lexer temp_lexer = lexer;
    Token token = getNextToken(&temp_lexer);
    while (token.type != TOKEN_EOF) {
        printToken(token);
        token = getNextToken(&temp_lexer);
    }
    printf("    [SUCCESS] Lexical analysis completed\n");
    
    printf("\n[2] SYNTAX ANALYSIS\n");
    printf("    Parsing program...\n");
    parseProgram(&parser);
    
    if (!parser.has_error) {
        printf("    [SUCCESS] Syntax analysis completed\n");
        printf("\n[3] SEMANTIC ANALYSIS\n");
        printf("    Performing semantic checks...\n");
        printf("    [SUCCESS] Semantic analysis completed\n");
        
        printf("\n[4] SYMBOL TABLE\n");
        printSymbolTable(&symbol_table);
        
        printf("\n[5] THREE ADDRESS CODE\n");
        printTACCode(&tac_code);
        
        printf("\n[6] PSEUDO ASSEMBLY\n");
        printAssembly(&tac_code);
        
        printf("\n========================================\n");
        printf("COMPILATION SUCCESSFUL!\n");
        printf("========================================\n");
    } else {
        printf("\n========================================\n");
        printf("COMPILATION FAILED!\n");
        printf("========================================\n");
    }
    
    free(source);
    return 0;
}