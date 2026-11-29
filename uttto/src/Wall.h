#pragma once
#ifndef __WALL__
#define __WALL__
#include <SDL.h>
#include <string>
#include "Game.h"
#include "Entity.h"

using namespace std;
class Game;
class Player;
class Entity;
struct Chunk;

class Wall {
public:
    Game* game;
    Chunk* chunk;
    string name;
    int i, j; //th tile from the left/top
    double left, right;
    int dy, dx;
    SDL_Surface* surface = SDL_LoadBMP("assets/textures/redwhitechecker.bmp");
    int num;
    int height;
    double yBottom;
    bool unique, collides;
    bool open = false;

    virtual ~Wall() {}
    virtual Wall* clone() const = 0;

    void updateTexture();

    Wall();

    virtual int update(); //making superclass methods virtual allows subclass to override them
    virtual int setRay(double px, double py, double& rx, double& ry, double ra, bool& h);
};

template<typename Derived>
class CloneableWall : public Wall {
public:
    virtual Wall* clone() const override {
        return new Derived(static_cast<const Derived&>(*this));
    }
};

class TestWall : public CloneableWall<TestWall> {
public:
    TestWall();
};

class FloatingWall : public CloneableWall<FloatingWall> {
public:
    FloatingWall();
};

class BrickWall : public CloneableWall<BrickWall> {
public:
    BrickWall();
    //Wall* clone() const override;
};

class ThinWall : public CloneableWall<ThinWall>{
public:
    double halfGapWidth, leftLimit, rightLimit;
    bool open;
    ThinWall();
    int update() override;
    int setRay(double px, double py, double& rx, double& ry, double ra, bool& h) override;
};

class MossyWall : public CloneableWall<MossyWall> {
public:
    MossyWall();
    //Wall* clone() const override;
};

class GlassWall : public CloneableWall<GlassWall> {
public:
    GlassWall();
    //Wall* clone() const override;
};

class SpaceShipWindow : public CloneableWall<SpaceShipWindow> {
public:
    SpaceShipWindow();
};

class StoneWall : public CloneableWall<StoneWall> {
public:
    StoneWall();
};

class GateWall : public CloneableWall<GateWall> {
public:
    double halfGapWidth, leftLimit, rightLimit;
    GateWall();
    int update() override;
    int setRay(double px, double py, double& rx, double& ry, double ra, bool& h) override;
};

class FenceWall : public CloneableWall<FenceWall> {
public:
    double halfGapWidth = 0, leftLimit = 0, rightLimit = 0;
    FenceWall();
    int setRay(double px, double py, double& rx, double& ry, double ra, bool& h) override;
};

class BuildingWall : public CloneableWall<BuildingWall> {
public:
    BuildingWall(int type = 0);
};

class SkyWall : public CloneableWall<SkyWall> {
public:
    SkyWall(int type = 0);
};

class AnimatedWall : public CloneableWall<AnimatedWall> {
public:
    AnimatedWall();
    int update();
};

#endif