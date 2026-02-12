#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global counters for comparisons and swaps
long comparisons = 0;
long swaps = 0;

// Function to swap two elements
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
    swaps++;
}

// Partition using first element as pivot
int partition_first(int arr[], int low, int high) {
    int pivot = arr[low];
    int i = low + 1;
    int j = high;
    while (1) {
        while (i <= high && arr[i] <= pivot) {
            comparisons++;
            i++;
        }
        while (arr[j] > pivot) {
            comparisons++;
            j--;
        }
        if (i < j)
            swap(&arr[i], &arr[j]);
        else
            break;
    }
    swap(&arr[low], &arr[j]);
    return j;
}

// Partition using random element as pivot
int partition_random(int arr[], int low, int high) {
    int pivotIndex = low + rand() % (high - low + 1);
    swap(&arr[low], &arr[pivotIndex]); // move random pivot to first
    return partition_first(arr, low, high);
}

// Partition using median-of-three pivot
int median_of_three(int arr[], int low, int high) {
    int mid = (low + high) / 2;
    comparisons += 3; // comparing three elements
    if (arr[mid] < arr[low])
        swap(&arr[mid], &arr[low]);
    if (arr[high] < arr[low])
        swap(&arr[high], &arr[low]);
    if (arr[mid] < arr[high])
        swap(&arr[mid], &arr[high]);
    return high; // median element moved to high position
}

int partition_median(int arr[], int low, int high) {
    int medianIndex = median_of_three(arr, low, high);
    swap(&arr[low], &arr[medianIndex]);
    return partition_first(arr, low, high);
}

// Recursive QuickSort function
void quickSort(int arr[], int low, int high, int pivotType) {
    if (low < high) {
        int pi;
        if (pivotType == 1)
            pi = partition_first(arr, low, high);
        else if (pivotType == 2)
            pi = partition_random(arr, low, high);
        else
            pi = partition_median(arr, low, high);

        quickSort(arr, low, pi - 1, pivotType);
        quickSort(arr, pi + 1, high, pivotType);
    }
}

// Function to print array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        printf("Error: Cannot open file %s\n", argv[1]);
        return 1;
    }

    int arr[20], n = 0;
    while (fscanf(fp, "%1d", &arr[n]) == 1)  // read each digit
        n++;
    fclose(fp);

    int copy1[20], copy2[20], copy3[20];
    for (int i = 0; i < n; i++) {
        copy1[i] = arr[i];
        copy2[i] = arr[i];
        copy3[i] = arr[i];
    }

    srand(time(0));

    printf("Original array: ");
    printArray(arr, n);

    // (i) Pivot = first element
    comparisons = swaps = 0;
    quickSort(copy1, 0, n - 1, 1);
    printf("\nQuickSort with FIRST element as pivot:\n");
    printArray(copy1, n);
    printf("Comparisons: %ld, Swaps: %ld\n", comparisons, swaps);

    // (ii) Pivot = random element
    comparisons = swaps = 0;
    quickSort(copy2, 0, n - 1, 2);
    printf("\nQuickSort with RANDOM element as pivot:\n");
    printArray(copy2, n);
    printf("Comparisons: %ld, Swaps: %ld\n", comparisons, swaps);

    // (iii) Pivot = median-of-three
    comparisons = swaps = 0;
    quickSort(copy3, 0, n - 1, 3);
    printf("\nQuickSort with MEDIAN-OF-THREE pivot:\n");
    printArray(copy3, n);
    printf("Comparisons: %ld, Swaps: %ld\n", comparisons, swaps);

    return 0;
}
