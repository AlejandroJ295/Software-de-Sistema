#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <locale.h>
#include <stdio.h>
#include <cstdlib>
#include <conio.h>
#include <windows.h>
#include <intrin.h>

#include <string.h>

int esperaPulseTecla(int toutMs);
void LeeFabricanteCPU(char fabricante[], int tamfabricante);
void  LeeModeloCPU(char modelo[], int tamModelo);