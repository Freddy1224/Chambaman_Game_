#pragma once
#include "Mundo.h"
#include "matrices.h"
#include "Boss.h"
#include "Robot.h"
#include "Bomba.h"
#include "Laser.h"
#include <vector>
#include <conio.h>

class Mundo3 : public Mundo {
private:
    Boss* bossGigante;
    Robot* robotSoporte;
    Bomba* bombaCarrito;
    std::vector<Laser*> laseres;

    // variables de control de spawn
    int spawnRobotTimer;
    int timerBombaSpawn;

public:
    Mundo3(Jugador* jugador) {
        // esto me salvo la vida (el juego estaba demasiado lento sin esto xd)
        // 
        // --- EXPLICACIÓN TÉCNICA DE OPTIMIZACIÓN I/O ---
        // Estas dos líneas son el "turbo" que permite que la consola de Windows maneje 
        // gráficos de matrices sin lag ni parpadeos constantes:

        // 1. sync_with_stdio(false); 
        // [PROBLEMA]: Por defecto, C++ sincroniza sus buffers ('cout') con los de C ('printf'). Esta sincronización
        // añade una carga de procesamiento enorme cuando imprimimos miles de caracteres por segundo.
        // [SOLUCIÓN]: Al ponerlo en 'false', cortamos esa conexión. 'cout' puede escribir directamente
        // en el buffer de salida sin preguntar a nadie, aumentando la velocidad de renderizado exponencialmente.
        ios_base::sync_with_stdio(false); 

        // 2. cin.tie(NULL);
        // [PROBLEMA]: Por defecto, 'cin' está "atado" a 'cout'. Esto significa que antes de que el
        // programa pueda leer una tecla (cin), el sistema fuerza un vaciado (flush) de todo lo que 
        // esté pendiente en el buffer de salida (cout). 
        // [SOLUCIÓN]: En un juego pedimos entrada del teclado en cada tick del loop. Desvincularlos ('NULL')
        // evita que el renderizado se detenga a esperar por el teclado, manteniendo los FPS estables
        // y haciendo que el movimiento del personaje sea mucho más suave.
        cin.tie(NULL); 

        this->jugador = jugador;
        completado = false;

        bossGigante = nullptr;
        robotSoporte = nullptr;
        bombaCarrito = nullptr;

        // el jugador inicia con 3 vidas 
        jugador->setVidas(3);
    };

    ~Mundo3() {
        if (bossGigante) delete bossGigante;
        if (robotSoporte) delete robotSoporte;
        if (bombaCarrito) delete bombaCarrito;
        for (auto laser : laseres) {
            delete laser;
        }
        laseres.clear();
    };

    // resetea el estado de todos los elementos para un "reinicio de nivel desde cero"
    void ReiniciarComponentes() {
        // limpiar laseres existentes
        for (auto laser : laseres) delete laser;
        laseres.clear();

        // resetar Robot y Bomba
        if (robotSoporte) { delete robotSoporte; robotSoporte = nullptr; }
        if (bombaCarrito) { delete bombaCarrito; bombaCarrito = nullptr; }

        // resetear Boss (nueva instancia con vidas completas y sin explosiones)
        if (bossGigante) delete bossGigante;
        bossGigante = new Boss(145, 0);
        bossGigante->setFondo(&escenario_boss_m3);

        // reposicionar jugador
        jugador->setX(5);
        jugador->setY(20);
        jugador->setFondo(&escenario_boss_m3);

        spawnRobotTimer = 0;
        timerBombaSpawn = 0;
    }

    // muestra la matriz HUD correspondiente a las vidas actuales
    void MostrarHUDActual() {
        vvi* hudMatriz = nullptr;
        int vidas = jugador->getVidas();

        if (vidas == 3) hudMatriz = &HUD_3_vidas;
        else if (vidas == 2) hudMatriz = &HUD_2_vidas;
        else if (vidas == 1) hudMatriz = &HUD_1_vida;

        if (hudMatriz != nullptr && !hudMatriz->empty()) {
            system("cls");
            imprimirMatriz(*hudMatriz, 0, 0);
            Sleep(2500); // pausa para que el jugador vea el cambio de estado
        }
    }



	bool IniciarMundo() override {
        Console::CursorVisible = false;

        // LOOP DE VIDAS (ESTILO MARIO) 
        while (jugador->getVidas() > 0 && !completado) {

            // mostrar pantalla de vidas antes de empezar
            MostrarHUDActual();

            // preparar el nivel desde cero
            ReiniciarComponentes();

            system("cls");
            if (!escenario_boss_m3.empty()) {
                imprimirMatriz(escenario_boss_m3, 0, 0);
            }
            else {
                // modo fallback si no hay fondo
                for (int i = 0; i < 80; i++) { Console::SetCursorPosition(i, 3); cout << "_"; }
                for (int i = 0; i < 80; i++) { Console::SetCursorPosition(i, 28); cout << "_"; }
            }

            // jugador->Mostrar(escenario_boss_m3); // In M3 original code from user, it was just Mostrar() because jugador logic seems diff. 
            // WAIT, in "Version que mi compañero unio", M3 calls jugador->Mostrar(escenario_boss_m3);
            // In the "current" faulty version, it calls jugador->Mostrar().
            // I should stick to the current file's logic unless I see errors there too.
            // The user's M3.h has just jugador->Mostrar(). I will keep it as is but add the return type.
            jugador->Mostrar(); 

            bool vidaPerdidaLoop = false;
            char tecla;

            // loop de Gameplay de la Vida Actual (por cada vida)
            do {
                // GESTION DE ENTIDADES 
                // Same here, bossGigante->Mostrar() takes no args in user version, but takes matrix in partner version.
                // I will NOT change arguments, just return type.
                bossGigante->Mostrar();
                bossGigante->Mover();

                if (bossGigante->PuedeDisparar()) {
                    int spawnX = 118;
                    int spawnY = 3 + rand() % (66 - 3 + 1);
                    Laser* l = new Laser(spawnX, spawnY);
                    l->setFondo(&escenario_boss_m3);
                    laseres.push_back(l);
                }

                if (robotSoporte == nullptr && bombaCarrito == nullptr && rand() % 50 == 0) {
                    int spawnY = 3 + rand() % 35;
                    robotSoporte = new Robot(0, spawnY);
                    robotSoporte->setFondo(&escenario_boss_m3);
                    timerBombaSpawn = 200;
                }

                if (robotSoporte != nullptr) {
                    robotSoporte->Mover();
                    robotSoporte->Mostrar();

                    // logica escalonada para la bomba
                    if (timerBombaSpawn > 0) {
                        timerBombaSpawn--;
                        if (timerBombaSpawn == 0 && bombaCarrito == nullptr) {
                            // spawn de la bomba
                            bombaCarrito = new Bomba(robotSoporte->getAncho(), robotSoporte->getY() + 1);
                            bombaCarrito->setFondo(&escenario_boss_m3);
                        }
                    }

                    if (bombaCarrito != nullptr && bombaCarrito->EsRecogida()) {
                        robotSoporte->Borrar();
                        delete robotSoporte;
                        robotSoporte = nullptr;
                    }
                }

                if (bombaCarrito != nullptr) {
                    bombaCarrito->Mover();
                    if (bombaCarrito->Exploto()) {
                        bossGigante->TriggerExplosion(bombaCarrito->getX(), bombaCarrito->getY());
                        System::Drawing::Rectangle areaExplosion = bombaCarrito->Area();
                        areaExplosion.Inflate(5, 5);
                        if (jugador->Colision(areaExplosion)) {
                            //ANIMACIÓN DE EXPLOSION EN EL PERSONAJE 
                            imprimirMatriz(explosion_nucleo_frame1, jugador->getX(), jugador->getY());
                            Sleep(200);
                            imprimirMatriz(explosion_nucleo_frame2, jugador->getX(), jugador->getY());
                            Sleep(200);

                            vidaPerdidaLoop = true; // daño por area de bomba
                        }
                        bombaCarrito->Borrar();
                        delete bombaCarrito;
                        bombaCarrito = nullptr;
                    }
                    else if (!bombaCarrito->EsRecogida() && bombaCarrito->getX() >= 128) {
                        bossGigante->RecibirDano(bombaCarrito->getY());
                        bombaCarrito->Borrar();
                        delete bombaCarrito;
                        bombaCarrito = nullptr;
                    }
                    else if (bombaCarrito->getX() > 140) {
                        bossGigante->TriggerExplosion(bombaCarrito->getX(), bombaCarrito->getY());
                        bombaCarrito->Borrar();
                        delete bombaCarrito;
                        bombaCarrito = nullptr;
                    }
                }

                for (int i = 0; i < (int)laseres.size(); i++) {
                    laseres[i]->Mover();
                    if (laseres[i]->FueraDePantalla()) {
                        laseres[i]->Borrar();
                        delete laseres[i];
                        laseres.erase(laseres.begin() + i);
                        i--;
                    }
                    else if (laseres[i]->Colision(System::Drawing::Rectangle(jugador->getX(), jugador->getY(), jugador->getAncho(), jugador->getAlto()))) {
                        vidaPerdidaLoop = true; // daño por laser
                    }
                }

                // INPUT JUGADOR
                if (_kbhit()) {
                    tecla = toupper(_getch());
                    jugador->Borrar();
                    if (tecla == 'A' && jugador->getX() > 4) jugador->setX(jugador->getX() - 2);
                    if (tecla == 'D' && jugador->getX() < 117) jugador->setX(jugador->getX() + 2);
                    if (tecla == 'W' && jugador->getY() > 4) jugador->setY(jugador->getY() - 1);
                    if (tecla == 'S' && jugador->getY() < 70) jugador->setY(jugador->getY() + 1);
                    if (tecla == ' ' && bombaCarrito != nullptr && bombaCarrito->EsRecogida()) {
                        bombaCarrito->Lanzar();
                    }
                    jugador->Mostrar();
                }

                if (bombaCarrito != nullptr && bombaCarrito->EsRecogida()) {
                    bombaCarrito->SetPos(jugador->getX() + jugador->getAncho(), jugador->getY() + 1);
                }

                // COLISIONES EXTRA
                if (!vidaPerdidaLoop && bombaCarrito != nullptr && !bombaCarrito->EsActiva() && !bombaCarrito->EsRecogida()) {
                    if (jugador->Colision(bombaCarrito->Area())) {
                        bombaCarrito->Activar();
                        bombaCarrito->SetPos(jugador->getX() + jugador->getAncho(), jugador->getY() + 1);
                    }
                }

                if (bombaCarrito != nullptr && !bombaCarrito->EsRecogida() && bombaCarrito->EsActiva()) {
                    if (bossGigante->Colision(bombaCarrito->Area())) {
                        bossGigante->RecibirDano(bombaCarrito->getY());
                        bombaCarrito->Borrar();
                        delete bombaCarrito;
                        bombaCarrito = nullptr;
                    }
                }

                if (vidaPerdidaLoop) {
                    jugador->RestarVida();
                    break;
                }

                // CONDICIÓN DE VICTORIA 
                if (bossGigante->getEstado() == 3 && bossGigante->getFinalExplosionTimer() <= 0) {
                    completado = true;
                    Console::SetCursorPosition(30, 10);
                    cout << "VICTORIA! BOSS DERROTADO";
                    Sleep(3000);
					return completado;
                }

                Sleep(5);

            } while (!completado && !vidaPerdidaLoop);

            // secuencia tras perder una vida
            if (vidaPerdidaLoop) {
                system("cls");
                imprimirMatriz(game_overM1F1, 0, 0);
                Sleep(2000);
            }
        }

        // SECUENCIA DE GAME OVER DEFINITIVA
        if (jugador->getVidas() <= 0) {
            system("cls");
            imprimirMatriz(game_overM1F2, 0, 0); // texto GAME OVER final 
            Sleep(3000);
        }
        return completado;
    }
};
