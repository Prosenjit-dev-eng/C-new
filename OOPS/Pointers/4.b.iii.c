#include <stdio.h>
#include <stdlib.h>
// one malloc statement
void getdim(int *rows,int  *cols){
    printf("Enter number of rows and columns: ");
    scanf("%d %d", rows, cols);
}
int **allocate2D(int rows, int cols){
    
    int **arr = (int**)malloc(rows * sizeof(int *)+rows * cols * sizeof(int));
    for (int i = 0; i < rows; i++)
    {
        arr[i] = (int *)(arr+rows)+i*cols;
    }
    return arr;
}
void accept2D(int **arr,int rows, int cols){

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            scanf("%d", (*(arr + i) + j));
        }
    }
}
void print2D(int **arr, int rows, int cols){
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            printf("%d ", *(*(arr + i) + j));
        }
        printf("\n");
    }
}
int main()
{
    int rows, cols;
    getdim(&rows,&cols);

    int **arr = allocate2D(rows,cols);

    accept2D(arr,rows,cols);
    print2D(arr,rows,cols);
    
    free(arr);
    return 0;
}