#include <stdio.h>
#include <stdlib.h>

// Node structure for heap
typedef struct Node {
    int data;
    struct Node *left, *right, *parent;
} Node;

// Queue node for level-order traversal
typedef struct QueueNode {
    Node *node;
    struct QueueNode *next;
} QueueNode;

// Queue structure
typedef struct {
    QueueNode *front, *rear;
} Queue;

// Queue functions
Queue *createQueue() {
    Queue *q = (Queue *)malloc(sizeof(Queue));
    q->front = q->rear = NULL;
    return q;
}

void enqueue(Queue *q, Node *node) {
    QueueNode *temp = (QueueNode *)malloc(sizeof(QueueNode));
    temp->node = node;
    temp->next = NULL;
    if (q->rear == NULL)
        q->front = q->rear = temp;
    else {
        q->rear->next = temp;
        q->rear = temp;
    }
}

Node *dequeue(Queue *q) {
    if (q->front == NULL)
        return NULL;
    QueueNode *temp = q->front;
    Node *node = temp->node;
    q->front = q->front->next;
    if (q->front == NULL)
        q->rear = NULL;
    free(temp);
    return node;
}

int isEmpty(Queue *q) {
    return q->front == NULL;
}

// Create a new heap node
Node *createNode(int data) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    newNode->left = newNode->right = newNode->parent = NULL;
    return newNode;
}

// Function to swap data of two nodes
void swap(Node *a, Node *b) {
    int temp = a->data;
    a->data = b->data;
    b->data = temp;
}

// Insert into Max Heap
void insert(Node **root, int data) {
    Node *newNode = createNode(data);

    // If heap is empty
    if (*root == NULL) {
        *root = newNode;
        return;
    }

    Queue *q = createQueue();
    enqueue(q, *root);

    while (!isEmpty(q)) {
        Node *temp = dequeue(q);

        if (temp->left == NULL) {
            temp->left = newNode;
            newNode->parent = temp;
            break;
        } else
            enqueue(q, temp->left);

        if (temp->right == NULL) {
            temp->right = newNode;
            newNode->parent = temp;
            break;
        } else
            enqueue(q, temp->right);
    }

    // Fix the Max Heap property (heapify up)
    Node *current = newNode;
    while (current->parent != NULL && current->data > current->parent->data) {
        swap(current, current->parent);
        current = current->parent;
    }

    free(q);
}

// Helper to find the last node (deepest rightmost)
Node *getLastNode(Node *root) {
    if (root == NULL)
        return NULL;

    Queue *q = createQueue();
    enqueue(q, root);
    Node *temp = NULL;

    while (!isEmpty(q))
        temp = dequeue(q), 
        (temp->left ? enqueue(q, temp->left) : 0),
        (temp->right ? enqueue(q, temp->right) : 0);

    free(q);
    return temp;
}

// Heapify down (restore max-heap after deletion)
void heapifyDown(Node *root) {
    if (root == NULL)
        return;

    Node *largest = root;

    if (root->left && root->left->data > largest->data)
        largest = root->left;
    if (root->right && root->right->data > largest->data)
        largest = root->right;

    if (largest != root) {
        swap(root, largest);
        heapifyDown(largest);
    }
}

// Delete root node (max element)
void deleteRoot(Node **root) {
    if (*root == NULL)
        return;

    Node *last = getLastNode(*root);

    // If only one node
    if (last == *root) {
        free(*root);
        *root = NULL;
        return;
    }

    // Replace root data with last node data
    (*root)->data = last->data;

    // Remove last node
    Node *parent = last->parent;
    if (parent->right == last)
        parent->right = NULL;
    else
        parent->left = NULL;

    free(last);

    // Restore max heap property
    heapifyDown(*root);
}

// Level order print (for debugging)
void printLevelOrder(Node *root) {
    if (root == NULL)
        return;

    Queue *q = createQueue();
    enqueue(q, root);
    while (!isEmpty(q)) {
        Node *temp = dequeue(q);
        printf("%d ", temp->data);
        if (temp->left)
            enqueue(q, temp->left);
        if (temp->right)
            enqueue(q, temp->right);
    }
    printf("\n");
}

int main() {
    Node *root = NULL;

    insert(&root, 10);
    insert(&root, 30);
    insert(&root, 20);
    insert(&root, 40);
    insert(&root, 35);

    printf("Max Heap (Level Order): ");
    printLevelOrder(root);

    deleteRoot(&root);
    printf("After Deleting Root: ");
    printLevelOrder(root);

    return 0;
}
