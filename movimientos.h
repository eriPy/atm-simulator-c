#ifndef MOVIMIENTOS_H
#define MOVIMIENTOS_H
#include <time.h>

//estrucutra de los movimientos que se hagan en el ATM
struct Movimientos_Bancarios {
    int id;//id para el movimiento que haga
    int id_usuario;
    int id_beneficiado;
    char nombre_movimiento[20];//si saca o ingresa dinero
    int saldo;//para ver cuanto dinero movio
    time_t fecha;//cuando hizo el movimiento
};

void registrarMovimiento(struct Movimientos_Bancarios lista[], int *total, int id_usuario, char tipo[], int monto, int id_destinatario);
void guardarMovimientos(struct Movimientos_Bancarios lista[], int total);
int cargarMovimientos(struct Movimientos_Bancarios lista[]);

#endif