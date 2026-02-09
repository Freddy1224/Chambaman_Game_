#pragma once
#include "dependencias.h"
#include "Entidad.h"

//solo tiene el nombre y un constructor diferente, por lo demas es identica a entidad xd; solo existe para  legibilidad;
class Paredes : public Entidad
{
public:
	Paredes(int x, int y, int alto, int ancho) {
		this->x = x;
		this->y = y;
		this->alto = alto;
		this->ancho = ancho;
	};
	~Paredes() {};

	void Mover() override {};
	void Mostrar() override {};
	void Borrar() override {};
};
