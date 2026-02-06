#pragma once
#include "Mundo.h"
#include "podadora.h"

class Mundo1 : public Mundo
{	
private:
	vector<Podadora*> podadoras;
	int n_podadoras;
public:
	Mundo1(Jugador * jugador) {
		completado = false;
		n_podadoras = 9;
		this->jugador = jugador;
		jugador->setX(20);
		jugador->setY(30);
	};
	~Mundo1() {
		if (jugador != nullptr) {
			delete jugador;
			jugador = nullptr;
		}
		for (auto p : podadoras) delete p;
		podadoras.clear();
	};
	//borrar de espacio
	void deletearPodadoras() {
		for (auto p : podadoras) delete p;
		podadoras.clear();
	}
	void verificar_colisiones() {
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
					Sleep(200);
					imprimirMatriz(game_overM1F2, 0, 0);
					Sleep(200);
				}
				
				break;
			}
		}
	}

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
	
	void IniciarMundo() override {
		imprimirMatriz(Mundo1Escena1, 0, 0);
		Sleep(50);
		imprimirMatriz(Mundo1Escena2, 0, 0);
		Sleep(50);
		imprimirMatriz(FondoJardinMundo1, 0, 0);
		jugador->setVidad(2);
		deletearPodadoras();
		setNPodadoras(9); //esta linea fue agregada pq me di cuenta de que cuando se vuelve a iniciar el mundo como ya se declaro antes lo del M1, el numero de podadoras se queda disminuido;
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
					jugador->setDY(0);
					break;
				case 'S':
				case 's':
					jugador->setDY(velocidad);
					jugador->Mover();
					jugador->setDY(0);
					break;
				case 'A':
				case 'a':
					jugador->setDX(-velocidad);
					jugador->Mover();
					jugador->setDX(0);
					break;
				case 'D':
				case 'd':
					jugador->setDX(velocidad);
					jugador->Mover();
					jugador->setDX(0);
					break;
				default:
					break;
				}
			};

			MoverPodadoras();
			imprimir_podadoras();

			jugador->Mostrar();
			verificar_colisiones();

			Sleep(50);
			if (jugador->getVidas() == 0) {
					break;
			}
			
		} while (completado == false);

		/*return completado;*/
	}

	//setters;
	void setNPodadoras(int n_podadoras) {
		this->n_podadoras = n_podadoras;
	};

	//getter;
};

