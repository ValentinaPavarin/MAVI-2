#pragma once
#include <raylib.h>
#include <box2d.h>

class Proyectil {
public:

    Proyectil(b2World* mundo, b2Vec2 posicionMetros, b2Vec2 impulso, float escala, Texture2D textura);
    ~Proyectil();

    void Dibujar();

    b2Body* GetBody() const { return m_cuerpo; }

private:
    b2World* m_mundo;       
    b2Body* m_cuerpo;       
    float m_escala;         
    float m_radioMetros;   
    Texture2D m_textura;    
};