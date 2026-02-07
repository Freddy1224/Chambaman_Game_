#pragma once
#include "Entidad.h"
#include "dependencias.h"

class Podadora : public Entidad
{
private:
	int direccion;
	int n_frames;
public:
	Podadora(int x, int y) {
		this->x = x;
		this->y = y;
		dx = 0;
		dy = rand() % 2 + 1;
		alto = (int)podadora_abajo.size();
		ancho = (int)podadora_abajo[0].size();
		if (y == 6) {
			direccion = 1;
		}
		else {
			direccion = 2;
		}
	};
	~Podadora() {};

	void Mover() override {
		if (y + dy < 4 || y + dy + alto > 66) {
			dy *= -1;
		}

		if (dy > 0) {
			direccion = 1;
		}
		else if (dy < 0) {
			direccion = 2;
		}

		y += dy;
	};
	
	void Mostrar() override {
		if (direccion == 1) {
			imprimirMatriz(FondoJardinMundo1,podadora_abajo, x, y);
		}
		else if (direccion == 2) {
			imprimirMatriz(FondoJardinMundo1,podadora_arriba, x, y);
		}
	};

	void Borrar() override {
		if (direccion == 1) {
			borrarMatriz(FondoJardinMundo1, podadora_abajo, x, y);
		}
		else if (direccion == 2) {
			borrarMatriz(FondoJardinMundo1, podadora_arriba, x, y);
		}
	};
	
};

