#ifndef PACIENTE_H_INCLUDED
#define PACIENTE_H_INCLUDED

#define MAX_TEXTO 30
#define MAX_FECHA 12
//Definicion de la estructura Historial Clinico
typedef struct {
  char fecha[MAX_FECHA];
  float costratamiento;
} HistoriaClin;
//Definiion de la estructura Paciente
typedef struct {
    int idPaciente;
    char nombre[MAX_TEXTO];
    int edad;
    char telefono [12];
    HistoriaClin *historial;
} Paciente;

//Protoripo de funciones
void capturarPaciente(Paciente *paciente);
void catalogarPaciente(Paciente paciente);
void buscarPaciente(Paciente *listaPacientes, int numPacientes);
void borrarPaciente(Paciente *listaPacientes, int *numPacientes, int idPaciente);
void liberarMemoria(Paciente *listaPacientes, int numpacientes);

#endif
