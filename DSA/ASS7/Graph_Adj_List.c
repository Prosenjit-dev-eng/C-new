#include <stdio.h>
#include <stdlib.h>
#define maxNode 4

typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

Node* createNode(int v) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->vertex = v;
    new_node->next = NULL;
    return new_node;
}

typedef struct List {
    Node* head;
} List;

void addNode(List **adjList, int s, int d) {
    Node* newNode = createNode(d);
    if (adjList[s]->head == NULL) {
        adjList[s]->head = newNode;
    } else {
        Node* temp = adjList[s]->head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
}

void printGraph(List **adjList) {
    for (int i = 0; i < maxNode; i++) {
        Node* temp = adjList[i]->head;
        printf("Adjacency list of vertex %d: ", i);
        while (temp) {
            printf("%d -> ", temp->vertex);
            temp = temp->next;
        }
        printf("NULL\n");
    }
}

int main() {
    List** adjList = (List**)malloc(maxNode * sizeof(List*));
    for (int i = 0; i < maxNode; i++) {
        adjList[i] = (List*)malloc(sizeof(List));
        adjList[i]->head = NULL;
    }

    addNode(adjList, 0, 1);
    addNode(adjList, 0, 2);
    addNode(adjList, 1, 2);
    addNode(adjList, 2, 3);

    printGraph(adjList);

    // free memory
    for (int i = 0; i < maxNode; i++) {
        Node* temp = adjList[i]->head;
        while (temp) {
            Node* toFree = temp;
            temp = temp->next;
            free(toFree);
        }
        free(adjList[i]);
    }
    free(adjList);

    return 0;
}
