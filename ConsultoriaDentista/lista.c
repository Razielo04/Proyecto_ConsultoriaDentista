#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include "paciente.h"
#include "lista.h"

NodoPaciente* construirListaCircular(Paciente *lista, int numPacientes) {
    if (numPacientes == 0) return NULL;

    NodoPaciente *inicio = NULL;
    NodoPaciente *anterior = NULL;

    for (int i = 0; i < numPacientes; i++) {
        NodoPaciente *nuevo = malloc(sizeof(NodoPaciente));
        nuevo->paciente = lista[i];
        nuevo->siguiente = NULL;
        nuevo->anterior = anterior;

        if (!inicio)
            inicio = nuevo;

        if (anterior)
            anterior->siguiente = nuevo;

        anterior = nuevo;
    }

    // Hacerla circular
    inicio->anterior = anterior;
    anterior->siguiente = inicio;

    return inicio;
}
void recorrerPacientesInteractivo(NodoPaciente *inicio) {
    if (!inicio) return;
    NodoPaciente *actual = inicio;
    int tecla;
    do {
        system("cls");  // En Windows, usa cls
        catalogarPaciente(actual->paciente);
        printf("\nUsa flechas <- ->para navegar de arriba hacia abajo, ESC para salir...\n");
        tecla = getch();  // Lee una tecla
        if (tecla == 0 || tecla == 224) {  // Tecla especial
            int flecha = getch();  // Leer el código de la flecha
            switch (flecha) {
                case 75:  // Flecha izquierda
                    actual = actual->anterior;
                    break;
                case 77:  // Flecha derecha
                    actual = actual->siguiente;
                    break;
            }
        }
    } while (tecla != 27);  // 27 = tecla ESC
}
void liberarLista(NodoPaciente *inicio) {
    if (!inicio) return;
    NodoPaciente *actual = inicio->siguiente;
    while (actual != inicio) {
        NodoPaciente *temp = actual;
        actual = actual->siguiente;
        free(temp);
    }
    free(inicio);
}
