#ifndef LISTA_H_INCLUDED
#define LISTA_H_INCLUDED
//Inclucion de la libreria paciente
#include "paciente.h"
//Definicion de la estructura lista circular
 typedef struct NodoPaciente{
    Paciente paciente;
    struct NodoPaciente *anterior;
    struct NodoPaciente *siguiente;
 }NodoPaciente;

//Funciones
NodoPaciente* construirListaCircular(Paciente *lista, int numPacientes);
void recorrerPacientesInteractivo(NodoPaciente *inicio);
void liberarLista(NodoPaciente *inicio);



#endif // LISTA_H_INCLUDED
