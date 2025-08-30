//Inclusion de librerias principales
#include <stdio.h>
#include <stdlib.h>
#include "menu.h"
#include "paciente.h"
#include "estadisticas.h"
#include "pila.h"
#include "lista.h"
//Definicion de capacidad incial de 10 paciente
#define CAPACIDAD_INICIAL 10
//Funcion main
int main() {
    //Declaracion de variables
    int opcion, numPacientes = 0, capacidad = CAPACIDAD_INICIAL;
    //Creacion de memoria dinamica para la lista de pacientes de la estructura Paciente, inicializada en 0
    //Uso de arreglo llamado listaPacientes
    Paciente *listaPacientes = (Paciente*)calloc(capacidad, sizeof(Paciente));
    if (listaPacientes == NULL) {
        printf("Error al asignar memoria para los pacientes.\n");
        return 1;
    }
    //Llamado a la pila para inicializarla con la estructura Pila
    Pila pilaPacientesEliminados;
    inicializarPila(&pilaPacientesEliminados, 10);
    do {
    //Desplegue de menu
        printf("\nConsultorio Dental\n====================");
        opcion = desplegarMenu("\n1) Registrar Paciente\n2) Catalogar pacientes\n3) Buscar paciente por id\n4) Ver estadisticas del consultorio\n5) Borrar paciente\n 6) Deshacer eliminacion\n 7)Salir\n Opcion:", 7);
        //Estructrua de control
        switch (opcion) {
            case 1: {
                if (numPacientes == capacidad) {
                    capacidad *= 2;
                    //Uso de memoria dinamina a redimenciones si se resgistran pacientes
                    listaPacientes = (Paciente*)realloc(listaPacientes, capacidad * sizeof(Paciente));
                    if (listaPacientes == NULL) {
                        printf("Error al reasignar memoria para los pacientes.\n");
                        return 1;
                    }
                }
                //Creacion de memoria dinamica inicializada a 0 para el arreglo listaPacientes
                listaPacientes[numPacientes].historial = (HistoriaClin*)calloc(1, sizeof(HistoriaClin));
                if (listaPacientes[numPacientes].historial == NULL) {
                    printf("Error al asignar memoria para el historial clínico.\n");
                    return 1;
                }
                //Llenado de pacientes y su registro con funciones
                capturarPaciente(&listaPacientes[numPacientes]);
                numPacientes++;
            }
            break;

            case 2: {
                    if (numPacientes == 0) {
                        printf("\nNo hay pacientes registrados.\n");
                    } else {
                        NodoPaciente *lista = construirListaCircular(listaPacientes, numPacientes);//Contruccion de la lista circular
                        recorrerPacientesInteractivo(lista);//Recorrer la lista de paciente de manera interactiva
                        liberarLista(lista); // Libera los nodos después
                    }
                }
            break;

            case 3: {
                if (numPacientes == 0) {
                    printf("\nNo hay pacientes registrados para buscar.\n");
                } else {
                    //Uso de la funcion buscarPaciente
                    buscarPaciente(listaPacientes, numPacientes);
                }
            }
            break;

            case 4: {
                if (numPacientes == 0) {
                    printf("\nNo hay pacientes registrados.\n");
                } else {
                    mostrarEstadisticas(listaPacientes, numPacientes);
                }
            }
            break;

            case 5: {
              if (numPacientes == 0) {
              printf("\nNo hay pacientes registrados para borrar.\n");
              } else {
                      int idPaciente;
                      printf("\nIngresa el ID del paciente que deseas borrar: ");
                      scanf("%d", &idPaciente);
                // Buscar el índice del paciente
                      int i;
                      for (i = 0; i < numPacientes; i++) {
              if (listaPacientes[i].idPaciente == idPaciente) {
            break;
                }
            }
            if (i == numPacientes) {
                printf("Paciente con ID %d no encontrado.\n", idPaciente);
            } else {
                // Guardar copia completa de la lista de paciente
                push(&pilaPacientesEliminados, listaPacientes[i]); //Guarda al paciente eliminado
                borrarPaciente(listaPacientes, &numPacientes, idPaciente);
                    }
                }
            }
            break;
            case 6: {
                if (!pilaVacia(&pilaPacientesEliminados)) {
                //Uso de la funcion pop para borrar pacientes
                Paciente restaurado = pop(&pilaPacientesEliminados);//Deshacer la eliminacion del paciente
                if (numPacientes == capacidad) {
                    capacidad *= 2;
                    //Uso de apuntador temporal
                    Paciente *tmp = realloc(listaPacientes, capacidad * sizeof(Paciente));//Creacion de memoria dinamica a redimensionar
                if (tmp == NULL) {
                    printf("Error al reasignar memoria.\n");
                break;
                    }
                    //Creacion de lista temporal
                    listaPacientes = tmp;
                }
                    //Creacion de una lista temporal para buscar un paciente borrado accidentalmente
                    listaPacientes[numPacientes] = restaurado;
                    listaPacientes[numPacientes].historial = malloc(sizeof(HistoriaClin));
                if (listaPacientes[numPacientes].historial == NULL) {
                    printf("Error al asignar memoria para historial.\n");
                break;
                    }
                //Paciente encontrado y restaurado
                *(listaPacientes[numPacientes].historial) = *(restaurado.historial);
                    numPacientes++;
                    printf("Paciente con ID %d restaurado exitosamente.\n", restaurado.idPaciente);
                } else {
                    printf("No hay pacientes para restaurar.\n");
                    }
                }
            break;

            case 7: {
                //Cierre y borrado de la pila
                liberarMemoria(listaPacientes, numPacientes);
                destruirPila(&pilaPacientesEliminados);
                printf("Saliendo...");
            }
            break;
        }
    } while (opcion != 7);

    return 0;
}
