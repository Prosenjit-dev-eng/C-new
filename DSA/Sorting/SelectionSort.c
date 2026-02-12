#include <stdio.h>
#include <stdlib.h>
void swap(int *a, int *b){
    int temp = *a;
    *a = *b;
    *b = temp;
}
void selectionSort(int *arr, int n){
    for (int i = 0; i < n-1; i++)
    {
        int min_idx = i;
        for (int j = i+1; j < n; j++)
        {
            if (arr[j]<arr[min_idx])
            {
                min_idx = j;
            }
            
        }
        if (min_idx!=i)
        {
            swap(&arr[i],&arr[min_idx]);
        }
        
        
    }
    
}
int main(int argc, char* argv[])
{
    if(argc<2){
        printf("Please provide the number of elements followed by the elements themselves.\n");
        return 1;
    }
    FILE *fp = fopen("input.txt","r");
    if (fp == NULL)
    {
        printf("Error opening file.\n");
        return 1;
    }
    int n;
    fscanf(fp, "%d", &n);
    int *arr = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++)
    {
        fscanf(fp, "%d", &arr[i]);
    }
    fclose(fp);
    selectionSort(arr, n);
    printf("Sorted array: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    free(arr);
    return 0;
}