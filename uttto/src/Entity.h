#pragma once
#ifndef ENTITY_H
#define ENTITY_H
#include <SDL.h>
#include <string>
#include <vector>
#include "Effects.h"
#include "Moves.h"
#include "Wall.h"
#include "SDL_mixer.h"
#include "Chunk.h"

using namespace std;
class Game;
class Effect;
class Move;
class Wall;

class Entity {
public:
    Game* game = nullptr;
    string name = "";
    string nickname = "";
    bool destroy = false, collides = true, random = false, hasWallCollision = false, hasTarget = false;
    double angle = 0, zDist = 0, sectorSize = 0, delta = 0, yBottom = 0, up = 0, yBottomVel = 0;
    double energyMax = 100; double energy = energyMax; double energyRegen = 0.5, range = 128; double attackRange = 64; double attackAngle = M_PI / 4;
    double x = 0, y = 0, xVel = 0, yVel = 0, xAcc = 0, yAcc = 0, velMag = 0, accMag = 0, walkScalar = 0, mass = 0, damage = 0, shadeMultiplier = 0.0;
    int srcWidth = 0, srcHeight = 0, entityHeight = 0, BPP = 0, spriteColumn = 0, spriteRow = 0, frameCount = 0;
    int targetX = 0, targetY = 0, targetRadius = 0, spriteRowCount = 0, spriteColumnCount = 0, rate = 0, flashCounter = 0;
    int moveIndex = 0, moveStun = 0, unlockX = 0, unlockY = 0;
    int XP = 0;
    double health = 0, turnSpeed = 0.25, radius = 0, speed = 0;

    double minRange = 64, maxRange = 64*3;

	Chunk* chunk = nullptr;

    SDL_Surface* surface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/barrel.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
    std::vector<Effect*> effects = {};
    std::vector<Move*> moves;

    Entity* caster = nullptr;
    Entity* target = nullptr;
    int frameLife = 0;
    Mix_Chunk* soundEffect = nullptr;
    string state = "neutral";
    int channel = -1;

    virtual ~Entity() {}
    virtual Entity* clone() const = 0;
    Entity();

    virtual int update();
    virtual int updateSound();
	virtual int onHit(Entity* source, int damage);
    virtual int die();
    virtual int moveFoward(double angleOffset = 0, double speedModifier = 1);
    virtual int behave();
};

template<typename Derived>
class CloneableEntity : public Entity {
public:
    virtual Entity* clone() const override {
        return new Derived(static_cast<const Derived&>(*this));
    }
};

class Player : public CloneableEntity<Player> {
public:
    int mouseX, mouseY, handFrame;
    SDL_Surface* handModelSurface;
    SDL_Texture* handModelTexture;
    SDL_Rect handSrcRect;
    SDL_Rect handDstRect;
    int handFrameHeight, handFrameWidth;
    double recoil;

    //stats
    double VITALITY = 1.0;
    double AGILITY = 1.0;
    double POWER = 1.0;
    double INTELLIGENCE = 1.0;

    Player( SDL_Renderer* renderer);
    void handleInput();
    int update() override;
	int die() override;
    void leftClick();
    Entity* clone() const override { return new Player(*this); }
};

class Barrel : public CloneableEntity<Barrel> {
public:
    Barrel();
    int update();
    // Inherits: Game* game; from Entity
};

class Banana : public CloneableEntity<Banana> {
private:
    bool dir;
public:
    Banana();
    int update();
};

class Merlin : public CloneableEntity<Merlin> {
public:
    Merlin();
    int update();
};

class Plush : public  CloneableEntity<Plush> {
public:
    int type;
    Plush(int type = 0);
    int update();
    Entity* clone() const override;
};

class Tree : public  CloneableEntity<Tree> {
public:
    Tree( int type = 0);
    int update();
};

class Miku : public  CloneableEntity<Miku> {
public:
    Miku();
    int update();
};

class Fish : public  CloneableEntity<Fish> {
public:
    Fish();
    int update();
    Entity* clone() const override;
};

class Dolphin : public  CloneableEntity<Dolphin> {
public:
    Dolphin();
    int update();
};

class Horse : public  CloneableEntity<Horse> {
public:
    Horse();
    int update();
	int onHit(Entity* source, int damage) override;
};

class Pillar : public  CloneableEntity<Pillar> {
public:
    Pillar();
    int update();
};

class Statue : public  CloneableEntity<Statue> {
public:
    Statue();
    int update();
    Entity* clone() const override;
};

class Mountain : public  CloneableEntity<Mountain> {
public:
    Mountain();
    int update();
};

class Cylinder : public CloneableEntity<Cylinder> {
public:
    SDL_Surface* roundSurface;
    int radiusLimit = 0;
    Cylinder();
    int update();
    int expand();
};

class Lamp : public  CloneableEntity<Lamp> {
public:
    Lamp();
    int update();
};

class Machine : public  CloneableEntity<Machine> {
public:
    Machine();
    int update();
};

class Tongue : public  CloneableEntity<Tongue> {
public:
    Tongue();
    int update();
    int die() override;
};

class Arcade : public  CloneableEntity<Arcade> {
public:
    Arcade();
    int update();
};

class StopSign : public  CloneableEntity<StopSign> {
public:
    StopSign();
    int update();
};

class Portal : public  CloneableEntity<Portal> {
public:
    bool teleport = false;
    Portal();
    int update();
};

class Xeno : public  CloneableEntity<Xeno> {
public:
    Xeno();
    int update();
};

class Ninja : public  CloneableEntity<Ninja> {
public:
    Ninja();
    int update();
};

class Penguin : public  CloneableEntity<Penguin> {
public:
    Penguin();
    int update();
};

class Chicken : public  CloneableEntity<Chicken> {
public:
    Chicken();
    int update();
};

class Projectile : public  CloneableEntity<Projectile> {
public:
    Projectile(Entity* caster);
    int update();
};

class Wizard : public  CloneableEntity<Wizard> {
public:
    Wizard();
    int update();
};

class Tank : public  CloneableEntity<Tank> {
public:
    Tank();
    int update();
};

#endif
