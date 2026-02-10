#include "matrices.h"
#include "Controladora.h"


void enableANSI() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;

    DWORD dwMode = 0;
    if (!GetConsoleMode(hOut, &dwMode)) return;

    // Agrega el flag para permitir secuencias ANSI
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
}

int main() {
    enableANSI();
	srand((unsigned int)time(0));
	Console::CursorVisible = false;
	Controladora *controller = new Controladora; 
	controller->IniciarJuego();
	delete controller;
	return 0;
}