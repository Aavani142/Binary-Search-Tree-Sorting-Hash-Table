//Q) Implement the following sorting algorithms and compare the number of steps involved in each algorithm:
// Bubble Sort
// Insertion Sort
// Radix Sort
// Quick Sort
// Merge Sort
// The program should accept a list of integers and display the number of steps required by each sorting technique.


#include <stdio.h>

int steps;

void bubbleSort(int a[], int n) {
    steps = 0;
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++) {
            steps++;
            if (a[j] > a[j + 1]) {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    printf("Bubble Sort steps: %d\n", steps);
}

void insertionSort(int a[], int n) {
    steps = 0;
    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            j--;
            steps++;
        }
        a[j + 1] = key;
    }
    printf("Insertion Sort steps: %d\n", steps);
}

void merge(int a[], int l, int m, int r) {
    int i = l, j = m + 1, k = 0;
    int temp[100];

    while (i <= m && j <= r) {
        steps++;
        if (a[i] < a[j])
            temp[k++] = a[i++];
        else
            temp[k++] = a[j++];
    }

    while (i <= m) temp[k++] = a[i++];
    while (j <= r) temp[k++] = a[j++];

    for (i = l, k = 0; i <= r; i++, k++)
        a[i] = temp[k];
}

void mergeSort(int a[], int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        mergeSort(a, l, m);
        mergeSort(a, m + 1, r);
        merge(a, l, m, r);
    }
}

int partition(int a[], int low, int high) {
    int pivot = a[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        steps++;
        if (a[j] < pivot) {
            i++;
            int t = a[i];
            a[i] = a[j];
            a[j] = t;
        }
    }

    int t = a[i + 1];
    a[i + 1] = a[high];
    a[high] = t;

    return i + 1;
}

void quickSort(int a[], int low, int high) {
    if (low < high) {
        int pi = partition(a, low, high);
        quickSort(a, low, pi - 1);
        quickSort(a, pi + 1, high);
    }
}

int main() {
    int n;
    int a[100], b[100], c[100], d[100];

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
        b[i] = c[i] = d[i] = a[i];
    }

    bubbleSort(a, n);
    insertionSort(b, n);

    steps = 0;
    mergeSort(c, 0, n - 1);
    printf("Merge Sort steps: %d\n", steps);

    steps = 0;
    quickSort(d, 0, n - 1);
    printf("Quick Sort steps: %d\n", steps);

    return 0;
}
