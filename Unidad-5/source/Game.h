#pragma once
#include <raylib.h>
#include <box2d.h>
#include "Cannon.h"
#include "Proyectil.h"
#include "MyContactListener.h"

enum class GameState {
    Waiting,        
    Running,        
    EventDetected,  
    Finished        
};


enum eBodyType {
    TIPO_SUELO = 1,
    TIPO_PROYECTIL = 2,
    TIPO_SENSOR = 3,
    TIPO_OBJETIVO = 4
};

class Game {
public:
    Game();
    ~Game();

    void Ejecutar(); 

private:
    void Inicializar();
    void InicializarEscena();
    void ProcesarEntrada();
    void ActualizarFisica();
    void Dibujar();
    void LanzarProyectil();
    void ReiniciarEscena();
    void LimpiarRecursos();

    // Ventana e Interfaz
    const int m_screenWidth = 1024;
    const int m_screenHeight = 768;
    const float m_scale = 30.0f; 

    GameState m_currentState;
    bool m_resultadoVictoria;

    Texture2D m_texBase;
    Texture2D m_texTubo;
    Texture2D m_texBall;
    Texture2D m_texObjetivo;


    Cannon* m_cannon;
    Proyectil* m_proyectil;

    b2World* m_world;
    MyContactListener m_listener;

 
    b2Body* m_sueloBody;
    b2Body* m_sensorBody;
    b2Body* m_objetivoBody;

    float m_sensorW = 3.0f;
    float m_sensorH = 4.0f;
};