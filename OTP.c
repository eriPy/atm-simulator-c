#include <stdio.h>
#include "OTP.h"
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

//funcion para genera tokens aleatorios
void generar_token(struct OTP lista[], int id, int index_actual, int *total) {
    //primero se verifica si la persona conectada inicio sesion
    if (index_actual == -1) {
        printf("DEBE INICIAR SESION ANTES\n");
    } else {
        lista[*total].id_usuario = id;
        lista[*total].expira = time(NULL) + 60;//esto es para que expire en 1 minuto, time(NULL) el tiempo actual mas 60 segundos
        lista[*total].codigo = rand() % 10000;//que genere un numero random
        lista[*total].validacion = true;
        printf("El codigo es %d\n", lista[*total].codigo);
        *total += 1;
    }
};

bool validar_token(struct OTP lista[], int token, int id, int *total) {
    for (int i = 0; i < *total; i++) {
        if (lista[i].id_usuario == id && lista[i].codigo == token) {//si el id coincide con el usuario y de paso con el token
            if (!lista[i].validacion) {//primero verifica si el token ya habia sido colocado como false
                printf("Codigo invalido\n");
                return false;
            } else if (time(NULL) > lista[i].expira) {//si no era false pero ya vencio se coloca el false
                printf("Codigo invalido\n");
                return false;
            } else {
                lista[i].validacion = false;
                return true;//se hace false la validacion y de paso se retorna un -1, que se usara para dejar hacer la transaccion
            }
        }
    }
    printf("Codigo no encontrado\n");
    return false;
};

int cargar_otp(struct OTP lista[]) {
    int total = 0;
    FILE *archivo = fopen("otps.db", "rb");//rb le dice a C que lo lea como texto binario
    if (archivo != NULL) {
        //como se usa rb es necesario fread, es como fwrite con wb,como fwrite escribe en bytes se necesita leer en bytes
        total = fread(lista, sizeof(struct OTP), 20, archivo);
        fclose(archivo);//cierra el archivo
    }
    return total;
};

void guardar_otp(struct OTP lista[], int total) {
    FILE * archivo = fopen("otps.db", "wb");//se abre el archivo y le dice que lo lea como bytes
    if (archivo != NULL) {//si encontro el archivo
        //fwrite necesita de wb, sizeof sirve para sumar el tamaño de todos los campos de struct, el total sirve para decirle al archivo
        //cuantos datos tiene el struct, como se actualizara no le dice que tiene 20 inmediatamente
        fwrite(lista, sizeof(struct OTP), total, archivo);
        fclose(archivo);//se cierra el archivo
    }
};