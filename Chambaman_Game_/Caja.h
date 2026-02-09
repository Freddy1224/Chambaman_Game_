#pragma once
#include "dependencias.h"
#include "Entidad.h"
#include "matrices.h"

class Caja : public Entidad
{
private:
	bool recolectada;
public:
	Caja(int x, int y) {
		this->x = x;
		this->y = y;
		recolectada = false;
		dx = dy = 0;
		alto = (int)objeto_caja.size();
		ancho = (int)objeto_caja[0].size();
	};
	~Caja() {};

	void Mover() override {};

	void Mostrar() override {
		if (!recolectada) {
			imprimirMatriz(Mundo2fondo, objeto_caja, x, y);
		}
	};

	void Borrar() override {
		if (!recolectada) {
			borrarMatriz(Mundo2fondo, objeto_caja, x, y);
		}
	};

	bool estaRecolectada() {
		return recolectada;
	}

	void recolectar() {
		recolectada = true;
		Borrar();
	}

	// Getters para posición
	int getPosX() { return x; }
	int getPosY() { return y; }
};
