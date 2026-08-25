#ifndef TAC_H
#define TAC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_TAC 500
#define MAX_ARG_LEN 50
#define MAX_OP_LEN 10

typedef struct {
    char op[MAX_OP_LEN];
    char arg1[MAX_ARG_LEN];
    char arg2[MAX_ARG_LEN];
    char result[MAX_ARG_LEN];
    bool is_label;
    char label[MAX_ARG_LEN];
} TACInstruction;

typedef struct {
    TACInstruction instructions[MAX_TAC];
    int count;
    int temp_count;
    char last_temp[MAX_ARG_LEN];
    char last_temp2[MAX_ARG_LEN];
} TACCode;

void initTACCode(TACCode *tac);
void addTACInstruction(TACCode *tac, const char *op, const char *arg1, 
                       const char *arg2, const char *result);
void addTACLabel(TACCode *tac, const char *label);
void addTACGoto(TACCode *tac, const char *label);
void addTACPrint(TACCode *tac);
void addTACPrintString(TACCode *tac, const char *str);
void addTACRead(TACCode *tac, const char *var);
void addTACArithmetic(TACCode *tac, const char *op, const char *result, 
                      const char *arg1, const char *arg2);
void printTACCode(TACCode *tac);

#endif