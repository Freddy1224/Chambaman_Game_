#pragma once
#include "matrices.h"
#include "Mundo1.h"
#include "Mundo2.h"
#include "Mundo3.h"

class Controladora
{
private:
	Mundo1* M1;
	Mundo2* M2;
	Mundo3* M3;
	Jugador* jugador;
public:
	Controladora() {
		jugador = new Jugador();
		M1 = new Mundo1(jugador);
		M2 = new Mundo2(jugador);
		M3 = nullptr;
	};
	~Controladora() {
		if(M1) delete M1;
		if(M2) delete M2;
		if(M3) delete M3;
		if(jugador) delete jugador;
	};

	int Menu() {
		int opcion_amarilla = 1;
		int opcion_definitiva = 0;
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
			if (tecla == 'W' || tecla == 'w') {
				opcion_amarilla--; 
				if (opcion_amarilla < 1) opcion_amarilla = 3;
			}
			if (tecla == 'S' || tecla == 's') {
				opcion_amarilla++; 
				if (opcion_amarilla > 3) opcion_amarilla = 1;
			}
			if (tecla == 13) {
				opcion_definitiva = opcion_amarilla;
			}
	    } while (opcion_definitiva == 0);
		
		return opcion_definitiva;
	};

	void IniciarJuego() {
		int opcion = 0;
		bool completadoM1 = true;
		bool completadoM2 = true;
		bool completadoM3 = false;

		do {
			opcion = Menu();
			switch (opcion)
			{
			case 1:
				// Ejecutar Mundo 1
				if (M1) completadoM1 = M1->IniciarMundo();
				
				// Si M1 completado, ir a M2
				if (completadoM1) {
					// Preparar transicion (se puede borrar M1 si se quiere ahorrar memoria)
					if (M2 != nullptr) {
						delete M2; // reiniciarlo por si acaso
					}
					M2 = new Mundo2(jugador);
					
					// Ejecutar Mundo 2
					completadoM2 = M2->IniciarMundo();
					
					if (completadoM2) {
						// Secuencia Cinematica Transicion M2 -> M3
						system("cls");
						imprimirMatriz(Cinematica_IA_1, 0, 0); _getch(); system("cls");
						imprimirMatriz(Cinematica_IA_2, 0, 0); _getch(); system("cls");
						imprimirMatriz(Cinematica_Humano_1, 0, 0); _getch(); system("cls");
						imprimirMatriz(Cinematica_Humano_2, 0, 0); _getch(); system("cls");
						imprimirMatriz(Cinematica_Final_M2_M3, 0, 0); _getch(); system("cls");
					}
				}

				// Si M2 completado, ir a M3
				if (completadoM2) {
					if (M3 != nullptr) delete M3;
					M3 = new Mundo3(jugador);
					completadoM3 = M3->IniciarMundo();
					
					if (completadoM3) {
						// Secuencia de Victoria Final
						system("cls");
						imprimirMatriz(YouWin, 0, 0);
						_getch();
						system("cls");
						imprimirMatriz(Pregunta_Mundo3, 0, 0);
						Sleep(4000); // Sin interaccion
						system("cls");
						// Animacion Despido (Loop hasta presionar tecla)
						while (!_kbhit()) {
							system("cls");
							imprimirMatriz(Despido_Chambaman_F1, 0, 0);
							Sleep(500);
							system("cls");
							imprimirMatriz(Despido_Chambaman_F2, 0, 0);
							Sleep(500);
						}
						_getch(); // Consumir tecla para volver al menu
					}

					// Limpieza post-juego
					delete M3; 
					M3 = nullptr;
				}
				break;
			case 2:
				imprimirMatriz(creditos, 0, 0);
				_getch();
				break;
			case 3:
				break;
			default:
				break;
			}
		} while (opcion != 3);
	};
};
