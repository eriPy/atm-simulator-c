#include <stdio.h>
#include "diseno_de_cuenta.h"//los datos de los archivos que se usaran
#include "movimientos.h"
#include "OTP.h"
#include <string.h>
#include <ctype.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

int main() {
    struct ATM lista_usuarios[20];//se crean las listas para cada structure
    int total_cuentas = cargarCuentas(lista_usuarios);//los usuarios con los que se creo el dato
    struct Movimientos_Bancarios lista_movimientos[100];
    int total_movimientos = cargarMovimientos(lista_movimientos);
    struct OTP lista_otp[30];
    int total_otp = cargar_otp(lista_otp);//se deben guardar los tokens
    int sesion_activa_index = -1;//variable para despues cambiarlo con el resultaado que de la verificacion de la cuenta
    bool bucle = true;
    do {
        int opcion;
        printf("-----ATM-------\n");
        printf("1.Iniciar Sesion\n2. Hacer un movimiento\n3. Pedir un Token\n4. Salir\n");
        printf("Bienvenido, que desea hacer hoy? \n");
        scanf("%d", &opcion);
        switch (opcion) {
            case 1: {
                sesion_activa_index = verificarCuentaExistente(lista_usuarios, &total_cuentas);
                guardarCuentas(lista_usuarios, total_cuentas);
                getchar();
                break;
            }
            case 2: {
                //primero se verifica si pidio el token, o si el token es invalido
                int codigo_verificacion;
                printf("Coloque el pin: ");
                scanf("%d", &codigo_verificacion);
                bool resultado = validar_token(lista_otp, codigo_verificacion, lista_usuarios[sesion_activa_index].numero_cuenta, &total_otp);
                if (resultado) {
                    int movimiento;
                    printf("1. TRANSACCION\n2. RETIRO\n3. DEPOSITO\n");
                    printf("¿Que desea hacer?");
                    scanf("%d", &movimiento);
                    switch (movimiento) {
                        case 1: {
                            int beneficiario;
                            int monto;
                            printf("Ingrese el numero de cuenta del beneficiario\n");
                            scanf("%d", &beneficiario);
                            printf("Ingrese el monto a transferir: \n");
                            scanf("%d", &monto);
                            int index_beneficiario = buscarIndex(lista_usuarios, beneficiario, total_cuentas);
                            hacerTransferencia(lista_usuarios, sesion_activa_index, index_beneficiario, monto);
                            registrarMovimiento(lista_movimientos, &total_movimientos, lista_usuarios[sesion_activa_index].numero_cuenta, "TRANSFERENCIA", monto, beneficiario);
                            getchar();
                            break;
                        }
                        case 2: {
                            int dinero_retirar;
                            printf("Ingrese el saldo que desea retirar");
                            scanf("%d", &dinero_retirar);
                            hacerRetiro(lista_usuarios, sesion_activa_index, dinero_retirar);
                            registrarMovimiento(lista_movimientos, &total_movimientos, lista_usuarios[sesion_activa_index].numero_cuenta, "RETIRO", dinero_retirar, sesion_activa_index);
                            getchar();
                            break;
                        }
                        case 3: {
                            int dinero_depositar;
                            printf("Ingrese el saldo que desea depositar");
                            scanf("%d", &dinero_depositar);
                            hacerDeposito(lista_usuarios, sesion_activa_index, dinero_depositar);
                            registrarMovimiento(lista_movimientos, &total_movimientos, lista_usuarios[sesion_activa_index].numero_cuenta, "DEPOSITO", dinero_depositar, sesion_activa_index);
                            getchar();
                            break;
                        }
                        default: {
                            printf("OPCION INVALIDA\n");
                            break;
                        }
                    }
                }
                guardarMovimientos(lista_movimientos, total_movimientos);
                getchar();
                break;
            }
            case 3: {
                generar_token(lista_otp, lista_usuarios[sesion_activa_index].numero_cuenta, sesion_activa_index, &total_otp);
                while (getchar() != '\n');//esto es para evitar problemas con el \n
                printf("Presione Enter para continuar...\n");
                guardar_otp(lista_otp, total_otp);
                getchar();
                break;
            }
            case 4: {
                int cerrar_sesion;
                printf("1. Cerrar sesion\n2. Salir\n");
                printf("Que desea hacer? \n");
                scanf("%d", &cerrar_sesion);
                switch (cerrar_sesion) {
                    case 1: {
                        sesion_activa_index = -1;//se cambia el index a -1
                        getchar();
                        break;
                    }
                    case 2: {
                        bucle = false;//si elige el 4 se cierra el bucle   
                        getchar(); 
                        break;
                    }
                    default: {
                        printf("OPCION INVALIDA\n");
                        break;
                    }
                }
                break;
            }
            default: {
                printf("OPCION INVALIDA\n");
                break;
            }
        }
    } while (bucle);
    return 0;
}