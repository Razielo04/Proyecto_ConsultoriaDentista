#ifndef CPILA_H
#define CPILA_H

#include "paciente.h"

typedef struct {
    Paciente *data;
    int tope;
    int capacidad;
} Pila;

void inicializarPila(Pila *p, int capacidadInicial);
int pilaLlena(Pila *p);
int pilaVacia(Pila *p);
void push(Pila *p, Paciente paciente);
Paciente pop(Pila *p);
void destruirPila(Pila *p);

#endif
