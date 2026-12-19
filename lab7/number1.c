#include <stdio.h>
#include <stdlib.h>


int stringCmp(char *str1, char *str2);
void stringSwap(char **str1, char **str2);
void bubbleSort(char **arr, int arrLen, int (*cmp)(char *, char *), void (*swap)(char **, char **));


int main(int argc, char **argv) {

    int arrLen = argc - 1;
    if (arrLen < 1) {
        printf("No elements to sort\n");
        return -1;
    }
    char **arr = malloc(arrLen * sizeof(*arr));
    if (arr == NULL) {
        perror("malloc\n");
        return -1;
    }

    for (int i = 1; i < argc; i++) {
        *(arr + i - 1) = *(argv + i);
    }

    for (int i = 0; i < arrLen; i++) {
        printf("%s\n", *(arr + i));
    }
    printf("\n================================================================================\n\n");

    bubbleSort(arr, arrLen, &stringCmp, &stringSwap);

    for (int i = 0; i < arrLen; i++) {
        printf("%s\n", *(arr + i));
    }

    free(arr);
    arr = NULL;

    return 0;
}


int stringCmp(char *str1, char *str2){
    if (*str1 == *str2) return 0;
    if (*str1 > *str2) return 1;
    return -1;
}


void stringSwap(char **str1, char **str2) {
    char *temp = *str1;
    *str1 = *str2;
    *str2 = temp;
}


void bubbleSort(char **arr,
                int arrLen,
                int (*cmp)(char *, char *),
                void (*swap)(char **, char **)
                ) {
    for (int i = 0; i < arrLen - 1; i++) {
        for (int j = 0; j < arrLen - i - 1; j++) {
            if ((*cmp)(*(arr + j), *(arr + j + 1)) > 0){
                (*swap)(&*(arr + j), &*(arr + j + 1));
            }
        }
    }
}
