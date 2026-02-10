#pragma once

#include "Mundo.h"
#include "Paredes.h"
#include "Meta.h"
#include "Caja.h"
#include "TrabajadorTorpe.h"
#include "Carrito.h"

class Mundo2 : public Mundo
{
private:
	vector<Paredes*> paredesM2;
	Meta* metaM2;
	vector<Caja*> cajasM2;
	vector<TrabajadorTorpe*> trabajadores;
	Carrito* carrito;
	int n_paredes;
	int n_cajas;
	int n_trabajadores;
	int cajasRequeridas;

public:
	Mundo2(Jugador* jugador) {
		completado = false;
		n_paredes = 4;
		n_trabajadores = 4;
		cajasRequeridas = 5;
		this->jugador = jugador;
		carrito = new Carrito();

		jugador->setX(20);
		jugador->setY(30);
		// jugador->setCajasRecolectadas(0); // This method doesnt exist in our unified version, we use constructor init

		metaM2 = new Meta(173, 20, 7, 18);

		paredesM2.push_back(new Paredes(0, 0, 4, 180));
		paredesM2.push_back(new Paredes(0, 66, 4, 180));
		paredesM2.push_back(new Paredes(0, 4, 62, 4));
		paredesM2.push_back(new Paredes(176, 4, 62, 4));

		crearCajasIniciales();
		crearTrabajadores();

		carrito->activar(jugador->getX(), jugador->getY());
	};

	~Mundo2() {
		for (auto p : paredesM2) delete p;
		paredesM2.clear();
		for (auto c : cajasM2) delete c;
		cajasM2.clear();
		for (auto t : trabajadores) delete t;
		trabajadores.clear();
		delete carrito;
		delete metaM2;
	};

	void crearCajasIniciales() {
		cajasM2.push_back(new Caja(40, 20));
		cajasM2.push_back(new Caja(100, 30));
		cajasM2.push_back(new Caja(150, 25));
		cajasM2.push_back(new Caja(60, 50));
		cajasM2.push_back(new Caja(120, 55));
		n_cajas = (int)cajasM2.size();
	}

	bool posicionValidaParaCaja(int x, int y) {
		for (auto caja : cajasM2) {
			if (!caja->estaRecolectada()) {
				int dx_caja = abs(x - caja->getPosX());
				int dy_caja = abs(y - caja->getPosY());
				if (dx_caja < 15 && dy_caja < 8) {
					return false;
				}
			}
		}

		System::Drawing::Rectangle areaCaja = System::Drawing::Rectangle(x, y,
			(int)objeto_caja[0].size(), (int)objeto_caja.size());

		for (auto pared : paredesM2) {
			if (areaCaja.IntersectsWith(pared->Area())) {
				return false;
			}
		}

		return true;
	}

	void crearNuevaCaja() {
		int nx, ny;
		int intentos = 0;

		do {
			nx = rand() % 150 + 15;
			ny = rand() % 50 + 10;
			intentos++;

			if (intentos > 50) {
				nx = 80;
				ny = 40;
				break;
			}

		} while (!posicionValidaParaCaja(nx, ny));

		cajasM2.push_back(new Caja(nx, ny));
		n_cajas++;
	}

	void crearTrabajadores() {
		trabajadores.push_back(new TrabajadorTorpe(60, 10));
		trabajadores.push_back(new TrabajadorTorpe(120, 10));
		trabajadores.push_back(new TrabajadorTorpe(80, 60));
		trabajadores.push_back(new TrabajadorTorpe(140, 60));
	}

	void ReinicioDeValores() {
		completado = false;
        jugador->setMundoActual(2);
        jugador->setFondo(&Mundo2fondo);
		jugador->setX(20);
		jugador->setY(30);
		jugador->setCajas(0);

		for (auto caja : cajasM2) {
			delete caja;
		}
		cajasM2.clear();

		crearCajasIniciales();

		for (auto t : trabajadores) {
			delete t;
		}
		trabajadores.clear();

		crearTrabajadores();

		carrito->desactivar();
		delete carrito;
		carrito = new Carrito();
		carrito->activar(jugador->getX(), jugador->getY());
	}

	bool verificar_colisionesParedes() {
		for (int i = 0; i < n_paredes; i++) {
			if (jugador->Colision(paredesM2.at(i)->Area())) {
				return true;
			}
		}
		return false;
	}

	void verificar_colisionesCajas() {
		for (int i = 0; i < n_cajas; i++) {
			Caja* caja = cajasM2.at(i);
			if (!caja->estaRecolectada() && jugador->Colision(caja->Area())) {
				caja->recolectar();
				jugador->incCajas();
				break;
			}
		}
	}

	void verificar_colisionesTrabajadores() {
		for (int i = 0; i < n_trabajadores; i++) {
			if (jugador->Colision(trabajadores.at(i)->Area())) {
				if (carrito->estaActivo() && carrito->getUsosRestantes() > 0) {
					carrito->usarEscudo();

					for (int j = 0; j < 2; j++) {
						carrito->Borrar();
						Sleep(30);
						carrito->Mostrar();
						Sleep(30);
					}
				}
				else {
					if (jugador->getCajas() > 0) {
						jugador->setCajas(jugador->getCajas() - 1);
						crearNuevaCaja();

						for (int j = 0; j < 3; j++) {
							jugador->Borrar();
							Sleep(30);
							jugador->Mostrar();
							Sleep(30);
						}
					}
				}
				break;
			}
		}
	}

	void mostrarCajas() {
		for (auto caja : cajasM2) {
			caja->Mostrar();
		}
	}

	void mostrarTrabajadores() {
		for (auto trabajador : trabajadores) {
			trabajador->Mostrar();
		}
	}

	void borrarTrabajadores() {
		for (auto trabajador : trabajadores) {
			trabajador->Borrar();
		}
	}

	void moverTrabajadores() {
		for (auto trabajador : trabajadores) {
			trabajador->Mover();
		}
	}

	void animacion_inicialM2() {
		system("cls");
		imprimirMatriz(Pregunta_Mundo2, 0, 0);
		Sleep(3000);
		system("cls");
		imprimirMatriz(mundo2_instrucciones, 0, 0);
		_getch();
		imprimirMatriz(mundo2_instrucciones2, 0, 0);
		_getch();
		imprimirMatriz(Mundo2fondo, 0, 0);
		Sleep(1000);
	}

	bool IniciarMundo() override {
		Console::CursorVisible = false;
		ReinicioDeValores();
		jugador->setVidas(3);

		animacion_inicialM2();

		char tecla;
		const int velocidad = 4;

		do {
			if (_kbhit()) {
				tecla = _getch();
				jugador->Borrar();

				if (carrito->estaActivo()) {
					carrito->Borrar();
				}

				switch (tecla)
				{
				case 'W':
				case 'w':
					jugador->setDY(-velocidad);
					jugador->Mover();
					if (verificar_colisionesParedes() == true) {
						jugador->setDY(velocidad);
						jugador->Mover();
					}
					jugador->setDY(0);
					break;
				case 'S':
				case 's':
					jugador->setDY(velocidad);
					jugador->Mover();
					if (verificar_colisionesParedes() == true) {
						jugador->setDY(-velocidad);
						jugador->Mover();
					}
					jugador->setDY(0);
					break;
				case 'A':
				case 'a':
					jugador->setDX(-velocidad);
					jugador->Mover();
					if (verificar_colisionesParedes() == true) {
						jugador->setDX(velocidad);
						jugador->Mover();
					}
					jugador->setDX(0);
					break;
				case 'D':
				case 'd':
					jugador->setDX(velocidad);
					jugador->Mover();
					if (verificar_colisionesParedes() == true) {
						jugador->setDX(-velocidad);
						jugador->Mover();
					}
					jugador->setDX(0);
					break;
				default:
					break;
				}
			}

			if (carrito->estaActivo()) {
				carrito->Borrar();
				carrito->seguirJugador(jugador->getX(), jugador->getY());
			}

			borrarTrabajadores();
			moverTrabajadores();

			mostrarCajas();
			mostrarTrabajadores();
			jugador->Mostrar();
			if (carrito->estaActivo()) {
				carrito->Mostrar();
			}

			verificar_colisionesCajas();
			verificar_colisionesTrabajadores();

			// Victoria Mundo 2
			if (jugador->Colision(metaM2->Area())) {
				if (jugador->getCajas() >= 5) {
					completado = true;
					break;
				}
			}

			if (jugador->getVidas() <= 0) {
				system("cls");
				imprimirMatriz(game_overM1F1, 0, 0);
				_getch();
				completado = false;
				break;
			}

			Sleep(50);

		} while (true);
		
		return completado;
	}

	void setCompletado(bool completado) {
		this->completado = completado;
	}
};
