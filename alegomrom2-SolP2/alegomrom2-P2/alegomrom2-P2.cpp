#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include "Crono.h"

void TestClase();
void TestParametros(int valor, int par1, int par2[], Struct1_t par3, Union1_t par4, Clase1 par5)
//ss::Crono cronoGlobal;

int main(int argc, char* argv[], char* envp[])
{
	// Necesario para imprimir caracteres específicos del español
	setlocale(LC_ALL, "Spanish"); // Necesita #include <locale.h>


	//->aquí va el código inicial de la práctica

	//struct {
	//	int entero;
	//	char car;
	//} vEstructura = { 256, 1 }; // Define + inicializa la estructura Se puede poner tambie {.entero = 256, .char = 1};
	//union {
	//	int entero;
	//	char car;
	//	char matriz[4];
	//}  vUnion = { 256 }; // Define + inicializa la unión

	//vUnion.car = 1;
	//printf("Estructura: %d Tam: %zu\n", vEstructura.entero, sizeof(vEstructura)); // Advertencia: sizeof devuelve un size_t que es sin signo por lo tanto se debe usar %zu.
	//printf("Union: %d Tam: %zu\n", vUnion.entero, sizeof(vUnion));

	//vUnion.entero = 0x89abcdef; // byte 0: 0xef, byte 1: 0xcd, byte 2: 0xab, byte 3: 0x89
	//printf("vUnion.entero vale 0x%x\n", vUnion.entero);
	//printf("El valor del byte 2 de vUnion.entero es: 0x%x\n", (vUnion.entero & 0x00ff0000) >>16);  // sustituir ??? por la xpresión que calcula el byte 2 de vUnion.entero 
	//printf("El valor del byte 2 de vUnion.entero es: 0x%x\n", vUnion.matriz[2]);

	//CronoInicio();
	//Sleep(1200);
	//double segs = CronoLee();
	//printf("Han pasado %f segundos.\n", segs);
	//ss::Crono crono;
	//Sleep(1200);
	//double segs = crono.Lee();
	//printf("Han pasado %f segundos.\n", segs);

	//TestClase();

	TestParametros(10, var1, var2, var3, var4, var5);
	printf("Valores tras la llamada printf: var1=%d, var2[0]=%d, var3.entero=%d, var4.entero=%d, var5.entero=%d\n",
		var1, var2[0], var3.entero, var4.entero, var5.entero);

	printf("\nPor favor, pulse la tecla ENTRAR para terminar ...\n");
	(void)getchar();  // printf y getchar=> necesitan #include <stdio.h>
	return 0;
}

void TestClase() {
	Sleep(500);
	double segs2 = cronoGlobal.Lee();
	printf("Han pasado %f segundos.\n", segs2);
	static ss::Crono cronoLocalStatic;
	Sleep(500);
	double segs = cronoLocalStatic.Lee();
	printf("Han pasado %f segundos.\n", segs);
}

void TestParametros(int valor, int par1, int par2[], Struct1_t par3, Union1_t par4, Clase1 par5) {
	par1 = par2[0] = par3.entero = par4.entero = par5.entero = valor;
}