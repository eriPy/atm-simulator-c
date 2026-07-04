#ifndef OTP_H
#define OTP_H
#include <time.h>
#include <stdlib.h>
#include <stdbool.h>

//este structure servira para el token aleatorio que tiene que se eliminara cada minuto
struct OTP {
    int id_usuario;
    int codigo;
    bool validacion;//esto sera para que al pasar el minuto o si lo uso lo clasifique como false, mientras no pase sera true
    time_t expira;
};

void generar_token(struct OTP lista[], int id, int index_actual, int *total);
bool validar_token(struct OTP lista[], int token, int id, int *total);
void guardar_otp(struct OTP lista[], int total);
int cargar_otp(struct OTP lista[]);

#endif