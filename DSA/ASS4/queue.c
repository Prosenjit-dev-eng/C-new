#include <stdio.h>
#include<stdlib.h>
typedef struct Node {
    // data field would typically go here
    int data;
    struct Node* next;
} Node;
typedef struct Queue {
    Node* front;
    Node* rear;
} Queue;
Node *createNode(int val) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = val;
    new_node->next = NULL;
    return new_node;
}
Queue *createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = q->rear = NULL;
    return q;
}
void enqueue(Queue* q, int val) {
    Node* new_node = createNode(val);
    if (q->rear == NULL) {
        q->front = q->rear = new_node;
        return;
    }

    q->rear->next = new_node;
    q->rear = new_node;
}
void dequeue(Queue* q) {
    if (q->front == NULL) {
        printf("Queue Underflow\n");
        return;
    }
    Node* temp = q->front;
    q->front = q->front->next;

    if (q->front == NULL) {
        q->rear = NULL;
    }
    free(temp);
}
int peek(Queue q) {
    if (q.front == NULL) {
        printf("Queue is empty\n");
        return -1; // Indicating empty queue
    }
    return q.front->data;
}
void isempty(Queue q) {
    if (q.front == NULL) {
        printf("Queue is empty\n");
    } else {
        printf("Queue is not empty\n");
    }
}
int main()
{
    Queue *q = createQueue();
    isempty(*q);
    enqueue(q, 10);
    enqueue(q, 20);
    enqueue(q, 30);
    isempty(*q);
    printf("Front element is %d\n", peek(*q));
    return 0;
}