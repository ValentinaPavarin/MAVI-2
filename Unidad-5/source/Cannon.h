#ifndef CANNON_H
#define CANNON_H

#include "raylib.h"

class Cannon {
public:
 
    Cannon(Vector2 posicionPixeles, Texture2D texBase, Texture2D texTubo);
    ~Cannon();

    void RotarIzquierda(float velocidad);
    void RotarDerecha(float velocidad);
    void AumentarPotencia(float incremento);
    void DisminuirPotencia(float decremento);
    void Dibujar();

    Vector2 GetPosition() const { return m_posicionPx; }
    float GetAngle() const { return m_angle; }
    float GetPower() const { return m_power; }

private:
    Vector2 m_posicionPx;
    Texture2D m_texBase;
    Texture2D m_texTubo;

    float m_angle;
    float m_power;


    float m_escalaBase;
};

#endif 