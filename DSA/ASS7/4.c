#include <stdio.h>
#include <stdlib.h>

#define SIZE 10   // Hash table size
#define SIZE_FOR_DOUBLE_HASH 11

// ==============================
// Node Structure for Separate Chaining
// ==============================
typedef struct Node {
    int data;
    struct Node* next;
} Node;

// ==============================
// Create a new node
// ==============================
Node* createNode(int val) {
    Node* newnode = (Node*)malloc(sizeof(Node));
    newnode->data = val;
    newnode->next = NULL;
    return newnode;
}

// ==============================
// Insert node at tail of a linked list
// ==============================
void insertAtTail(Node** head, int val) {
    Node* newnode = createNode(val);
    if (*head == NULL) {
        *head = newnode;
        return;
    }
    Node* temp = *head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = newnode;
}

// ==============================
// Hash using Separate Chaining
// ==============================
void hashBySeparateChaining(int array[], int n, Node* table[]) {
    for (int i = 0; i < n; i++) {
        int index = array[i] % SIZE;
        insertAtTail(&table[index], array[i]);
    }
}

// ==============================
// Print linked list
// ==============================
void printNode(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL");
}

// ==============================
// Print Separate Chaining Table
// ==============================
void printHashTable(Node* table[]) {
    for (int i = 0; i < SIZE; i++) {
        printf("[%d]: ", i);
        printNode(table[i]);
        printf("\n");
    }
}

// ==============================
// LINEAR PROBING
// ==============================
void linearProbing(int array[], int n, int table[]) {
    for (int i = 0; i < n; i++) {
        int index = array[i] % SIZE;
        int j = 0;
        while (table[(index + j) % SIZE] != -1)
            j++;
        table[(index + j) % SIZE] = array[i];
    }
}

void printLinear(int table[]) {
    for (int i = 0; i < SIZE; i++) {
        if (table[i] == -1)
            printf("[%d]: NULL\n", i);
        else
            printf("[%d]: %d\n", i, table[i]);
    }
}

// ==============================
// QUADRATIC PROBING
// ==============================
void quadraticProbing(int array[], int n, int table[]) {
    for (int i = 0; i < n; i++) {
        int index = array[i] % SIZE;
        int j = 0;
        while (table[(index + j * j) % SIZE] != -1)
            j++;
        table[(index + j * j) % SIZE] = array[i];
    }
}

void printQuadratic(int table[]) {
    for (int i = 0; i < SIZE; i++) {
        if (table[i] == -1)
            printf("[%d]: NULL\n", i);
        else
            printf("[%d]: %d\n", i, table[i]);
    }
}

// ==============================
// DOUBLE HASHING
// ==============================
int h2(int x) {
    return 7 - (x % 7);
}

void doubleHashing(int array[], int n, int table[]) {
    for (int i = 0; i < n; i++) {
        int index = array[i] % SIZE_FOR_DOUBLE_HASH;
        int step = h2(array[i]);
        int j = 0;
        while (table[(index + j * step) % SIZE_FOR_DOUBLE_HASH] != -1)
            j++;
        table[(index + j * step) % SIZE_FOR_DOUBLE_HASH] = array[i];
    }
}

void printDoubleHash(int table[]) {
    for (int i = 0; i < SIZE_FOR_DOUBLE_HASH; i++) {
        if (table[i] == -1)
            printf("[%d]: NULL\n", i);
        else
            printf("[%d]: %d\n", i, table[i]);
    }
}

// ==============================
// MAIN PROGRAM
// ==============================
int main() {
    int array[100];
    int n = 0;
    FILE* fp = fopen("4.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open file 4.txt\n");
        return 1;
    }

    while (fscanf(fp, "%d", &array[n]) == 1)
        n++;
    fclose(fp);

    int choice;
    do {
        printf("\n========== HASHING MENU ==========\n");
        printf("1. Separate Chaining\n");
        printf("2. Linear Probing\n");
        printf("3. Quadratic Probing\n");
        printf("4. Double Hashing\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                Node* table[SIZE];
                for (int i = 0; i < SIZE; i++) table[i] = NULL;
                hashBySeparateChaining(array, n, table);
                printf("\nHash Table (Separate Chaining):\n");
                printHashTable(table);
                break;
            }
            case 2: {
                int table[SIZE];
                for (int i = 0; i < SIZE; i++) table[i] = -1;
                linearProbing(array, n, table);
                printf("\nHash Table (Linear Probing):\n");
                printLinear(table);
                break;
            }
            case 3: {
                int table[SIZE];
                for (int i = 0; i < SIZE; i++) table[i] = -1;
                quadraticProbing(array, n, table);
                printf("\nHash Table (Quadratic Probing):\n");
                printQuadratic(table);
                break;
            }
            case 4: {
                int table[SIZE_FOR_DOUBLE_HASH];
                for (int i = 0; i < SIZE_FOR_DOUBLE_HASH; i++) table[i] = -1;
                doubleHashing(array, n, table);
                printf("\nHash Table (Double Hashing):\n");
                printDoubleHash(table);
                break;
            }
            case 0:
                printf("\nExiting program.\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }
    } while (choice != 0);

    return 0;
}
