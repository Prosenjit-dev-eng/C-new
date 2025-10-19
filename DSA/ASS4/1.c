#include <stdio.h>
#include <stdlib.h>

// ---------- STACK IMPLEMENTATION ----------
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

int isEmpty(Node *top) {
    return (top == NULL);
}

void push(Node **top, int val) {
    Node *newNode = createNode(val);
    newNode->next = *top;
    *top = newNode;
}

int pop(Node **top) {
    if (*top == NULL) return -1;
    Node *temp = *top;
    int val = temp->data;
    *top = (*top)->next;
    free(temp);
    return val;
}

// ---------- PRIME CHECK ----------
int isPrime(int x) {
    if (x < 2) return 0;
    for (int i=2; i*i <= x; i++) {
        if (x % i == 0) return 0;
    }
    return 1;
}

// ---------- MAIN FUNCTION ----------
int main() {
    int n;
    printf("Enter an integer: ");
    scanf("%d", &n);

    Node *stack = NULL;

    // Find prime divisors
    for (int i=2; i<=n; i++) {
        if (n % i == 0 && isPrime(i)) {
            push(&stack, i);  // push prime divisor
        }
    }

    // Transfer to another stack to print ascending
    Node *stack2 = NULL;
    while (!isEmpty(stack)) {
        int val = pop(&stack);
        push(&stack2, val);
    }

    printf("Prime divisors in ascending order: ");
    while (!isEmpty(stack2)) {
        printf("%d ", pop(&stack2));
    }
    printf("\n");

    return 0;
}
