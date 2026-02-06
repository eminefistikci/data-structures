#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

char stack[MAX];
int top = -1;

void push(char c)
{
    if (top < MAX - 1)
        stack[++top] = c;
}

char pop()
{
    if (top == -1)
        return '\0';
    return stack[top--];
}

int isMatchingPair(char open, char close)
{
    if (open == '(' && close == ')')
        return 1;
    if (open == '{' && close == '}')
        return 1;
    if (open == '[' && close == ']')
        return 1;
    return 0;
}

int parenthesesChecker(const char *expr)
{
    for (int i = 0; expr[i] != '\0'; i++)
    {
        char ch = expr[i];

        if (ch == '(' || ch == '{' || ch == '[')
            push(ch);

        else if (ch == ')' || ch == '}' || ch == ']')
        {
            char topChar = pop();
            if (!isMatchingPair(topChar, ch))
                return 0;
        }
    }
    return (top == -1);
}

int main()
{
    char expr[MAX];
    scanf("%s", expr);

    if (parenthesesChecker(expr))
        printf("Balanced\n");
    else
        printf("Not Balanced\n");

    return 0;
}
