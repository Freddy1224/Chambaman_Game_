#pragma once
#include "dependencias.h"
#include "Entidad.h"

class Aliado : public Entidad
{
public:
	Aliado() {};

	~Aliado() {};

	virtual void Mover() = 0;
	virtual void Mostrar() = 0;
	virtual void Borrar() = 0;

};
