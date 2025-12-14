// Uso de _CRT_SECURE_NO_WARNINGS. Ver https://t.ly/aZuv  
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include "sslib/SSLib.h"
#include <thread>

using namespace ss;

static Dbg dbg(true);
CRITICAL_SECTION sc;
HANDLE mtx;

void HiloNoReentrante_Simple_sc(int nroVeces, int* pContador) {
	EnterCriticalSection(&sc);
	for (int i = 0; i < nroVeces; i++) {
		//EnterCriticalSection(&sc);
		*pContador += nroVeces + 1;
		*pContador -= nroVeces + 1;
		//LeaveCriticalSection(&sc);
	}
	LeaveCriticalSection(&sc);
}

void HiloNoReentrante_Simple(int nroVeces, int* pContador) {
	for (int i = 0; i < nroVeces; i++) {
		*pContador += nroVeces + 1;
		*pContador -= nroVeces + 1;
	}
}
static bool TestHiloNoReentranteSimple(int nroIncrementos, int nroHilos) {
	int contador = 0;
	thread* hilos = new thread[nroHilos];
	for (int i = 0; i < nroHilos; i++) {
		hilos[i] = thread(HiloNoReentrante_Simple, nroIncrementos, &contador);
		dbg.CheckError(hilos[i].native_handle() == NULL, "No se pudo crear el hilo");
	}
	for (int i = 0; i < nroHilos; i++)
		hilos[i].join();
	delete[] hilos;

	printf("Contador vale: %d (calculado con %d hilos).\n", contador, nroHilos);
	return contador == 0;
}

static bool TestHiloNoReentranteSimple_sc(int nroIncrementos, int nroHilos) {
	int contador = 0;
	Crono cr;
	cr.Inicio();
	thread* hilos = new thread[nroHilos];

	InitializeCriticalSection(&sc);
	//InitializeCriticalSectionAndSpinCount(&sc, 500); //Inicializa diciendo cuantos intento puede hacerun hilo para entrar sin dormirse.
	for (int i = 0; i < nroHilos; i++) {
		hilos[i] = thread(HiloNoReentrante_Simple_sc, nroIncrementos, &contador);
		dbg.CheckError(hilos[i].native_handle() == NULL, "No se pudo crear el hilo");
	}
	for (int i = 0; i < nroHilos; i++)
		hilos[i].join();
	delete[] hilos;
	DeleteCriticalSection(&sc);
	double tiempo = cr.Lee();

	printf("Contador vale: %d (calculado con %d hilos).  Tiempo: %lf s\n", contador, nroHilos, tiempo);
	return contador == 0;
}






void HiloNoReentrante_Simple_Mutex(int nroVeces, int* pContador) {
	DWORD res = WaitForSingleObject(mtx, INFINITE);
	switch (res) {
	case WAIT_OBJECT_0:
		for (int i = 0; i < nroVeces; i++) {
			*pContador += nroVeces + 1;
			*pContador -= nroVeces + 1;
		}
		ReleaseMutex(mtx);
		break;
	defautl:
		break;
	}
	
}
static bool TestHiloNoReentranteSimple_Mutex(int nroIncrementos, int nroHilos) {
	int contador = 0;
	Crono cr;
	cr.Inicio();
	mtx = CreateMutex(NULL, false, NULL);
	dbg.CheckError(mtx == NULL, false, NULL);

	thread* hilos = new thread[nroHilos];
	for (int i = 0; i < nroHilos; i++) {
		hilos[i] = thread(HiloNoReentrante_Simple_Mutex, nroIncrementos, &contador);
		dbg.CheckError(hilos[i].native_handle() == NULL, "No se pudo crear el hilo");
	}
	for (int i = 0; i < nroHilos; i++)
		hilos[i].join();
	delete[] hilos;
	CloseHandle(mtx);
	double tiempo = cr.Lee();
	printf("Contador vale: %d (calculado con %d hilos). Tiempo: %lf s\n", contador, nroHilos, tiempo);
	return contador == 0;
}


int main(int argc, char* argv[], char* envp[])
{
	// Necesario para imprimir caracteres específicos del español
	setlocale(LC_ALL, "Spanish"); // Necesita #include <locale.h>


	//->aquí va el código inicial de la práctica
	//for (int nroHilos = 1; nroHilos <= 20; nroHilos++) {
	//	if (!TestHiloNoReentranteSimple(10 * 1000, nroHilos))
	//		break;
	//}

	while (1) {
		//TestHiloNoReentranteSimple(100 * 1000, 20);
		TestHiloNoReentranteSimple_Mutex(100 * 1000, 20);
	}

	printf("\nPor favor, pulse la tecla ENTRAR para terminar ...\n");
	(void)getchar();  // printf y getchar=> necesitan #include <stdio.h>
	return 0;
}