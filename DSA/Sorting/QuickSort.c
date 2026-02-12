#include <stdio.h>
#include<stdlib.h>
void swap(int *a, int *b){
    int temp = *a;
    *a = *b;
    *b = temp;
}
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
int findPivot(int *t){
    insertionSort(t,3);
    return t[1];
}
int partition(int *arr, int first, int last){
    int s = first;
    int e = last;
    int mid = (first+last)/2;
    int t[] = {arr[s],arr[e],arr[mid]}; 
    int pivot = findPivot(t);
    while (s<e)
    {
        while (arr[s]<=pivot)
        {
            s++;
        }
        while (arr[e]>pivot)
        {
            e--;
        }    
        if(s<e) swap(&arr[s],&arr[e]);    
    }
    swap(&arr[first],&arr[e]);
    return e;
    
}
void quickSort(int *arr, int n){
    int first = 0;
    int last = n - 1;
    if (first>=last)
    {
        return;
    }
    int pi = partition(arr, first, last);
    partition(arr, first, pi-1);
    partition(arr, pi+1, last);

    
}
int main()
{
    int arr[] = {10,15,1,2,9,11,16};
    int n = 7;
    quickSort(arr,n);
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    
    return 0;
}