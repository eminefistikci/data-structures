#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

struct Node *TOP = NULL;

void push(int val)
{
    struct Node *newNode = malloc(sizeof(struct Node));
    newNode->data = val;
    newNode->next = TOP;
    TOP = newNode;
}

int pop()
{
    if (TOP == NULL)
    {
        printf("UNDERFLOW\n");
        return -1;
    }
    struct Node *temp = TOP;
    int val = temp->data;
    TOP = TOP->next;
    free(temp);
    return val;
}

int main()
{
    push(1);
    push(2);
    printf("%d\n", pop());
    return 0;
}
