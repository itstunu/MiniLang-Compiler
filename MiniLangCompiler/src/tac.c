#include "tac.h"

void initTACCode(TACCode *tac) {
    tac->count = 0;
    tac->temp_count = 0;
    strcpy(tac->last_temp, "");
    strcpy(tac->last_temp2, "");
}

void addTACInstruction(TACCode *tac, const char *op, const char *arg1, 
                       const char *arg2, const char *result) {
    if (tac->count < MAX_TAC) {
        strcpy(tac->instructions[tac->count].op, op);
        strcpy(tac->instructions[tac->count].arg1, arg1);
        strcpy(tac->instructions[tac->count].arg2, arg2);
        strcpy(tac->instructions[tac->count].result, result);
        tac->instructions[tac->count].is_label = false;
        tac->count++;
    }
}

void addTACLabel(TACCode *tac, const char *label) {
    if (tac->count < MAX_TAC) {
        strcpy(tac->instructions[tac->count].label, label);
        tac->instructions[tac->count].is_label = true;
        tac->count++;
    }
}

void addTACGoto(TACCode *tac, const char *label) {
    addTACInstruction(tac, "GOTO", label, "", "");
}

void addTACPrint(TACCode *tac) {
    addTACInstruction(tac, "PRINT", tac->last_temp, "", "");
}

void addTACPrintString(TACCode *tac, const char *str) {
    addTACInstruction(tac, "PRINT_STR", str, "", "");
}

void addTACRead(TACCode *tac, const char *var) {
    addTACInstruction(tac, "READ", var, "", "");
}

void addTACArithmetic(TACCode *tac, const char *op, const char *result, 
                      const char *arg1, const char *arg2) {
    addTACInstruction(tac, op, arg1, arg2, result);
    strcpy(tac->last_temp, result);
    strcpy(tac->last_temp2, result);
}

void printTACCode(TACCode *tac) {
    printf("\n========================================\n");
    printf("THREE ADDRESS CODE\n");
    printf("========================================\n");
    for (int i = 0; i < tac->count; i++) {
        if (tac->instructions[i].is_label) {
            printf("%s:\n", tac->instructions[i].label);
        } else {
            if (strcmp(tac->instructions[i].op, "PRINT") == 0) {
                printf("PRINT %s\n", tac->instructions[i].arg1);
            } else if (strcmp(tac->instructions[i].op, "PRINT_STR") == 0) {
                printf("PRINT \"%s\"\n", tac->instructions[i].arg1);
            } else if (strcmp(tac->instructions[i].op, "READ") == 0) {
                printf("READ %s\n", tac->instructions[i].arg1);
            } else if (strcmp(tac->instructions[i].op, "GOTO") == 0) {
                printf("GOTO %s\n", tac->instructions[i].arg1);
            } else {
                printf("%s = %s %s %s\n", tac->instructions[i].result, 
                       tac->instructions[i].arg1, 
                       tac->instructions[i].op, 
                       tac->instructions[i].arg2);
            }
        }
    }
    printf("========================================\n");
}