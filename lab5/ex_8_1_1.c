#include <stdio.h>
#include <stdlib.h>


//объявление функции
void getSometing(){
    int *array = (int *) malloc(10*sizeof(int));
    /* делаем здесь что-то и освобождаем выделенную память*/
    free(array);
    return;
}
int main() {
    int i;
    for(i = 0; i < 100; i++){
        getSometing();
    }

    return 0;
}
