#include <stdio.h>
#define MAX 100

typedef struct Term{
    int row, col, val;
} Term;

void fastTranspose(Term a[], Term b[]) {
    int rowTerms[MAX], startingPos[MAX];
    int i, j, numCols = a[0].col, numTerms = a[0].val;

    b[0].row = a[0].col;
    b[0].col = a[0].row;
    b[0].val = numTerms;

    if (numTerms > 0) {
        // Step 1: Initialize rowTerms[]
        for (i = 0; i < numCols; i++)
            rowTerms[i] = 0;

        // Step 2: Count how many terms in each column of a[]
        for (i = 1; i <= numTerms; i++)
            rowTerms[a[i].col]++;

        // Step 3: Find starting positions for each col in b[]
        startingPos[0] = 1;
        for (i = 1; i < numCols; i++)
            startingPos[i] = startingPos[i - 1] + rowTerms[i - 1];

        // Step 4: Place elements directly in b[]
        for (i = 1; i <= numTerms; i++) {
            j = startingPos[a[i].col]++;
            b[j].row = a[i].col;
            b[j].col = a[i].row;
            b[j].val = a[i].val;
        }
    }
}

int main() {
    Term a[MAX], b[MAX];

    // Example input matrix B (6x5 with 6 non-zeros)
    a[0].row = 6; a[0].col = 5; a[0].val = 6;

    a[1].row = 0; a[1].col = 0; a[1].val = 10;
    a[2].row = 2; a[2].col = 1; a[2].val = 6;
    a[3].row = 2; a[3].col = 3; a[3].val = 2;
    a[4].row = 3; a[4].col = 4; a[4].val = -8;
    a[5].row = 4; a[5].col = 1; a[5].val = -7;
    a[6].row = 5; a[6].col = 4; a[6].val = 5;

    fastTranspose(a, b);

    printf("Row Col Val\n");
    for (int i = 0; i <= b[0].val; i++) {
        printf("%d   %d   %d\n", b[i].row, b[i].col, b[i].val);
    }
    return 0;
}
