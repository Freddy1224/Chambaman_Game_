#pragma once
#include "aliado.h"
#include "matrices.h"

class Carrito : public Aliado
{
private:
	int usosRestantes;
	bool activo;
	int offsetX;
	int offsetY;

public:
	Carrito() {
		x = y = dx = dy = 0;
		offsetX = 0;     // Misma columna que jugador
		offsetY = 8;     // 8 píxeles ABAJO del jugador
		alto = (int)aliado_mundo2.size();
		ancho = (int)aliado_mundo2[0].size();
		usosRestantes = 2;
		activo = false;
	};
	~Carrito() {};

	void activar(int jugadorX, int jugadorY) {
		activo = true;
		// Posicionarse DEBAJO del jugador
		x = jugadorX + offsetX;
		y = jugadorY + offsetY;
	}

	void desactivar() {
		activo = false;
		Borrar();
	}

	void seguirJugador(int jugadorX, int jugadorY) {
		if (!activo) return;

		// Seguir al jugador manteniendo offset DEBAJO
		x = jugadorX + offsetX;
		y = jugadorY + offsetY;

		// Asegurar que no se salga de los límites
		if (x < 4) x = 4;
		if (x + ancho > 176) x = 176 - ancho;
		if (y < 4) y = 4;
		if (y + alto > 66) y = 66 - alto;
	}

	void usarEscudo() {
		if (usosRestantes > 0) {
			usosRestantes--;
			if (usosRestantes <= 0) {
				desactivar();
			}
		}
	}

	bool estaActivo() {
		return activo;
	}

	int getUsosRestantes() {
		return usosRestantes;
	}

	void Mover() override {
		// El movimiento lo controla seguirJugador()
	};

	void Mostrar() override {
		if (activo) {
			imprimirMatriz(Mundo2fondo, aliado_mundo2, x, y);
		}
	};

	void Borrar() override {
		if (activo) {
			borrarMatriz(Mundo2fondo, aliado_mundo2, x, y);
		}
	};
};
