#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char title[100];
    int  isbn;
    char author[100];
    struct Node *next;
} Node;


Node *create_node(char* title, int isbn, char* author) {
    Node *n = (Node*)malloc(sizeof(Node));
    strcpy(n->title,  title);
    strcpy(n->author, author);
    n->isbn = isbn;
    n->next = NULL;
    return n;
}


Node *add_beg(Node *head, char *title, int isbn, char *author) {
    Node *n = create_node(title, isbn, author);
    n->next = head;
    return n;
}


Node *add_end(Node *head, char *title, int isbn, char *author) {
    Node *n = create_node(title, isbn, author);
    if (head == NULL) return n;
    Node *cur = head;
    while (cur->next) cur = cur->next;
    cur->next = n;
    return head;
}


Node *del_beg(Node *head) {
    if (head == NULL) return NULL;
    Node *old = head;
    head = old->next;
    free(old);
    return head;
}


void print_list(Node *head) {
    if (head == NULL) { puts(("empty")); return; }
    int i = 1;
    while (head) {
        printf("%d %s  %s  %d\n",i, head->title, head->author, head->isbn);
        head = head->next;
        i++;
    }
}


Node* del_isbn(Node *head,int s_isbn){
    Node* temp=head;
    Node* pre=temp;

    if(s_isbn == head->isbn){
        temp=head->next;
        free(head);
        return temp;
    }
    while(temp!=NULL && s_isbn!= temp->isbn){
        pre=temp;
        temp=temp->next;
    }
    pre->next=temp->next;
    free(temp);
    return head;

}

Node* move_end(Node* head, char* book_name){
    Node* temp=head;
    Node* pre=temp;
    Node* iter=head;
    //sonu bulucaz
    while(iter->next!=NULL){
        iter=iter->next;
    }

    if(strcmp(book_name,head->title)==0){//head i sona
        head=temp->next;
        iter->next=temp;
        temp->next=NULL;
        return head;}

   while(temp!=NULL && strcmp(book_name,temp->title)!=0){
        pre=temp;
        temp=temp->next;
}       
    pre->next=temp->next;
    iter->next=temp;
    temp->next=NULL;
    return head;
}

int main(void) {
    Node *head = NULL;
    char cmd[32];

    while (scanf("%31s", cmd) == 1) {
        if (strcmp(cmd, "QUIT") == 0) break;

        if (strcmp(cmd, "ADD_BEG") == 0) {
            char title[100], author[100]; int isbn;
            scanf("%99s %d %99s", title, &isbn, author);
            head = add_beg(head, title, isbn, author);

        } else if (strcmp(cmd, "ADD_END") == 0) {
            char title[100], author[100]; int isbn;
            scanf("%99s %d %99s", title, &isbn, author);
            head = add_end(head, title, isbn, author);

        } else if (strcmp(cmd, "DEL_BEG") == 0) {
            head = del_beg(head);

        } else if (strcmp(cmd, "PRINT") == 0) {
            print_list(head);
        }else if (strcmp(cmd, "DEL_ISBN") == 0) {
            int s_isbn;
            scanf("%d",&s_isbn);
            head=del_isbn(head,s_isbn);
        }else if (strcmp(cmd, "MOVE_END") == 0) {
            char book_name[100];
            scanf("%s",book_name);
            head=move_end(head,book_name);
        
    }
    }
    return 0;
}