#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TESTS 5

// ---------- SORTING ALGORITHMS ----------
// Swap function
void swap(int *a, int *b) {
    int temp = *a; *a = *b; *b = temp;
}
// Bubble Sort
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++){
        int flag = 0;
        for (int j = 0; j < n - i - 1; j++){
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
                flag = 1;
            }
        }
        if (flag == 0) break;
    }
}
// Selection Sort
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++)
            if (arr[j] < arr[minIndex])
                minIndex = j;
        if(minIndex != i) swap(&arr[minIndex], &arr[i]);
    }
}
// Insertion Sort
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// partition function for Quick Sort
int partition(int arr[], int low, int high) {
    int s = low;
    int e = high;
    int pivot = arr[low];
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
    swap(&arr[low],&arr[e]);
    return e;
}
// Quick Sort
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// ---------- HELPER FUNCTIONS ----------

void generateRandomArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        arr[i] = rand() % 1000000; // numbers between 0–999999
}

void generateSortedArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        arr[i] = i;
}

void generateReverseSortedArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        arr[i] = n - i;
}

void copyArray(int src[], int dest[], int n) {
    for (int i = 0; i < n; i++)
        dest[i] = src[i];
}

double measureTime(void (*sortFunc)(int[], int), int arr[], int n) {
    clock_t start = clock();
    sortFunc(arr, n);
    clock_t end = clock();
    return ((double)(end - start)) / CLOCKS_PER_SEC;
}

double measureQuickTime(void (*sortFunc)(int[], int, int), int arr[], int n) {
    clock_t start = clock();
    sortFunc(arr, 0, n - 1);
    clock_t end = clock();
    return ((double)(end - start)) / CLOCKS_PER_SEC;
}

// ---------- MAIN TESTING ----------

int main() {
    srand(time(NULL));

    int sizes[] = {10000, 50000, 100000, 200000};
    int numSizes = 4;

    for (int s = 0; s < numSizes; s++) {
        int n = sizes[s];
        printf("\n==============================\n");
        printf("Array size: %d\n", n);
        printf("==============================\n");

        int *original = (int *)malloc(n * sizeof(int));
        int *temp = (int *)malloc(n * sizeof(int));

        // --- RANDOM LIST ---
        printf("\n--- RANDOM LIST ---\n");
        generateRandomArray(original, n);

        double total;
        // Bubble Sort
        total = 0;
        for (int t = 0; t < TESTS; t++) {
            copyArray(original, temp, n);
            total += measureTime(bubbleSort, temp, n);
        }
        printf("Bubble Sort Avg Time: %.6f sec\n", total / TESTS);

        // Selection Sort
        total = 0;
        for (int t = 0; t < TESTS; t++) {
            copyArray(original, temp, n);
            total += measureTime(selectionSort, temp, n);
        }
        printf("Selection Sort Avg Time: %.6f sec\n", total / TESTS);

        // Insertion Sort
        total = 0;
        for (int t = 0; t < TESTS; t++) {
            copyArray(original, temp, n);
            total += measureTime(insertionSort, temp, n);
        }
        printf("Insertion Sort Avg Time: %.6f sec\n", total / TESTS);

        // Quick Sort
        total = 0;
        for (int t = 0; t < TESTS; t++) {
            copyArray(original, temp, n);
            total += measureQuickTime(quickSort, temp, n);
        }
        printf("Quick Sort Avg Time: %.6f sec\n", total / TESTS);

        // --- SORTED LIST (BEST CASE) ---
        printf("\n--- SORTED LIST (BEST CASE) ---\n");
        generateSortedArray(original, n);

        total = 0;
        for (int t = 0; t < TESTS; t++) {
            copyArray(original, temp, n);
            total += measureTime(bubbleSort, temp, n);
        }
        printf("Bubble Sort Avg Time: %.6f sec\n", total / TESTS);

        total = 0;
        for (int t = 0; t < TESTS; t++) {
            copyArray(original, temp, n);
            total += measureTime(selectionSort, temp, n);
        }
        printf("Selection Sort Avg Time: %.6f sec\n", total / TESTS);

        total = 0;
        for (int t = 0; t < TESTS; t++) {
            copyArray(original, temp, n);
            total += measureTime(insertionSort, temp, n);
        }
        printf("Insertion Sort Avg Time: %.6f sec\n", total / TESTS);

        total = 0;
        for (int t = 0; t < TESTS; t++) {
            copyArray(original, temp, n);
            total += measureQuickTime(quickSort, temp, n);
        }
        printf("Quick Sort Avg Time: %.6f sec\n", total / TESTS);

        // --- REVERSE SORTED LIST (WORST CASE) ---
        printf("\n--- REVERSE SORTED LIST (WORST CASE) ---\n");
        generateReverseSortedArray(original, n);

        total = 0;
        for (int t = 0; t < TESTS; t++) {
            copyArray(original, temp, n);
            total += measureTime(bubbleSort, temp, n);
        }
        printf("Bubble Sort Avg Time: %.6f sec\n", total / TESTS);

        total = 0;
        for (int t = 0; t < TESTS; t++) {
            copyArray(original, temp, n);
            total += measureTime(selectionSort, temp, n);
        }
        printf("Selection Sort Avg Time: %.6f sec\n", total / TESTS);

        total = 0;
        for (int t = 0; t < TESTS; t++) {
            copyArray(original, temp, n);
            total += measureTime(insertionSort, temp, n);
        }
        printf("Insertion Sort Avg Time: %.6f sec\n", total / TESTS);

        total = 0;
        for (int t = 0; t < TESTS; t++) {
            copyArray(original, temp, n);
            total += measureQuickTime(quickSort, temp, n);
        }
        printf("Quick Sort Avg Time: %.6f sec\n", total / TESTS);

        free(original);
        free(temp);
    }

    return 0;
}