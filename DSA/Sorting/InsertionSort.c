#include <stdio.h>
#include <stdlib.h>
void insertionSort(int *arr, int n){
    for (int i = 1; i < n; i++)
    {
        int curr = arr[i];
        int j = i - 1;
        while (j>=0 && curr<arr[j])
        {
            arr[j+1] = arr[j];// Right shift
            j--;
        }
       arr[j+1] = curr;
    }
    
}
int main(int argc, char*argv[])
{
    if (argc<2)
    {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE*fp = fopen(argv[1],"r");
    if(!fp){
        printf("File can't be opened\n");
        return 1;
    } 
    int n;
    fscanf(fp,"%d",&n);
    int *arr = (int*)malloc(n*sizeof(int));
    for (int i = 0; i < n; i++)
    {
        fscanf(fp,"%d",&arr[i]);
        
    }
    fclose(fp);
    insertionSort(arr,n);
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    
    free(arr);
    return 0;
}