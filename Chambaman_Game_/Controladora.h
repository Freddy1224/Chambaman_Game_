#pragma once
#include "matrices.h"
#include "Mundo1.h"
#include "Mundo3.h"

class Controladora
{
private:
	Mundo1* M1;
	Mundo3* M3;
	bool completadoM1;
	bool completadoM2;
	bool completadoM3;
	Jugador* jugador;
public:
	Controladora() {
		jugador = new Jugador();
		M1 = new Mundo1(jugador);
		M3 = nullptr;
		completadoM1 = false;
		completadoM2 = false;
		completadoM3 = false;
		
	};
	~Controladora() {
		delete M1;
	};

	int Menu() {
		int opcion_amarilla = 1;
		int opcion_definitiva = 0;
		int seleccion = 0;
		imprimirMatriz(menu_neutral, 0, 0);
		
		do {
			
			if (opcion_amarilla == 1) {
					borrarMatriz(menu_neutral, MenuCreditosAmarillo, 63, 41);
					borrarMatriz(menu_neutral, MenuSalirAmarillo, 63, 52);
					imprimirMatriz(MenuIniciarAmarillo, 63, 30);
			}
			else if (opcion_amarilla == 2) {
					borrarMatriz(menu_neutral, MenuIniciarAmarillo, 63, 30);
					borrarMatriz(menu_neutral, MenuSalirAmarillo, 63, 52);
					imprimirMatriz(MenuCreditosAmarillo, 63, 41);
			}
			else if (opcion_amarilla == 3) {
					borrarMatriz(menu_neutral, MenuIniciarAmarillo, 63, 30);
					borrarMatriz(menu_neutral, MenuCreditosAmarillo, 63, 41);
					imprimirMatriz(MenuSalirAmarillo, 63, 52);
			}

			char tecla = _getch();

			if (tecla == 119 || tecla == 'W' || tecla == 'w') { // w
				opcion_amarilla--; 
				if (opcion_amarilla < 1) {
					opcion_amarilla = 3;
				}
			}
			if (tecla == 115 || tecla == 'S' || tecla == 's') { // s
				opcion_amarilla++; 
				if (opcion_amarilla > 3) {
					opcion_amarilla = 1;
				}
			}
			//si es enter la wea se coloca osea se manda como int;
			if (tecla == 13) {
				opcion_definitiva = opcion_amarilla;
			}

	    } while (opcion_definitiva == 0);
		
		return opcion_definitiva;
	};

	void IniciarJuego() {
		int  opcion = 0;
		do {
			opcion = Menu();
			switch (opcion)
			{
			case 1:
				// M1->IniciarMundo();
				// if (completadoM1 == true) {
				// 	std::cout << " ";
				// };
				
				// Salto directo a Mundo 3 para pruebas
				M3 = new Mundo3(jugador);
				M3->IniciarMundo();
				delete M3;
				M3 = nullptr;
				break;
			case 2:
				imprimirMatriz(creditos, 0, 0);
				_getch();
				break;
			case 3:
				//aca deberia de ir una matriz de gracias por jugar o alg
				//imprimirMatriz(MenuIniciarAmarillo, 0, 0);
				break;
			default:
				break;
			}
		} while (opcion != 3);
		_getch();
	};


};