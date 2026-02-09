#pragma once
#include "dependencias.h"
#include "Entidad.h"

//literal un clon de paredes, hechas solo pa legibilidad
class Meta : public Entidad
{
public:
	Meta() {};
	Meta(int x, int y, int alto, int ancho) {
		this->x = x;
		this->y = y;
		this->alto = alto;
		this->ancho = ancho;
	};
	~Meta() {};

	void Mover() override {};
	void Mostrar() override {};
	void Borrar() override {};
};
