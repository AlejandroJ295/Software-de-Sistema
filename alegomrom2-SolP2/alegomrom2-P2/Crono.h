#pragma once
#pragma once
#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>
#include <Windows.h>
#include <stdexcept>

//bool CronoInicio();
//double CronoLee();
namespace ss {

	class Crono {	// Declaración de la clase Crono

	private:	//opcional. por defecto todo es privad
		bool CronoInicio();
		double CronoLee();
		int64_t _ticsAntes;
		int64_t _ticsPorSegundoDelTimerDelPC;
	public:
		Crono();  // Constructor (opcional)
		~Crono(); // Destructor (opcional)
		double Lee();
	}; // fin clase
} // fin namespace ss

