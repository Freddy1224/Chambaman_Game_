#pragma once
#include "Entidad.h"
#include "matrices.h"

class Robot : public Entidad {
    int tiempoVida;
    vvi* fondo;
    bool haDejadoBomba;

public:
    Robot(int x, int y) {
        this->x = x; 
        this->y = y;
        this->dx = 0;
        this->dy = 0;
        this->haDejadoBomba = false;
        this->tiempoVida = 9999; 
        this->fondo = nullptr;

        if (!robot_soporte_frame1.empty()) {
            this->ancho = (int)robot_soporte_frame1[0].size();
            this->alto = (int)robot_soporte_frame1.size();
        } else {
            this->ancho = 3;
            this->alto = 3;
        }
    }

    ~Robot() {}
    
    void setFondo(vvi* f) { fondo = f; }

    void Mover() override {
        
        tiempoVida++; 
    }

    void Mostrar() override {
        // alternar entre frame 1 y 2 
        vvi* sprite = (tiempoVida % 16 < 8) ? &robot_soporte_frame1 : &robot_soporte_frame2;
        
        if (!sprite->empty()) {
            if (fondo != nullptr && !fondo->empty())
                 imprimirMatriz(*fondo, *sprite, x, y);
            else 
                 imprimirMatriz(*sprite, x, y);
        } else {
            Console::SetCursorPosition(x, y);
            cout << "RBT";
        }
    }

    void Borrar() override {
        if (fondo != nullptr && !fondo->empty()) {
            if(!robot_soporte_frame1.empty()) 
                borrarMatriz(*fondo, robot_soporte_frame1, x, y); 
             else {
                for (int i = 0; i < alto; i++) 
                    for (int j = 0; j < ancho; j++) { Console::SetCursorPosition(x + j, y + i); cout << " "; }
             }
        } else {
            for (int i = 0; i < alto; i++) {
                for (int j = 0; j < ancho; j++) {
                    Console::SetCursorPosition(x + j, y + i);
                    cout << "   "; 
                }
            }
        }
    }

    bool DebeDejarBomba() {
        // deja la bomba  claro, si no la ha dejado ya
        if (!haDejadoBomba) {
            haDejadoBomba = true;
            return true;
        }
        return false;
    }

    bool DebeDesaparecer() {
        return tiempoVida <= 0;
    }
};
