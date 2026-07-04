#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));//da la hora actual para que no repita secuencia cada vez que se ejecuta el programa
    int pin = rand() % 10000;//número entre 0 y 9999
    printf("%d",pin);
    return 0;
}