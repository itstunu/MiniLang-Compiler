#include "assembly.h"

void generateAssembly(TACCode *tac) {
    // Assembly generation is done during printing
    // This function is a placeholder for future enhancements
}

void printAssembly(TACCode *tac) {
    printf("\n========================================\n");
    printf("PSEUDO ASSEMBLY CODE\n");
    printf("========================================\n");
    for (int i = 0; i < tac->count; i++) {
        if (tac->instructions[i].is_label) {
            printf("%s:\n", tac->instructions[i].label);
        } else {
            if (strcmp(tac->instructions[i].op, "ADD") == 0) {
                printf("LOAD %s\n", tac->instructions[i].arg1);
                printf("ADD %s\n", tac->instructions[i].arg2);
                printf("STORE %s\n", tac->instructions[i].result);
            } else if (strcmp(tac->instructions[i].op, "SUB") == 0) {
                printf("LOAD %s\n", tac->instructions[i].arg1);
                printf("SUB %s\n", tac->instructions[i].arg2);
                printf("STORE %s\n", tac->instructions[i].result);
            } else if (strcmp(tac->instructions[i].op, "MUL") == 0) {
                printf("LOAD %s\n", tac->instructions[i].arg1);
                printf("MUL %s\n", tac->instructions[i].arg2);
                printf("STORE %s\n", tac->instructions[i].result);
            } else if (strcmp(tac->instructions[i].op, "DIV") == 0) {
                printf("LOAD %s\n", tac->instructions[i].arg1);
                printf("DIV %s\n", tac->instructions[i].arg2);
                printf("STORE %s\n", tac->instructions[i].result);
            } else if (strcmp(tac->instructions[i].op, "PRINT") == 0) {
                printf("PRINT %s\n", tac->instructions[i].arg1);
            } else if (strcmp(tac->instructions[i].op, "PRINT_STR") == 0) {
                printf("PRINT \"%s\"\n", tac->instructions[i].arg1);
            } else if (strcmp(tac->instructions[i].op, "READ") == 0) {
                printf("READ %s\n", tac->instructions[i].arg1);
            } else if (strcmp(tac->instructions[i].op, "GOTO") == 0) {
                printf("GOTO %s\n", tac->instructions[i].arg1);
            }
        }
    }
    printf("========================================\n");
}