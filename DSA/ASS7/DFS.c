#include <stdio.h>
#include<stdlib.h>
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
void DFS(int i){
    int j;
    printf("%d ",i);
    visited[i] = 1;
    for (int j = 0; j < 7; j++)
    {
        if (adjMatrix[i][j] == 1 && !visited[j])
        {
            DFS(j);
        }
        
    }
    
}
int main()
{

    // In dfs, we use adjLists
    int i = 0;
    DFS(i);

    
    return 0;
}