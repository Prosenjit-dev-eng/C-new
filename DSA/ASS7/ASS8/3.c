#include <stdio.h>
#include <stdlib.h>

#define MAX 100
// ------------------- GRAPH STRUCTURES --------------------

typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

typedef struct Graph {
    int v;
    Node* adjList[MAX];
} Graph;

// ------------------- QUEUE FOR BFS -----------------------

typedef struct Queue {
    int arr[MAX];
    int front, rear;
} Queue;

void initQueue(Queue* q) {
    q->front = q->rear = -1;
}

int isEmpty(Queue* q) {
    return q->front == -1;
}

void enqueue(Queue* q, int x) {
    if (q->rear == MAX-1) return;
    if (q->front == -1) q->front = 0;
    q->arr[++q->rear] = x;
}

int dequeue(Queue* q) {
    if (isEmpty(q)) return -1;
    int x = q->arr[q->front];
    if (q->front == q->rear) q->front = q->rear = -1;
    else q->front++;
    return x;
}

// ------------------- GRAPH FUNCTIONS ---------------------

Graph* createGraph(int v) {
    Graph* g = (Graph*)malloc(sizeof(Graph));
    g->v = v;

    for (int i = 0; i < v; i++)
        g->adjList[i] = NULL;

    return g;
}

void addEdge(Graph* g, int src, int dest) {
    // Add src -> dest
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->vertex = dest;
    newNode->next = g->adjList[src];
    g->adjList[src] = newNode;

    // Add dest -> src (undirected)
    newNode = (Node*)malloc(sizeof(Node));
    newNode->vertex = src;
    newNode->next = g->adjList[dest];
    g->adjList[dest] = newNode;
}

// ----------------------------------------------------------
// (i) CONNECTED – Check if there is a path between u and v
// ----------------------------------------------------------

int Connected(Graph* g, int u, int v) {
    int visited[MAX] = {0};
    Queue q;
    initQueue(&q);

    visited[u] = 1;
    enqueue(&q, u);

    while (!isEmpty(&q)) {
        int curr = dequeue(&q);

        if (curr == v)
            return 1;   // Found path

        Node* temp = g->adjList[curr];
        while (temp) {
            if (!visited[temp->vertex]) {
                visited[temp->vertex] = 1;
                enqueue(&q, temp->vertex);
            }
            temp = temp->next;
        }
    }
    return 0;
}

// ----------------------------------------------------------
// (ii) BFS – shortest path tree (distance + parent)
// ----------------------------------------------------------

void bfs(Graph* g, int start, int dist[], int parent[]) {
    int visited[MAX] = {0};
    Queue q;
    initQueue(&q);

    for (int i = 0; i < g->v; i++) {
        dist[i] = -1;
        parent[i] = -1;
    }

    visited[start] = 1;
    dist[start] = 0;

    enqueue(&q, start);

    while (!isEmpty(&q)) {
        int u = dequeue(&q);

        Node* temp = g->adjList[u];
        while (temp) {
            int v = temp->vertex;

            if (!visited[v]) {
                visited[v] = 1;
                dist[v] = dist[u] + 1;  // edges count
                parent[v] = u;
                enqueue(&q, v);
            }
            temp = temp->next;
        }
    }
}


int distance(Graph* g, int v1, int v2) {
    int dist[MAX], parent[MAX];
    bfs(g, v1, dist, parent);

    return dist[v2];   // returns -1 if unreachable
}

// ----------------------------------------------------------
// (iv) DFS – Depth + Parent (not shortest path)
// ----------------------------------------------------------

void dfsUtil(Graph* g, int u, int visited[], int depth[], int parent[], int currentDepth) {
    visited[u] = 1;
    depth[u] = currentDepth;

    Node* temp = g->adjList[u];
    while (temp) {
        int v = temp->vertex;
        if (!visited[v]) {
            parent[v] = u;
            dfsUtil(g, v, visited, depth, parent, currentDepth + 1);
        }
        temp = temp->next;
    }
}

void dfs(Graph* g, int start, int depth[], int parent[]) {
    int visited[MAX] = {0};

    for (int i = 0; i < g->v; i++) {
        depth[i] = -1;
        parent[i] = -1;
    }

    dfsUtil(g, start, visited, depth, parent, 0);
}


int main() {
    Graph* g = createGraph(6);

    addEdge(g,0,1);
    addEdge(g,1,2);
    addEdge(g,2,3);
    addEdge(g,3,4);
    addEdge(g,4,5);

    printf("Connected(0,5) = %d\n", Connected(g,0,5));
    printf("Connected(0,3) = %d\n", Connected(g,0,3));

    int dist[MAX], parent[MAX];
    bfs(g,0,dist,parent);

    printf("\nBFS distances from 0:\n");
    for (int i=0;i<6;i++)
        printf("To %d = %d  (parent=%d)\n", i, dist[i], parent[i]);

    printf("\nDistance(0,4) = %d\n", distance(g,0,4));

    int depth[MAX], par[MAX];
    dfs(g,0,depth,par);

    printf("\nDFS depth from 0:\n");
    for(int i=0;i<6;i++)
        printf("Vertex %d: depth=%d, parent=%d\n", i, depth[i], par[i]);

    return 0;
}