#pragma once
#ifndef FLOOR_H
#define FLOOR_H
#include <SDL.h>
#include <string>
#include "Game.h"
#include "Entity.h"

using namespace std;
class Game;
class Player;
class Entity;

class Floor {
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

    virtual ~Floor() {}
    virtual Floor* clone() const = 0;

    Floor();

    virtual int update(); //making superclass methods virtual allows subclass to override them
};

template<typename Derived>
class CloneableFloor : public Floor {
public:
    virtual Floor* clone() const override {
        return new Derived(static_cast<const Derived&>(*this));
    }
};

class TestFloor : public CloneableFloor<TestFloor> {
public:
    TestFloor();
};

class BrickFloor : public CloneableFloor<BrickFloor> {
public:
    BrickFloor();
    //Floor* clone() const override;
};

class CeramicFloor : public CloneableFloor<CeramicFloor> {
public:
    CeramicFloor();
};

class GrassFloor : public CloneableFloor<GrassFloor> {
public:
    GrassFloor();
};

class StoneFloor : public CloneableFloor<StoneFloor> {
public:
    StoneFloor();
};

class CityFloor : public CloneableFloor<CityFloor> {
public:
    CityFloor();
};

class SkyFloor : public CloneableFloor<SkyFloor> {
public:
    SkyFloor();
};

#endif
