#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int num;
    int prio;
    int time;
    struct Node* next;
    struct Node* prev;
}Node;

Node* createNode(int num,int prio,int time){
    Node* n = (Node*)malloc(sizeof(Node));
    n->next=NULL;
    n->prev=NULL;
    n->num=num;
    n->prio=prio;
    n->time=time;
    return n;
}

Node* insertOrdered(Node* head, int num, int prio, int time){
    Node* n=createNode(num,prio,time);
    if(head==NULL){
        return n;
    }
    //başa ekleyeceksek
    if(prio < head->prio){
        n->next=head;
        head->prev=n;
        head=n;
        return head;
    }
    Node* temp=head;

    while(temp->next!=NULL && prio >= temp->prio){
        temp=temp->next;
    }
    if(temp->next==NULL && temp->prio <= prio){
        //sona ekleyeceğiz
        temp->next=n;
        n->prev=temp;
        return head;
    }
    temp->prev->next=n;
    n->prev=temp->prev;
    temp->prev=n;
    n->next=temp;
    return head;
}


Node* deleteByPriority(Node* head){
    Node* temp=head;
    Node* delete=head;
    int prio_head=head->prio;

    while(temp!=NULL && prio_head == temp->prio){
        if(delete->time >= temp->time){
           delete = temp;
        }
        temp=temp->next;
    }
    Node* iter=head;
    if(delete == iter){
        head=iter->next;
        head->prev=NULL;
        free(iter);
        return head;
    }
    Node* prev;
    while(iter != delete){
        prev=iter;
        iter=iter->next;
    }
    prev->next=iter->next;
    iter->next->prev=prev;
    free(iter);
    return head;

}

void printList(Node* head){
    Node* temp=head;
    while(temp!=NULL){
        printf("%d|%d ",temp->num,temp->prio);
        temp=temp->next;
    }
    printf("\n");
}

int main() { 
    Node* head = NULL; 
    int num, prio, time; 
    while (1) { 
        scanf("%d", &num); 
        if (num == -1) 
        break; 
        scanf("%d %d", &prio, &time); 
        head = insertOrdered(head, num, prio, time); 
    } 
    printList(head);  
    head = deleteByPriority(head); 
    printList(head); 
    return 0; 
} 