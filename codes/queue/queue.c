#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

struct Node *front = NULL;
struct Node *rear = NULL;

int isEmpty()
{
    return (front == NULL);
}

void enqueue(int value)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->next = NULL;

    if (isEmpty())
    {
        front = rear = newNode;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
    }
}

int dequeue()
{
    if (isEmpty())
    {
        return -1;
    }

    struct Node *temp = front;
    int val = temp->data;

    front = front->next;
    if (front == NULL)
    {
        rear = NULL;
    }

    free(temp);
    return val;
}

int peek()
{
    if (isEmpty())
    {
        return -1;
    }
    return front->data;
}

void display()
{
    struct Node *temp = front;
    while (temp != NULL)
    {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main()
{
    enqueue(10);
    enqueue(20);
    enqueue(30);

    display();

    printf("%d\n", dequeue());
    printf("%d\n", peek());

    display();

    return 0;
}
