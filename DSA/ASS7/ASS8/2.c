
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

// ==============================================
// (a) PRIORITY QUEUE USING LINKED LIST
// ==============================================
typedef struct Node
{
    int data;
    int priority;
    struct Node *next;
} Node;

Node *front = NULL; // front node (highest priority)
int compLinked = 0; // comparison counter

// Create new node
Node *createNode(int data, int priority)
{
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    newNode->priority = priority;
    newNode->next = NULL;
    return newNode;
}

// Insert into priority queue (sorted by priority)
void insertLinked(int data, int priority)
{
    Node *newNode = createNode(data, priority);
    if (front == NULL || front->priority < priority)
    {
        compLinked++;
        newNode->next = front;
        front = newNode;
    }
    else
    {
        Node *temp = front;
        while (temp->next != NULL && temp->next->priority >= priority)
        {
            compLinked++;
            temp = temp->next;
        }
        newNode->next = temp->next;
        temp->next = newNode;
    }
}

// Delete highest priority
void deleteLinked()
{
    if (front == NULL)
    {
        printf("Queue Underflow\n");
        return;
    }
    Node *temp = front;
    front = front->next;
    printf("Deleted element: %d (priority %d)\n", temp->data, temp->priority);
    free(temp);
}

// Peek highest priority
void peekLinked()
{
    if (front == NULL)
        printf("Queue is empty\n");
    else
        printf("Highest Priority Element: %d (priority %d)\n", front->data, front->priority);
}

// Display Linked List Queue
void displayLinked()
{
    Node *temp = front;
    printf("Priority Queue (Linked List): ");
    while (temp != NULL)
    {
        printf("[%d, p=%d] -> ", temp->data, temp->priority);
        temp = temp->next;
    }
    printf("NULL\n");
}

// ==============================================
// (b) PRIORITY QUEUE USING BINARY HEAP
// ==============================================
int heap[MAX];
int priorities[MAX];
int size = 0;
int compHeap = 0;

// Swap utility
void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Insert element in heap
void insertHeap(int data, int priority)
{
    size++;
    heap[size] = data;
    priorities[size] = priority;

    int i = size;
    while (i > 1 && priorities[i / 2] < priorities[i])
    {
        compHeap++;
        swap(&heap[i / 2], &heap[i]);
        swap(&priorities[i / 2], &priorities[i]);
        i /= 2;
    }
}

// Delete (extract max)
void deleteHeap()
{
    if (size == 0)
    {
        printf("Heap is empty\n");
        return;
    }
    printf("Deleted element: %d (priority %d)\n", heap[1], priorities[1]);
    heap[1] = heap[size];
    priorities[1] = priorities[size];
    size--;

    int i = 1;
    while (1)
    {
        int largest = i;
        int left = 2 * i;
        int right = 2 * i + 1;

        if (left <= size)
        {
            compHeap++;
            if (priorities[left] > priorities[largest])
                largest = left;
        }
        if (right <= size)
        {
            compHeap++;
            if (priorities[right] > priorities[largest])
                largest = right;
        }

        if (largest != i)
        {
            swap(&heap[i], &heap[largest]);
            swap(&priorities[i], &priorities[largest]);
            i = largest;
        }
        else
            break;
    }
}

// Peek top element
void peekHeap()
{
    if (size == 0)
        printf("Heap is empty\n");
    else
        printf("Highest Priority Element: %d (priority %d)\n", heap[1], priorities[1]);
}

// Display heap
void displayHeap()
{
    printf("Priority Queue (Heap): ");
    for (int i = 1; i <= size; i++)
        printf("[%d, p=%d] ", heap[i], priorities[i]);
    printf("\n");
}

int main()
{
    int choice, data, priority;
    do
    {
        printf("\n=============================\n");
        printf(" PRIORITY QUEUE MENU \n");
        printf("=============================\n");
        printf("1. Insert (Linked List)\n");
        printf("2. Delete (Linked List)\n");
        printf("3. Peek (Linked List)\n");
        printf("4. Display (Linked List)\n");
        printf("5. Insert (Binary Heap)\n");
        printf("6. Delete (Binary Heap)\n");
        printf("7. Peek (Binary Heap)\n");
        printf("8. Display (Binary Heap)\n");
        printf("9. Show Comparisons\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Enter value and priority: ");
            scanf("%d%d", &data, &priority);
            insertLinked(data, priority);
            break;
        case 2:
            deleteLinked();
            break;
        case 3:
            peekLinked();
            break;
        case 4:
            displayLinked();
            break;
        case 5:
            printf("Enter value and priority: ");
            scanf("%d%d", &data, &priority);
            insertHeap(data, priority);
            break;
        case 6:
            deleteHeap();
            break;
        case 7:
            peekHeap();
            break;
        case 8:
            displayHeap();
            break;
        case 9:
            printf("Comparisons (Linked List): %d\n", compLinked);
            printf("Comparisons (Binary Heap): %d\n", compHeap);
            break;
        case 0:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid choice!\n");
        }
    } while (choice != 0);
    return 0;
}
