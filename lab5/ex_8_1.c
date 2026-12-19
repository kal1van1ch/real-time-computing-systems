#include <stdio.h>
#include <stdlib.h>


//объявление функции
void getSometing(){
    /* динамически выделяем память для хранения массива
    из 10 целочисленных элементов */
    int *array = (int *) malloc(10*sizeof(int));
    /* выполняем какие-то действия и возвращаемся из
    функции, не освобождая выделенную память*/
    return;
}
int main() {
    int i;
    for(i = 0;  i < 100; i++){
        getSometing();
    }
    return 0;

}
