#pragma once
#include "aliado.h"
#include "matrices.h"

class RobotM1 : public Aliado
{
private:
	int frame;
public:
	RobotM1() {
		frame = 1;
		x = 17;
		y = 57;
		alto = 7;
		ancho = 8;
		dx = dy = 0;
	};
	~RobotM1() {

	};
	void Mover() override {};
	void Mostrar() override {
		if (frame == 1) {
			imprimirMatriz(FondoJardinMundo1,robotM1Encendido, x, y);
		}
		if (frame == 2) {
			imprimirMatriz(FondoJardinMundo1, robotM2Apagado, x, y);
		}
	}
	void Borrar() override {
		borrarMatriz(FondoJardinMundo1, robotM1Encendido, x, y);
	}

	//setter
	void setFrame(int frame) {
		this->frame = frame;
	}
};
