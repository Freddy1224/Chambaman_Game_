#pragma once
#include "dependencias.h"



class Entidad
{
protected:
	int x, y, dx, dy, alto, ancho;
public:
	Entidad() {
		x = y = dx = dy = alto = ancho = 0;
	};
	~Entidad() {};
	
	// Getters comunes
	int getX() { return x; }
	int getY() { return y; }
	int getDX() { return dx; }
	int getDY() { return dy; }
	int getAncho() { return ancho; }
	int getAlto() { return alto; }
	
	// Setters comunes
	void setX(int val) { x = val; }
	void setY(int val) { y = val; }
	void setDX(int val) { dx = val; }
	void setDY(int val) { dy = val; }

	virtual void Mover() = 0;
	virtual void Mostrar() = 0;
	virtual void Borrar() = 0;

	System::Drawing::Rectangle Area() {
		return System::Drawing::Rectangle(x, y, ancho, alto);
	};

	bool Colision(System::Drawing::Rectangle area) {
		if (Area().IntersectsWith(area)) {
			return true;
		}
		return false;
	}

};
