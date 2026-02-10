#pragma once
#include "Entidad.h"
#include "matrices.h"
#include <vector>

class Boss : public Entidad {
private:
    int vidas;
    int estado; // 0: Normal, 1: Atacando, 2: Dañado, 3: Derrotado
    int timer;
    int tiempoAtaque;
    std::vector<bool> nucleosActivos;
    int animacionExplosion;
    bool nucleosAnteriores[3];
    bool redibujar;
    bool redibujarExplosion;
    vvi* fondo; 


    // control de explosiones
    int expX, expY, expTimer;
    bool explosionActiva;
    bool limpiezaPendiente;
    int finalExplosionTimer; // la victoria epica :>

public:
    Boss(int x, int y) {
        this->x = x;
        this->y = y;
        this->dx = 0;
        this->dy = 0;
        this->ancho = 0; 
        this->alto = 0;
        
        vidas = 3;
        estado = 0; 
        timer = 0;
        tiempoAtaque = 100; 
        nucleosActivos = { true, true, true };
        for(int i=0; i<3; i++) nucleosAnteriores[i] = true;
        animacionExplosion = 0;
        fondo = nullptr;
        redibujar = true; 
        redibujarExplosion = false;

        expX = 0; expY = 0; expTimer = 0;
        explosionActiva = false;
        limpiezaPendiente = false;
        finalExplosionTimer = 0;
    }

    ~Boss() {}
    
    void setFondo(vvi* f) { fondo = f; }

    void Mover() override {
        if (estado == 3 && finalExplosionTimer <= 0) return; // da;ar y terminó explosion

        timer++;
        
        int estadoAnterior = estado;

        // explosion final epica 
        if (finalExplosionTimer > 0) {
            finalExplosionTimer--;
            redibujarExplosion = true;
            if (finalExplosionTimer == 0) {
                limpiezaPendiente = true;
                redibujar = true;
            }
        }

        // explosion independiente
        if (explosionActiva) {
            expTimer++;
            redibujarExplosion = true;
            if (expTimer > 12) { 
                explosionActiva = false;
                expTimer = 0;
                limpiezaPendiente = true; // limpieza de rastro
                redibujar = true; 
            }
        }

        switch (estado) {
        case 0: // normal
            if (timer > 60) { 
                estado = 1; 
                timer = 0;
            }
            break;
        case 1: // atacando
            if (timer > tiempoAtaque) {
                estado = 0; 
                timer = 0;
            }
            break;
        case 2: // dañado (Estado especial post-hit)
            if (timer > 40) { 
                tiempoAtaque = (vidas > 1) ? 80 : 60; 
                estado = 1; 
                timer = 0;
            }
            break;
        }

        if (estado != estadoAnterior) redibujar = true;
    }

    void Mostrar() override {
        if (!redibujar && !redibujarExplosion) return;

        // limpiar rastro de explosión si es necesario
        if (limpiezaPendiente && fondo != nullptr && !fondo->empty()) {
            if (!explosion_nucleo_frame1.empty()) {
                borrarMatriz(*fondo, explosion_nucleo_frame1, expX, expY);
                // si fue explosion final, se limpia los 3 nucleos
                int coreX = x - 16;
                borrarMatriz(*fondo, explosion_nucleo_frame1, coreX, y + 3);
                borrarMatriz(*fondo, explosion_nucleo_frame1, coreX, y + 27);
                borrarMatriz(*fondo, explosion_nucleo_frame1, coreX, y + 51);
            }
            limpiezaPendiente = false;
        }

        if (redibujar) {
            // dibujar Boss
            vvi* spriteActual = nullptr;
            switch (estado) {
            case 0: spriteActual = &boss3_normal; break;
            case 1: spriteActual = &boss3_atacando; break;
            case 2: spriteActual = &boss3_nucleo_desactivado; break;
            case 3: spriteActual = &boss3_derrotado; break;
            }

            if (spriteActual != nullptr && !spriteActual->empty()) {
                this->ancho = (int)(*spriteActual)[0].size();
                this->alto = (int)spriteActual->size();
                if (fondo != nullptr && !fondo->empty())
                    imprimirMatriz(*fondo, *spriteActual, x, y);
                else 
                    imprimirMatriz(*spriteActual, x, y);
            }

            // dibujar Nucleos
            int coreX = x - 16;
            int coreOffsetsY[] = { 3, 27, 51 };

            for (int i = 0; i < 3; i++) {
                vvi* spriteNucleo = &nucleo_azul; 
                if (estado == 3 || (estado == 2 && !nucleosActivos[i])) spriteNucleo = &nucleo_rojo;
                else if (estado == 1) spriteNucleo = &nucleo_morado;

                if (!spriteNucleo->empty()) {
                    if (fondo != nullptr && !fondo->empty())
                        imprimirMatriz(*fondo, *spriteNucleo, coreX, y + coreOffsetsY[i]);
                    else
                        imprimirMatriz(*spriteNucleo, coreX, y + coreOffsetsY[i]);
                }
            }
        }

        // explosion Final (Triple)
        int coreX = x - 16;
        int coreOffsetsY[] = { 3, 27, 51 };
        if (finalExplosionTimer > 0) {
            vvi* explosion = (finalExplosionTimer % 8 < 4) ? &explosion_nucleo_frame1 : &explosion_nucleo_frame2;
            if (!explosion->empty()) {
                for(int i=0; i<3; i++) {
                    if (fondo != nullptr && !fondo->empty())
                        imprimirMatriz(*fondo, *explosion, coreX, y + coreOffsetsY[i]);
                    else
                        imprimirMatriz(*explosion, coreX, y + coreOffsetsY[i]);
                }
            }
        }
        // explosion Activa (cualquier pocision)
        else if (explosionActiva) {
            vvi* explosion = (expTimer % 4 < 2) ? &explosion_nucleo_frame1 : &explosion_nucleo_frame2;
            if (!explosion->empty()) {
               if (fondo != nullptr && !fondo->empty())
                    imprimirMatriz(*fondo, *explosion, expX, expY);
               else
                    imprimirMatriz(*explosion, expX, expY);
            }
        }

        redibujar = false; 
        redibujarExplosion = false;
    }

    void Borrar() override {
        redibujar = true; 
        if (fondo != nullptr && !fondo->empty()) {
            if(!boss3_normal.empty()) borrarMatriz(*fondo, boss3_normal, x, y);
            int coreX = x - 16;
            int coreOffsetsY[] = { 3, 27, 51 };
            for(int i=0; i<3; i++) {
                 if(!nucleo_azul.empty()) borrarMatriz(*fondo, nucleo_azul, coreX, y + coreOffsetsY[i]);
            }
            // borrar explosion si estaba activa
            if (explosionActiva && !explosion_nucleo_frame1.empty()) {
                borrarMatriz(*fondo, explosion_nucleo_frame1, expX, expY);
            }
        }
    }

    // activar explosion visual en cualquier parte
    void TriggerExplosion(int px, int py) {
        expX = px;
        expY = py;
        expTimer = 0;
        explosionActiva = true;
        redibujar = true;
    }

    bool RecibirDano(int hitY) {
        // encontrar cual de los 3 núcleos esta mas cerca del impacto
        int coreY[] = { y + 3, y + 27, y + 51 };
        int indiceMasCercano = -1;
        int minDiferencia = 1000;

        for (int i = 0; i < 3; i++) {
            int diff = abs(hitY - coreY[i]);
            if (diff < minDiferencia) {
                minDiferencia = diff;
                indiceMasCercano = i;
            }
        }

        if (indiceMasCercano != -1) {
            // SIEMPRE mostrar explosion en el núcleo mas cercano 
            TriggerExplosion(x - 16, coreY[indiceMasCercano]);

            // solo procesar daño real si el jefe está en estado atacando y no derrotado
            if (estado != 1) {
                redibujar = true; 
                return false; 
            }

            // SIEMPRE entrar en estado de "daño/aturdido" visual para feedback, aunque el nucleo este roto
            estado = 2;
            timer = 0;

            // SOLO restar vida si el nucleo estaba activo
            if (nucleosActivos[indiceMasCercano]) {
                nucleosActivos[indiceMasCercano] = false;
                vidas--;

                if (vidas <= 0) {
                    estado = 3; // derrotado
                    finalExplosionTimer = 20; 
                }
                redibujar = true;
                return true; // Hubo daño real
            } else {
                // el nucleo ya estaba destruido: solo redibujamos el estado visual
                redibujar = true;
                return false; // no hubo daño a la vida total
            }
        }

        return false;
    }

    int getEstado() { return estado; }
    int getVidas() { return vidas; }
    bool isExplosionActiva() { return explosionActiva; }
    int getFinalExplosionTimer() { return finalExplosionTimer; }
    
    bool PuedeDisparar() {
        // dispara solo en estado atacando y en ciertos intervalos
        return (estado == 1 && timer % 20 == 0);
    }
};
