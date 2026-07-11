#include "Cannon.h"

Cannon::Cannon(Vector2 posicionPixeles, Texture2D texBase, Texture2D texTubo) {
    m_posicionPx = posicionPixeles;
    m_texBase = texBase;
    m_texTubo = texTubo;

    m_escalaBase = 0.4f;

    m_angle = -45.0f;
    m_power = 15.0f;
}

Cannon::~Cannon() {

}

void Cannon::RotarIzquierda(float velocidad) {
    m_angle -= velocidad; 
    if (m_angle < -90.0f) m_angle = -90.0f;
}

void Cannon::RotarDerecha(float velocidad) {
    m_angle += velocidad;
    if (m_angle > 0.0f) m_angle = 0.0f;
}

void Cannon::AumentarPotencia(float incremento) {
    m_power += incremento;
    if (m_power > 50.0f) m_power = 50.0f;
}

void Cannon::DisminuirPotencia(float decremento) {
    m_power -= decremento;
    if (m_power < 0.0f) m_power = 0.0f;
}

void Cannon::Dibujar() {

    float factorEscalaTubo = 2.5f;


    Rectangle srcTubo = { 0.0f, 0.0f, (float)m_texTubo.width, (float)m_texTubo.height };

    Rectangle destTubo = {
        m_posicionPx.x,
        m_posicionPx.y - 35.0f,
        (float)m_texTubo.width * factorEscalaTubo,
        (float)m_texTubo.height * factorEscalaTubo
    };

    Vector2 origenTubo = { (float)m_texTubo.width * factorEscalaTubo, ((float)m_texTubo.height * factorEscalaTubo) / 2.0f };

    DrawTexturePro(m_texTubo, srcTubo, destTubo, origenTubo, m_angle + 180.0f, WHITE);


    // --- DIBUJAR LA BASE ---
    float baseWidthEscalada = (float)m_texBase.width * m_escalaBase;
    float baseHeightEscalada = (float)m_texBase.height * m_escalaBase;

    Rectangle srcBase = { 0.0f, 0.0f, (float)m_texBase.width, (float)m_texBase.height };

    Rectangle destBase = {
        m_posicionPx.x - (baseWidthEscalada / 2.0f),
        m_posicionPx.y - (baseHeightEscalada / 2.0f),
        baseWidthEscalada,
        baseHeightEscalada
    };

    DrawTexturePro(m_texBase, srcBase, destBase, { 0.0f, 0.0f }, 0.0f, WHITE);
}