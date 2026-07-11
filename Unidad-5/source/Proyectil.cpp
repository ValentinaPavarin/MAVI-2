#include "Proyectil.h"
#include "Game.h" 


#ifndef RAD2DEG
#define RAD2DEG
#endif

Proyectil::Proyectil(b2World* mundo, b2Vec2 posicionMetros, b2Vec2 impulso, float escala, Texture2D textura) {
    m_mundo = mundo;
    m_escala = escala;
    m_textura = textura;

    float factorEscala = 3.5f;

    m_radioMetros = (((float)m_textura.width * factorEscala) / 2.0f) / m_escala;


    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody;
    bodyDef.position = posicionMetros;


    bodyDef.userData.pointer = (uintptr_t)TIPO_PROYECTIL;

    m_cuerpo = m_mundo->CreateBody(&bodyDef);

    b2CircleShape circleShape;
    circleShape.m_radius = m_radioMetros;
    b2FixtureDef fixtureDef;
    fixtureDef.shape = &circleShape;
    fixtureDef.density = 1.0f;       
    fixtureDef.friction = 0.3f;      
    fixtureDef.restitution = 0.4f;  

    m_cuerpo->CreateFixture(&fixtureDef);

    m_cuerpo->SetLinearVelocity(impulso);
}

Proyectil::~Proyectil() {
 
    if (m_mundo && m_cuerpo) {
        m_mundo->DestroyBody(m_cuerpo);
        m_cuerpo = nullptr;
    }
}

void Proyectil::Dibujar() {
    if (!m_cuerpo) return;

    float factorEscala = 3.5f;

    b2Vec2 posFisica = m_cuerpo->GetPosition();

    float pxX = posFisica.x * m_escala;
    float pxY = posFisica.y * m_escala;

    float rotacionGrados = m_cuerpo->GetAngle() * RAD2DEG;

    Rectangle src = { 0.0f, 0.0f, (float)m_textura.width, (float)m_textura.height };

    Rectangle dest = {
        pxX,
        pxY,
        (float)m_textura.width * factorEscala,
        (float)m_textura.height * factorEscala
    };

    Vector2 centroSprite = {
        ((float)m_textura.width * factorEscala) / 2.0f,
        ((float)m_textura.height * factorEscala) / 2.0f
    };

    DrawTexturePro(m_textura, src, dest, centroSprite, rotacionGrados, WHITE);
}