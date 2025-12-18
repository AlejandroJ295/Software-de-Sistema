#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <Windows.h>
using namespace std;
HANDLE evento;

int main(int argc, char* argv[], char* envp[])
{
	// Necesario para imprimir caracteres específicos del español
	setlocale(LC_ALL, "Spanish"); // Necesita #include <locale.h>
	evento = CreateEventA(NULL, true, true, "sincronizador");
	char tecla = 0;
	while (tecla != 's') {
		printf("Orden?");
		tecla = getchar();
		switch (tecla) {
		case 'p':
			//resetear evento
			ResetEvent(evento);
			break;
		case 'c':
			//señalizar evento
			SetEvent(evento);
			break;
		}
	}
	CloseHandle(evento);

	printf("\nPor favor, pulse la tecla ENTRAR para terminar ...\n");
	(void)getchar();  // printf y getchar=> necesitan #include <stdio.h>
	return 0;
}