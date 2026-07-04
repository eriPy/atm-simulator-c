#ifndef CUENTA_H//se crea el archivo .h que tendra los structure
#define CUENTA_H
#include <stdbool.h>
//en el archivo.h se va a nombrar lo que tendra, para despues en el archivo.c diseñar como funciona lo que tiene el archivo.h
//estructura del ATM
struct ATM {
    int numero_cuenta;
    char nombre[10];
    int saldo;
    char pin[5];
};

//funciones para identificar al usuario
bool numeroCuentaExiste(struct ATM lista[], int numero, int total);
void crearCuenta(struct ATM lista[], int *total, char nombre[], int saldoInicial, char pinElegido[]);
int login(struct ATM lista[], int total, int numeroCuenta, char pin[]);
int buscarIndex(struct ATM lista[], int id, int total);
void mostrar_datos(struct ATM lista[], int index);

//funciones para movimientos
void hacerDeposito(struct ATM lista[], int index, int monto);
void hacerTransferencia(struct ATM lista[], int index_usuario, int index_benefirio, int monto);
void hacerRetiro(struct ATM lista[], int index, int monto);

//funciones para guardar los datos
void guardarCuentas(struct ATM lista[], int total);//luego los guardas al final
int cargarCuentas(struct ATM lista[]);//esta se usara primero para tener los datos

//funciones para el login
int verificarCuentaExistente(struct ATM lista_usuarios[], int *total_cuentas);

#endif