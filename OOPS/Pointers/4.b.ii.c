// 3. Implement a two dimensional array of integers using a) array of pointers b) pointer to pointer (with two
// malloc statements and again with one malloc statement, c) pointer to an array. Accept the value for the
// elements and print those.

#include <stdio.h>
#include <stdlib.h>

void allocate2D(int *arr[], int rows, int cols) {
    for (int i = 0; i < rows; i++)
        arr[i] = malloc(cols * sizeof(int));
}

void accept2D(int *arr[], int rows, int cols) {
    printf("Enter %d x %d elements:\n", rows, cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            scanf("%d", &arr[i][j]);
}

void print2D(int *arr[], int rows, int cols) {
    printf("Matrix:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            printf("%d ", arr[i][j]);
        printf("\n");
    }
}

void free2D(int *arr[], int rows) {
    for (int i = 0; i < rows; i++)
        free(arr[i]);
}

int main() {
    int *arr[3];   // fixed: 3 row pointers
    int rows , cols;
    printf("Enter the rows & columns:\n");
    scanf("%d %d",&rows,&cols);

    allocate2D(arr, rows, cols);
    accept2D(arr, rows, cols);
    print2D(arr, rows, cols);
    free2D(arr, rows);

    return 0;
}

// int *arr[rows]; is a VLA (Variable Length Array) of pointers, which is allocated on the stack.

// In C, you cannot return a local array from a function (it disappears after the function ends).

// That’s why this form (int *arr[rows];) usually stays in main().