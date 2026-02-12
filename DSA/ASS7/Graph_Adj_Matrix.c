#include <stdio.h>
#include <stdlib.h>
// Undirected unweighted graph
int main()
{
    printf("Enter no of pairs(edges): ");
    int n;
    scanf("%d", &n);
    printf("No of coordinates: \n");

    int **pairs = (int**)malloc(n*sizeof(int*));
    for (int i = 0; i < n; i++)
    {
        pairs[i] = (int*)malloc(2*sizeof(int));
    }
        // Read the number of vertices
    int v;
    printf("Enter number of vertices: ");
    scanf("%d", &v);
    
    int **adjMatrix = (int**)malloc((v+1)*sizeof(int*));
    for (int i = 0; i < v+1; i++)
    {
        adjMatrix[i] = (int*)malloc((v+1)*sizeof(int));
        for (int j = 0; j < v+1; j++)
        {
            adjMatrix[i][j] = 0;
        }
        
    }
    
    printf("Enter each edge (u v):\n");

    for (int i = 0; i < n; i++)
    {
        scanf("%d %d",&pairs[i][0],&pairs[i][1]);
    }
    
    for (int i = 0; i < n; i++)
    {
        int u = pairs[i][0];
        int w = pairs[i][1];
        adjMatrix[u][w] = 1;
        adjMatrix[w][u] = 1;
    }
    printf("\nAdjacency Matrix:\n");
    for (int i = 1; i <= v; i++)
    {
        for (int j = 1; j <= v; j++)
        {
            printf("%d ",adjMatrix[i][j]);
        }
        printf("\n");
        
    }
    for (int i = 0; i < n; i++)
    {
        free(pairs[i]);

    }
    free(pairs);
    
    for (int i = 0; i < v+1; i++)
    {
        free(adjMatrix[i]);

    }
    free(adjMatrix);
    

    return 0;
}