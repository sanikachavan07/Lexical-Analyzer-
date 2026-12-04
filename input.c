#include<stdio.h>
int main()
{
    int a = 10;
    char ch = 'A';
    float b = 10.5;
    char str[] = "hello world";
    if (a == b)
    {
       a = a + b;
    }
    printf("a = %d b = %d\n",a,b);
    return 0;
}