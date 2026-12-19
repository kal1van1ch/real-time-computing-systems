#include <stdio.h>
#include <stdlib.h>
#include <string.h>


void arrayApply(int *arr, void (*toSec)(int *));
void toSec(int *arr);
void toThird(int *arr);


int arr[] = {1, 2, 3, 4, 5};


int main(int argc, char **argv) {
    if (argc < 2) {
        printf("No operation has given\n");
        return -1;
    }

    char *op = *(argv + 1);

    if (strcmp(op, "^2") == 0) arrayApply(arr, toSec);
    else if (strcmp(op, "^3") == 0) arrayApply(arr, toThird);
    
    for (int i = 0; i < 5; i++) {
        printf("%d\n", arr[i]);
    }

    return 0;
}


void arrayApply(int *arr, void (*toSec)(int *)) {
    (*toSec)(arr);
}


void toSec(int *arr) {
    for (int i = 0; i < 5; i++) {
        *(arr + i) = *(arr + i) * (*(arr + i));
    }
}

void toThird(int *arr) {
    for (int i = 0; i < 5; i++) {
        *(arr + i) = *(arr + i) * (*(arr + i)) * (*(arr + i));
    }
}
