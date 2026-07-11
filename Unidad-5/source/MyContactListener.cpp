#include "MyContactListener.h"
#include "Game.h" 

MyContactListener::MyContactListener() {
    ResetFlags();
}

void MyContactListener::ResetFlags() {
    entroEnSensor = false;
    impactoObjetivo = false;
    impactoSuelo = false;
}

void MyContactListener::BeginContact(b2Contact* contact) {

    uintptr_t dataA = contact->GetFixtureA()->GetBody()->GetUserData().pointer;
    uintptr_t dataB = contact->GetFixtureB()->GetBody()->GetUserData().pointer;

    if ((dataA == TIPO_PROYECTIL && dataB == TIPO_SENSOR) ||
        (dataA == TIPO_SENSOR && dataB == TIPO_PROYECTIL)) {
        entroEnSensor = true;
    }


    if ((dataA == TIPO_PROYECTIL && dataB == TIPO_OBJETIVO) ||
        (dataA == TIPO_OBJETIVO && dataB == TIPO_PROYECTIL)) {
        impactoObjetivo = true;
    }

    if ((dataA == TIPO_PROYECTIL && dataB == TIPO_SUELO) ||
        (dataA == TIPO_SUELO && dataB == TIPO_PROYECTIL)) {
        impactoSuelo = true;
    }
}