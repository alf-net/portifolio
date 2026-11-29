#pragma once
#ifndef CEILING_H
#define CEILING_H
#include <SDL.h>
#include <string>
#include "Game.h"
#include "Entity.h"

using namespace std;
class Game;
class Player;
class Entity;

class Ceiling {
public:
    Game* game;
    string name;
    int i, j; //th tile from the left/top
    double left, right;
    int dy, dx;
    SDL_Surface* surface = SDL_LoadBMP("assets/textures/redwhitechecker.bmp");
    int num;
    int height;
    bool unique;

    virtual ~Ceiling() {}
    virtual Ceiling* clone() const = 0;

    Ceiling();

    virtual int update(); //making superclass methods virtual allows subclass to override them
};

template<typename Derived>
class CloneableCeiling : public Ceiling {
public:
    virtual Ceiling* clone() const override {
        return new Derived(static_cast<const Derived&>(*this));
    }
};

class TestCeiling : public CloneableCeiling<TestCeiling> {
public:
    TestCeiling();
};

class BrickCeiling : public CloneableCeiling<BrickCeiling> {
public:
    BrickCeiling();
    //Ceiling* clone() const override;
};

class CeramicCeiling : public CloneableCeiling<CeramicCeiling> {
public:
    CeramicCeiling();
};

class GrassCeiling : public CloneableCeiling<GrassCeiling> {
public:
    GrassCeiling();
};

#endif
