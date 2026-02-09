#pragma once
#include "Entidad.h"
#include "dependencias.h"
#include "matrices.h"

class TrabajadorTorpe : public Entidad
{
private:
	int direccion;
	int frame;
	int velocidad;

public:
	TrabajadorTorpe(int x, int y) {
		this->x = x;
		this->y = y;
		velocidad = rand() % 2 + 1;
		direccion = (rand() % 2 == 0) ? 1 : 2;
		alto = (int)enemigo_relajado.size();
		ancho = (int)enemigo_relajado[0].size();
		frame = 1;
	};
	~TrabajadorTorpe() {};

	void Mover() override {
		if (direccion == 1) {
			if (y + velocidad + alto > 66) {
				direccion = 2;
				y = 66 - alto;
			}
			else {
				y += velocidad;
			}
		}
		else if (direccion == 2) {
			if (y - velocidad < 4) {
				direccion = 1;
				y = 4;
			}
			else {
				y -= velocidad;
			}
		}

		frame++;
		if (frame > 4) frame = 1;
	};

	void Mostrar() override {
		if (frame == 1) {
			imprimirMatriz(Mundo2fondo, enemigo_relajado, x, y);
		}
		else if (frame == 2) {
			imprimirMatriz(Mundo2fondo, enemigo_frame1, x, y);
		}
		else if (frame == 3) {
			imprimirMatriz(Mundo2fondo, enemigo_frame2, x, y);
		}
		else if (frame == 4) {
			imprimirMatriz(Mundo2fondo, enemigo_frame3, x, y);
		}
	};

	void Borrar() override {
		borrarMatriz(Mundo2fondo, enemigo_relajado, x, y);
	};
};
