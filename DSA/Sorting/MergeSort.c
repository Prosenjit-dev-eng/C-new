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
int main()
{
    int arr[] = {9,2,6,4,7,3,8,1};
    mergeSort(arr,0,7);
    for (int i = 0; i < 8; i++)
    {
        printf("%d ", arr[i]);
    }
    
    return 0;
}