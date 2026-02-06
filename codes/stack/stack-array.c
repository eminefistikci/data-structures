#include <stdio.h>

#define MAX 10
int stack[MAX];
int TOP = -1;

void push(int val)
{
    if (TOP == MAX - 1)
        printf("OVERFLOW\n");
    else
    {
        TOP++;
        stack[TOP] = val;
    }
}

int pop()
{
    if (TOP == -1)
        printf("UNDERFLOW\n");
    else
    {
        int val = stack[TOP];
        TOP--;
        return val;
    }
    return -1;
}

int peek()
{
    if (TOP == -1)
        printf("Stack is empty\n");
    else
        return stack[TOP];

    return -1;
}

int main()
{
    push(5);
    push(10);
    printf("%d\n", pop());
    printf("%d\n", peek());
    return 0;
}
