#include <stdio.h>
#include <stdlib.h>

// Queue using linked list
typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *createNode(int val) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = val;
    newNode->next = NULL;
    return newNode;
}

int isEmpty(Node *front) {
    return (front == NULL);
}

void enqueue(Node **front, Node **rear, int x) {
    Node *newNode = createNode(x);
    if (*rear == NULL) { // Queue empty
        *front = *rear = newNode;
    } else {
        (*rear)->next = newNode;
        *rear = newNode;
    }
}

int dequeue(Node **front, Node **rear) {
    if (*front == NULL) {
        printf("Queue is empty\n");
        return -1;
    }
    Node *temp = *front;
    int val = temp->data;
    *front = (*front)->next;
    if (*front == NULL) *rear = NULL; // Queue became empty
    free(temp);
    return val;
}

int peek(Node *front) {
    if (front == NULL) {
        printf("Queue is empty\n");
        return -1;
    }
    return front->data;
}

int size(Node *front) {
    int n = 0;
    while (front != NULL) {
        n++;
        front = front->next;
    }
    return n;
}

void display(Node *front) {
    if (front == NULL) {
        printf("Queue is empty\n");
        return;
    }
    printf("Queue elements: ");
    while (front != NULL) {
        printf("%d ", front->data);
        front = front->next;
    }
    printf("\n");
}

int main() {
    Node *front = NULL, *rear = NULL;
    int choice, val;

    while (1) {
        printf("\n--- Queue Menu ---\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Peek\n");
        printf("4. Display\n");
        printf("5. Size\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &val);
                enqueue(&front, &rear, val);
                break;
            case 2:
                val = dequeue(&front, &rear);
                if (val != -1) printf("Dequeued: %d\n", val);
                break;
            case 3:
                val = peek(front);
                if (val != -1) printf("Front element: %d\n", val);
                break;
            case 4:
                display(front);
                break;
            case 5:
                printf("Queue size: %d\n", size(front));
                break;
            case 6:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}
