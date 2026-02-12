#include <stdio.h>
void merge(int *arr, int l, int mid, int r){
    int an = mid-l+1;
    int bn = r-mid;
    int a[an], b[bn];
    // Left half
    for (int i = 0; i < an; i++)
    {
        a[i] = arr[l+i];
    }
    // Right half
    for (int j = 0; j < bn; j++)
    {
        b[j] = arr[mid+1+j];
    }
    int i = 0, j = 0, k = l;
    while (i<an && j <bn)
    {
        if (a[i]<b[j])
        {
            arr[k++] = a[i++];
        }
        if (a[i]>b[j])
        {
            arr[k++] = b[j++];
        }
    }
    while (i<an)
    {
            arr[k++] = a[i++];
        
    }
    while (j<bn)
    {
        arr[k++] = b[j++];
    }
    

}
void mergeSort(int *arr, int l, int r){
    if(l>=r) return;
    int mid = (l+r)/2;
    mergeSort(arr,l,mid);
    mergeSort(arr,mid+1,r);
    merge(arr,l,mid,r);
}
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main(int argc, char *argv[])
{
    if (argc!=2)
    {
        printf("Usage: %s <input_file>\n",argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp)
    {
        printf("Error opening file\n");
        return 1;
    }
    int arr[100], n = 0;
    while (fscanf(fp, "%d", &arr[n])==1)
    {
        n++;
    }
    fclose(fp);

    printf("Original array: \n");
    
    printArray(arr,n);
    mergeSort(arr, 0, n-1);
    printf("Sorted array: \n");
    printArray(arr, n);
    return 0;
}