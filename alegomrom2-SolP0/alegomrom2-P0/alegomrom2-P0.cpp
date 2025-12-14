#include <stdio.h>
#include <locale.h>

static void HolaMundo_ComoC(); // Declaración

int main(int argc, char* argv[], char* envp[])
{
	// Necesario para imprimir caracteres específicos del español
	setlocale(LC_ALL, "Spanish"); // Necesita #include <locale.h>

	HolaMundo_ComoC();

	printf("\nPor favor, pulse la tecla ENTRAR para terminar ...\n");
	(void)getchar();  // printf y getchar=> necesitan #include <stdio.h>
	return 0;
}
static void HolaMundo_ComoC() { // Definición
	printf("\nHola mundo, desde C/C++\n");
}

