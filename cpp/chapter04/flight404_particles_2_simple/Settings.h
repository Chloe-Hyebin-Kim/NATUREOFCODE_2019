#pragma once

#include "noc/PVector.h"

// Updated version of flight404 Particle Emitter release 2
// Daniel Shiffman / Robert Hodgin (flight404.com)
//
// The original sketch keeps ALLOWGRAVITY/ALLOWPERLIN/ALLOWTRAILS/
// ALLOWFLOOR/ALLOWNEBULA and the gravity vector/floorLevel as file-scope
// globals shared by Particle, Emitter and Nebula. Since our port routes
// drawing through a `Sketch&` reference rather than true globals, this
// small struct plays the same role and is passed alongside `Sketch& p` to
// anything that needs it.
struct Flight404Settings {
    bool ALLOWNEBULA = false;
    bool ALLOWGRAVITY = true;
    bool ALLOWPERLIN = false;
    bool ALLOWTRAILS = false;
    bool ALLOWFLOOR = true;

    PVector gravity;
    float floorLevel = 0;
};
