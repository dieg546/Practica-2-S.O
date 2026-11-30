#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <ctype.h>
#include <dirent.h>
#include <string.h>

//Codigo Desarrollado Por:
//Leiver Garcia C.I 28.131.245
//Diego Sanchez C.I 27.311.730

void limpiar_buffer(void) {
	int c;
	while ((c = getchar()) != '\n' && c != EOF) {
        	/* descarta caracteres sobrantes hasta el salto de linea */
	}
}


void nuevo_proceso(){

	printf("Ejecutando un nuevo proceso. \n");

}

static int es_numero(const char *s) {
	if (s == NULL || *s == '\0') {
        	return 0;
	}

    	for (size_t i = 0; s[i] != '\0'; i++) {
        	if (!isdigit((unsigned char)s[i])) {
            		return 0;
        	}

    	}

   	return 1;
}

void leer_comm(const char *pid_str, char *buffer, size_t tam) {
    	char ruta[256];
    	snprintf(ruta, sizeof(ruta), "/proc/%s/comm", pid_str);

    	FILE *fp = fopen(ruta, "r");
    	if (fp == NULL) {
        	snprintf(buffer, tam, "(terminado o sin acceso)");
        	return;
    	}

    	if (fgets(buffer, (int)tam, fp) != NULL) {
        	buffer[strcspn(buffer, "\n")] = '\0'; /* quita el salto de línea final */
    	} else {
        	snprintf(buffer, tam, "(desconocido)");
    	}

    	fclose(fp);
}

int listado_procesos(){

	printf("\n *** Listando Procesos....*** \n");

	DIR *dir = opendir("/proc");
	
	if(dir == NULL){
	
		printf("Error al abrir /proc \n");
		return 1;
	
	}
	
	printf("%-8s %s\n", "PID", "PROCESO");
    	printf("-------- ----------------\n");

	struct dirent *entrada;

	while ((entrada = readdir(dir)) != NULL) {
        	if (es_numero(entrada->d_name)) {
            		char comm[128];
            		leer_comm(entrada->d_name, comm, sizeof(comm));
            		printf("%-8s %s\n", entrada->d_name, comm);
        	}
    	}
	
	closedir(dir);

}

void terminar_proceso(){

	printf("\n TERMINAR UN PROCESO \n");
	
	listado_procesos();

	char entrada[64];
	printf("\nPID del proceso a matar (0 para cancelar): ");

	if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
	    printf("Error de lectura.\n");
	    return;
	}
	

	entrada[strcspn(entrada, "\n")] = '\0'; //Elimina el salto de linea de fgets
	
	if(strcmp(entrada,"0")==0){

		printf("Operacion Cancelada \n");
		return;
	}
	
	char *fin=NULL;
    	long pid_val = strtol(entrada, &fin, 10);

    	if (fin == entrada || *fin != '\0' || pid_val <= 0) {
        	printf("PID invalido.\n");
        	return;
    	}
	
	pid_t pid = (pid_t)pid_val;
    	if (kill(pid, SIGTERM) == -1) {
        	perror("No se pudo matar el proceso");
        	return;
    	}

	printf("Proceso con PID %d terminado (SIGTERM).\n", (int)pid);

	printf("Terminandouu");
}


int main(){

	
	int opcion = 0;

	do{
	
		printf("\n=== MENU INTERACTIVO ===\n");
	        printf("1. Iniciar un Nuevo Proceso.\n");
        	printf("2. Listar procesos del sistema.\n");
	        printf("3. Terminar un proceso que desees.\n");
        	printf("0. Salir.\n");
	        printf("Elige una opcion: ");
		

		scanf("%d", &opcion);
		
		printf("La opcion elegida es: %d \n",opcion);
		limpiar_buffer();
		switch(opcion){

			case 1:
				nuevo_proceso();
				break;
			case 2:
				listado_procesos();
				break;
			case 3:
				terminar_proceso();
				break;
			case 0:
				printf("Saliendo del programa. \n");
				break;
			default:
				printf("Opcion no valida. Ingresa otra Opcion.");
				break;
		}	


	}while(opcion!=0);
	
	printf("Fin del programa...\n");

	return 0;

}
