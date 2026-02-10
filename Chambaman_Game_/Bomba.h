#pragma once
#include "Entidad.h"
#include "matrices.h"

class Bomba : public Entidad {
private:
    bool activo;
    int timer;
    bool recogida;
    int velocidadLanzamiento;

    vvi* fondo;

public:
    Bomba(int x, int y) {
        this->x = x;
        this->y = y;
        this->dx = 0;
        this->dy = 0;
        this->activo = false;
        this->recogida = false;
        this->timer = 2000; 
        this->velocidadLanzamiento = 3;
        this->fondo = nullptr;

        if (!item_carrito_bomba.empty()) {
            this->ancho = (int)item_carrito_bomba[0].size();
            this->alto = (int)item_carrito_bomba.size();
        } else {
            this->ancho = 3;
            this->alto = 2;
        }
    }

    ~Bomba() {}
    
    void setFondo(vvi* f) { fondo = f; }

    void Mover() override {
        // siempre mostrar, incluso si no esta activa (esperando a ser recogida)
        if (!activo) {
            Mostrar();
            return;
        }

        if (recogida) {
            // sigue al jugador (logica manejada en Mundo3 o aqui si pasamos pos jugador)
        }
        else {
            Borrar();
            x += dx;
            Mostrar();
        }

        if (activo) {
            timer--;
        }
    }

    void Mostrar() override {
        vvi* sprite = (activo && timer % 4 < 2) ? &item_carrito_rojo : &item_carrito_bomba;
        
        if (sprite != nullptr && !sprite->empty()) {
            if (fondo != nullptr && !fondo->empty())
                imprimirMatriz(*fondo, *sprite, x, y);
             else
                imprimirMatriz(*sprite, x, y);
        } else {
            Console::SetCursorPosition(x, y);
            cout << (activo ? "[!]" : "[ ]");
        }
    }

    void Borrar() override {
        if (fondo != nullptr && !fondo->empty()) {
            vvi* sprite = (activo && timer % 4 < 2) ? &item_carrito_rojo : &item_carrito_bomba;
            if(!sprite->empty()) 
                borrarMatriz(*fondo, *sprite, x, y);
             else {
                for (int i = 0; i < alto; i++) 
                    for (int j = 0; j < ancho; j++) { Console::SetCursorPosition(x + j, y + i); cout << " "; }
             }
        } else {
            for (int i = 0; i < alto; i++) {
                for (int j = 0; j < ancho; j++) {
                    Console::SetCursorPosition(x + j, y + i);
                    cout << " ";
                }
            }
        }
    }

    void Activar() {
        activo = true;
        recogida = true; // el jugador la tiene
    }

    void Lanzar() {
        if (recogida) {
            recogida = false;
            dx = velocidadLanzamiento; // hacia el boss osea derecha :v
        }
    }

    bool Exploto() {
        return (activo && timer <= 0);
    }

    bool EsActiva() { return activo; }
    bool EsRecogida() { return recogida; }
    void SetPos(int px, int py) { 
        Borrar();
        x = px; 
        y = py; 
        Mostrar();
    }
};
