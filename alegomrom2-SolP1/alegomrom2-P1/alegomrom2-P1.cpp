
#include "alegomrom2-P1.h"

int main(int argc, char* argv[], char* envp[])
{
	// Necesario para imprimir caracteres específicos del español
	setlocale(LC_ALL, "Spanish"); // Necesita #include <locale.h>

	//int tout = 10; 	// Opcional (solo C++):   int tout(10);  
	//int tecla = 0; 	// Opcional (solo C++):   int tecla(0);
	//for (int i = 0; i < tout; i++)
	//{
	//	printf("Pulsa una tecla antes de %d segundos\n", tout - i);
	//	tecla = esperaPulseTecla(1000); // int tecla = esperaPulseTecla(1000); Error vuelve a definir tecla 

	//	if (tecla != 0)
	//		break;
	//}
	//if (tecla)
	//	printf("Se ha pulsado la tecla \'%c\'\n", tecla);
	//else
	//	printf("\nNo se ha pulsado ninguna tecla en %d segundos\n", tout);

	//printf("Pulsa una tecla para salir \n");
	//int contador = 0;
	//int tecla = 0;
	//printf("Tam. contador: %d bytes\n", sizeof(contador));
	//while (tecla == 0) // Error: Tecla = 0 asigna a la variable tecla 0, por lo tanto automaticamente sale del while.
	//{
	//	printf("\r%d        ", ++contador);
	//	tecla = esperaPulseTecla(0);
	//}

	char fab[13];
	char mod[13];
	LeeFabricanteCPU(fab, sizeof(fab));
	LeeModeloCPU(mod, sizeof mod);
	printf("El fabricante de la CPU es: %s\n", fab);
	printf("El fabricante de la CPU es: %s\n", mod);


	printf("\nPor favor, pulse la tecla ENTRAR para terminar ...\n");
	(void)getchar();  // printf y getchar=> necesitan #include <stdio.h>
	return 0;
}