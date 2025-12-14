#include "alegomrom2-P1.h"

int esperaPulseTecla(int toutMs)
{
	int res = 0;
	int antes = GetTickCount();
	int ahora;
	if (toutMs < 0) {
		printf("ERROR: esperaPulseTecla: el tiempo de espera no puede ser negativo\n");
		exit(EXIT_FAILURE);
	}
	do {
		if (_kbhit())
		{
			res = _getch();
			break;
		}
		if (toutMs > 0)
			Sleep(1);
		ahora = GetTickCount();
	} while (ahora - antes < toutMs);
	return res;
}