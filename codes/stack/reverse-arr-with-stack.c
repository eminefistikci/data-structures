#include <stdio.h>

int stack[10];
int top = -1;

void push(int val)
{
    stack[++top] = val;
}

int pop()
{
    return stack[top--];
}

int main()
{
    int arr[10];

    for (int i = 0; i < 10; i++)
        scanf("%d", &arr[i]);

    for (int i = 0; i < 10; i++)
        push(arr[i]);

    for (int i = 0; i < 10; i++)
        arr[i] = pop();

    for (int i = 0; i < 10; i++)
        printf("%d ", arr[i]);

    return 0;
}
