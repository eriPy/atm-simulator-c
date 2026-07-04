#include <stdio.h>
#include "movimientos.h"
#include <string.h>
#include <ctype.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <stdbool.h>

//esta funcion sera la encargada que si se realiza un movimiento, retiro o deposito
void registrarMovimiento(struct Movimientos_Bancarios lista[], int *total, int id_usuario, char tipo[], int monto, int id_destinatario) {
    lista[*total].id = *total + 1;
    lista[*total].id_beneficiado = id_destinatario;
    strcpy(lista[*total].nombre_movimiento, tipo);
    lista[*total].id_usuario = id_usuario;
    lista[*total].saldo = monto;
    *total += 1;
};

int cargarMovimientos(struct Movimientos_Bancarios lista[]) {
    int total = 0;
    FILE *archivo = fopen("movimientos.db", "rb");//rb le dice a C que lo lea como texto binario
    if (archivo != NULL) {
        //como se usa rb es necesario fread, es como fwrite con wb,como fwrite escribe en bytes se necesita leer en bytes
        total = fread(lista, sizeof(struct Movimientos_Bancarios), 20, archivo);
        fclose(archivo);//cierra el archivo
    }
    return total;
};

void guardarMovimientos(struct Movimientos_Bancarios lista[], int total) {
    FILE * archivo = fopen("movimientos.db", "wb");//se abre el archivo y le dice que lo lea como bytes
    if (archivo != NULL) {//si encontro el archivo
        //fwrite necesita de wb, sizeof sirve para sumar el tamaño de todos los campos de struct, el total sirve para decirle al archivo
        //cuantos datos tiene el struct, como se actualizara no le dice que tiene 20 inmediatamente
        fwrite(lista, sizeof(struct Movimientos_Bancarios), total, archivo);
        fclose(archivo);//se cierra el archivo
    }
};