#pragma once
#include "Mundo.h"
#include "podadora.h"
#include "Paredes.h"
#include "Meta.h"
#include "RobotM1.h"

class Mundo1 : public Mundo
{	
private:
	vector<Podadora*> podadoras;
	vector<Paredes*> paredesM1;
	Meta* metaM1;
	RobotM1* robot;
	int n_podadoras;
	int n_paredes;
public:
	Mundo1(Jugador * jugador) {
		completado = false;
		n_podadoras = 9;
		n_paredes = 4;
		this->jugador = jugador;
		jugador->setX(20);
		jugador->setY(30);
		metaM1 = new Meta(173, 20, 7, 18);
		robot = new RobotM1();
		paredesM1.push_back(new Paredes(0, 0, 4, 180));
		paredesM1.push_back(new Paredes(0, 66, 4, 180));
		paredesM1.push_back(new Paredes(175, 4, 5, 16));
		paredesM1.push_back(new Paredes(175, 39, 5, 28));
		
	};
	~Mundo1() {
        // En el original de compañeros borran al jugador aqui, lo cual es peligroso
        // si la controladora tambien lo borra. Pero seguire su logica si asi lo tienen.
        // Espera, la controladora de compañeros tambien hace delete jugador. 
        // Eso causaria crash. Quitaremos el delete jugador de aqui.
		for (auto p : podadoras) delete p;
		podadoras.clear();
		for (auto p : paredesM1) delete p;
		paredesM1.clear();
		delete robot;
		delete metaM1;
	};

	void ReinicioDeValores() {
		completado = false;
        jugador->setMundoActual(1);
        jugador->setFondo(&FondoJardinMundo1);
		jugador->setX(20);
		jugador->setY(30);
	}
	//borrar de espacio
	void deletearPodadoras() {
		for (auto p : podadoras) delete p;
		podadoras.clear();
	}
	
	void verificar_colisionesEnemigos() {
	
		for (int i = 0; i < n_podadoras; i++) {
			if (jugador->Colision(podadoras.at(i)->Area())) {
				//borras la imagen de podadora;
				podadoras.at(i)->Borrar();
				//borras el contenido del espacio, del puntero
				delete podadoras.at(i);
				//eliminas el indice de las podadoras como tal del vector
				podadoras.erase(podadoras.begin() + i);
				//disminuyes el numero de podadoras;
				n_podadoras--;
				jugador->RestarVida();
				jugador->Borrar();
				jugador->setX(20);
				jugador->setY(30);
				if (jugador->getVidas() == 1) {
					animacionSacrificioRobot();
				}
				else if (jugador->getVidas() == 0) {
					imprimirMatriz(game_overM1F1, 0, 0);
					Sleep(300);
					imprimirMatriz(game_overM1F2, 0, 0);
					_getch();
				}
				
				break;
			}
		}
	}
	bool verificar_colisionesAmigos() {
		bool colision = false;
		if (jugador->Colision(robot->Area())) {
			colision = true;
		}
		for (int i = 0; i < n_paredes; i++) {
			if (jugador->Colision(paredesM1.at(i)->Area())) {
				colision = true;
			}
		}
		return colision;
	}

	void animacion_inicialM1_despido() {
		imprimirMatriz(Mundo1Escena1, 0, 0);
		_getch();
		imprimirMatriz(Mundo1Escena2, 0, 0);
		_getch();
		imprimirMatriz(Mundo1Pregunta, 0, 0);
		_getch();
		imprimirMatriz(FondoJardinMundo1, 0, 0);
	};
	void animacionSacrificioRobot() {
		imprimirMatriz(animacion_robot_f1, 0, 0);
		Sleep(100);
		imprimirMatriz(animacion_robot_f2, 0, 0);
		Sleep(100);
		imprimirMatriz(animacion_robot_f3, 0, 0);
		Sleep(100);
		imprimirMatriz(FondoJardinMundo1, 0, 0);

	}
	void generar_podadoras() {
		int contador_iarriba = 0;
		int contador_iabajo = 0;

		for (int i = 0; i < n_podadoras; i++) {
			if (i % 2 == 0) {
				podadoras.push_back(new Podadora(52 + (contador_iarriba * 24), 6));
				contador_iarriba++;
			}
			else {
				podadoras.push_back(new Podadora(64 + (contador_iabajo * 24), 61));
				contador_iabajo++;
			}
		}
	};
	//cosas de matrices
	void imprimir_podadoras() {
		for (int i = 0; i < n_podadoras; i++) {
			podadoras.at(i)->Mostrar();
		};
	};
	void borrarPodadoras() {
		for (int i = 0; i < n_podadoras; i++) {
			podadoras.at(i)->Borrar();
		}
	}
	void MoverPodadoras() {
		for (int i = 0; i < n_podadoras; i++) {
			podadoras.at(i)->Mover();
		}
	
	};
	
	bool IniciarMundo() override {
		Console::CursorVisible = false;
		ReinicioDeValores();
		animacion_inicialM1_despido();
		jugador->setVidas(3);
		deletearPodadoras();
		setNPodadoras(9); 
		generar_podadoras();
		jugador->Mostrar();
		imprimir_podadoras();
		char tecla;
		const int velocidad = 4;
		do {
			borrarPodadoras();
			if (_kbhit()) {
				tecla = _getch();
				jugador->Borrar();

				switch (tecla)
				{
				case 'W':
				case 'w':
					jugador->setDY(-velocidad);
					jugador->Mover();
					if (verificar_colisionesAmigos() == true) {
						jugador->setDY(velocidad);
						jugador->Mover();
					}
					jugador->setDY(0);
					break;
				case 'S':
				case 's':
					jugador->setDY(velocidad);
					jugador->Mover();
					if (verificar_colisionesAmigos() == true) {
						jugador->setDY(-velocidad);
						jugador->Mover();
					}
					jugador->setDY(0);
					break;
				case 'A':
				case 'a':
					jugador->setDX(-velocidad);
					jugador->Mover();
					if (verificar_colisionesAmigos() == true) {
						jugador->setDX(velocidad);
						jugador->Mover();
					}
					jugador->setDX(0);
					break;
				case 'D':
				case 'd':
					jugador->setDX(velocidad);
					jugador->Mover();
					if (verificar_colisionesAmigos() == true) {
						jugador->setDX(-velocidad);
						jugador->Mover();
					}
					jugador->setDX(0);
					break;
				default:
					break;
				}
			};

			MoverPodadoras();
			imprimir_podadoras();
			jugador->Mostrar();
			robot->Mostrar();
			verificar_colisionesEnemigos();

			if (jugador->Colision(metaM1->Area())) {
				completado = true;
			}
			if (jugador->getVidas() == 1) {
				robot->setFrame(2);
			}
			
			Sleep(50);
			if (jugador->getVidas() == 0) {
				break;
			}
			
		} while (completado == false);
		return completado;
	}

	//setters;
	void setNPodadoras(int n_podadoras) {
		this->n_podadoras = n_podadoras;
	};
	void setCompletado(bool completado) {
		this->completado = completado;
	}
};
