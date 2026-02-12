#include <stdio.h>
#include <stdlib.h>

void swap(int *a, int *b){
    int temp = *a;
    *a = *b;
    *b = temp;
}
void bubbleSort(int *arr, int n){
    for (int i = 0; i < n-1; i++)
    {
        int flag = 0;
        for (int j = 0; j < n-i-1; j++)
        {
            if (arr[j]>arr[j+1])
            {
                swap(&arr[j],&arr[j+1]);
                flag = 1;
            }
            
        }
        if(!flag) break;
    }
    
}
int main(int argc, char *argv[])
{
    if (argc<2)
    {
        printf("Please provide the number of elements followed by the elements themselves.\n");
        return 1;
    }
    FILE *fp = fopen("B_sort.txt","r");
    if (!fp)
    {
        printf("Error opening file\n");
    }
    int n;
    fscanf(fp,"%d", &n);
    int *arr = (int*)malloc(n*sizeof(int));
    for (int i = 0; i < n; i++)
    {
        fscanf(fp,"%d", &arr[i]);
    }
    fclose(fp);
    bubbleSort(arr,n);
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    
    
    return 0;
}