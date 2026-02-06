#include <stdio.h>
#include <stdlib.h>

enum color
{
    RED,
    BLACK
};

struct Node
{
    enum color colour;
    int data;
    struct Node *left;
    struct Node *right;
    struct Node *parent;
};

void case1(struct Node *n);
void case2(struct Node *n);
void case3(struct Node *n);
void case4(struct Node *n);
void case5(struct Node *n);

void rotate_left(struct Node *x)
{
    struct Node *y = x->right;
    x->right = y->left;
    if (y->left != NULL)
    {
        y->left->parent = x;
    }
    y->parent = x->parent;
    if (x->parent != NULL)
    {
        if (x->parent->left == x)
        {
            x->parent->left = y;
        }
        else if (x->parent->right == x)
        {
            x->parent->right = y;
        }
    }
    x->parent = y;
    y->left = x;
}

void rotate_right(struct Node *x)
{
    struct Node *y = x->left;
    x->left = y->right;
    if (y->right != NULL)
    {
        y->right->parent = x;
    }
    y->parent = x->parent;
    if (x->parent != NULL)
    {
        if (x->parent->left == x)
        {
            x->parent->left = y;
        }
        else if (x->parent->right == x)
        {
            x->parent->right = y;
        }
    }
    x->parent = y;
    y->right = x;
}

struct Node *grandparent(struct Node *n)
{
    if (n != NULL && n->parent != NULL)
    {
        return n->parent->parent;
    }
    else
    {
        return NULL;
    }
}

struct Node *uncle(struct Node *n)
{
    struct Node *g = grandparent(n);
    if (g == NULL)
    {
        return NULL;
    }
    else
    {
        if (n->parent == g->left)
        {
            return g->right;
        }
        else
        {
            return g->left;
        }
    }
}

void case1(struct Node *n)
{
    if (n->parent == NULL)
    {
        n->colour = BLACK;
    }
    else
    {
        case2(n);
    }
}

void case2(struct Node *n)
{
    if (n->parent->colour == BLACK)
    {
        return;
    }
    else
    {
        case3(n);
    }
}

void case3(struct Node *n)
{
    struct Node *u = uncle(n);
    struct Node *g = grandparent(n);
    if (u != NULL && u->colour == RED)
    {
        u->colour = BLACK;
        n->parent->colour = BLACK;
        g->colour = RED;
        case1(g);
    }
    else
    {
        case4(n);
    }
}

void case4(struct Node *n)
{
    struct Node *g = grandparent(n);
    if ((n->parent->right == n) && (g->left == n->parent))
    {
        rotate_left(n->parent);
        n = n->left;
    }
    else if ((n->parent->left == n) && (g->right == n->parent))
    {
        rotate_right(n->parent);
        n = n->right;
    }
    case5(n);
}

void case5(struct Node *n)
{
    struct Node *g = grandparent(n);
    if ((g->left == n->parent) && (n->parent->left == n))
    {
        rotate_right(g);
    }
    else if ((g->right == n->parent) && (n->parent->right == n))
    {
        rotate_left(g);
    }
    n->parent->colour = BLACK;
    g->colour = RED;
}

struct Node *create_node(int data)
{
    struct Node *n = malloc(sizeof(struct Node));
    n->data = data;
    n->colour = RED;
    n->left = n->right = n->parent = NULL;
    return n;
}

struct Node *insert(struct Node *root, int data)
{
    struct Node *newnode = create_node(data);
    struct Node *y = NULL;
    struct Node *x = root;

    while (x != NULL)
    {
        y = x;
        if (newnode->data < x->data)
            x = x->left;
        else
            x = x->right;
    }

    newnode->parent = y;

    if (y == NULL)
    {
        root = newnode;
    }
    else if (newnode->data < y->data)
    {
        y->left = newnode;
    }
    else
    {
        y->right = newnode;
    }

    case1(newnode);

    while (root->parent != NULL)
        root = root->parent;

    return root;
}

void inorder(struct Node *root)
{
    if (root == NULL)
        return;
    inorder(root->left);
    printf("%d(%s) ", root->data, root->colour == RED ? "R" : "B");
    inorder(root->right);
}

int main()
{
    struct Node *root = NULL;

    int values[] = {10, 20, 30, 15, 25, 5, 1};
    int size = sizeof(values) / sizeof(values[0]);

    for (int i = 0; i < size; i++)
    {
        root = insert(root, values[i]);
    }

    inorder(root);
    return 0;
}
