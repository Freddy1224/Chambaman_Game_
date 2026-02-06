#pragma once
#include "dependencias.h"
#include "matrices.h"
#include "Entidad.h"

class Jugador : public Entidad
{
private:
	int n_vidas;
	int frame;
public:
	Jugador() {
		alto = prota_relajado.size();
		ancho = prota_relajado[0].size();
		frame = 1;
	};
	~Jugador() {};
	
	//setters;
	void setVidad(int n_vidas) {
		this->n_vidas = n_vidas;
	}
	void setX(int x) {
		this->x = x;
	}
	void setY(int y) {
		this->y = y;
	}
	void setDX(int dx) {
		this->dx = dx;
	}
	void setDY(int dy) {
		this->dy = dy;
	}
	//getters;
	int getX() {
		return x;
	}
	int getY() {
		return y;
	}
	int getDX() {
		return dx;
	}
	int getDY() {
		return dy;
	}
	int getVidas() {
		return n_vidas;
	}

	void Mover() override {

		if (x + dx >= 0 && x + dx + ancho <= 180) {
			x += dx;
		}
		if (y + dy >= 0 && y + dy + alto <= 70) {
			y += dy;
		}

	}
	void Mostrar() override {
		//provisionalmente coloco fondojardinMundo 1; pero esta funcion tendra que ser mejorada, tal vez un indice para mundo y esas cosas:
		if (_kbhit()) {
			if (frame == 1) {
				imprimirMatriz(FondoJardinMundo1, prota_mov_frame1, x, y);
				frame++;
			}
			else if (frame == 2) {
				imprimirMatriz(FondoJardinMundo1, prota_mov_frame2, x, y);
				frame--;
			}
		}
		else {
			imprimirMatriz(FondoJardinMundo1,prota_relajado, x, y);
		}
	};

	void Borrar() override {
		borrarMatriz(FondoJardinMundo1, prota_relajado, x, y);
	};

	void RestarVida() {
		if (n_vidas > 0) {
			n_vidas--;
		}
	}
};

