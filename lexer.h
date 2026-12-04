#ifndef LEXER_H
#define LEXER_H
#define MAX_TOKEN_SIZE 100

int initializeLexer(char* filename);
char *getNextToken();
int isConstant(char*);
int isKeyword(char*);
int isarithmetic_operators(char *);
int isrelational_operators(char *);
int assignment_operators(char *);
int increment_decrement_operators(char *);
int bitwise_operators(char *);
int conditional_operator(char *);
int isIdentifier(char *str);
int isSpecialCharacter(char *);
int isstringconstant(char*);
int ischarconstant(char *);
int isnumericconstant(char*);
int error();
#endif
