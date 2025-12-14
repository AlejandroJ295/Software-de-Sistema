#include "alegomrom2-P1.h"

void LeeFabricanteCPU(char fabricante[], int tamfabricante)
{

	int info[4]; // Para inicializar con todo a 0 -> int info[4] = {0}
	__cpuid(info, 0); // Ver la ayuda de VS para ver qué hace la funcion __cpuid
	// Ver https://en.wikipedia.org/wiki/CPUID  para la instruccion CPUID.

	// Lo que hace función anterior es cargar EAX con 0 y ejecutar la instrucción CPUID
	// Tras ello, EBX, EDX, ECX contienen 12 bytes ASCII con la "cadena del fabricante"

	//for (size_t k = 0; k < sizeof(info[0]); k++)
	//{
	//	fabricante[0 * 4 + k] = info[1] >> k * 8; // Qué hace esta línea?
	//}
	//for (size_t k = 0; k < sizeof(info[0]); k++)
	//{
	//	fabricante[1 * 4 + k] = info[3] >> k * 8;
	//}
	//for (size_t k = 0; k < sizeof(info[0]); k++)
	//{
	//	fabricante[2 * 4 + k] = info[2] >> k * 8;
	//}

	memcpy(fabricante, &info[1],4);
	memcpy(fabricante + 4, &info[3], 4);
	memcpy(fabricante + 8, &info[2], 4);


	fabricante[tamfabricante - 1] = { '\0' };
}

void  LeeModeloCPU(char modelo[], int tamModelo)
{
	int info[4];
	__cpuid(info, 0x80000000);	// Comprueba que el procesador soporta las caracteristicas extendidas de EAX
	if (info[0] < 0x80000000)
	{
		strncpy(modelo,
			"La CPU no soporta caracteristicas extendidas de CPUID\n",
			tamModelo - 1);
	}
	else
	{
		// Ejecuta __cpuid con los códigos 0x80000002, 0x80000003 y 0x80000004
		//for (int i = 0; i < 3; i++)
		//{
		//	__cpuid(info, 0x80000002 + i);
		//	for (int j = 0; j < 4; j++)	// Copia el bloque de 4x4 caracteres
		//	{
		//		for (size_t k = 0; k < sizeof(info[0]); ++k)
		//		{
		//			modelo[i * 12 + j * 4 + k] = info[j] >> k * 8;
		//		}
		//	}
		//}

		memcpy(modelo , &info[1], tamModelo);
		memcpy(modelo +4, &info[2], tamModelo);
		memcpy(modelo + 8, &info[3], tamModelo);
	}
}