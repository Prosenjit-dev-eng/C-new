#include <stdio.h>
#include <stdlib.h>

// Convert matrix -> compact
int **compact(int **matrix, int rows, int cols, int *outRows) {
    int count = 0;

    // Count non-zeros
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (matrix[i][j] != 0)
                count++;
        }
    }

    // Allocate (count + 1) rows, 3 columns
    int **sparse = (int **)malloc((count + 1) * sizeof(int *));
    for (int i = 0; i < count + 1; i++) {
        sparse[i] = (int *)malloc(3 * sizeof(int));
    }

    // Fill metadata row
    sparse[0][0] = rows;
    sparse[0][1] = cols;
    sparse[0][2] = count;

    // Fill sparse representation
    int k = 1;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (matrix[i][j] != 0) {
                sparse[k][0] = i;
                sparse[k][1] = j;
                sparse[k][2] = matrix[i][j];
                k++;
            }
        }
    }

    *outRows = count + 1; // total rows in sparse
    return sparse;
}

// Print compact matrix
void printSparse(int **sparse, int rows) {
    printf("Row Col Val\n");
    for (int i = 0; i < rows; i++) {
        printf("%d   %d   %d\n", sparse[i][0], sparse[i][1], sparse[i][2]);
    }
}

int main() {
    int **matrix;
    int rows, cols;
    scanf("%d %d", &rows, &cols);

    // Allocate normal matrix
    matrix = (int **)malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++) {
        matrix[i] = (int *)malloc(cols * sizeof(int));
    }

    // Read elements
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            scanf("%d", &matrix[i][j]);
        }
    }

    // Convert to compact
    int sparseRows;
    int **sparse = compact(matrix, rows, cols, &sparseRows);

    // Print compact matrix
    printSparse(sparse, sparseRows);

    return 0;
}
