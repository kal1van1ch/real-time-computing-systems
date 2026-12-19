#include <stdio.h>


#define RADIUS_SQUARE 25


struct Point {
    int x;
    int y;
};


void countPoints(struct Point *arr, int len, int *inCircle, int *onCircle, int (*isGood)(struct Point));
int isGood(struct Point point);


int main() {
    int inCircle = 0;
    int onCircle = 0;

    struct Point arr[] = {
        {1, 2},
        {4, -5},
        {3, 4},
        {3, 2},
        {10, 13},
        {-14, 2},
        {0, 0},
        {1, 1},
        {2, 3},
        {4, -3}
    };
    int len = sizeof(arr) / sizeof(arr[0]);

    countPoints(arr, len, &inCircle, &onCircle, isGood);

    printf("In: %d\nOn: %d\nOut: %d\n",
            inCircle,
            onCircle,
            len - (inCircle + onCircle)
    );

    return 0;
}


void countPoints(struct Point *arr,
                int len,
                int *inCircle,
                int *onCircle,
                int (*isGood)(struct Point)
    ) {
    for (int i = 0; i < len; i++) {
        int res = (*isGood)(arr[i]);
        if (res == 1) (*inCircle)++;
        else if (res == 0) (*onCircle)++;
    }
}


int isGood(struct Point point) {
    int len = point.x * point.x + point.y * point.y;
    if (len < RADIUS_SQUARE) return 1;
    if (len == RADIUS_SQUARE) return 0;
    return -1;
}
