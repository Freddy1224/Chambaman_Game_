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
