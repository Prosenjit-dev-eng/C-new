#include <stdio.h>
#include <stdlib.h>

// Swap function
void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Bubble Sort
void bubbleSort(int arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int flag = 0;
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                swap(&arr[j], &arr[j + 1]);
                flag = 1;
            }
        }
        if (flag == 0)
            break;
    }
}

// Sequential Search
int sequential_search(int arr[], int size, int x, int *cnt)
{
    for (int i = 0; i < size; i++)
    {
        (*cnt)++; // count comparison
        if (arr[i] == x)
        {
            return i; // return index
        }
    }
    return -1; // not found
}

// Binary Search
int binarySearch(int arr[], int size, int x, int *cnt)
{
    bubbleSort(arr, size); // must sort before binary search

    int l = 0, h = size - 1;

    while (l <= h)
    {
        int mid = l + (h - l) / 2;

        (*cnt)++; // comparison for equality
        if (arr[mid] == x)
            return mid;

        (*cnt)++; // comparison for > or <
        if (arr[mid] > x)
            h = mid - 1;
        else
            l = mid + 1;
    }
    return -1; // not found
}

int main()
{

    int arr1[] = {55, 66, 78, 25, 69, 87, 111, 223, 89, 101};
    int size = sizeof(arr1) / sizeof(arr1[0]);
    int key = 111;

    int cnt1 = 0, cnt2 = 0;

    printf("Sequential search index: %d\n",
           sequential_search(arr1, size, key, &cnt1));

    printf("No. of comparisons in Sequential search: %d\n", cnt1);

    printf("Binary search index: %d\n",
           binarySearch(arr1, size, key, &cnt2));

    printf("No. of comparisons in Binary search: %d\n", cnt2);

    return 0;
}
