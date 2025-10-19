#include <stdio.h>
#include<stdlib.h>
typedef struct Term
{
    int row,col,value; 
}Term;

// rows,cols->sparse matrixs'
Term *compactMatrix(int (*arr)[4], int rows, int cols){
    int cnt = 0;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (arr[i][j] != 0)
            {
                cnt++;
            }
            
        }
        
    }

    // bcz we need cnt amount of rows
    Term *array = (Term*)malloc((cnt+1)*sizeof(Term));
    array[0].row = rows;
    array[0].col = cols;
    array[0].value = cnt;
    int k = 1;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (arr[i][j] != 0)
            {
                array[k].row = i;
                array[k].col = j;
                array[k].value = arr[i][j];
                k++;
            }
            
            
        }
        
    }
    return array;
}

Term *addition(Term *comp1, Term*comp2,int size1, int size2){
    if (comp1[0].row != comp2[0].row || comp1[0].col != comp2[0].col)
    {
        printf("The addition can't be done\n");
        return NULL;
    }
    int i = 1, j = 1,k = 1,cnt = 0;
    Term *res = (Term*)malloc((size1+size2)*sizeof(Term));

    while (i<=size1 && j<=size2)
    {
        // Check if the row & col are same for a value
        if (comp1[i].row == comp2[j].row && comp1[i].col == comp2[j].col)
        {
            int sum = comp1[i].value+comp2[j].value;
            if(sum != 0){
                res[k].row = comp1[i].row;
                res[k].col = comp2[i].col;
                res[k].value = sum;

                k++;
                cnt++;
            }
            i++;
            j++;
        }
        // the row of small one is greater than another
        else if ((comp1[i].row < comp2[j].row) || ((comp1[i].row == comp2[j].row) && (comp1[i].col < comp2[j].col)))
        {
            res[k++] = comp1[i++];
        }
        
        else{
            res[k++] = comp2[j++];
        }
    }
    // The rest part
    while (i <= size1)
    {
            res[k++] = comp1[i++];
        
    }
    
    while (j <= size2)
    {
            res[k++] = comp2[j++];
    }
    res[0].row = comp1[0].row;
    res[0].col = comp1[0].col;
    res[0].value = cnt;

    return res;

}

Term *multiplication(Term *comp1, Term *comp2) {
    if (comp1[0].col != comp2[0].row) {
        printf("The multiplication can't be done\n");
        return NULL;
    }

    int rows = comp1[0].row;
    int cols = comp2[0].col;

    // Temporary full result matrix
    int **temp = (int**)malloc(rows * sizeof(int*));
    for (int i = 0; i < rows; i++) {
        temp[i] = (int*)malloc(cols*sizeof(int));
    }

    // Multiply
    for (int i = 1; i <= comp1[0].value; i++) {
        for (int j = 1; j <= comp2[0].value; j++) {
            if (comp1[i].col == comp2[j].row) {
                int r = comp1[i].row;
                int c = comp2[j].col;
                temp[r][c] += comp1[i].value * comp2[j].value;
            }
        }
    }

    // Convert back to compact form
    Term *res = compactMatrix((int (*)[4])temp, rows, cols);

    // Free temp
    for (int i = 0; i < rows; i++) free(temp[i]);
    free(temp);

    return res;
}

void printComp(Term *comp){
    printf("ROW\tCOLUMN\tVALUES\n");
    for (int i = 0; i <= comp[0].value; i++)
    {
        printf("%d\t%d\t%d\n",comp[i].row,comp[i].col,comp[i].value);
    }
}

int main()
{
    int sparse[3][4] = {
        {0, 0, 3, 0},
        {0, 0, 0, 0},
        {5, 0, 0, 9}
    };

    Term *comp1 = compactMatrix(sparse,3,4);
    printComp(comp1);
    printf("\n");
    Term *comp2 = compactMatrix(sparse,3,4);
    printComp(comp2);
    printf("\n");

    
    Term *res = addition(comp1,comp2,comp1[0].value,comp2[0].value);
    printComp(res);
    printf("\n");
    
    Term *prod = multiplication(comp1, comp2);
    if (prod != NULL) {
    printf("Multiplication Result:\n");
    printComp(prod);
    }

    return 0;
}