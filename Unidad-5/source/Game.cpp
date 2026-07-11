#include "Game.h"
#include <cmath>

#ifndef DEG2RAD
#define DEG2RAD
#endif
#ifndef RAD2DEG
#define RAD2DEG 
#endif

Game::Game() {
    m_world = nullptr;
    m_cannon = nullptr;
    m_proyectil = nullptr;
    m_sueloBody = nullptr;
    m_sensorBody = nullptr;
    m_objetivoBody = nullptr;
    m_currentState = GameState::Waiting;
    m_resultadoVictoria = false;
}

Game::~Game() {
    LimpiarRecursos();
}

void Game::Inicializar() {
    InitWindow(m_screenWidth, m_screenHeight, "Modelos y Algoritmos para Videojuegos II - Ejercicio Unidad 5");
    SetTargetFPS(60);

    // 1. Cargar Texturas
    m_texBase = LoadTexture("resources/cannon_base.png");
    m_texTubo = LoadTexture("resources/cannon_tubo.png");
    m_texBall = LoadTexture("resources/bola.png");
    m_texObjetivo = LoadTexture("resources/target.png");

    // 2. Inicializar Mundo Box2D
    b2Vec2 gravity(0.0f, 9.81f);
    m_world = new b2World(gravity);
    m_world->SetContactListener(&m_listener);

    // 3. Crear el Cañón 
    m_cannon = new Cannon({ 100.0f, 650.0f }, m_texBase, m_texTubo);

    // 4. Construir el escenario estático
    InicializarEscena();
}

void Game::InicializarEscena() {
    b2BodyDef sueloDef;
    sueloDef.position.Set(0.0f, 0.0f);
    sueloDef.userData.pointer = (uintptr_t)TIPO_SUELO;
    m_sueloBody = m_world->CreateBody(&sueloDef);

    float mundoAnchoMetros = (float)m_screenWidth / m_scale;
    float mundoAltoMetros = (float)m_screenHeight / m_scale;
    float sueloAlturaMetros = 700.0f / m_scale;

    b2EdgeShape paredShape;

    paredShape.SetTwoSided(b2Vec2(0.0f, sueloAlturaMetros), b2Vec2(mundoAnchoMetros, sueloAlturaMetros));
    m_sueloBody->CreateFixture(&paredShape, 0.0f);

    paredShape.SetTwoSided(b2Vec2(0.0f, 0.0f), b2Vec2(0.0f, sueloAlturaMetros));
    m_sueloBody->CreateFixture(&paredShape, 0.0f);

    paredShape.SetTwoSided(b2Vec2(mundoAnchoMetros, 0.0f), b2Vec2(mundoAnchoMetros, sueloAlturaMetros));
    m_sueloBody->CreateFixture(&paredShape, 0.0f);

    paredShape.SetTwoSided(b2Vec2(0.0f, 0.0f), b2Vec2(mundoAnchoMetros, 0.0f));
    m_sueloBody->CreateFixture(&paredShape, 0.0f);


    // CREAR ZONA SENSOR
    b2BodyDef sensorDef;
    sensorDef.position.Set(750.0f / m_scale, 450.0f / m_scale);
    sensorDef.userData.pointer = (uintptr_t)TIPO_SENSOR;
    m_sensorBody = m_world->CreateBody(&sensorDef);

    b2PolygonShape sensorShape;
    sensorShape.SetAsBox(m_sensorW / 2.0f, m_sensorH / 2.0f);

    b2FixtureDef sensorFixture;
    sensorFixture.shape = &sensorShape;
    sensorFixture.isSensor = true; 
    m_sensorBody->CreateFixture(&sensorFixture);


    // --- CREAR OBJETIVO ---
    b2BodyDef objDef;
    objDef.position.Set(750.0f / m_scale, 450.0f / m_scale);
    objDef.userData.pointer = (uintptr_t)TIPO_OBJETIVO;
    m_objetivoBody = m_world->CreateBody(&objDef);

    b2PolygonShape objShape;
    float objW = (m_texObjetivo.width > 0) ? (float)m_texObjetivo.width / m_scale : 50.0f / m_scale;
    float objH = (m_texObjetivo.height > 0) ? (float)m_texObjetivo.height / m_scale : 50.0f / m_scale;
    objShape.SetAsBox(objW / 2.0f, objH / 2.0f);

    b2FixtureDef objFixture;
    objFixture.shape = &objShape;
    objFixture.density = 1.0f;
    m_objetivoBody->CreateFixture(&objFixture);
}

void Game::Ejecutar() {
    Inicializar();

    while (!WindowShouldClose()) {
        ProcesarEntrada();
        ActualizarFisica();
        Dibujar();
    }
}

void Game::ProcesarEntrada() {
    switch (m_currentState) {
    case GameState::Waiting:
        if (IsKeyDown(KEY_LEFT))  m_cannon->RotarIzquierda(1.5f);
        if (IsKeyDown(KEY_RIGHT)) m_cannon->RotarDerecha(1.5f);
        if (IsKeyDown(KEY_UP))    m_cannon->AumentarPotencia(0.3f);
        if (IsKeyDown(KEY_DOWN))  m_cannon->DisminuirPotencia(0.3f);

        if (IsKeyPressed(KEY_SPACE)) {
            LanzarProyectil();
            m_currentState = GameState::Running;
        }
        break;

    case GameState::Running:
    case GameState::EventDetected:
        break;

    case GameState::Finished:
        if (IsKeyPressed(KEY_R)) {
            ReiniciarEscena();
            m_currentState = GameState::Waiting;
        }
        break;
    }
}

void Game::LanzarProyectil() {

    Vector2 pivotePx = m_cannon->GetPosition();

    pivotePx.y -= 35.0f;

    float angleRad = m_cannon->GetAngle() * DEG2RAD;
    float potencia = m_cannon->GetPower();

    float largoTuboPx = 40.0f * 2.5f;

    Vector2 puntaCanonPx;
    puntaCanonPx.x = pivotePx.x + cosf(angleRad) * largoTuboPx;
    puntaCanonPx.y = pivotePx.y + sinf(angleRad) * largoTuboPx;

    b2Vec2 posDisparoMetros = { puntaCanonPx.x / m_scale, puntaCanonPx.y / m_scale };

    b2Vec2 impulso;
    impulso.x = fabsf(cosf(angleRad)) * potencia; 
    impulso.y = -fabsf(sinf(angleRad)) * potencia; 

    if (m_proyectil != nullptr) {
        delete m_proyectil; 
    }
    m_proyectil = new Proyectil(m_world, posDisparoMetros, impulso, m_scale, m_texBall);
}


void Game::ActualizarFisica() {
    if (m_currentState == GameState::Running || m_currentState == GameState::EventDetected) {
        float timeStep = 1.0f / 60.0f;
        m_world->Step(timeStep, 8, 3);

        if (m_listener.entroEnSensor && m_currentState == GameState::Running) {
            m_currentState = GameState::EventDetected;
        }

        if (m_listener.impactoObjetivo) {
            m_resultadoVictoria = true;
            m_currentState = GameState::Finished;

        }
        else if (m_listener.impactoSuelo) {
            m_resultadoVictoria = false;
            m_currentState = GameState::Finished;
            if (m_proyectil) { delete m_proyectil; m_proyectil = nullptr; }
        }
    }
}

void Game::ReiniciarEscena() {
    if (m_proyectil) {
        delete m_proyectil;
        m_proyectil = nullptr;
    }

    m_listener.ResetFlags();
}

void Game::Dibujar() {
    BeginDrawing();

    DrawRectangleGradientV(0, 0, m_screenWidth, m_screenHeight, CLITERAL(Color){ 12, 16, 28, 255 }, BLACK);

    for (int i = 0; i < m_screenWidth; i += 64) {
        DrawLine(i, 0, i, 700, CLITERAL(Color){ 50, 60, 90, 45 });
    }
    for (int j = 0; j < 700; j += 64) {
        DrawLine(0, j, m_screenWidth, j, CLITERAL(Color){ 50, 60, 90, 45 });
    }

    int alturaSueloPx = 700;
    int espesorSueloPx = m_screenHeight - alturaSueloPx;
    DrawRectangle(0, alturaSueloPx, m_screenWidth, espesorSueloPx, CLITERAL(Color){ 30, 32, 38, 255 });
    DrawLine(0, alturaSueloPx, m_screenWidth, alturaSueloPx, CLITERAL(Color){ 0, 200, 160, 255 }); 

    // Zona Sensor Translúcida 
    b2Vec2 sPos = m_sensorBody->GetPosition();
    Color colorSensor = (m_currentState == GameState::EventDetected) ? Fade(YELLOW, 0.45f) : Fade(YELLOW, 0.15f);

    float sensorPxW = m_sensorW * m_scale;
    float sensorPxH = m_sensorH * m_scale;
    float sensorPxX = (sPos.x * m_scale) - (sensorPxW / 2.0f);
    float sensorPxY = (sPos.y * m_scale) - (sensorPxH / 2.0f);

    DrawRectangle((int)sensorPxX, (int)sensorPxY, (int)sensorPxW, (int)sensorPxH, colorSensor);
    DrawRectangleLines((int)sensorPxX, (int)sensorPxY, (int)sensorPxW, (int)sensorPxH, YELLOW);

    // Objetivo (Target)
    b2Vec2 oPos = m_objetivoBody->GetPosition();
    float objPxX = oPos.x * m_scale;
    float objPxY = oPos.y * m_scale;

    if (m_texObjetivo.width > 0) {
        DrawTexture(m_texObjetivo, (int)(objPxX - m_texObjetivo.width / 2.0f), (int)(objPxY - m_texObjetivo.height / 2.0f), WHITE);
    }
    else {
        DrawRectangle((int)(objPxX - 25), (int)(objPxY - 25), 50, 50, RED);
    }

    if (m_cannon) m_cannon->Dibujar();
    if (m_proyectil) m_proyectil->Dibujar();


    // ---  INTERFAZ: PANEL IZQUIERDO ---
    DrawRectangle(10, 10, 260, 135, Fade(GRAY, 0.5f));
    DrawText("LEFT / RIGHT: cambiar angulo", 20, 20, 14, RAYWHITE);
    DrawText("UP / DOWN: cambiar potencia", 20, 40, 14, RAYWHITE);
    DrawText(TextFormat("Angulo: %.1f", m_cannon ? m_cannon->GetAngle() : 0.0f), 20, 65, 14, YELLOW);
    DrawText(TextFormat("Potencia: %.1f", m_cannon ? m_cannon->GetPower() : 0.0f), 20, 85, 14, YELLOW);
    DrawText("SPACE: lanzar proyectil", 20, 110, 14, RAYWHITE);
    DrawText("R: reiniciar escena", 20, 125, 14, RAYWHITE);


    // ---  INTERFAZ: TEXTOS DE ESTADO DERECHOS ---
    switch (m_currentState) {
    case GameState::Waiting:
        DrawText("Esperando accion del usuario...", 720, 40, 16, RAYWHITE);
        break;
    case GameState::Running:
        DrawText("Simulacion en ejecucion...", 720, 40, 16, RAYWHITE);
        break;
    case GameState::EventDetected:
        DrawText("Evento detectado: ingreso a zona sensor", 650, 40, 16, YELLOW);
        break;
    case GameState::Finished:
        if (m_resultadoVictoria) {
            DrawText("Resultado final: objetivo impactado", 680, 40, 16, GREEN);
        }
        else {
            DrawText("Resultado final: intento finalizado", 680, 40, 16, ORANGE);
        }
        break;
    }

    EndDrawing();
}

void Game::LimpiarRecursos() {
    if (m_proyectil) delete m_proyectil;
    if (m_cannon) delete m_cannon;

    UnloadTexture(m_texBase);
    UnloadTexture(m_texTubo);
    UnloadTexture(m_texBall);
    UnloadTexture(m_texObjetivo);

    if (m_world) delete m_world;

    CloseWindow();
}