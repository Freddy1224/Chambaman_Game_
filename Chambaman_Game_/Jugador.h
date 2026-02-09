#pragma once
#include "dependencias.h"
#include "matrices.h"
#include "Entidad.h"

class Jugador : public Entidad
{
private:
	int n_vidas;
	int frame;
    int mundoActual;
    int cajasRecolectadas;
	vvi* fondo; // Puntero al fondo actual
    vvi* s_relajado;
    vvi* s_frame1;
    vvi* s_frame2;

public:
	Jugador() {
		frame = 1;
		n_vidas = 3;
		mundoActual = 1;
		cajasRecolectadas = 0;
		fondo = &FondoJardinMundo1; 
        s_relajado = &prota_relajado;
        s_frame1 = &prota_mov_frame1;
        s_frame2 = &prota_mov_frame2;
        alto = (int)s_relajado->size();
        ancho = (int)(*s_relajado)[0].size();
	};
	~Jugador() {};

	// Getters and Setters for integration
	int getMundoActual() { return mundoActual; }
    void setMundoActual(int m) { 
        mundoActual = m; 
        if (m == 1) {
            s_relajado = &prota_relajado;
            s_frame1 = &prota_mov_frame1;
            s_frame2 = &prota_mov_frame2;
        } else if (m == 2) {
            s_relajado = &prota2Relajado;
            s_frame1 = &prota2Frame1;
            s_frame2 = &prota2Frame2;
        }
        alto = (int)s_relajado->size();
        ancho = (int)(*s_relajado)[0].size();
    }

	int getCajas() { return cajasRecolectadas; }
    void setCajas(int c) { cajasRecolectadas = c; }
	void incCajas() { cajasRecolectadas++; }

	void setFondo(vvi* nuevoFondo) {
		this->fondo = nuevoFondo;
	}
	
	//setters;
	void setVidas(int n_vidas) {
		this->n_vidas = n_vidas;
	}

	void setX(int x) {
		if (this->x != x) frame = (frame == 1) ? 2 : 1;
		this->x = x;
	}
	void setY(int y) {
		if (this->y != y) frame = (frame == 1) ? 2 : 1;
		this->y = y;
	}
	void setDX(int dx) {
		this->dx = dx;
	}
	void setDY(int dy) {
		this->dy = dy;
	}
	//getters;
	int getX() {
		return x;
	}
	int getY() {
		return y;
	}
	int getDX() {
		return dx;
	}
	int getDY() {
		return dy;
	}
	int getVidas() {
		return n_vidas;
	}
	int getAncho() {
		return ancho;
	}
	int getAlto() {
		return alto;
	}

	void Mover() override {

		if (x + dx >= 0 && x + dx + ancho <= 180) {
            if (dx != 0) frame = (frame == 1) ? 2 : 1;
			x += dx;
		}
		if (y + dy >= 0 && y + dy + alto <= 70) {
            if (dy != 0) frame = (frame == 1) ? 2 : 1;
			y += dy;
		}

	}
	void Mostrar() override {
        vvi* spriteActual;
        if (dx == 0 && dy == 0) {
            spriteActual = s_relajado;
        } else {
            spriteActual = (frame == 1) ? s_frame1 : s_frame2;
        }

        if (fondo != nullptr && !fondo->empty()) {
            imprimirMatriz(*fondo, *spriteActual, x, y);
        } else {
            imprimirMatriz(*spriteActual, x, y);
        }
	};

	void Borrar() override {
        if (fondo != nullptr && !fondo->empty()) {
		    borrarMatriz(*fondo, *s_relajado, x, y);
        } else {
            for(int i=0; i<alto; i++) {
                for(int j=0; j<ancho; j++) {
                    Console::SetCursorPosition(x+j, y+i);
                    cout << " ";
                }
            }
        }
	};

	void RestarVida() {
		if (n_vidas > 0) {
			n_vidas--;
		}
	}
};
