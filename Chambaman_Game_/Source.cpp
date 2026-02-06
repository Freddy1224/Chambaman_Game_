#include "matrices.h"
#include "Controladora.h"


int main() {
	srand(time(0));
	Console::CursorVisible = false;
	Controladora *controller = new Controladora; 
	controller->IniciarJuego();
	delete controller;
	return 0;
}