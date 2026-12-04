#include <stdio.h>
#include <string.h>
#include<stdlib.h>
#include <ctype.h>
#include "lexer.h"

static FILE *fp;
static int o_round,c_round, o_curl,c_curl, o_square, c_square,header;
int initializeLexer(char *str)
{
    fp = fopen(str, "r");//open file in read mode
    if (fp == NULL)//check file successfully opened or not
    {
        printf("\n========================================================\n");
        printf(" Error : Unable to open file\n");
        printf(" File Not Found!\n");
        printf("========================================================\n\n");
        return 0;
    }
    return 1;
}
char *getNextToken()
{
    char ch;
    int i;
    static char str[100];// array to store the current token
    while ((ch = fgetc(fp)) != EOF)
    {
        if (isspace(ch))
        {
            continue;
        }
        else if (ch == '#')//Read a preprocessor directive
        {
            i = 0;
            str[i++] = ch;
            while ((ch = fgetc(fp)) != EOF && ch != '\n' && ch != '\r')
            {
                str[i++] = ch;
            }
            str[i] = '\0';
            return str;
        }
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '%' || ch == '=' || ch == '<' || ch == '>' ||
        ch == '&' || ch == '|' || ch == '^' || ch == '~' || ch == '?' || ch == '!')//read operators
        {
            i = 0;
            str[i++] = ch;
            ch = fgetc(fp);
            if ((str[0] == '+' && (ch == '+' || ch == '=')) ||(str[0] == '-' && (ch == '-' || ch == '=')) ||
            (str[0] == '*' && ch == '=') || (str[0] == '/' && ch == '=') || (str[0] == '%' && ch == '=') ||
            (str[0] == '=' && ch == '=') || (str[0] == '<' && (ch == '=' || ch == '<')) ||
            (str[0] == '>' && (ch == '=' || ch == '>')) || (str[0] == '!' && ch == '=') ||
            (str[0] == '&' && (ch == '=' || ch == '&')) || (str[0] == '|' && (ch == '=' || ch == '|')) ||
            (str[0] == '^' && ch == '='))
            {
                str[i++] = ch;
            }
            else if (ch != EOF)
            {
                fseek(fp, -1, SEEK_CUR);// Move the file position back by one character
            }
            str[i] = '\0';
            return str;
        }
        else if(ch == '"')//Read a string constant
        {
           i = 0;
           str[i++] = ch;
           while((ch = fgetc(fp))!= EOF && ch != '"' )
           {
               str[i++] = ch;
           }
           if(ch == EOF)//string not terminate print error message
           {
               
               printf("STATUS : ERROR - Unterminated String Constant\n");
               return NULL;
           }
           str[i++] = '"';
           str[i++] = '\0';
           return str;
        }
        else if(ch == '\'')//Read a character constant
        {
          i = 0;
          str[i++] = ch;
          while((ch = fgetc(fp)) != EOF && ch != '\'')
          { 
          str[i++] = ch;
          }
          if(ch == EOF)// Check whether the character constant is terminated
          {
            printf("STATUS : ERROR - Unterminated Character Constant\n");
            return NULL;
          }
          str[i++] = '\'';
          str[i++] = '\0';
          return str;
        }
        else if (ch == '(' || ch == ')' || ch == '{' || ch == '}' || ch == '[' || ch == ']' || 
        ch == ';' || ch == ',' || ch == ':')//Identify brackets and punctuation symbols
        {
            if(ch == '(')
            {
                o_round++;
            }
            else if(ch == ')')
            {
               c_round++;
            }
            else if(ch == '{')
            {
               o_curl++;
            }
            else if(ch == '}')
            {
               c_curl++;
            }
           else if(ch == '[')
           {
               o_square++;
           }
           else if(ch == ']')
           {
               c_square++;
           }
            str[0] = ch;
            str[1] = '\0';
            return str;
        }
        else if (isalpha(ch) || ch == '_')//Identify identifiers and keywords
        {
           i = 0;
           str[i++] = ch;
           while ((ch = fgetc(fp)) != EOF && (isalpha(ch) || isdigit(ch) || ch == '_'))
           {
             str[i++] = ch;
           }
           if (ch != EOF)
           {
             fseek(fp, -1, SEEK_CUR);
           }
           str[i] = '\0';
           return str;
        }
        else if(isdigit(ch))//Identify integer and decimal constants
        {
            i = 0;
            str[i++] = ch;
            while((ch = fgetc(fp))!= EOF && (isdigit(ch) || ch == '.'))
            {
                 str[i++] = ch;
            }
            str[i] = '\0';
            if(ch != EOF)
            {
                fseek(fp,-1,SEEK_CUR);
            }
            return str;
        }
        else
        {
            i=0;
            str[i++] = ch;
            str[i] = '\0';
            return str; 
        }
    }
    return NULL;
}
int isstringconstant(char *str)//Function to check whether a token is a string constant
{
    int i = 0;
    int len = strlen(str);
    if(str[0] == '"' && str[len-1] == '"')
    return 1;//token is string constant
    else
    return 0;
}
int ischarconstant(char *str)//function to check whether token is character constant
{
    int i = 0;
    int len = strlen(str);
    if(str[0] == '\'' && str[len-1] == '\'')
    return 1;//Token is a character constant
    else
    return 0;
}
int isnumericconstant(char *str)//Function to check whether a token is a numeric constant
{
    int i = 0;
    int dot = 0;
    while (str[i] != '\0')
    {
        if (str[i] == '.')
        {
            dot++;
        }
        else if (!isdigit(str[i]))
        {
            return 0;//Invalid numeric character
        }
        i++;
    }
    if (dot == 0)
        return 1;//Return integer constant
    if (dot == 1)
        return 2;//return floating constant
    return 0;
}
int isKeyword(char *str)//Function to check whether a token is a keyword
{
    const char *keywords[] = {"auto", "break", "case", "char", "const", "continue","default", 
    "do", "double", "else", "enum", "extern", "float", "for", "goto", "if", "int", "long",
    "register", "return", "short", "signed", "sizeof", "static", "struct", "switch", "typedef", "union",
    "unsigned", "void", "volatile", "while",NULL};
    int i = 0;
    while (keywords[i] != NULL)
    {
        if (strcmp(keywords[i], str) == 0)
        {
            return 1;//Token is a keyword
        }
        i++;
    }
    return 0;//Token is a not keyword
}

int isarithmetic_operators(char *str)//Function to identify arithmatic operators
{
    const char *arithmetic_operators[] = { "+", "-", "*", "/", "%", NULL};
    int i = 0;
    while (arithmetic_operators[i] != NULL)
    {
        if (strcmp(arithmetic_operators[i], str) == 0)
        {
            return 1;//Token is arithmatic operator
        }
        i++;
    }
    return 0;//Token is not arithmatic operator
}

int isrelational_operators(char *str)//Function to identify relational operators
{
    const char *relational_operators[] = { "<", ">", "<=", ">=", "==", "!=" ,NULL};
    int i = 0;
    while (relational_operators[i] != NULL)
    {
        if (strcmp(relational_operators[i], str) == 0)
        {
            return 1;//Token is relational operator
        }
        i++;
    }
    return 0;//Token is not relational operator
}

int assignment_operators(char *str)//Function to identify assignment operators
{
    const char *assignment_operators[] = {"=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=",
     "<<=", ">>=",NULL};
    int i = 0;
    while (assignment_operators[i] != NULL)
    {
        if (strcmp(assignment_operators[i], str) == 0)
        {
            return 1;//Token is assignment operator
        }
        i++;
    }
    return 0;//Token is not assigment operator
}

int increment_decrement_operators(char *str)//Function to identify increment and decrement operators
{
    const char *increment_decrement_operators[] = { "++", "--",NULL};
    int i = 0;
    while (increment_decrement_operators[i] != NULL)
    {
        if (strcmp(increment_decrement_operators[i], str) == 0)
        {
            return 1;
        }
        i++;
    }
    return 0;
}

int bitwise_operators(char *str)//Function to identify bitwise operators
{
    const char *bitwise_operators[] = {"&", "|", "^", "~", "<<", ">>",NULL};
    int i = 0;
    while (bitwise_operators[i] != NULL)
    {
        if (strcmp(bitwise_operators[i], str) == 0)
        {
            return 1;//Token is bitwise operator
        }
        i++;
    }
    return 0;//Token is not bitwise operator
}

int conditional_operator(char *str)//Function to identify the conditional operator
{
    const char *conditional_operator[] = {"?",NULL};
    int i = 0;
    while (conditional_operator[i] != NULL)
    {
        if (strcmp(conditional_operator[i], str) == 0)
        {
            return 1;//Token is conditional operator
        }
        i++;
    }
    return 0;//Token is not conditional operator
}

int isIdentifier(char *str)//Function to check whether a token is an identifier
{
    int i = 0;
    if (!(isalpha(str[0]) || str[0] == '_'))//identifier must start with a letter or underscore
    {
    return 0;
    }
    i = 1;
    while (str[i] != '\0')
    {
        if (!(isalpha(str[i]) || isdigit(str[i]) || str[i] == '_'))
        {
           return 0;//Token is not identifier
        }
        i++;
    }
    return 1;
}

int isSpecialCharacter(char *str)//Function to identify special characters and classify them
{
    if(str[0] == '#')//Return 1 for a preprocessor directive
    {
        return 1;
    }
    const char *special_symbols2[] = {"(", "{", "[",NULL};
    const char *special_symbols3[] = {")", "}", "]",NULL};
    const char *special_symbols4[] = {";",NULL};
    const char *special_symbols5[] = {",", ".", ":",NULL};
    int i = 0;
    while (special_symbols2[i] != NULL)//Return 2 for opening brackets
    {
        if (strcmp(special_symbols2[i], str) == 0)
        {
            return 2;
        }
        i++;
    }
    i = 0;
    while (special_symbols3[i] != NULL)//Return 3 for closing brackets
    {
        if (strcmp(special_symbols3[i], str) == 0)
        {
            return 3;
        }
        i++;
    }

    i = 0;
    while (special_symbols4[i] != NULL)// Return 4 for a semicolon
    {
        if (strcmp(special_symbols4[i], str) == 0)
        {
            return 4;
        }
        i++;
    }

    i = 0;
    while (special_symbols5[i] != NULL)//Return 5 for commas, dots and colons
    {
        if (strcmp(special_symbols5[i], str) == 0)
        {
            return 5;
        }
        i++;
    }
    return 0;//token is not in these special-character category
}
int error()//Function to check whether opening and closing brackets match
{
    if(o_round != c_round || o_curl != c_curl || o_square != c_square)
    {
        return 1;
    }
    return 0;
}