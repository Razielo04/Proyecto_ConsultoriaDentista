#include "estadisticas.h"
#include <stdio.h>

void mostrarEstadisticas(Paciente *listaPacientes, int numPacientes){
    float edadPromedio = calcularEdadPromedio(listaPacientes, numPacientes);
    float costoPromedio = calcularCostoPromedio(listaPacientes, numPacientes);
    printf("=== Estadisticas del consultorio ===\n");
    printf("\nNumero de pacientes registrados: %d\n", numPacientes);
    printf("Edad promedio de los pacientes: %.2f\n", edadPromedio);
    printf("Costo promedio de los tratamientos: %.2f\n", costoPromedio);
}

float calcularEdadPromedio(Paciente *listaPacientes, int numPacientes){
    if (numPacientes == 0) return 0.0;
    //Declaracion de variables
    int sumaEdades = 0;
    for (int i = 0; i < numPacientes; i++) {
        //Variable sumaEdades, suma los datos de las edades del arreglo lista pacientes
        sumaEdades += listaPacientes[i].edad;
    }
    return (float)sumaEdades / numPacientes;
}

float calcularCostoPromedio(Paciente *listaPacientes, int numPacientes)
{
    float sumaCostos = 0.0;
    for (int i = 0; i < numPacientes; i++)
    {
    if (listaPacientes[i].historial != NULL)
    //Variable sumaCostos, ingresa  a la estructura historial clinico y toma los numeros almacenados en costo del tratamiento
    sumaCostos += listaPacientes[i].historial->costratamiento;
    }
    return sumaCostos / numPacientes;
}
