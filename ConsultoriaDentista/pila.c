#include <stdio.h>
#include <stdlib.h>
#include "pila.h"

void inicializarPila(Pila *p, int capacidadInicial) {
    p->data = (Paciente*)malloc(capacidadInicial * sizeof(int));
    p->tope = -1;
    p->capacidad = capacidadInicial;
}

int pilaLlena(Pila *p) {
    return p->tope == p->capacidad - 1;
}

int pilaVacia(Pila *p) {
    return p->tope == -1;
}

void push(Pila *p, Paciente paciente) {
    if (p->tope + 1 == p->capacidad) {
        p->capacidad *= 2;
        p->data = (Paciente *)realloc(p->data, p->capacidad * sizeof(Paciente));
    }
    // Reservar memoria para el historial y copiarlo
    HistoriaClin *histCopy = malloc(sizeof(HistoriaClin));
    memcpy(histCopy, paciente.historial, sizeof(HistoriaClin));
    paciente.historial = histCopy;
    p->tope++;
    p->data[p->tope] = paciente;
}
Paciente pop(Pila *p) {
    if (p->tope == -1) {
        Paciente vacio = {0};
        return vacio;
    }

    Paciente paciente = p->data[p->tope];
    p->tope--;
    return paciente;
}

Paciente obtenerTope(Pila *p) {
    if (pilaVacia(p)) {
        printf("Pila vacía, no hay elemento en el tope.\n");
        exit(1);
    }
    return p->data[p->tope];
}

void destruirPila(Pila *p) {
    free(p->data);
    p->tope = -1;
    p->capacidad = 0;
}
