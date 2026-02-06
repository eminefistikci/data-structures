#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100

char stack[MAX];
int top = -1;

void push(char c) { stack[++top] = c; }
char pop() { return stack[top--]; }

int precedence(char c)
{
    if (c == '^')
        return 3;
    if (c == '*' || c == '/' || c == '%')
        return 2;
    if (c == '+' || c == '-')
        return 1;
    return 0;
}

void infixToPrefix(char infix[], char prefix[])
{
    char rev[MAX], temp[MAX];
    int len = strlen(infix);
    int j = 0;

    for (int i = len - 1; i >= 0; i--)
    {
        if (infix[i] == '(')
            rev[j++] = ')';
        else if (infix[i] == ')')
            rev[j++] = '(';
        else
            rev[j++] = infix[i];
    }
    rev[j] = '\0';

    top = -1;
    int k = 0;

    for (int i = 0; i < strlen(rev); i++)
    {
        char c = rev[i];

        if (isalnum(c))
            temp[k++] = c;
        else if (c == '(')
            push(c);
        else if (c == ')')
        {
            while (top != -1 && stack[top] != '(')
                temp[k++] = pop();
            pop();
        }
        else
        {
            while (top != -1 && precedence(stack[top]) >= precedence(c))
                temp[k++] = pop();
            push(c);
        }
    }

    while (top != -1)
        temp[k++] = pop();

    temp[k] = '\0';

    len = strlen(temp);
    for (int i = 0; i < len; i++)
        prefix[i] = temp[len - i - 1];
    prefix[len] = '\0';
}

// evaluate prefix
float evalPrefix(char exp[])
{
    float stack[100];
    int TOP = -1;

    for (int i = strlen(exp) - 1; i >= 0; i--)
    {
        if (isdigit(exp[i]))
            stack[++TOP] = exp[i] - '0';
        else
        {
            float val1 = stack[TOP--];
            float val2 = stack[TOP--];

            switch (exp[i])
            {
            case '+':
                stack[++TOP] = val1 + val2;
                break;
            case '-':
                stack[++TOP] = val1 - val2;
                break;
            case '*':
                stack[++TOP] = val1 * val2;
                break;
            case '/':
                stack[++TOP] = val1 / val2;
                break;
            }
        }
    }
    return stack[TOP];
}

int main()
{
    char infix[MAX], prefix[MAX];
    scanf("%s", infix);
    infixToPrefix(infix, prefix);
    printf("Prefix: %s\n", prefix);
    return 0;
}
