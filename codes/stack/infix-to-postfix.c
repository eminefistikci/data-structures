#include <string.h>
#include <stdio.h>
#include <ctype.h>

#define MAX 100

char stack[MAX];
int TOP = -1;

void push(char c)
{
    stack[++TOP] = c;
}

char pop()
{
    return stack[TOP--];
}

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

void infixToPostfix(char infix[])
{
    char postfix[MAX];
    int j = 0;

    int len = strlen(infix);
    infix[len] = ')';
    infix[len + 1] = '\0';
    push('(');

    for (int i = 0; infix[i] != '\0'; i++)
    {
        char c = infix[i];

        if (isalnum(c))
            postfix[j++] = c;

        else if (c == '(')
            push(c);

        else if (c == ')')
        {
            while (stack[TOP] != '(')
                postfix[j++] = pop();
            pop();
        }
        else
        {
            while (precedence(stack[TOP]) >= precedence(c))
                postfix[j++] = pop();
            push(c);
        }
    }

    postfix[j] = '\0';
    printf("Postfix: %s\n", postfix);
}

// evaluate postfixs
float evalPostfix(char exp[])
{
    float stack[100];
    int TOP = -1;

    for (int i = 0; exp[i]; i++)
    {
        if (isdigit(exp[i]))
            stack[++TOP] = exp[i] - '0';
        else
        {
            float val2 = stack[TOP--];
            float val1 = stack[TOP--];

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
    char exp[] = "A+(B*C-(D/E^F)*G)*H";
    infixToPostfix(exp);
    return 0;
}
