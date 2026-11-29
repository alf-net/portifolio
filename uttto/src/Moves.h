#pragma once
#ifndef MOVE
#define MOVE
#include <SDL.h>
#include <string>
#include <vector>
#include "Effects.h"
#include "Entity.h"
#include "SDL_mixer.h"   

using namespace std;
class Game;
class Effect;
class Entity;
class Projectile;

class Move {
public:
    Game* game = nullptr;
    string name = "Move";
    Entity* caster = nullptr;
    Entity* target = nullptr;
    SDL_Surface* surface = nullptr;
    Mix_Chunk* soundEffect = nullptr;
    int damage = 0;
    int frameCount = 0;
    double energyCost = 0;
    double force = 0;

    virtual ~Move() {}
    virtual Move* clone() const = 0;
    Move();

    virtual int cast();
    virtual int update();
};

template<typename Derived>
class CloneableMove : public Move {
public:
    virtual Move* clone() const override {
        return new Derived(static_cast<const Derived&>(*this));
    }
};



class ShootProjectile : public CloneableMove<ShootProjectile> {
public:
    //projectile properties
    int frameCount = 0;
    int frameLife = 256;
    int speed = 12;
    int entityHeight = 2;
    double yBottom = 0;
    double radius = 4;
    int health = 1;
    int mass = 1;
    SDL_Surface* surface = nullptr; //SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/greenfireball.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
    ShootProjectile(Entity* caster);
    int cast();
};

class FireStorm : public CloneableMove<FireStorm> {
public:
    FireStorm(Entity* caster);
    int cast();
    int update();
};

class FireHelix : public CloneableMove<FireHelix> {
public:
    double dist;
    vector<Entity*> fireballs;
    FireHelix(Entity* caster);
    int cast();
    int update();
};

class MeteorShower : public CloneableMove<MeteorShower> {
public:
    double dist;
    vector<Entity*> fireballs;
    MeteorShower(Entity* caster);
    int cast();
    int update();
};

class Teleport : public CloneableMove<Teleport> {
public:
    double dist;
    Entity* e;
    Teleport(Entity* caster);
    int cast();
    int update();
};

class ThrownProjectile : public CloneableMove<ThrownProjectile> {
public:
    int frameCount = 0;
    int frameLife = 256;
    int speed = 12;
    int entityHeight = 2;
    double yBottom = 0;
    double radius = 4;
    int health = 1;
    int mass = 1;
    
    ThrownProjectile(Entity* caster);
    int cast();
    int update();
};

class SuperFireStorm : public CloneableMove<SuperFireStorm> {
public:
    SuperFireStorm(Entity* caster);
    int cast();
    int update();
};

class Force : public CloneableMove<Force> {
public:
    Entity* cylinder = nullptr;
    Force(Entity* caster);
    int cast();
    int update();
};

class Cyclone : public CloneableMove<Cyclone> {
public:
    Entity* cylinder = nullptr;
    Cyclone(Entity* caster);
    int cast();
    int update();
};

class HomingProjectile : public CloneableMove<HomingProjectile> {
public:
    Entity* p = nullptr;
    int frameCount = 0;
    int frameLife = 256;
    double speed = 2.25;
    int entityHeight = 12;
    double yBottom = 0;
    double radius = 4;
    int health = 1;
    int mass = 1;
    HomingProjectile(Entity* caster);
    int cast();
    int update();
};
#endif