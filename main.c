/*    
      Name : Sanika Chavan
      Student Id : 26018_077
      Start Date : 02/10/2026
      End Date : 06/10/2026
      Project Name : Lexical Analyser
*/


#include <stdio.h>
#include "lexer.h"
int main(int argc, char *argv[]) 
{
    if(argc == 2)
    {
        if((initializeLexer(argv[1])) == 0)
        return 0;
    }
    else
    {
        printf("\n============================================================\n");
        printf(" Error : INVALID ARGUMENTS\n");
        printf(" Usage:\n");
        printf(" Pass command like : ./lexer <source_file.c>\n");
        printf("============================================================\n\n");
        return 0;
    }
    char *token;
    token = getNextToken();
    int ret,con;
    printf("\n");
    while (token != NULL) 
    {
        
        if(isKeyword(token) != 0)
        {
            printf("------------------------------------------------------------\n");
            printf("%-25s ->   Keyword\n",token);
        }
        else if((isarithmetic_operators(token))!= 0)
        {
            printf("------------------------------------------------------------\n");
            printf("%-25s ->   Arithmatic Operator\n",token);
        }
        else if((isrelational_operators(token))!=0)
        {
            printf("------------------------------------------------------------\n");
            printf("%-25s ->   Relational Operator\n",token);
        }
        
        else if((assignment_operators(token))!=0)
        {
            printf("------------------------------------------------------------\n");
            printf("%-25s ->   Assignment Operator\n",token);
        }
        
        else if((increment_decrement_operators(token))!=0)
        {
            printf("------------------------------------------------------------\n");
            printf("%-25s ->   Increment Decrement Operator\n",token);
        }
        
        else if((bitwise_operators(token))!=0)
        {
            printf("------------------------------------------------------------\n");
            printf("%-25s ->   Bitwise Operator\n",token);
        }

        else if((conditional_operator(token))!=0)
        {
            printf("------------------------------------------------------------\n");
            printf("%-25s ->   Conditional Operator\n",token); 
        } 
        else if((ret = isSpecialCharacter(token)) != 0)
        {
            if(ret == 1)
            {
               printf("------------------------------------------------------------\n");
               printf("%-25s ->   Preprocessor Directive\n", token);
            }
            else if(ret == 2)
            {
                printf("------------------------------------------------------------\n");
                printf("%-25s ->   Open Brace\n", token);
            }
            else if(ret == 3)
            {
                printf("------------------------------------------------------------\n");
                printf("%-25s ->   Close Brace\n", token);
            }
            else if(ret == 4)
            {
                printf("------------------------------------------------------------\n");
                printf("%-25s ->   End of line\n", token);
            }
            else if(ret == 5)
            {
                printf("------------------------------------------------------------\n");
                printf("%-25s ->   Special Character\n", token);
            }
        }
        else if(isstringconstant(token) != 0)
        {
            printf("------------------------------------------------------------\n");
            printf("%-25s ->   String Constant\n",token);
        }
        else if(ischarconstant(token) != 0)
        {
            printf("------------------------------------------------------------\n");
            printf("%-25s ->   Character Constant\n",token);
        }
        else if ((con = isnumericconstant(token)) != 0)
        {
            if(con == 1)
            {
                printf("------------------------------------------------------------\n");
                printf("%-25s ->   Integer Constant\n", token);
            }
            if(con == 2)
            {
                printf("------------------------------------------------------------\n");
                printf("%-25s ->   Floating Constant\n", token);
            }
        }
        else if(isIdentifier(token)!=0)
        {
            printf("------------------------------------------------------------\n");
            printf("%-25s ->   Identifier\n", token);
        }
        else
        {
            printf("Error: Invalid  %s token\n", token);
            return 1;
        }
        token = getNextToken();
    }
    printf("------------------------------------------------------------\n");
    printf("\n============================================================\n");
    if(error() == 1)
    {
        printf(" STATUS : ERROR - Unmatched Brackets Detected!\n");
    }
    else
    {
    printf(" STATUS : SUCCESS - Lexical Analysis Completed!\n");
    }
    printf("============================================================\n");
}
