#pragma once
#include "Entidad.h"
#include "matrices.h"

class Laser : public Entidad {
public:
    vvi* fondo;

    Laser(int x, int y) {
        this->x = x;
        this->y = y;
        this->dx = -2; 
        this->dy = 0;
        this->fondo = nullptr;
        
        // asignar tamaño basado en matriz si existe
        if (!proyectil_laser.empty()) {
            this->ancho = (int)proyectil_laser[0].size();
            this->alto = (int)proyectil_laser.size();
        } else {
            this->ancho = 4; // Fallback
            this->alto = 1;
        }
    }

    ~Laser() {}
    
    void setFondo(vvi* f) { fondo = f; }

    void Mover() override {
        Borrar(); // borra posicion anterior
        x += dx;
        Mostrar(); // muestra nueva posición
    }

    void Mostrar() override {
        if (!proyectil_laser.empty()) {
            if (fondo != nullptr && !fondo->empty())
                imprimirMatriz(*fondo, proyectil_laser, x, y);
            else
                imprimirMatriz(proyectil_laser, x, y);
        } else {
            // Fallback visual si la matriz está vacía
            Console::SetCursorPosition(x, y);
            cout << "----"; 
        }
    }

    void Borrar() override {
        if (fondo != nullptr && !fondo->empty()) {
            if(!proyectil_laser.empty()) 
                borrarMatriz(*fondo, proyectil_laser, x, y);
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

    bool FueraDePantalla() {
        return x < 4; // desaparecer antes de tocar pared izquierda
    }
};
