// Uso de _CRT_SECURE_NO_WARNINGS. Ver https://t.ly/aZuv  
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <sslib/SSLib.h>
#include <shlwapi.h>
#include <thread>

static bool MuestraNroArchivosEncontradosEnDirectorio(int encontrados, char* pDir);
static void ImprimeArchivosEnDirectorio(char* listaArchivos[]);
static size_t CalculaBytesEnArchivos(char* listaArchivos[], int nroArchivos); 
static size_t CalculaBytesEnArchivosHilo(char* listaArchivos[], int nroArchivosInicial, int nroArchivosFinal, size_t *total);
static size_t CalculaBytesEnArchivosConVariosHilos(char* ruta, unsigned int hilosAdicionales, bool usaUltimaBusqueda);

using namespace std;
using namespace ss;

Dbg dbg(true);
static size_t tamAcumulado = 0;

union bufferdata {
	uint64_t tam;
uint32_t v[2];
} vUnion;

void Hilo(char* listaArchivos[], int desde, int hasta, size_t* suma) {
	*suma = CalculaBytesEnArchivosHilo(listaArchivos, desde, hasta, suma);
}

int main(int argc, char* argv[], char* envp[])
{
	// Necesario para imprimir caracteres específicos del español
	setlocale(LC_ALL, "Spanish"); // Necesita #include <locale.h>


	//->aquí va el código inicial de la práctica
	

	dbg.CheckError(argc < 2, 1, "Error en argumentos\n");
	//CalculaBytesEnArchivosConVariosHilos(argv[1],0, false);
	//CalculaBytesEnArchivosConVariosHilos(argv[1],0, true);
	CalculaBytesEnArchivosConVariosHilos(argv[1], 3, false);


	printf("\nPor favor, pulse la tecla ENTRAR para terminar ...\n");
	(void)getchar();  // printf y getchar=> necesitan #include <stdio.h>
	return 0;
}

static size_t CalculaBytesEnArchivosHilo(char* listaArchivos[], int nroArchivosInicial, int nroArchivosFinal, size_t *total) {
	*total = 0;
	WIN32_FILE_ATTRIBUTE_DATA info;
	//#pragma omp parallel for reduction(+:total)
	for (int i = nroArchivosInicial; i < nroArchivosFinal; i++) {
		if (dbg.CheckError(FALSE ==GetFileAttributesExA(listaArchivos[i], GetFileExInfoStandard, &info),
			"Error en GetFileAttributesExA para el archivo %s\n", listaArchivos[i]))
			continue;  // Salta a la siguiente iteración del bucle si hay error
		int64_t tam = ((int64_t)info.nFileSizeHigh << 32) + info.nFileSizeLow;
		*total += tam;
	}
	return *total;
}
	// VERSIÓ ORIGINAL.
	static size_t CalculaBytesEnArchivos(char* listaArchivos[], int nroArchivos) {
		size_t total = 0;
		int i = 0;
		WIN32_FILE_ATTRIBUTE_DATA info;
		//#pragma omp parallel for reduction(+:total)
		for (i = 0; i < nroArchivos; i++) {
			if (dbg.CheckError(FALSE ==
				GetFileAttributesExA(listaArchivos[i], GetFileExInfoStandard, &info),
				"Error en GetFileAttributesExA para el archivo %s\n", listaArchivos[i]))
				continue;  // Salta a la siguiente iteración del bucle si hay error
			int64_t tam = ((int64_t)info.nFileSizeHigh << 32) + info.nFileSizeLow;
			total += tam;
		}
		return total;
	}


static size_t CalculaBytesEnArchivosConVariosHilos(
	char* ruta, unsigned int hilosAdicionales, bool usaUltimaBusqueda) {
	static FileSys fs;
	static char** plistaArchivos = nullptr;
	static int encontrados = 0;
	if (!usaUltimaBusqueda || plistaArchivos == nullptr) {
		plistaArchivos = fs.ArchivosEnDirectorio(&encontrados, ruta, false);
		printf("\t\tLa búsqueda de archivos ha tardado %f segs\n", fs.TiempoUltimoMetodo());
	}
	if (!MuestraNroArchivosEncontradosEnDirectorio(encontrados, ruta))
		return 0;
	dbg.CronoInicio();
	size_t tamTotal = 0;
	if (hilosAdicionales == 0) {
		
		tamTotal = CalculaBytesEnArchivos(plistaArchivos, encontrados);
	}
	else {
		thread* hilos = new thread[hilosAdicionales];
		size_t* resultados = new size_t[hilosAdicionales];

		int rango = encontrados / hilosAdicionales + 1;

		for (int i = 1; i <= hilosAdicionales; i++) {
			int desde = (i + 1) * rango;
			int hasta = (i == hilosAdicionales) ? encontrados : (i + 2) * rango;
			hilos[i] = thread(Hilo, plistaArchivos, desde, hasta, &resultados[i]);
		}

		Hilo(plistaArchivos, 0, rango, &tamTotal);

		for (int i = 0; i < hilosAdicionales; i++) {
			hilos[i].join();
			tamTotal += resultados[i];
		}

		delete[] hilos;
		delete[] resultados;
	}

	auto segs = dbg.CronoLee();
	printf("\tCalculados %lld bytes\n", tamTotal);
	printf("\t\tCalculado en: %f segs por %s (%d hilos adicionales).\n\n", segs, __FUNCTION__, hilosAdicionales);
	return tamTotal;
}


static bool MuestraNroArchivosEncontradosEnDirectorio(int encontrados, char* pDir) {

	char dir[128];

	if (encontrados <= 0) return false;


	GetFullPathNameA(pDir, 128, dir, NULL);

	printf("Se han encontrado %d archivos en la carpeta %s\n", encontrados, dir);
	return true;
}






















//int main(int argc, char* argv[], char* envp[])
//{
//	// Necesario para imprimir caracteres específicos del español
//	setlocale(LC_ALL, "Spanish"); // Necesita #include <locale.h>
//
//
//	//->aquí va el código inicial de la práctica
//	ss::Dbg dbg(true);
//	ss::FileSys fs;
//	// Para depurar este programa, poner . en Propiedades del proyecto->Depurar->Directorio de trabajo
//	const char* pDir = argv[1];		//Nombre del directorio a procesar
//	// comprueba si el directorio existe
//	dbg.CheckError(argc < 2, 1, "Debe indicar el nombre del directorio a procesar");
//	DWORD atributos = GetFileAttributesA(argv[1]);
//	dbg.CheckError(atributos == INVALID_FILE_ATTRIBUTES, 2, "No se ha dado un nombre de directorio correcto: %s", argv[1]);
//	dbg.CheckError((atributos & FILE_ATTRIBUTE_DIRECTORY) == 0, 3, "No es un directorio: %s", argv[1]);
//
//	// Obtiene la lista de archivos en el directorio
//	int encontrados;
//	char** plistaArchivos;  // Este tipo se puede usar como dirección de una matriz de punteros a char. 
//	// Es similar a char* envp[], pero esa nomenclatura NO se puede usar en una definición de variable.
//
//	plistaArchivos = fs.ArchivosEnDirectorio(&encontrados, pDir); 
//	dbg.CheckError(plistaArchivos == nullptr, 4, "No se han encontrado archivos en la carpeta %s\n", pDir);
//
//	MuestraNroArchivosEncontradosEnDirectorio(encontrados, (char*)pDir);
//	ImprimeArchivosEnDirectorio(plistaArchivos);
//
//	printf("Se han encontrado %d archivos en la carpeta %s\n", encontrados, pDir);
//
//
//	printf("\nPor favor, pulse la tecla ENTRAR para terminar ...\n");
//	(void)getchar();  // printf y getchar=> necesitan #include <stdio.h>
//	return 0;
//}
//
//void MuestraNroArchivosEncontradosEnDirectorio(int encontrados, char* pDir) {
//	
//	char dir[128];
//
//	GetFullPathNameA(pDir, 128, dir,NULL);
//
//	printf("Se han encontrado %d archivos en la carpeta %s\n", encontrados, dir);
//
//}

static void ImprimeArchivosEnDirectorio(char* listaArchivos[]) {
	int i = 0;
	union bufferdata dato;
	WIN32_FILE_ATTRIBUTE_DATA info;

	char tama[64];

	LARGE_INTEGER size;

	// Imprime la lista de archivos mientras no se encuentre un puntero nulo
	while (listaArchivos[i] != nullptr) // Error: Pone = en vez de != 
	{
		GetFileAttributesExA(listaArchivos[i], GetFileExInfoStandard, &info);
		size.HighPart = info.nFileSizeHigh;
		size.LowPart = info.nFileSizeLow;

		dato.v[1] = info.nFileSizeHigh;
		dato.v[0] = info.nFileSizeLow;
		StrFormatByteSize64A(dato.tam, tama, sizeof tama);

		printf("#%d: %s Tamaño:%s\n", i, listaArchivos[i],tama);

		
		
		i++;
	}
}