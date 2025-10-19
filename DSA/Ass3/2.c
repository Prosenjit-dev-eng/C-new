#include <stdio.h>
#include<stdlib.h>
#define max_size 100000
// Stack using linkedlist
// 
typedef struct Node{
    int val;
    struct Node* next;
}Node;
Node *createNode(int data){
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->val = data;
    newNode->next = NULL;
    return newNode;
}
void push(Node**stack,int x){
    Node* newNode = createNode(x);
    Node* temp = newNode;
    temp->next = *stack;
    *stack = temp;
}
int pop(Node** stack){
    if(*stack == NULL){
        printf("The stack is empty\n");
        return -1;
    }   
    int x = (*stack)->val;
    (*stack) = (*stack)->next;
    return x;   
}   
int main()
{
    Node *stack;
    Node*top = NULL;

    push(&top,3);
    push(&top,5);
    push(&top,0);   
    push(&top,12);
    push(&top,4);
    push(&top,19);
    push(&top,26);
    while (1)
    {
        int y = pop(&top);  
        if(y == -1) break;
        printf("%d\n",y); 
    }
    return 0;
}