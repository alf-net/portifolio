#pragma once

#ifndef EFFECTS_H
#define EFFECTS_H
#include <SDL.h>
#include <string>
#include <vector>
#include "Entity.h"

using namespace std;
class Game;
class Entity;
class Effect;

class Effect {
public:
    int frame;
    string name;
    Entity* target;
    Entity* source;

    virtual ~Effect() {}
    virtual Effect* clone() const = 0;
    Effect();
    Effect(Entity* target);

    virtual int update();

};

template<typename Derived>
class CloneableEffect : public Effect {
public:
    virtual Effect* clone() const override {
        return new Derived(static_cast<const Derived&>(*this));
    }
};

class FreezeEffect : public CloneableEffect<FreezeEffect> {
public:
    FreezeEffect(Entity* target);
    int update();
};

//class DamageEffect : public CloneableEffect<DamageEffect> {
//public:
//    int damage;
//
//    DamageEffect(Entity* source, Entity* target, int damage);
//    int update();
//};

#endif
