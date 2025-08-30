#ifndef ESTADISTICAS_H_INCLUDED
#define ESTADISTICAS_H_INCLUDED

#include "paciente.h"

void mostrarEstadisticas(Paciente *listaPacientes, int numPacientes);
float calcularEdadPromedio(Paciente *listaPacientes, int numPacientes);
float calcularCostoPromedio(Paciente *listaPacientes, int numPacientes);

#endif
