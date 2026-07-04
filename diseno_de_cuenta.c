//en este archivo se definira la funcion de el archivo.h
#include <stdio.h>
#include "diseno_de_cuenta.h"//esto le da acceso a lo que tiene en el .h para definir sus funciones
#include <string.h>
#include <ctype.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <stdbool.h>

//devuelve true o false para ver si tien cuenta o no
bool numeroCuentaExiste(struct ATM lista[], int numero, int total) {
    for (int i = 0; i < total; i++) {
        if (lista[i].numero_cuenta == numero) {
            //si es parecido devolvera un true, que se usara para verificar que una cuenta existe o no, en el diseño se usara !exite
            return true;
        }
    }
    return false;//si no tiene cuenta se dara un false para mostrar que eno existe
};

void crearCuenta(struct ATM lista[], int *total, char nombre[], int saldoInicial, char pinElegido[]) {
    lista[*total].numero_cuenta = *total + 1;//el total sera el nuevo index
    strcpy(lista[*total].nombre, nombre);
    lista[*total].saldo = saldoInicial;
    strcpy(lista[*total].pin, pinElegido);
    printf("Cuenta creada\n");
    printf("Bienvenido al sistema %s\nSu numero de cuenta es %d\n",lista[*total].nombre, lista[*total].numero_cuenta);
    *total += 1;
};

//devuelve un int, que sera el id si es que si existe, si no sera un -1, que no existe
int login(struct ATM lista[], int total, int numeroCuenta, char pin[]) {
    for (int i = 0; i < total; i++) {
        if (lista[i].numero_cuenta == numeroCuenta) {
            if (strcmp(lista[i].pin, pin) == 0) {
                //si el numero de cueta es coincide y el pin coincide mandara el id para identificar quien los datos de quien este conectado
                return i;
            } else {//si no coincide el pin dara -2, para un mensaje de pin incorrecto, numeros negativos para evitar problemas con los index
                return -2;
            }
        }
    }
    return -1;
};

//funcion para buscar el index por medio del id
int buscarIndex(struct ATM lista[], int id, int total) {
    for (int i = 0; i < total; i++) {
        if (lista[i].numero_cuenta == id) {//retornara el index para poder usar los datos que se necesiten
            return i;
        }
    }
    return -1;//si no encontro nada devolvera un -1 para evitar problemas con el index
};

void hacerDeposito(struct ATM lista[], int index, int monto) {
    lista[index].saldo += monto;
    printf("DEPOSITO REALIZADO\n");
    printf("SU SALDO ACTUAL ES DE $%d\n", lista[index].saldo);
};

void hacerRetiro(struct ATM lista[], int index, int monto) {
    if (lista[index].saldo < monto) {
        printf("Dinero insuficiente para retirar, solo tiene $%d\n", lista[index].saldo);
    } else {
        lista[index].saldo -= monto;
        printf("RETIRO REALIADO CON EXITO\n");
        printf("SU SALDO ACTUAL ES DE $%d\n", lista[index].saldo);
    }
};

void hacerTransferencia(struct ATM lista[], int index_usuario, int index_benefirio, int monto) {
    if (lista[index_usuario].saldo < monto) {
        printf("Dinero insuficiente para retirar, solo tiene $%d\n", lista[index_usuario].saldo);
    } else {
        lista[index_benefirio].saldo += monto;
        lista[index_usuario].saldo -= monto;
        printf("TRANSFENCIA REALIZADA\n");
        printf("SU SALDO ACTUAL ES DE $%d\n", lista[index_usuario].saldo);
    }
};

void guardarCuentas(struct ATM lista[], int total) {
    FILE * archivo = fopen("cuentas.db", "wb");//se abre el archivo y le dice que lo lea como bytes
    if (archivo != NULL) {//si encontro el archivo
        //fwrite necesita de wb, sizeof sirve para sumar el tamaño de todos los campos de struct, el total sirve para decirle al archivo
        //cuantos datos tiene el struct, como se actualizara no le dice que tiene 20 inmediatamente
        fwrite(lista, sizeof(struct ATM), total, archivo);
        fclose(archivo);//se cierra el archivo
    }
};

int cargarCuentas(struct ATM lista[]) {
    int total = 0;
    FILE *archivo = fopen("cuentas.db", "rb");//rb le dice a C que lo lea como texto binario
    if (archivo != NULL) {
        //como se usa rb es necesario fread, es como fwrite con wb,como fwrite escribe en bytes se necesita leer en bytes
        total = fread(lista, sizeof(struct ATM), 20, archivo);
        fclose(archivo);//cierra el archivo
    }
    return total;
};

//funcion para mostrar los datos del usuari
void mostrar_datos(struct ATM lista[], int index) {
    printf("Bienvenido %s\nNumero de cuenta: %d\nSaldo: %d\n", lista[index].nombre, lista[index].numero_cuenta, lista[index].saldo);
};

int verificarCuentaExistente(struct ATM lista_usuarios[], int *total_cuentas) {
    int validacion;
    printf("1.Ya tengo cuenta\n2. No tenga cuenta\n..... \n");
    scanf("%d", &validacion);
    switch (validacion) {
        case 1: {
            int numero_de_cuenta;
            char pin[5];
            printf("Ingrese su numero de cuenta: ");
            scanf("%d", &numero_de_cuenta);
            printf("Ingrese su pin: ");
            scanf("%s", pin);
            int verificacion_login = login(lista_usuarios, *total_cuentas, numero_de_cuenta, pin);
            if (verificacion_login == -1) {
                printf("No se encontro una cuenta\n");
                return -1;
            } else if (verificacion_login == -2) {
                printf("Contraseña incorrecta\n");
                return -1;
            } else {
                mostrar_datos(lista_usuarios, verificacion_login);
                return verificacion_login;//si el usuario tiene cuenta se devuelve la variable de verificacion login
            }
            break;
        }
        case 2: {
            char nombre[10];
            char pin[5];
            int saldo_inicial;
            printf("Ingrese un nombre: ");
            scanf("%s", nombre);
            bool cumple = true;
            do {
                printf("Ingrese un pin por favor");
                scanf("%s", pin);
                if (strlen(pin) == 4) {//si el numero tiene 4 caracteres terminara el bucle
                    printf("Pin recibido\n");
                    cumple = false;
                } else {
                    printf("El pin no cumple, tiene qe tener 4 caracteres\n");
                }
            } while (cumple);
            printf("Ingrese el saldo con el que abrira su cuenta: \n");
            scanf("%d", &saldo_inicial);
            crearCuenta(lista_usuarios, total_cuentas, nombre, saldo_inicial, pin);
            //se llamara a la funcion de buscar index para darselo a la sesion activa
            return *total_cuentas - 1;//retorna el index de la ultima persona que se conecto
        }
        default: {
            printf("Opcion invalida\n");
            return -1;
        }
    }
};

//funcion en caso de que elija la opcion 2 en el archivo main
