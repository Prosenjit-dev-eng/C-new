#include <stdio.h>
#include <stdlib.h>

typedef struct Term {
    int row, col, value;
} Term;

// Function to convert a dense matrix to compact form
Term *compactMatrix(int **arr, int rows, int cols) {
    int cnt = 0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (arr[i][j] != 0) cnt++;

    Term *array = (Term *)malloc((cnt + 1) * sizeof(Term));
    array[0].row = rows;
    array[0].col = cols;
    array[0].value = cnt;

    int k = 1;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (arr[i][j] != 0) {
                array[k].row = i;
                array[k].col = j;
                array[k].value = arr[i][j];
                k++;
            }

    return array;
}

// Addition of two compact matrices
Term *addition(Term *comp1, Term *comp2) {
    if (comp1[0].row != comp2[0].row || comp1[0].col != comp2[0].col) {
        printf("Addition can't be done: dimensions mismatch\n");
        return NULL;
    }

    int size1 = comp1[0].value;
    int size2 = comp2[0].value;
    int i = 1, j = 1, k = 1, cnt = 0;

    Term *res = (Term *)malloc((size1 + size2 + 1) * sizeof(Term));

    while (i <= size1 && j <= size2) {
        if (comp1[i].row == comp2[j].row && comp1[i].col == comp2[j].col) {
            int sum = comp1[i].value + comp2[j].value;
            if (sum != 0) {
                res[k].row = comp1[i].row;
                res[k].col = comp1[i].col;
                res[k].value = sum;
                k++;
                cnt++;
            }
            i++;
            j++;
        } else if ((comp1[i].row < comp2[j].row) ||(comp1[i].row == comp2[j].row && comp1[i].col < comp2[j].col)) {
            res[k++] = comp1[i++];
            cnt++;
        } else {
            res[k++] = comp2[j++];
            cnt++;
        }
    }

    while (i <= size1) {
        res[k++] = comp1[i++];
        cnt++;
    }
    while (j <= size2) {
        res[k++] = comp2[j++];
        cnt++;
    }

    res[0].row = comp1[0].row;
    res[0].col = comp1[0].col;
    res[0].value = cnt;

    return res;
}

// Multiplication of two compact matrices
Term *multiplication(Term *comp1, Term *comp2) {
    if (comp1[0].col != comp2[0].row) {
        printf("Multiplication can't be done: dimensions mismatch\n");
        return NULL;
    }

    int rows = comp1[0].row;
    int cols = comp2[0].col;

    int **temp = (int **)malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++) {
        temp[i] = (int *)malloc(cols*sizeof(int));
    }

    for (int i = 1; i <= comp1[0].value; i++)
        for (int j = 1; j <= comp2[0].value; j++)
            if (comp1[i].col == comp2[j].row)
                temp[comp1[i].row][comp2[j].col] += comp1[i].value * comp2[j].value;

    Term *res = compactMatrix(temp, rows, cols);

    for (int i = 0; i < rows; i++) free(temp[i]);
    free(temp);

    return res;
}

// Print a compact matrix
void printComp(Term *comp) {
    printf("ROW\tCOLUMN\tVALUE\n");
    for (int i = 1; i <= comp[0].value; i++)
        printf("%d\t%d\t%d\n", comp[i].row, comp[i].col, comp[i].value);
    printf("\n");
}

// Function to read matrix from file
int **readMatrixFromFile(const char *filename, int *rows, int *cols) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Cannot open file %s\n", filename);
        return NULL;
    }

    fscanf(fp, "%d %d", rows, cols); // first line: rows cols

    int **arr = (int **)malloc(*rows * sizeof(int *));
    for (int i = 0; i < *rows; i++) {
        arr[i] = (int *)malloc(*cols * sizeof(int));
        for (int j = 0; j < *cols; j++)
            fscanf(fp, "%d", &arr[i][j]);
    }

    fclose(fp);
    return arr;
}

int main() {
    int rows1, cols1, rows2, cols2;

    // Read first matrix
    int **mat1 = readMatrixFromFile("matrix1.txt", &rows1, &cols1);
    if (!mat1) return 1;
    Term *comp1 = compactMatrix(mat1, rows1, cols1);

    // Free dense matrix after compacting
    for (int i = 0; i < rows1; i++) free(mat1[i]);
    free(mat1);

    // Read second matrix
    int **mat2 = readMatrixFromFile("matrix2.txt", &rows2, &cols2);
    if (!mat2) return 1;
    Term *comp2 = compactMatrix(mat2, rows2, cols2);

    for (int i = 0; i < rows2; i++) free(mat2[i]);
    free(mat2);

    // Print compact forms
    printf("Compact form of Matrix 1:\n");
    printComp(comp1);
    printf("Compact form of Matrix 2:\n");
    printComp(comp2);

    // Addition
    Term *sum = addition(comp1, comp2);
    if (sum) {
        printf("Addition Result:\n");
        printComp(sum);
        free(sum);
    }

    // Multiplication
    Term *prod = multiplication(comp1, comp2);
    if (prod) {
        printf("Multiplication Result:\n");
        printComp(prod);
        free(prod);
    }

    free(comp1);
    free(comp2);

    return 0;
}
