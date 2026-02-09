#pragma once
#include "dependencias.h"
#include "Jugador.h"
#include "matrices.h"

class Mundo
{
protected:
	Jugador* jugador;
	bool completado;
public:
	Mundo() {};
	~Mundo() {};

	virtual bool IniciarMundo() = 0;



};

