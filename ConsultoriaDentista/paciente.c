#include <stdio.h>
#include <stdlib.h>
#include "paciente.h"
//Llenado de los pacientes
void capturarPaciente(Paciente *paciente) {
	printf("\nIngrese el paciente\n====================");
	printf("\n  Id del Paciente: ");
	scanf("%d", &paciente->idPaciente);
	getchar();
	printf("\n  Nombre del paciente: ");
	fgets(paciente->nombre, MAX_TEXTO, stdin);
	printf("\n  Edad del paciente: ");
	scanf("%d", &paciente->edad);
	printf("  Ingrese el telefono: ");
	scanf("%s", paciente->telefono);
	printf("  Ingrese la fecha del tratamiento (dd/mm/aaaa): ");
	scanf("%s", paciente->historial->fecha);
	printf("  Costo del tratamiento: ");
	scanf("%f", &paciente->historial->costratamiento);
	printf("\n====================");
}
//Muestra a los pacientes
void catalogarPaciente(Paciente paciente) {
	printf("\n====================\n  Id: %d\t Nombre del paciente: %s\t \n  Edad: %d\t \n Telefono: %s\n \n  Fecha de tratamiento: %s\n \n  Costo del tratamiento: %.2f\n",
	       paciente.idPaciente,
	       paciente.nombre,
	       paciente.edad,
	       paciente.telefono,
	       paciente.historial->fecha,
	       paciente.historial->costratamiento);
	printf("\n====================");
}
//Busqueda de id
void buscarPaciente(Paciente *listaPacientes, int numPacientes) {
//Declaracion de variables
	int id;//Variable auxiliar
	int encontrado=0;//Variable auxiliar
	printf("\nIngrese el id del paciente que desea buscar:");
	scanf("%d", &id);

	for(int i=0; i< numPacientes; i++) {
		if(listaPacientes[i].idPaciente == id) { //Recorre la lista de pacientes, solamente la id y la compara con la que se deseea buscar
			printf("=== Paciente encontrado ===\n");
			catalogarPaciente(listaPacientes[i]);//Llamado de la funcion catalogar para mostrar la id encontrada junto con los datos
            encontrado = 1; //Retorno de valor
            break;
		}
	}
	if(!encontrado){
        printf("=== Paciente No encontrado ==\n");
	}
}
//Liberacion del arreglo
void liberarMemoria(Paciente *listaPacientes, int numPacientes) {
	for (int i = 0; i < numPacientes; i++) {
		free(listaPacientes[i].historial);
	}
	free(listaPacientes);
}

void borrarPaciente(Paciente *listaPacientes, int *numPacientes, int idPaciente) {
    int i, encontrado = 0;//Variable auxiliar
    for (i = 0; i < *numPacientes; i++) {
        if (listaPacientes[i].idPaciente == idPaciente) {//Comparacion del arreglo con la id del paciente a borrar
            encontrado = 1;
            break;
        }
    }
    if (!encontrado) {
        printf("Paciente con ID %d no encontrado.\n", idPaciente);
        return;
    }
    for (int j = i; j < *numPacientes - 1; j++) {
        listaPacientes[j] = listaPacientes[j + 1];
    }
    (*numPacientes)--;
    printf("Paciente con ID %d ha sido borrado.\n", idPaciente);
}
