#include <stdio.h>
#include<stdlib.h>
typedef struct queue
{
    int size;
    int r;
    int f;
    int *arr;
}Queue;

int isEmpty(Queue*q){
    return (q->f == q->r);
}
int isFull(Queue*q){
    return (q->r == (q->size-1));
}
void enqueue(Queue*q, int val){
    if(isFull(q)) return;
    else
    {
        q->r++;
        q->arr[q->r] = val;
    }
}
int deque(Queue*q){
    int a = -1;
    if(isEmpty(q)) return -1;
    else
    {
        q->f++;
        a = q->arr[q->f];
    }
    return a;
    
}
int main()
{
    Queue q;
    q.size = 400;
    q.f = q.r = 0;
    q.arr = (int *)malloc(q.size*sizeof(int));
    // In bfs, we use adjMatrix
    int i = 0;
    int visited[7] = {0,0,0,0,0,0,0};//7 nodes
    int adjMatrix[7][7] = {
        {0,1,1,1,0,0,0},
        {1,0,1,0,0,0,0},
        {1,1,0,1,1,0,0},
        {1,0,1,0,1,0,0},
        {0,0,1,1,0,1,1},
        {0,0,0,0,1,0,0},
        {0,0,0,0,1,0,0}
    };
    printf("%d ",i);
    visited[i] = 1;
    enqueue(&q,i);// Enqueue i for exploration
    while (!isEmpty(&q))
    {
        int u = deque(&q);
        for (int j = 0; j < 7; j++)
        {
            if(adjMatrix[u][j] == 1 && visited[j] == 0){
                printf("%d ",j);
                visited[j] = 1;
                enqueue(&q,j);

            }
        }
        
    }
    
    return 0;
}