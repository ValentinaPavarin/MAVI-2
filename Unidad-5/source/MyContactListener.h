#pragma once
#include <box2d.h>

class MyContactListener : public b2ContactListener {
public:

    bool entroEnSensor;
    bool impactoObjetivo;
    bool impactoSuelo;


    MyContactListener();
    virtual ~MyContactListener() = default;

    void BeginContact(b2Contact* contact) override;

    void ResetFlags();
};