#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <Windows.h>
#include "sslib/SSLib.h"

int main(int argc, char* argv[], char* envp[])
{
	// argc = Argument count
	// argv = Puntero hacia los argumentos - argv [0] = Nombre del programa (siempre existe un argumento),

	// Necesario para imprimir caracteres específicos del español
	setlocale(LC_ALL, "Spanish"); // Necesita #include <locale.h>


	//->aquí va el código inicial de la práctica
	ss::Dbg dbg(true);

	dbg.CheckError(argc < 2, 1, "Error: Debe indicar el nombre del directorio a procesar");
	/*
		if (argc < 2) {
		printf("Error: Debe indicar el nombre del directorio a procesar\n");
		return 1;
	}
	*/
	printf("Mostrando los archivos del directorio:\n%s\n\n", argv[1]);
	


	// comprueba si el directorio existe
	DWORD atributos = GetFileAttributesA(argv[1]);
	dbg.CheckError(atributos == INVALID_FILE_ATTRIBUTES, 2, "Error: No se ha dado un nombre de directorio correcto:\n(%s)\n", argv[1]);
	/*
	if (atributos == INVALID_FILE_ATTRIBUTES) {
		printf("Error: No se ha dado un nombre de directorio correcto:\n(%s)\n", argv[1]);
		return 2;
	}
	*/
	dbg.CheckError((atributos & FILE_ATTRIBUTE_DIRECTORY) == 0, "Error: No es un directorio check");
	// (atributos & FILE_ATTRIBUTE_DIRECTORY) != 0 -> (atributos & FILE_ATTRIBUTE_DIRECTORY) == 0 El codigo de error es cuando es 0 no diferente de 0.

	/*
	if ((atributos & FILE_ATTRIBUTE_DIRECTORY) != 0) {
		printf("Error: No es un directorio:\n(%s)\n", argv[1]);
		return 3;
	}
	*/
	

	printf("\nPor favor, pulse la tecla ENTRAR para terminar ...\n");
	(void)getchar();  // printf y getchar=> necesitan #include <stdio.h>
	return 0;
}