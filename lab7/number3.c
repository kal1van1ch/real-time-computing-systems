#include <stdio.h>


typedef int (*ftype)(void *, int);


int findpos(void *mass, int n, ftype fp);
int findMin(void *mass, int n);
int findMax(void *mass, int n);


int main(void) {
    int arr[] = {10, 25, 7, 40, 15};
    int n = 5;

    ftype fpMin = &findMin;
    ftype fpMax = &findMax;

    int minPos = findpos(arr, n, fpMin);
    int maxPos = findpos(arr, n, fpMax);

    printf("Min position: %d\n", minPos);
    printf("Max position: %d\n", maxPos);

    printf("Min value: %d\n", arr[minPos]);
    printf("Max value: %d\n", arr[maxPos]);

    return 0;
}


int findpos(void *mass, int n, ftype fp) {
    return (*fp)(mass, n);
}


int findMin(void *mass, int n) {
    int *arr = mass;
    int pos = 0;

    for (int i = 1; i < n; i++) {
        if (arr[i] < arr[pos]) {
            pos = i;
        }
    }

    return pos;
}


int findMax(void *mass, int n) {
    int *arr = mass;
    int pos = 0;

    for (int i = 1; i < n; i++) {
        if (arr[i] > arr[pos]) {
            pos = i;
        }
    }

    return pos;
}
