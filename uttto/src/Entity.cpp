//Alfredo Lozano
#include <iostream>
#include <vector>
#include "Entity.h"
#include <random>
#include <cmath>
#include "Config.h"
#include "Game.h"
#include <algorithm>
#include "Moves.h"
#include "SDL_mixer.h"
#include "Slice.h"
#include "Maps.h"
using namespace std;

class Entity;
class Game;
class Effect;
class MapObj;
struct DamageText;
struct Chunk;

struct DamageText {
    std::string text;
    SDL_Rect rect;
    int frameCounter;
	Entity* entity;
    double dist;
};

inline Entity::Entity() {
    //game = nullptr;
    health = INF;
    damage = 0;
    delta = 0;
    rate = 0;
    sectorSize = 0;
    target = nullptr;
    targetRadius = 0;
    targetX = 0; targetY = 0;
    name = "Null Entity";

    if (surface != nullptr) {
        srcWidth = surface->w;
        srcHeight = surface->h;
        BPP = surface->format->BytesPerPixel;
    }
    else {
        srcWidth = 0;
        srcHeight = 0;
        BPP = 0;
    }

    shadeMultiplier = 1;
    entityHeight = 64;
    x = -1000;
    y = -1000;
    angle = 0;
    radius = 16;
    zDist = 0;
    yBottom = 0;
    spriteColumn = 0;
    spriteRow = 0;
    spriteColumnCount = 0;
    spriteRowCount = 0;
    xVel = 0;
    yVel = 0;
    velMag = 0;
    xAcc = 0;
    yAcc = 0;
    accMag = 0;
    walkScalar = 0;
    frameCount = 0;
    mass = 32;
    flashCounter = 0;
    effects = {};
    moveIndex = 0;
    moves = {};
    moveStun = 0;
    caster = nullptr;
    speed = 0;
    destroy = false;
    yBottomVel = 0;
    up = false;
}

int Entity::update() {
    if (health <= 0) {
        die();
    }

    if (energyMax > 0 && energy < energyMax) {
		if (energy < 0) { energy = 0; }

        if (abs(xVel) <= 0.1 && abs(yVel) <= 0.1) {
            energy += energyRegen * 2;
        }
        else {
			energy += energyRegen;
        }
        
        if (energy > energyMax) { energy = energyMax; }
    }

    //produce index based on dif
    if (sectorSize > 0) {
        spriteColumn = (int)(fixAngle((atan2(y - game->player->y, x - game->player->x)) + sectorSize / 2 + angle) / sectorSize);
    }

 //   if (name == "Projectile") {
 //       cout << game << endl;
	//}

    delta = -std::atan2(y - targetY, x - targetX) - angle; //diff in angle with target
	delta = fixAngle(delta);

    xAcc *= game->friction;
    yAcc *= game->friction;

    //if (soundEffect != nullptr) {
    //    updateSound();
    //}

    if (moveStun > 0) moveStun--;
    frameCount++;
    return 0;
}

int Entity::updateSound() {
    if (soundEffect == nullptr || channel < 0 || game == nullptr || game->player == nullptr) {
        return 0;
    }

    Entity* p = game->player;
    double eTheta = fixAngle(-(atan2(y - p->y, x - p->x)) - p->angle + M_PI);

    int right, left;
    double balance = sin(eTheta);

    if (balance > 0) {
        right = (255 / 2.0) + (255 / 2.0) * balance;
        left = (255 / 2.0) * (1 - balance);
    }
    else {
        left = (255 / 2.0) + (255 / 2.0) * -balance;
        right = (255 / 2.0) * (1 + balance);
    }

    if (Mix_Playing(channel)) {
        Mix_SetPanning(channel,
            static_cast<Uint8>(std::clamp(left, 0, 255)),
            static_cast<Uint8>(std::clamp(right, 0, 255)));

        double vol = (1 - zDist / 512.0) * soundEffect->volume;
        vol = std::clamp(vol, 0.0, 255.0);
        Mix_Volume(channel, static_cast<int>(vol));
    }

    return 0;
}

int Entity::die()
{   
	game->removeEntity(this, nullptr);
    return 0;
}

int Entity::onHit(Entity* source, int damage)
{
    if (health < INF && hasTarget) {
        this->target = source;
        targetX = source->x;
        targetY = source->y;
    }

    this->flashCounter = 3;

    if (this->name == "The Player" && game->cameraShake < 18) {
        game->cameraShake += 8 * (damage / 32.0);
    }

    if (this != game->player) {
        
        //insert damage text;
        //cout << "Dealt " << damage << " damage to " << this->name << endl;
        DamageText* newDamageText = new DamageText();
        newDamageText->text = to_string(damage);
        newDamageText->rect = { 0, 0, 0, 0 };
        newDamageText->frameCounter = 0;
        newDamageText->entity = this;
        game->damageTexts.push_back(newDamageText);
    }

    Mix_Chunk* hurtSound;

    if (this != game->player) {
        hurtSound = Mix_LoadWAV("assets/audio/enemyHurt.wav");
    }
    else {
        hurtSound = Mix_LoadWAV("assets/audio/hurt.wav");
    }

    channel = game->getFreeChannel();

    if (this != game->player)
    {
        double distance = game->getEntityDist(this, game->player);
        int volume = std::clamp(255.0 - distance * 0.5f, 0.0, 255.0);

		volume /= 6;

		double eTheta = fixAngle(-(atan2(y - game->player->y, x - game->player->x)) - game->player->angle + M_PI);
        double pan = (std::sin(eTheta) + 1.0f) * 0.5f;

        Mix_Volume(channel, volume);
        Mix_SetPanning(
            channel,
            static_cast<Uint8>((1.0f - pan) * 255.0f),
            static_cast<Uint8>(pan * 255.0f));
    }
    else
    {
        Mix_Volume(channel, 50);
        Mix_SetPanning(channel, 255, 255);
    }

    Mix_PlayChannel(channel, hurtSound, 0);

    health -= damage;
    flashCounter = 2;
    if (health <= 0) {
        die();
    }

    return 0;
}

int Entity::moveFoward(double angleOffset, double speedModifier) {
    xAcc = cos(angle+angleOffset) * speed * speedModifier;
    yAcc = -sin(angle+angleOffset) * speed * speedModifier;
    return 0;
}

int Entity::behave() {

    if (target == nullptr) {
        if ((frameCount % (16) == 0 && rand()%16 == 0) || frameCount <= 1) {
			
            Chunk* chunk = game->getChunkAt(x, y);
            if (chunk != nullptr) {
                double dist = game->chunkSize * 5;
                targetX = x - dist/2.0 + (rand() % (int)dist);
                targetY = y - dist/2.0 + (rand() % (int)dist);
                //targetRadius = 64;
            }
        }
    }
    else {
        targetX = target->x;
        targetY = target->y;
        //targetRadius = target->radius;

        if (moveStun <= 0 && moves.size() > 0) {
            if (delta < M_PI + attackAngle / 2 && delta > M_PI - attackAngle / 2 && zDist <= maxRange) {
                moves[0]->caster = this;
                moves[0]->cast();
                moveStun = 64 + rand() % 32;
            }
        }

        if (target->health <= 0) target = nullptr;
    }

    zDist = game->getDist(this->x, this->y, targetX, targetY);

    if (delta > M_PI + 0.01) {
        angle += turnSpeed;
    }
    else if (delta < M_PI - 0.01) {
        angle -= turnSpeed;
    }

    bool facingTarget = (delta < M_PI + 0.05 && delta > M_PI - 0.05);
    bool closeEnough = zDist <= (target == nullptr?64:minRange);
    if (facingTarget && !closeEnough) {
        moveFoward(0.0, target == nullptr?0.5:1);
    }
    else {
        xAcc = 0;
        yAcc = 0;
    }

    return 0;
}

Entity* Entity::clone() const
{
    return nullptr;
}

//PLAYER UNIQUE FUNCTIONS
void Player::handleInput() {
    //INPUT HANDLING
    if ((*game->inputs)[PAUSED]) {
        SDL_GetMouseState(&mouseX, &mouseY);
        angle += mouseSpeed * (WINDOWWIDTH / 2 - mouseX);
        SDL_WarpMouseInWindow(game->window, WINDOWHEIGHT / 2, WINDOWWIDTH / 2);
    }

    if (angle > THREESIXTY) {
        angle -= THREESIXTY;
    }
    if (angle < 0) {
        angle += THREESIXTY;
    }

    if ((*game->inputs)[TURNLEFT]) {
        angle += mouseSpeed * 25;
    }
    if ((*game->inputs)[TURNRIGHT]) {
        angle -= mouseSpeed * 25;
    }

    walkScalar = ((*game->inputs)[SHIFT] ? 20.25 : 1);
    double xVec = 0;
    double yVec = 0;
    
    if ((*game->inputs)[FORWARDS]) {
        xVec += 1;
    }
    if ((*game->inputs)[BACKWARDS]) {
        xVec += -1;
    }
    if ((*game->inputs)[LSTRAFE]) {
        yVec += 1;
    }
    if ((*game->inputs)[RSTRAFE]) {
        yVec += -1;
    }

	if (xVec != 0 || yVec != 0) {
		double vecMag = sqrt(pow(xVec, 2) + pow(yVec, 2));
		xVec = (xVec / vecMag);
		yVec = (yVec / vecMag);

		double walkAngle = atan2(yVec, xVec);

		Entity::moveFoward(walkAngle, walkScalar);
	}

    if ((*game->inputs)[SHIFT]) energy -= 0.54;

    if ((*game->inputs)[SPACE]) {
        if (yBottom == 0) yBottomVel = +6;
    }

    if ((*game->inputs)[LCLICK] && moveStun <= 0 && energy >= moves[moveIndex]->energyCost) {
        moves[moveIndex]->game = game;
        moves[moveIndex]->cast();
    }

    //accMag = sqrt(pow(xAcc, 2) + pow(yAcc, 2));
}
void Player::leftClick() {
    //recoil = true;
    //m->entities.push_back(new Entity());
    if (handFrame > 12) {
        handFrame = 0;
    }
}
int Player::update() {
    Entity::update();
    handleInput();
    
    game->cameraZOffset = game->cameraShake * cos(pow(frameCount, 0.95));

    if (abs(game->cameraZOffset) > 16) {
        game->cameraZOffset = game->cameraZOffset*(game->cameraZOffset/abs(game->cameraZOffset));
    }

    //bring camera z closer to center
    if (game->cameraShake > 0) {
        game->cameraShake -= 0.3;
    }
    else { game->cameraShake = 0; }

    game->cameraZ = -yBottom + game->player->entityHeight + game->cameraZOffset;

    //MOVE LOGIC
    for (int i = NUM1; i <= NUM9; i++) {
        if (game->inputs->at(i) && (i-NUM1) < moves.size()) {
            moveIndex = i - NUM1;
        }
    }

    yBottom -= yBottomVel;

    if (yBottom > 0) {
        yBottom = 0;
        yBottomVel = 0;
    }

    if (yBottomVel > 0 || yBottom < 0) {
        yBottomVel -= 1;
    }
    return 0;
}

//CONSTRUCTORS
Player::Player(SDL_Renderer* renderer) {
    name = "The Player";
    handFrame = 0;
    this->x = 0;
    this->y = 0;
    this->angle = 0;
    this->walkScalar = (int)(1.0 / fps);
    this->mouseX = SCREENWIDTH / 2;
    this->mouseY = SCREENHEIGHT / 2;
    this->xVel = 0;
    this->yVel = 0;
    xAcc = 0; yAcc = 0;
    accMag = 0; velMag = 0;
    //handModelSurface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/revolverHandModel.bmp"), SDL_PIXELFORMAT_RGB888, 0);
    //handModelTexture = SDL_CreateTextureFromSurface(renderer, handModelSurface);
    handFrameWidth = 128;
    handFrameHeight = 256;
    handSrcRect = { 0, 0, handFrameWidth, handFrameHeight };
    handDstRect = { 52, -16, 100, 180 };
    recoil = 0;
    entityHeight = 32;
    health = 300;
    speed = 0.6;
    turnSpeed = 0.0;

	ShootProjectile* move = new ShootProjectile(this); 
    move->surface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/bluefireball.bmp"), SDL_PIXELFORMAT_RGB888, 0);
    move->damage = 8;
    move->entityHeight = 8;
    move->yBottom = 20;
    move->radius = 1;
	move->name = "Fireball";
    moves.push_back(move);

    moves.push_back(new FireStorm(this));
    moves.push_back(new SuperFireStorm(this));
	moves.push_back(new Force(this));
    moves.push_back(new Teleport(this));
    SDL_FreeSurface(handModelSurface);
}
Barrel::Barrel() { //already uses the default constructor beforehand
    name = "Barrel";
    this->x = 0;
    this->y = 0;
    srcWidth = 64;
    srcHeight = 64;
    entityHeight = 32;
    mass = 64;
    health = 32;
    this->angle = 0;
    SDL_FreeSurface(surface);
    surface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/barrel.bmp"), SDL_PIXELFORMAT_RGB888, 0);

}
Banana::Banana() {
    name = "Banana";
    this->x = 0;
    this->y = 0;
    srcWidth = 128;
    srcHeight = 128;
    entityHeight = 18;
    yBottom = -32;
    this->angle = angle;
    SDL_FreeSurface(surface);
    surface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/banana.bmp"), SDL_PIXELFORMAT_RGB888, 0);
    collides = false;
    dir = true;
}
Merlin::Merlin() {
    name = "Null Entity";
    this->x = x;
    this->y = y;
    this->angle = angle;
    SDL_FreeSurface(surface);
    surface = SDL_LoadBMP("assets/entity/merlin.bmp");
}
Plush::Plush(int type) {
    name = "Plush";
    this->type = type;
    random = true;
    health = 32 + rand()%6;
    this->x = 0;
    this->y = 0;
    this->srcWidth = 128;
    this->srcHeight = 128;
    this->angle = 0;
    radius = 16;
    spriteColumn = 0;
    frameCount = 0;
    speed = 2;
    turnSpeed = 0.05;
    mass = 16;
    entityHeight = 16 + (rand() % 48);
    nickname = std::vector<std::string>{ "Murphy", "Kitty", "Squishy", "Richard", "Fluffy", "Patootie", "Von", "Cindy", "Pumpkin", "Lola", "Bonita" } [rand() % 10] ;

    SDL_FreeSurface(surface);
    moves = { new FireStorm(this) };

    //Variations
    surface = redPlushSurface;
    switch (type) {
    case 0:
        surface = redPlushSurface;
        moves[0]->surface = redFireballSurface;
        break;
    case 1:
        surface = bluePlushSurface;
        moves[0]->surface = blueFireballSurface;
        break;
    case 2:
        surface = greenPlushSurface;
		moves[0]->surface = greenFireballSurface;
        break;
    }

    spriteRowCount = surface->h / srcHeight;
    spriteColumnCount = surface->w / srcWidth;
    target = nullptr;
    hasTarget = true;
    sectorSize = 2 * M_PI / spriteColumnCount;
    //soundEffect = Mix_LoadWAV("assets/audio/pou.mp3");
    //soundEffect->volume = 128;
}
Tree::Tree(int type) {
    name = "Tree";
    this->x = x;
    this->y = y;
    SDL_FreeSurface(surface);
    this->angle = angle;
    mass = INF;

    this->radius = 16;

    //TREE VARIATIONS
    switch (type) {
    case 0:
        srcWidth = 128;
        srcHeight = 256;
        entityHeight = 256;
        surface = treeSurface;
        break;
    case 1:
        srcWidth = 1020;
        srcHeight = 768;
        entityHeight = 512;
        surface = treeSurface2;
        break;
    }
}
Miku::Miku() { //already uses the default constructor beforehand
    name = "Miku";
    this->x = x;
    this->y = y;
    srcWidth = 720;
    srcHeight = 720;
    entityHeight = 80;
    this->angle = angle;
    SDL_FreeSurface(surface);
    surface = SDL_LoadBMP("assets/entity/mikuSheet.bmp");
    spriteRowCount = surface->h / srcHeight;
    spriteColumnCount = surface->w / srcWidth;
}
Fish::Fish() {
    name = "Fish";
    health = 20;
    this->x = x;
    this->y = y;
    srcWidth = 480;
    srcHeight = 480;
    entityHeight = 128;
    this->angle = angle;
    turnSpeed = 0.05;
    frameCount = 0;
    radius = 16;
    mass = 8;
    yBottom = -rand() % 256 + 64;
    SDL_FreeSurface(this->surface);
    this->surface = fishSurface;
    collides = true;
    speed = 1.5 + (rand() / (double)RAND_MAX)*0.5;
    rate = speed * 5;

    spriteRowCount = surface->h / srcHeight;
    spriteColumnCount = surface->w / srcWidth;
    target = nullptr;
    hasTarget = true;
    sectorSize = 2 * M_PI / spriteColumnCount;
}
Dolphin::Dolphin() {
    name = "Dolphin";
    this->x = x;
    this->y = y;
    srcWidth = 480;
    srcHeight = 480;
    entityHeight = 64;
    this->angle = angle;
    frameCount = 0;
    radius = 32;
    yBottom = -rand() % 256 + 64;
    SDL_FreeSurface(surface);
    surface = SDL_LoadBMP("assets/entity/dolphinSheet.bmp");
    spriteRowCount = surface->h / srcHeight;
    spriteColumnCount = surface->w / srcWidth;

    sectorSize = 2 * M_PI / spriteColumnCount;
    rate = 10 - rand() % 5;
}
Horse::Horse() {
    name = "Horse";
    this->x = x;
    this->y = y;
    srcWidth = 480;
    srcHeight = 480;
    entityHeight = 64 + rand()%8;
    this->angle = angle;
    frameCount = 0;
    radius = 12;
    SDL_FreeSurface(surface);
    yBottom = 4;
    surface = SDL_LoadBMP("assets/entity/horseSheet.bmp");
    spriteRowCount = surface->h / srcHeight;
    spriteColumnCount = surface->w / srcWidth;
    health = 32;
    sectorSize = 2 * M_PI / spriteColumnCount;
    speed = rand() % 3;
    rate = speed * 5;
}
Pillar::Pillar() {
    name = "Pillar";
    this->x = x;
    this->y = y;
    srcWidth = 640;
    srcHeight = 640;
    entityHeight = 128;
    mass = INF;
    this->angle = angle;
    SDL_FreeSurface(surface);
    surface = SDL_LoadBMP("assets/entity/pillar.bmp");
}
Statue::Statue() {
    name = "Statue";
    this->x = x;
    this->y = y;
    entityHeight = 64;
    health = 1024;
    this->angle = angle;
    mass = 1028;
    SDL_FreeSurface(surface);
    surface = SDL_LoadBMP((vector<string>{ "assets/entity/realStatue.bmp", "assets/entity/femaleStatue.bmp" })[rand()%2].c_str() );
    srcWidth = surface->w;
    srcHeight = surface->h;
}
Mountain::Mountain() {
    name = "Mountain";
    this->x = x;
    this->y = y;
    srcWidth = 512;
    srcHeight = 128;
    entityHeight = 3*1280;
    this->angle = angle;
    SDL_FreeSurface(surface);
    surface = SDL_LoadBMP("assets/entity/mountain.bmp");
    shadeMultiplier = INF;
}
Cylinder::Cylinder() {
    name = "Cylinder";
    this->x = x;
    this->y = y;
    this->angle = angle;
    srcWidth = 256;
    srcHeight = 64;
    entityHeight = 64;
    SDL_FreeSurface(surface);
    surface = nullptr;
    roundSurface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/bluefireline.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
    shadeMultiplier = INF;
    radius = 4;
}
Lamp::Lamp() {
    name = "Lamp";
    this->x = x;
    this->y = y;
    srcWidth = 128;
    srcHeight = 256;
    entityHeight = 128 - 16;
    this->angle = angle;
    SDL_FreeSurface(surface);
    surface = SDL_LoadBMP("assets/entity/lamp.bmp");
}
Machine::Machine() {
    name = "Machine";
    this->x = x;
    this->y = y;
    srcWidth = 360;
    srcHeight = 360;
    entityHeight = 32 + 16;
    this->angle = angle;
    mass = 512;
    health = INF;
    SDL_FreeSurface(surface);
    surface = SDL_LoadBMP("assets/entity/bagwormSheet.bmp");

    spriteRowCount = surface->h / srcHeight;
    spriteColumnCount = surface->w / srcWidth;

    soundEffect = Mix_LoadWAV("assets/audio/dialup.mp3");
    soundEffect->volume = 100;
    updateSound();
}
Tongue::Tongue() {
    name = "Tounge";
    health = 64 + rand() % 16;
    this->x = x;
    this->y = y;
    this->srcWidth = 512;
    this->srcHeight = 512;
    this->angle = angle;
    radius = 16;
    entityHeight = 64 + rand()%32;
    spriteColumn = 0;
    frameCount = 0;
    speed = 0.5;
	turnSpeed = 0.05;
    
    SDL_FreeSurface(surface);

    soundEffect = Mix_LoadWAV("assets/audio/laugh.mp3");
    if (soundEffect == nullptr) { printf("failed to load audio\n"); }

    surface = SDL_LoadBMP("assets/entity/tongueSheet.bmp");
    spriteRowCount = surface->h / srcHeight;
    spriteColumnCount = surface->w / srcWidth;
    target = nullptr;
    hasTarget = true;
    sectorSize = 2 * M_PI / spriteColumnCount;
    ShootProjectile* move = new ShootProjectile(this);
	move->surface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/weirdfireball.bmp"), SDL_PIXELFORMAT_RGB888, 0);
    move->speed = 3;
    move->damage = 24;
    move->entityHeight = 20;
    moves.push_back(move);
}
Arcade::Arcade() {
    name = "Arcade";
    this->x = x;
    this->y = y;
    srcWidth = 512;
    srcHeight = 512;
    entityHeight = 64;
    this->angle = angle;
    mass = 128;
    SDL_FreeSurface(surface);
    surface = SDL_LoadBMP("assets/textures/bricks.bmp");

    spriteRowCount = surface->h / srcHeight;
    spriteColumnCount = surface->w / srcWidth;
}
StopSign::StopSign() {
    name = "StopSign";
    this->x = x;
    this->y = y;
    srcWidth = 160;
    srcHeight = 480;
    entityHeight = 64;
    this->angle = angle;
    mass = INF;
    collides = false;
    SDL_FreeSurface(surface);
    surface = SDL_LoadBMP("assets/entity/stopSign.bmp");
}
Portal::Portal() {
    name = "Portal";
    this->x = x;
    this->y = y;
    srcWidth = 128;
    srcHeight = 360;
    entityHeight = 64+12;
    this->angle = angle;
    mass = INF;
    radius = 4;
    collides = true;
    SDL_FreeSurface(surface);
    surface = SDL_LoadBMP("assets/entity/portal.bmp");
}
Xeno::Xeno() {
    name = "Xeno";
    health = 255 + rand() % 5;
    this->x = x;
    this->y = y;
    this->srcWidth = 512;
    this->srcHeight = 512;
    this->angle = angle;
    radius = 8;
    entityHeight = 128;
    spriteColumn = 0;
    frameCount = 0;
    speed = 5;
    SDL_FreeSurface(surface);

    surface = SDL_LoadBMP("assets/entity/xeno.bmp");
    spriteRowCount = surface->h / srcHeight;
    spriteColumnCount = surface->w / srcWidth;
    target = nullptr;
    hasTarget = true;
    turnSpeed = 0.1;
    sectorSize = 2 * M_PI / spriteColumnCount;

	SuperFireStorm* move = new SuperFireStorm(this);
	move->surface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/sparkle.bmp"), SDL_PIXELFORMAT_RGB888, 0);
    move->damage = 1;
    moves.push_back(move);
}
Ninja::Ninja() {
    name = "Ninja";
    health = 64 + rand() % 16;
    this->x = x;
    this->y = y;
    this->srcWidth = 512;
    this->srcHeight = 512;
    this->angle = angle;
    radius = 8;
    entityHeight = 32 + 8;
    spriteColumn = 0;
    frameCount = 0;
    speed = 2;
    SDL_FreeSurface(surface);
    surface = SDL_LoadBMP("assets/entity/ninjaSheet.bmp");
    spriteRowCount = surface->h / srcHeight;
    spriteColumnCount = surface->w / srcWidth;
    target = nullptr;
    sectorSize = 2 * M_PI / spriteColumnCount;

    ShootProjectile* move = new ShootProjectile(this);

    move->surface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/star.bmp"), SDL_PIXELFORMAT_RGB888, 0);
    move->damage = 12;
    move->entityHeight = 6;
    move->yBottom = 18;
    moves.push_back(move);
}
Penguin::Penguin() {
    name = "Penguin";
    health = 64 + rand() % 16;
    this->x = x;
    this->y = y;
    this->srcWidth = 512;
    this->srcHeight = 512;
    this->angle = rand() / RAND_MAX * 2 * M_PI;
    radius = 8;
    entityHeight = 22 + rand()%8;
    spriteColumn = 0;
    frameCount = 0;
    speed = 0.5;
    turnSpeed = 0.1;
    SDL_FreeSurface(surface);
    surface = SDL_LoadBMP("assets/entity/penguin.bmp");
    spriteRowCount = surface->h / srcHeight;
    spriteColumnCount = surface->w / srcWidth;
    target = nullptr;
    sectorSize = 2 * M_PI / spriteColumnCount;
    mass = 16;
    hasTarget = true;

    ShootProjectile* shoot = new ShootProjectile(this);

    shoot->surface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/snowball.bmp"), SDL_PIXELFORMAT_RGB888, 0);
    shoot->damage = 6;
    shoot->entityHeight = 12;
    shoot->yBottom = 18;
    shoot->speed = 3;
    moves.push_back(shoot);

    //HomingProjectile* homing = new HomingProjectile(this);
    //moves.push_back(homing);
}
Chicken::Chicken() {
    name = "Chicken";
    health = 32 + rand() % 16;
    this->x = x;
    this->y = y;
    this->srcWidth = 512;
    this->srcHeight = 512;
    this->angle = angle;
    radius = 6;
    entityHeight = 16 + rand() % 8;
    spriteColumn = 0;
    frameCount = 0;
    speed = 0.4;
    SDL_FreeSurface(surface);
    surface = SDL_LoadBMP("assets/entity/chicken.bmp");
    spriteRowCount = surface->h / srcHeight;
    spriteColumnCount = surface->w / srcWidth;
    target = nullptr;
	turnSpeed = 0.1;
    sectorSize = 2 * M_PI / spriteColumnCount;
	ThrownProjectile* move = new ThrownProjectile(this);
    move->speed = 4;
    move->damage = 6;
	move->entityHeight = 8;
    move->caster = this;
	move->surface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/egg.bmp"), SDL_PIXELFORMAT_RGB888, 0);
    moves.push_back(move);
    mass = 8;
    hasTarget = true;

    //ShootProjectile* move = new ShootProjectile(this);
    //move->surface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/snowball.bmp"), SDL_PIXELFORMAT_RGB888, 0);
    //move->damage = 6;
    //move->entityHeight = 12;
    //move->yBottom = 18;
    //move->speed = 3;
    //moves.push_back(move);
}
Projectile::Projectile(Entity* caster) { //already uses the default constructor beforehand
    name = "Projectile";
    this->caster = caster;
    this->game = caster->game;
    this->x = 0;
    this->y = 0;
    this->angle = 0;
    damage = 0;

    SDL_FreeSurface(this->surface);
    xVel = -0.0001;
    yVel = -0.0001;

    surface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/redfireball.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
}
Wizard::Wizard() {
    name = "Wizard";
    health = 64 + rand() % 16;
    this->x = x;
    this->y = y;
    this->srcWidth = 512;
    this->srcHeight = 512;
    this->angle = angle;
    radius = 8;
    entityHeight = 32 + 8;
    spriteColumn = 0;
    frameCount = 0;
    speed = 1;
    mass = 32;
    SDL_FreeSurface(surface);
    surface = SDL_LoadBMP("assets/entity/wizard.bmp");
    spriteRowCount = surface->h / srcHeight;
    spriteColumnCount = surface->w / srcWidth;
    target = nullptr;
    sectorSize = 2 * M_PI / spriteColumnCount;

    ShootProjectile* move = new ShootProjectile(this);

    move->surface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/greenfireball.bmp"), SDL_PIXELFORMAT_RGB888, 0);
    move->damage = 24;
    move->entityHeight = 18;
    move->yBottom = 18;
    move->speed = 5;
    moves.push_back(move);
}
Tank::Tank() {
    name = "Tank";
    health = 128 + rand() % 32;
    this->x = x;
    this->y = y;
    this->srcWidth = 512;
    this->srcHeight = 512;
    this->angle = angle;
    radius = 32;
    entityHeight = 64;
    spriteColumn = 0;
    frameCount = 0;
    speed = 1;
    turnSpeed = 0.1;
    mass = 32;
    SDL_FreeSurface(surface);
    surface = SDL_LoadBMP("assets/entity/tankSheet.bmp");
    spriteRowCount = surface->h / srcHeight;
    spriteColumnCount = surface->w / srcWidth;
    target = nullptr;
    sectorSize = 2 * M_PI / spriteColumnCount;
    hasTarget = true;

    ShootProjectile* move = new ShootProjectile(this);

    move->surface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/redfireball.bmp"), SDL_PIXELFORMAT_RGB888, 0);
    move->damage = 32;
    move->entityHeight = 24;
    move->yBottom = 18;
    move->speed = 8;
    moves.push_back(move);
}

//ENTITY UPDATE
int Barrel::update() {
    return 0;
}
int Banana::update() {
    if (dir) {
        //move up
        yBottom--;
    }
    else {
        yBottom++;
    }
    if (yBottom <= -60) { //past max height
        dir = false;
    }
    else if (yBottom >= -30) {
        dir = true;
    }
    return 0;
}
int Merlin::update() {
    return 0;
}
int Plush::update() {
    Entity::update();
    Entity::behave();
    return 0;
}
int Tree::update() {
    return 0;
}
int Miku::update() {
    sectorSize = 2 * M_PI / spriteColumnCount;
    delta = (std::atan2(y - game->player->y, x - game->player->x)) + sectorSize / 2 + angle;
    while (delta < 0) { delta += 2 * M_PI; }
    while (delta > 2 * M_PI) { delta -= 2 * M_PI; } //produce index based on dif 
    spriteColumn = (int)(delta / sectorSize);
    return 0;
}
int Fish::update() {
    Entity::update();

    //UP DOWN STUFF
    if (rand() % 10 == 0) {
        up = -up;
    }

    if (up) {
        yBottom -= 0.3;
    }
    else {
        yBottom += 0.3;
    }

    if (yBottom >= -8) { //lower limit
        up = true;
    }
    else if (yBottom <= -32) { //upper limit
        up = false;
    }

    Entity::behave();

    rate = ceil(8.0 / speed);

    if (speed != 0 && frameCount % rate == 0) {
        spriteRow++;
        spriteRow %= spriteRowCount;
    }

    return 0;
}
int Dolphin::update() {
    if (rand() % 500 == 0 || frameCount == 0 || std::sqrt(pow(x - targetX, 2) + pow(y - targetY, 2) < radius + 8)) {
        while (game->wallIndexes.at(targetY / 64).at(targetX / 64) != -1) {
            targetX = rand() % (game->wallIndexes.size() * 64);
            targetY = rand() % (game->wallIndexes.size() * 64);
        }
        targetRadius = 64;
    }

    auto norm = [](double theta) {
        while (theta < 0) { theta += 2 * M_PI; }
        while (theta > 2 * M_PI) { theta -= 2 * M_PI; }
        return theta;
        };

    delta = norm(-(std::atan2(y - game->player->y, x - game->player->x)) + sectorSize / 2 + angle);

    if (norm(std::atan2(y - targetY, x - targetX) - angle) > M_PI) {
        angle += 0.025;
    }
    else {
        angle -= 0.025;
    }

    //out of bounds delta may crash, so please dont change it beyond here

    //produce index based on dif
    spriteColumn = (int)(delta / sectorSize);
    if (rand() % fps * 20 == 0) { rate = 20 - rand() % 18; }
    if (frameCount % rate == 0) {
        spriteRow++;
        spriteRow %= spriteRowCount;
    }

    xVel = cos(angle) * (15.0 / rate);
    yVel = sin(angle) * (15.0 / rate);

    frameCount++;
    return 0;
}
int Horse::update() {
    Entity::update();
    if (target == nullptr) {
        bool stuck = (rate > 0 && (abs(xVel) < 0.001 || abs(yVel) < 0.001));
        if (rand() % 256 == 0 || stuck) {
            do {
                targetX = rand() % (game->wallIndexes.size() * 64);
                targetY = rand() % (game->wallIndexes.size() * 64);
            } while ((game->wallIndexes[(targetY / 64)][(targetX / 64)] != -1));
            targetRadius = 64;
        }
    }
    else {
        targetX = target->x;
        targetY = target->y;
        targetRadius = target->radius;
    }

    auto norm = [](double theta) {
        while (theta < 0) { theta += 2 * M_PI; }
        while (theta > 2 * M_PI) { theta -= 2 * M_PI; }
        return theta;
        };

    if (norm(std::atan2(y - targetY, x - targetX) + (target != nullptr ? M_PI : 0) - angle) > M_PI) {
        angle += 0.025;
    }
    else {
        angle -= 0.025;
    }

    if (target == nullptr) {
        if (rand() % (512) == 0) {
            speed = rand() % 3;
        }
    }
    else {
		speed = 3;
    }

    rate = ceil(8.0 / speed);

    if (speed != 0 && frameCount % rate == 0) {
        spriteRow++;
        spriteRow %= spriteRowCount;
    }

    if (speed != 0) {
        xVel = cos(angle) * speed;
        yVel = sin(angle) * speed;
    }
    else {
        spriteRow = 7;
    }
    return 0;
}
int Pillar::update() {
    return 0;
}
int Statue::update() {
    //set target
    targetX = game->player->x;
    targetY = game->player->y;
    targetRadius = 128;

    //check if close enough to target
    //double the = game->getEntityDist(this, target);
    //if (the < targetRadius) {
    //    return 0;
    //}

    //lamda to normalize angle
    auto norm = [](double theta) {
        while (theta < 0) { theta += 2 * M_PI; }
        while (theta > 2 * M_PI) { theta -= 2 * M_PI; }
        return theta;
        };

    delta = norm(std::atan2(y - targetY, x - targetX) - angle);

    if (delta > M_PI) {
        angle += 0.01;
    }
    else {
        angle -= 0.01;
    }

    delta = norm(-(atan2(y - game->player->y, x - game->player->x)) - game->player->angle + M_PI);

    //only moves when player is looking away
    if (delta < M_PI - (FOV / 1.6) || delta > M_PI + FOV / 1.6) {
        frameCount = 0;

        xVel = cos(angle) * 0.32;
        yVel = sin(angle) * 0.34;
    }
    else {
        if (frameCount < rand() % 32) {
            xVel = cos(angle) * 0.42;
            yVel = sin(angle) * 0.43;
        }
    }

    frameCount++;
    return 0;
}
int Mountain::update() {
    return 0;
}
int Cylinder::update() {
    if (game == nullptr || game->player == nullptr || roundSurface == nullptr) {
        frameCount++;
        return 0;
    }

    //angle = fixAngle(angle + 0.1);

    Entity* player = game->player;
    double px = player->x;
    double py = player->y;
    double pa = player->angle;

    // Direction from cylinder center to player in this engine's angle system.
    double towardPlayerAngle = std::atan2(y - py, px - x);

    // Estimate the world-space spacing that covers about half a screen column.
    // Half-column spacing slightly oversamples, which helps prevent gaps.
    double centerDist = game->getDist(px, py, x, y);
    double nearestDist = std::max(1.0, centerDist - radius);
    double sliceSpacing = 2.0 * nearestDist * std::tan(FOV / (2.0 * SCREENWIDTH));
    sliceSpacing *= 0.5;

    double angleStep = M_PI;
    if (sliceSpacing < radius * 2.0) {
        angleStep = 2.0 * std::asin(std::clamp(sliceSpacing / (2.0 * radius), 0.0, 1.0));
    }

    angleStep = std::clamp(angleStep, 0.01, M_PI / 8.0);
    int sampleCount = std::max(2, (int)std::ceil(M_PI / angleStep));

    for (int side = 0; side < 2; side++) {
        double sideCenterAngle = towardPlayerAngle + side * M_PI;
        double startAngle = sideCenterAngle - M_PI / 2.0;

        for (int step = 0; step <= sampleCount; step++) {
            double edgeAngle = fixAngle(startAngle + (M_PI * step) / sampleCount);

            double sliceWorldX = x + std::cos(edgeAngle) * radius;
            double sliceWorldY = y - std::sin(edgeAngle) * radius;

            double pointDist = game->getDist(px, py, sliceWorldX, sliceWorldY);

            double eTheta = -(std::atan2(sliceWorldY - py, sliceWorldX - px)) - pa + M_PI;
            eTheta = fixAngle(eTheta);

            if (eTheta > M_PI * 1.5 - M_PI / 8 || eTheta < M_PI / 2 + M_PI / 8) {
                continue;
            }

            int screenX = (int)(SCREENWIDTH * (1.0 - ((eTheta - (M_PI - HALFFOV)) / ((M_PI + HALFFOV) - (M_PI - HALFFOV)))));
            if (screenX < 0 || screenX >= (int)game->sliceBuffer.size()) {
                continue;
            }

            double finalDist = std::abs(pointDist * std::cos(std::clamp(eTheta, M_PI - HALFFOV, M_PI + HALFFOV)));
            if (finalDist <= 0.0001) {
                continue;
            }

            int projectedHeight = (int)((64.0 / finalDist) * PLANEDIST);
            if (projectedHeight <= 0) {
                continue;
            }

            int dstY = SCREENHEIGHT / 2
                + ((int)(((game->cameraZ * 2 + yBottom) / finalDist) * PLANEDIST) / 2)
                - projectedHeight;

            double textureAngle = fixAngle(edgeAngle - angle);
            int sourceX = (int)((textureAngle / THREESIXTY) * roundSurface->w);
            sourceX = std::clamp(sourceX, 0, roundSurface->w - 1);

            int shade = 0;
            if (game->SHADE) {
                shade = (int)(255.0 * ((pointDist / 2.0) / 1024.0 * game->shadeFactor) * shadeMultiplier);
                shade = std::clamp(shade, 0, 255);
            }

            game->sliceBuffer[screenX].push_back(
                new Slice(
                    (int)finalDist,
                    sourceX,
                    shade,
                    roundSurface,
                    { 0, 0, 1, 64 },
                    { screenX, dstY, 1, projectedHeight }
                )
            );
        }
    }

    frameCount++;
    return 0;
}
int Lamp::update() {
    return 0;
}
int Machine::update() {
    Entity::update();
    sectorSize = 2 * M_PI / spriteColumnCount;
    delta = (std::atan2(y - game->player->y, x - game->player->x)) + sectorSize / 2 + angle;
    delta = fixAngle(delta);
    spriteColumn = (int)(delta / sectorSize);

    if (channel < 0) {
        channel = game->getFreeChannel();
        Mix_PlayChannel(channel, soundEffect, 0);
    }
    else {
        if (!Mix_Playing(channel)) {
            Mix_PlayChannel(channel, soundEffect, 0);
        }
    }

    updateSound();

    return 0;
}
int Tongue::update() {
    Entity::update();
    Entity::behave();

    return 0;
}
int Arcade::update() {
    sectorSize = 2 * M_PI / spriteColumnCount;
    delta = (std::atan2(y - game->player->y, x - game->player->x)) + sectorSize / 2 + angle;
    while (delta < 0) { delta += 2 * M_PI; }
    while (delta > 2 * M_PI) { delta -= 2 * M_PI; } //produce index based on dif 
    spriteColumn = (int)(delta / sectorSize);
    return 0;
}
int StopSign::update() {
    return 0;
}
int Portal::update() {
    for (vector<Entity*>& pair : game->collisions) {
        auto it = find(pair.begin(), pair.end(), this);
        if (it != pair.end()) {
            int index = it - pair.begin();
            index = (index == 0) ? 1 : 0;

            if (pair[index] == game->player) {
                cout << "TELEPORT" << endl;
                teleport = true;
                //map<string, MapObj*> maps = InitializeMapObjects();

                game->window = game->window;
                string mapStr = std::vector<std::string>{ "forest", "testMap", "testMap2", "castleMap", "arenaMap", "cityMap", "mazeMap", "labMap", "winterMap", "gauntletMap", "skyMap"}[rand() % 11];
                game->initializeGame(mapStr, game->renderer, game->window);
            }
        }
    }
    return 0;
}
int Xeno::update() {
    Entity::update();
    Entity::behave();
	yBottom = 32 -std::sin(frameCount / 16.0) * 8;
    return 0;
}
int Ninja::update() {
    Entity::update();
    Entity::behave();
    return 0;
}
int Penguin::update() {
    Entity::update();
    Entity::behave();
    
    return 0;
}
int Chicken::update() {
    Entity::update();

    Entity::behave();

    return 0;
}
int Projectile::update() {
	Entity::update();

    if (!destroy) {
        for (vector<Entity*>& pair : game->collisions) {
            auto it = find(pair.begin(), pair.end(), this);
            if (it != pair.end()) {
                int index = it - pair.begin();
                index = (index == 0) ? 1 : 0; //index is now of victim
                Entity* target = pair[index];
                if (target == caster || pair[0]->name == pair[1]->name || target->name == caster->name || target->health == INF) {
                    break;
                }

                
                target->onHit(caster, damage);
                //make sure this happens once

                destroy = true;
                die();
                break;
            }
        }

        if (frameCount >= frameLife || hasWallCollision || destroy) {
            destroy = true;
        }
        else {
            xVel = cos(angle) * speed;
            yVel = -sin(angle) * speed;
        }
    }

    else { //destroy
        health = 0;
        die();
    }

    frameCount++;
    return 0;
}
int Wizard::update() {
    Entity::update();
    Entity::behave();
    return 0;
}
int Tank::update() {
    Entity::update();
    Entity::behave();
    return 0;
}

//CLONE OVERRIDE (for when clone needs to call default constructor)
Entity* Plush::clone() const {
    return new Plush( type);
}

Entity* Fish::clone() const {
    return new Fish();
}

Entity* Statue::clone() const {
    return new Statue();
}

//onHit
int Horse::onHit(Entity* source, int damage) {
    Entity::onHit(source, damage);
    target = source;
    return 0;
}

//die
int Player::die() {

    SDL_Quit();
    return 1;
}

int Tongue::die() {
    Entity::die();
    target = nullptr;
    if (unlockX >= 0 && unlockY >= 0 && unlockX < game->wallIndexes.size() && unlockY < game->wallIndexes.size() && game->wallIndexes[unlockY][unlockX] != -1) {
		GateWall* gate = dynamic_cast<GateWall*>(game->wallObjects[game->wallIndexes[unlockY][unlockX]]);
        if (gate) {
            gate->open = true;
        }
    }
	return 0;
}

/*int Projectile::update() {
    updateSound();

    //if in contact with entity, give them the effect DamageEffect and kys
    if (!destroy) {
        //if (up) {
        //    yBottom -= 0.6;
        //}
        //else {
        //    yBottom += 0.6;
        //}
        //if (frameCount % 32 == 0) { //lower limit
        //    up = up ? false : true;
        //}

        for (vector<Entity*>& pair : game->collisions) {
            auto it = find(pair.begin(), pair.end(), this);
            if (it != pair.end()) {
                int index = it - pair.begin();
                index = (index == 0) ? 1 : 0; //index is of the fireballs 
                if (pair[index] == caster || pair[0]->name == pair[1]->name || pair[index]->name == caster->name || pair[index]->health == INF) {
                    break;
                }

                if (pair[index]->x >= 0) {
                    pair[index]->effects.push_back(new DamageEffect(caster, pair[index], damage));
                }
                //make sure this happens once

                destroy = true;
                break;
            }
        }

        if (frameCount >= frameLife || hasWallCollision || destroy) {
            destroy = true;
        }
        else {
            xVel = cos(angle) * speed;
            yVel = -sin(angle) * speed;
        }
    }

    else { //destroy
        //if (fireWall == nullptr) {
        //    collides = false;
        //    xVel = 0;
        //    yVel = 0;
        //    //before deleting self, change sprite to explosion
        //    SDL_FreeSurface(surface); //get rid of original image
        //    surface = explosionSheetSurface; //set to explosion
        //    srcWidth = 200;
        //    srcHeight = 180;

        //    yBottom = 0;
        //    entityHeight = entityHeight * 6;
        //    frameCount = 0;
        //    spriteColumnCount = 16;
        //    spriteColumn = 0;

        //    //spawn cylinder wall lol
        //    fireWall = new Cylinder(x, y, 0.0);
        //    fireWall->game = game;
        //    fireWall->collides = false;
        //    fireWall->radius = 2;
        //    fireWall->entityHeight = entityHeight*0.40;
        //    fireWall->radiusLimit = entityHeight * 1.5;
        //    fireWall->frameLife = fireWall->radiusLimit*0.2;

        //    game->entities.push_back(fireWall);
        //}

        //spriteColumn = (int)(frameCount / (double)(entityHeight/2) * (double)spriteColumnCount);
        //
        //if (spriteColumn > spriteColumnCount) {
        //    die();

        //    return 1;
        //}
        die();
        return 1;
    }
    frameCount++;
    return 0;
}*/
