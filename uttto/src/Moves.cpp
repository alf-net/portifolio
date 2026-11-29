//Alfredo Lozano
#include <iostream>
#include <vector>
#include "Moves.h"
#include <random>
#include <cmath>
#include "Config.h"
#include "Game.h"
#include "Effects.h"
#include "Entity.h"
#include <algorithm>
#include "Chunk.h"

using namespace std;

class Entity;
class Game;
class Effect;

inline Move::Move() {
    string name = "";
    //game = nullptr;
    target = nullptr;
    caster = nullptr;

    //move data
/*    bool damage = 0;
    int speed = 0;
    int distance = 0;  */ 
    frameCount = 0;
    //std::cout << "DEFAULT CONSTRUCTOR USED" << std::endl;
}

int Move::cast() {
    return 0;
}

int Move::update() {
    return 1;
}

Move* Move::clone() const
{
    return nullptr;
}


ShootProjectile::ShootProjectile(Entity* caster = nullptr) { //already uses the default constructor beforehand
    name = "Projectile";
    this->caster = caster;
    this->game = caster->game;
	this->surface = redFireballSurface;
    energyCost = 5;
}

FireStorm::FireStorm(Entity* caster = nullptr) { //already uses the default constructor beforehand
    name = "Fire Storm";
	surface = redFireballSurface;
    soundEffect = Mix_LoadWAV("assets/audio/fire.wav");
    this->caster = caster;
    energyCost = 30;
}

FireHelix::FireHelix(Entity* caster = nullptr) { //already uses the default constructor beforehand
    name = "Fire Helix";
    this->caster = caster;
    frameCount = 0;
    dist = 0;
    //this->game = caster->game;
}

MeteorShower::MeteorShower(Entity* caster = nullptr) { //already uses the default constructor beforehand
    name = "Meteor Shower";
    this->caster = caster;
    frameCount = 0;
    fireballs = {};
    dist = 0;
    //this->game = caster->game;
}

Teleport::Teleport(Entity* caster = nullptr) { //already uses the default constructor beforehand
    name = "Teleport";
    this->caster = caster;
    e = nullptr;
    dist = 0;
    energyCost = 20;
}

ThrownProjectile::ThrownProjectile(Entity* caster = nullptr) { //already uses the default constructor beforehand
    name = "Throw";
    this->caster = caster;
}

SuperFireStorm::SuperFireStorm(Entity* caster = nullptr) { //already uses the default constructor beforehand
    name = "Super Fire Storm";
    surface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/redfireball.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
    soundEffect = Mix_LoadWAV("assets/audio/fire.wav");
    this->caster = caster;
    damage = 1;
    energyCost = 50;
}

Force::Force(Entity* caster = nullptr) {
	name = "Force";
	this->caster = caster;
    energyCost = 16;
    this->force = 512;
    this->damage = 6;
	surface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/bluefireline.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
}

Cyclone::Cyclone(Entity* caster = nullptr) {
    name = "Cyclone";
    this->caster = caster;
    energyCost = 30;
    this->force = 0;
    this->damage = 6;
	surface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/bluefireline.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
}

HomingProjectile::HomingProjectile(Entity* caster = nullptr) {
    name = "Homing Projectile";
    this->caster = caster;
    this->game = caster->game;
    this->surface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/redfireball.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
    energyCost = 15;
}

//CAST
int ShootProjectile::cast() {
    int x = caster->x;
    int y = caster->y;
    double angle = caster->angle - M_PI/16/2 + ((double)rand()/RAND_MAX * M_PI/16);
    angle = fixAngle(angle);
    this->radius = 1;
	double dist = caster->radius + this->radius;
    Projectile* p = new Projectile(caster);
    p->x = x + (cos(angle) * dist);
    p->y = y + (-sin(angle) * dist);
    p->name = "Projectile";
    p->caster = caster;
    p->game = caster->game;
    p->angle = angle;
	p->surface = this->surface;
    p->srcWidth = this->surface->w;
    p->srcHeight = this->surface->h ;
    p->entityHeight = entityHeight;
    p->radius = this->radius;
    p->health = health;
    p->mass = mass;
    p->frameLife = frameLife;
    p->yBottom = -yBottom + caster->yBottom - p->entityHeight*2;// +CAMERAZ * 4.25;
    p->speed = speed;
    p->damage = damage * (0.75+((double)rand()/RAND_MAX)*0.5);
    caster->game->addEntity(p);
    caster->moveStun += 6;
    caster->energy -= energyCost;
    return 0;
}

int FireStorm::cast() {
    Move* move = clone();
    move->game = caster->game;
    move->frameCount = 0;
    move->surface = this->surface;
    move->game->moveBuffer.push_back(move);
    caster->channel = game->getFreeChannel();
    Mix_PlayChannel(caster->channel, soundEffect, 0);
    caster->moveStun += 64 * 2;
    caster->energy -= energyCost;
    return 0;
}

int FireHelix::cast() {

    if (game == nullptr) {
        game = caster->game;
        game->moveBuffer.push_back(this);
    }

    int x = caster->x;
    int y = caster->y;
    double angle = caster->angle;
    double radius = caster->radius + 32;
    int count = 6;
    for (int i = 0; i < count; i++) {
        Projectile* fireball = new Projectile(caster);
        fireball->x = x + (cos(angle) * radius);
        fireball->y = y + (-sin(angle) * radius);
        fireball->angle = angle;
        fireball->game = game;
        fireball->speed = 0.1;
        fireball->entityHeight = 12;
        fireball->yBottom = -game->playerHeadZ;// +CAMERAZ * 4.25;
        fireball->frameLife = 1024;
        dist = 6;
        fireball->frameCount = 0;
        
        for (int j = 0; j < i * (int)(8/(M_PI*M_PI))/count; j++) {
            
            fireball->x += cos(fireball->angle + M_PI / 2) * sin(fireball->frameCount / 4.0 / M_PI + M_PI / 2) * dist / 4;
            fireball->y += -sin(fireball->angle + M_PI / 2) * sin(fireball->frameCount / 4.0 / M_PI + M_PI / 2) * dist / 4;

            fireball->yBottom += cos((fireball->frameCount / 4.0 / M_PI) + M_PI / 2) * dist/2;
            fireball->frameCount++;
        }

        game->addEntity(fireball);
        fireballs.push_back(fireball);
    }
    //fireball1 = new Projectile(caster, x + (cos(angle) * radius), y + (-sin(angle) * radius), angle, 2);
    //fireball2 = new Projectile(caster, x + (cos(angle) * radius), y + (-sin(angle) * radius), angle, 2);
    //fireball1->game = game; fireball2->game = game;
    //fireball1->speed = 2, fireball2->speed
    // 
    //fireball1->entityHeight = 18, fireball2->entityHeight = 18;
    //fireball1->collides = false; fireball2->collides = false;
    //fireball1->frameLife = 1024; fireball2->frameLife = 1024;
    //fireball1->frameCount = 0; fireball2->frameCount = 0;
    //dist = 16;
    //fireball1->x += cos(fireball1->angle + M_PI / 2) * -dist * 2 + 8;
    //fireball1->y += -sin(fireball1->angle + M_PI / 2) * -dist * 2 + 8;

    //fireball2->x += cos(fireball1->angle + M_PI / 2) * dist * 2 - 8;
    //fireball2->y += -sin(fireball1->angle + M_PI / 2) * dist * 2 - 8;

    //game->entities.push_back(fireball1);
    //game->entities.push_back(fireball2);

    caster->moveStun += 16;
    return 0;
}

int MeteorShower::cast() {
    if (fireballs.size() != 0) {

        return 1;
    }

    game = caster->game;
    game->moveBuffer.push_back(this);

    fireballs.clear();
    this->game = this->caster->game; //find a better solution
    double angle = caster->angle;
    double dist = 256;
    double radius = 16;
    int x = caster->x + (cos(angle) * dist);
    int y = caster->y + (-sin(angle) * dist);
    for (int i = 0; i < 32; i++) {
        double randAngle = (double)rand() / RAND_MAX * 2*M_PI;
        double finalX = x +cos(randAngle) * radius * 0.45;
        double finalY = y -sin(randAngle) * radius * 0.45;

        //angle = caster->angle + width - (width * 2 * ((double)rand()) / RAND_MAX);
        Entity* fireball = new Projectile(caster);
        fireball->x = finalX;
        fireball->y = finalY;
        fireball->angle = randAngle;
        fireball->game = caster->game;
        fireball->speed = 1.2 + (double)(rand()/RAND_MAX)*2;
        fireball->entityHeight = 16 + rand() % 8;
        fireball->yBottom = -256 - rand()%1028;
        fireball->frameLife = 999999;
        fireball->collides = false;
        fireball->radius = 64;

        fireballs.push_back(fireball);
        caster->game->addEntity(fireball);
    }

    caster->moveStun += 128;
    return 0;
}

int Teleport::cast() {
    game = caster->game;
    game->moveBuffer.push_back(this);

    if (e == nullptr) {
        e = new Banana();
        e->x = caster->x;
        e->y = caster->y;
        e->angle = caster->angle;
        e->game = caster->game;
        e->collides = false;
        e->entityHeight = 24;
        e->speed = 24;
        caster->game->addEntity(e);
        caster->moveStun += 8;
    }
    else {
        caster->x = e->x;
        caster->y = e->y;

        e->game->removeEntity(e, nullptr);
        e = nullptr;

        caster->moveStun += 32;
        caster->energy -= energyCost;
    }

    return 0;
}

int ThrownProjectile::cast() {
    Move* move = clone();
    move->game = caster->game;
    move->frameCount = 0;
    move->surface = this->surface;
    Projectile* p = new Projectile(caster);
	p->caster = caster;
    p->collides = false;
    p->yBottom = -caster->entityHeight;
    p->speed = speed;
    p->up = true;
	p->radius = 32;
	p->surface = this->surface;
    p->entityHeight = entityHeight;
	p->frameLife = frameLife;
	p->damage = damage;
    move->target = p;
    caster->game->addEntity(p);
	caster->game->moveBuffer.push_back(move);
    caster->moveStun += 8;

    return 0;
}

int SuperFireStorm::cast() {
    Move* move = clone();
    move->game = caster->game;
    move->frameCount = 0;
    move->surface = this->surface;
    move->game->moveBuffer.push_back(move);
    move->damage = damage;
    caster->channel = game->getFreeChannel();
    Mix_PlayChannel(caster->channel, soundEffect, 0);
    caster->moveStun += 64 * 4;
    return 0;
}

int Force::cast() {
    Move* move = Force::clone();
    move->game = caster->game;
    move->frameCount = 0;
    move->surface = surface;

	Cylinder* cylinder = new Cylinder();
    cylinder->x = caster->x;
	cylinder->y = caster->y;
    cylinder->angle = caster->angle;
    cylinder->radius = caster->radius;
    cylinder->radiusLimit = 128;
    cylinder->game = game;
    cylinder->collides = false;
    move->target = cylinder;
    game->addEntity(move->target);

    move->game->moveBuffer.push_back(move);

    caster->moveStun += 64;
    caster->xVel *= 0.0000001;
    caster->yVel *= 0.0000001;
    return 0;
}

int Cyclone::cast() {
    Move* move = Cyclone::clone();
    move->game = caster->game;
    move->frameCount = 0;
    move->surface = this->surface;
    Cylinder* cylinder = new Cylinder();
	cylinder->x = caster->x;
	cylinder->y = caster->y;
    cylinder->radius = caster->radius;
    cylinder->radiusLimit = 64;
    cylinder->game = game;
    cylinder->collides = false;
    move->target = cylinder;
    game->addEntity(move->target);
    move->game->moveBuffer.push_back(move);
    caster->moveStun += 64;
    caster->xVel *= 0.0000001;
    caster->yVel *= 0.0000001;
    return 0;
}

int HomingProjectile::cast() {
    Move* move = HomingProjectile::clone();
    move->game = caster->game;
    move->frameCount = 0;
    move->surface = this->surface;

    int x = caster->x;
    int y = caster->y;
    double angle = caster->angle - M_PI / 16 / 2 + ((double)rand() / RAND_MAX * M_PI / 16);
    angle = fixAngle(angle);
    this->radius = 1;
    double dist = caster->radius + this->radius;

    Projectile* p = new Projectile(caster);
    p->x = x + (cos(angle) * dist);
    p->y = y + (-sin(angle) * dist);
    p->angle = angle;
    p->name = "Projectile";
    p->caster = caster;
    p->game = caster->game;
    p->angle = angle;
    p->surface = this->surface;
    p->srcWidth = this->surface->w;
    p->srcHeight = this->surface->h;
    p->entityHeight = entityHeight;
    p->radius = this->radius;
    p->health = health;
    p->mass = mass;
    p->frameLife = frameLife;
    p->yBottom = -yBottom + caster->yBottom - p->entityHeight * 2;// +CAMERAZ * 4.25;
    p->speed = speed;
    p->damage = damage * (0.75 + ((double)rand() / RAND_MAX) * 0.5);

    move->target = p;
    caster->game->addEntity(p);
    caster->moveStun += 6;
    caster->energy -= energyCost;

    move->game->moveBuffer.push_back(move);
    caster->moveStun += 128;
    caster->xVel *= 0.0000001;
    caster->yVel *= 0.0000001;
    return 0;
}

//UPDATE
int FireStorm::update() {

    if (frameCount >= 16 * 3) {
        return 1;
    }

    if (frameCount % 1 == 0) {
        int x = caster->x;
        int y = caster->y;
        double angle = caster->angle;
        double radius = caster->radius + 4;
        double width = M_PI / 6;
        angle = caster->angle + width - (width * 2 * ((double)rand() / RAND_MAX));

        Entity* fireball = new Projectile(caster);
		fireball->x = x + (cos(angle) * radius);
		fireball->y = y + (-sin(angle) * radius);
		fireball->angle = angle;
		fireball->surface = this->surface;
        fireball->srcWidth = surface->w;
        fireball->srcHeight = surface->h;
        fireball->soundEffect = nullptr;
        fireball->game = game;
        fireball->radius = 4;
        fireball->speed = 4 + 2 * ((double)rand() / RAND_MAX);
        fireball->frameLife = 512 + rand() % 64;
        fireball->entityHeight = (rand() % 2) + 4;
        fireball->damage = rand() % 4 + 2;
        //fireball->angle = caster->angle + width - (width * 2 * ((double)rand() / RAND_MAX));
        fireball->yBottom = -1*caster->entityHeight - (caster->entityHeight/2.0 * ((double)rand() / RAND_MAX));
        fireball->up = rand() % 2 == 0 ? true : false;
        fireball->mass = 1;

        caster->game->addEntity(fireball);
    }

    frameCount++;
    return 0;
}

int FireHelix::update() {

    for (Entity* fireball : fireballs) {
        fireball->x += cos(fireball->angle + M_PI / 2) * sin(fireball->frameCount/4.0/M_PI + M_PI/2) * dist/2;
        fireball->y += -sin(fireball->angle + M_PI / 2) * sin(fireball->frameCount/4.0/M_PI + M_PI/2) * dist/2;

        fireball->yBottom += cos((fireball->frameCount / 4.0 / M_PI) + M_PI / 2) * dist;
    }

    for (Entity* fireball : fireballs) {
        if (fireball->destroy) {
            game->removeEntity(fireball, &fireballs);
        }
    }
    
    //fireball1->x += cos(fireball1->angle + M_PI / 2) * sin(fireball1->frameCount/4.0/M_PI) * dist/4;
    //fireball1->y += -sin(fireball1->angle + M_PI / 2) * sin(fireball1->frameCount/4.0/M_PI) * dist/4;

    //fireball2->x += cos(fireball2->angle + M_PI / 2) * sin(fireball2->frameCount / 4.0 / M_PI) * -dist / 4;
    //fireball2->y += -sin(fireball2->angle + M_PI / 2) * sin(fireball2->frameCount / 4.0 / M_PI) * -dist / 4;

    //fireball1->yBottom += sin((fireball1->frameCount / 4.0 / M_PI) + M_PI/2) * dist / 2;
    //fireball2->yBottom -= sin((fireball1->frameCount / 4.0 / M_PI) + M_PI / 2) * dist / 2;

    frameCount++;
    return 0;
}

int MeteorShower::update() {
    if (fireballs.size() <= 0) {
        return 1;
    }

    for (Entity* meteor : fireballs) {
        if (meteor->yBottom >= 0) {
            game->removeEntity(meteor, &fireballs);
            meteor->die();
        }
        else {
            meteor->yBottom += 8;
            if (meteor->yBottom >= -16) {
                meteor->collides = true;
            }
        }
    }
    return 0;
}

int Teleport::update() {
    if (e == nullptr) {
        return 1;
    }

    e->moveFoward();
    e->moveFoward();

    return 0;
}

int ThrownProjectile::update() {
    if (target == nullptr || target->destroy) {
        return 1;
    }

    if (target->yBottom >= 0) {
        target->destroy = true;
    }
    else {
        target->yBottom -= 12 - pow(target->frameCount, 0.75);
    }

    if (target->yBottom > -8) {
        target->collides = true;
    }

    return 0;
}

int SuperFireStorm::update() {

    for (int i = 0; i < (2 + rand() % 4); i++) {
        int x = caster->x;
        int y = caster->y;
        double angle = caster->angle;
        double radius = caster->radius + 16;
        double width = M_PI / 4;

        Entity* fireball = new Projectile(caster);
        fireball->x = x + (cos(angle) * radius);
        fireball->y = y + (-sin(angle) * radius);
        fireball->angle = angle;
        fireball->soundEffect = nullptr;
        fireball->caster = caster;
        fireball->game = game;
        fireball->speed = 16 + 16 * ((double)rand() / RAND_MAX);
        fireball->frameLife = 1024;
        fireball->entityHeight = (rand() % 8) + 8;
		fireball->surface = this->surface;
		fireball->srcWidth = surface->w;
		fireball->srcHeight = surface->h;
        fireball->radius = 4;
		fireball->damage = damage;
        fireball->angle = caster->angle + width - (width * 2 * ((double)rand() / RAND_MAX));
        fireball->yBottom = caster->yBottom*2 - caster->entityHeight - (caster->entityHeight / 2.0 * ((double)rand() / RAND_MAX));
        //fireball->up = rand() % 2 == 0 ? true : false;
        fireball->collides = true;
        caster->game->addEntity(fireball);
    }

    if (frameCount >= 16 * 3) {
        return 1;
    }

    frameCount++;
    return 0;
}

int Force::update() {
    target->angle = fixAngle(target->angle + 0.05);
    this->target->radius += 42;
	
    if (this->target->radius >= 256+128) {
        this->target->die();
        this->target = nullptr;
        return 1;
	}

    // iterate through surrounding chunks
    for (auto& row : game->loadedChunks) {
        for (Chunk* chunk : row) {
            if (game->getDist(chunk->border.x, chunk->border.y, target->x, target->y) < target->radius + game->chunkSize * 1.5) {
                for (Entity* e : chunk->entities) {
                    if (e == caster || e == target) continue;
                    double dx = e->x - target->x;
                    double dy = e->y - target->y;
                    double dist = game->getEntityDist(e, target);
                    if (dist < target->radius && target->mass < INF) {
                        e->xVel += (dx / dist) * force / e->mass ;
                        e->yVel += (dy / dist) * force / e->mass;
                        e->moveStun += 16;
                        //e->onHit(caster, damage);
                    }
                }
            }
        }
    }

    frameCount++;
    return 0;
}

int Cyclone::update() {
    target->angle = fixAngle(target->angle + 0.05);
    this->target->radius += 32;
    if (this->target->radius >= 256 + 128) {
        this->target->die();
        this->target = nullptr;
        return 1;
    }

    //iterate through surrounding chunks
    //for (auto& inner : loadedChunks) {            // inner is std::deque<Chunk*>&
    //    for (Chunk* chunk : inner) {
    //        // use chunk
    //    }
    //}

    //// using iterators
    //auto it = loadedChunks.begin();               // it->type is std::deque<Chunk*>
    //std::deque<Chunk*>& inner = *it;
    //Chunk* first = inner.front();                 // get a Chunk*
    //// replace
    //std::deque<std::deque<Chunk*>> loadedChunks = {};
    //std::deque<std::deque<Chunk*>> storedChunks = {};
    
    //// with
    //std::deque<Chunk*> loadedChunks = {};
    //std::deque<Chunk*> storedChunks = {};
    //// get the k-th inner deque, then a chunk from it
    //std::deque<Chunk*>& inner = loadedChunks[k];
    //Chunk* c = inner[m];->loadedChunks) {
    //    if (game->getDist(chunk->border.x, chunk->border.y, target->x, target->y) < target->radius + game->chunkSize * 1.5) {
    //        for (Entity* e : chunk->entities) {
    //            if (e == caster || e == target) continue;
    //            double dx = e->x - target->x;
    //            double dy = e->y - target->y;
    //            double dist = game->getEntityDist(e, target);
    //            if (dist < target->radius && target->mass < INF) {
    //                e->xVel += (dx / dist) * force / e->mass;
    //                e->yVel += (dy / dist) * force / e->mass;
    //                e->moveStun += 1;
    //                e->onHit(caster, damage);
    //            }
    //        }
    //    }

    frameCount++;
    return 0;
}

int HomingProjectile::update() {
    p = target;
    if (p == nullptr || p->destroy) return 1;
    p->delta = -std::atan2(p->y - caster->targetY, p->x - caster->targetX) - p->angle; //diff in angle with target
    p->delta = fixAngle(p->delta);
    if (p->delta > M_PI + 0.05) {
        p->angle += 0.05;
    }
    else if (p->delta < M_PI - 0.05) {
        p->angle -= 0.05;
    }

    frameCount++;
    return 0;
}

