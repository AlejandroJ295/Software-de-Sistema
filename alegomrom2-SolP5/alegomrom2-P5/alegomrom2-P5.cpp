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
HANDLE smf;
HANDLE evento;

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


static void TurnosHilo(int nroHilo) {
	for (int i = 0; i < nroHilo; i++)
		printf(" ");
	printf("hilo %i iniciado >>", nroHilo);
	for (int i = 0; i < nroHilo; i++)
		printf(" ");
	printf("<< hilo %i finalizado\n", nroHilo);
}
static void TestTurnos(int nroHilos) {
	bool res = true;
	Dbg dbg(true);
	thread* hilos = new thread[nroHilos];
	for (int i = 0; i < nroHilos; i++) {
		hilos[i] = thread(TurnosHilo, i);
		dbg.CheckError(hilos[i].native_handle() == NULL, "No se pudo crear el hilo");
	}
	for (int i = 0; i < nroHilos; i++)
		hilos[i].join();
	

	return;
}


static void TurnosHilo_EV(int nroHilo, HANDLE evt_Actual, HANDLE evt_Siguiente) {
	DWORD res = WaitForSingleObject(evt_Actual, INFINITE);
	switch (res) {
	case WAIT_OBJECT_0:
		for (int i = 0; i < nroHilo; i++)
			printf(" ");
		printf("hilo %i iniciado >>", nroHilo);
		for (int i = 0; i < nroHilo; i++)
			printf(" ");
		printf("<< hilo %i finalizado\n", nroHilo);
		CloseHandle(evt_Actual);
		SetEvent(evt_Siguiente);
		break;
	default:
		break;
	}
	
}
static void TestTurnos_EV(int nroHilos) {
	bool res = true;
	Dbg dbg(true);
	thread* hilos = new thread[nroHilos];
	HANDLE evt_Actual, evt_Siguiente;
	evt_Actual = CreateEvent(NULL, false, true, NULL);
	for (int i = 0; i < nroHilos; i++) {
		evt_Siguiente = CreateEvent(NULL, false, false, NULL);
		hilos[i] = thread(TurnosHilo_EV, i,  evt_Actual, evt_Siguiente);
		evt_Actual = evt_Siguiente;
		dbg.CheckError(hilos[i].native_handle() == NULL, "No se pudo crear el hilo");
	}
	for (int i = 0; i < nroHilos; i++)
		hilos[i].join();
	delete[] hilos;
	CloseHandle(evt_Actual);
	return;
}

static void TurnosHiloBeep(int nroHilo, HANDLE *turnos, int nroHilos) {
		DWORD res = WaitForSingleObject(turnos[nroHilo], INFINITE);
		switch (res) {
		case WAIT_OBJECT_0:
			for (int i = 0; i < nroHilo; i++)
				printf(" ");
			printf("hilo %i iniciado >>", nroHilo);
			for (int i = 0; i < nroHilo; i++)
				printf(" ");
			printf("<< hilo %i finalizado\n", nroHilo);
			(nroHilo == nroHilos - 1) ? SetEvent(turnos[nroHilo]) : SetEvent(turnos[nroHilo + 1]);
			break;
		default:
			break;
		}
	}
	
static void TestTurnos_Ev2(int nroHilos) {
	bool res = true;
	Dbg dbg(true);
	thread* hilos = new thread[nroHilos];
	HANDLE* turnos = new HANDLE[nroHilos];
	for (int i = 0; i < nroHilos; i++) {
		turnos[i] = CreateEventA(NULL, FALSE, (i==0)?true:false, NULL);
		dbg.CheckError(turnos[i] == NULL, 2, "No se pudo crear el evento inicial\n");
		hilos[i] = thread(TurnosHiloBeep, i, turnos, nroHilos);
		dbg.CheckError(hilos[i].native_handle() == NULL, "No se pudo crear el hilo");
	}
	for (int i = 0; i < nroHilos; i++)
		hilos[i].join();
	for (int j = 0; j < nroHilos; j++)
		CloseHandle(turnos[j]);
	delete[] hilos;
	return;
}

static void TurnosHiloBeepM(int nroHilo, HANDLE* turnos, int nroHilos) {
	DWORD res = WaitForSingleObject(turnos[nroHilo], INFINITE);
	switch (res) {
	case WAIT_OBJECT_0:
		for (int i = 0; i < nroHilo; i++)
			printf(" ");
		printf("hilo %i iniciado >>", nroHilo);
		for (int i = 0; i < nroHilo; i++)
			printf(" ");
		printf("<< hilo %i finalizado\n", nroHilo);
		(nroHilo == 0) ? SetEvent(turnos[nroHilo]) : SetEvent(turnos[nroHilo -1]);
		break;
	default:
		break;
	}
}

static void TestTurnos_Ev2M(int nroHilos) {
	bool res = true;
	Dbg dbg(true);
	thread* hilos = new thread[nroHilos];
	HANDLE* turnos = new HANDLE[nroHilos];
	for (int i = 0; i > nroHilos; i++) {
		turnos[i] = CreateEventA(NULL, FALSE, (i == 19) ? true : false, NULL);
		dbg.CheckError(turnos[i] == NULL, 2, "No se pudo crear el evento inicial\n");
		hilos[nroHilos - 1 - i] = thread(TurnosHiloBeepM, nroHilos-1-i, turnos, nroHilos);
		dbg.CheckError(hilos[i].native_handle() == NULL, "No se pudo crear el hilo");
	}
	for (int i = 0; i < nroHilos; i++)
		hilos[i].join();
	for (int j = 0; j < nroHilos; j++)
		CloseHandle(turnos[j]);
	delete[] hilos;
	return;
}

void ParteA(){
	evento = OpenEventA(EVENT_ALL_ACCESS,FALSE,"sincronizador");
	for (int i = 0; i < 100; i++) {
		DWORD res = WaitForSingleObject(evento, INFINITE);
		if (res == WAIT_OBJECT_0) {
				printf("Ciclo %2d\n", i);
				fflush(stdout);
				Sleep(1000);
		}
		
	}
	CloseHandle(evento);
}

void ParteB(int nroprocesos, char* nombreprograma) {
	for (int i = 0; i < nroprocesos; i++) {
		BOOL Resultado;
		PROCESS_INFORMATION ProcI;
		STARTUPINFOA ProcStartInfo;

		ZeroMemory(&ProcStartInfo, sizeof ProcStartInfo);
		ProcStartInfo.cb = sizeof(STARTUPINFO);
		Resultado = CreateProcessA(NULL, nombreprograma, NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &ProcStartInfo, &ProcI);
		CheckError(0 == Resultado, 1, "Error: No se pudo crear el prceso");
	}
	Sleep(1000);
	ParteA();
	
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

	//while (1) {
	//	//TestHiloNoReentranteSimple(100 * 1000, 20);
	//	TestHiloNoReentranteSimple_Mutex(100 * 1000, 20);
	//}

	//TestTurnos(20);
	//TestTurnos_EV(20);
	//TestTurnos_Ev2(20);
	//TestTurnos_Ev2M(20);

	/*if (argc == 1) {
		smf = CreateSemaphoreA(NULL, 0, 2, "mi_evento");
		if (smf == INVALID_HANDLE_VALUE) {
			smf = OpenSemaphoreA(NULL, FALSE, "mi_evento");

		}
		DWORD res = WaitForSingleObject(smf, 0);
		switch (res) {
		case WAIT_OBJECT_0:
			ParteA();
			ReleaseSemaphore(smf,1,NULL);
			CloseHandle(smf);
			break;
		case WAIT_TIMEOUT:
			printf("Ya se esta ejecutando una instancia");
			fflush(stdout);
			CloseHandle(smf);
			break;
		}
		
	}
	else {


		int nproc = atoi(argv[1]);
		ParteB(nproc, argv[0]);
	}*/

	Sleep(2000);
	ParteA();

	printf("\nPor favor, pulse la tecla ENTRAR para terminar ...\n");
	(void)getchar();  // printf y getchar=> necesitan #include <stdio.h>
	return 0;
}