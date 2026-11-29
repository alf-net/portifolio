

#include <iostream>
#include <vector>
#include "Entity.h"
#include "Effects.h"
#include <random>
#include <cmath>
#include "Config.h"
#include "Game.h"
using namespace std;

class Entity;
class Game;

//no target

//overload with target
inline Effect::Effect() {
	frame = 0;
	name = "Base Effect";
	target = nullptr;
}

Effect::Effect(Entity* target)
{
	frame = 0;
	name = "Base Effect";
	this->target = target;
}

int Effect::update() {
	return 0;
}

Effect* Effect::clone() const
{
	return nullptr;
}

//EFFECTS BEGIN

//-------COSNTRUCTORS---------//
FreezeEffect::FreezeEffect(Entity* targetEntity) {
	name = "Freeze Effect";
	target = targetEntity;
}

//DamageEffect::DamageEffect(Entity* sourceEntity, Entity* targetEntity, int damage) {
//	name = "Damage Effect";
//	target = targetEntity;
//	source = sourceEntity;
//	this->damage = damage;
//}

//-------COSNTRUCTORS END---------//

//-------UPDATES---------//
int FreezeEffect::update() {

	return 0;
}

/*
int DamageEffect::update() {
	if (target == nullptr) { return 1; }
	
	target->onHit(source, damage);
	//if (target->health <= 0) {
	//	source->target = nullptr;
	//}
	target->flashCounter


	if (target == target->game->player && target->game->cameraShake < 16) {
		target->game->cameraShake += 10*(damage/12.0);
	}

	if (target != target->game->player) {

		double eTheta = (atan2(target->game->player->y - target->y, target->game->player->x - target->x)) - target->game->player->angle;// +M_PI;

		eTheta = fixAngle(eTheta);

		//skip entity if not in view
		//if (eTheta > M_PI * 1.5 - M_PI / 8 || eTheta < M_PI / 2 + M_PI / 8) {
		//	return 0;
		//}

		//spriteColumn = position of entity center (x position on screen)
		int xColumn = SCREENWIDTH * (1 - ((eTheta - (M_PI - HALFFOV)) / ((M_PI + HALFFOV) - (M_PI - HALFFOV)))); //what

		//insert damage text;
		cout << "Dealt " << damage << " damage to " << target->name << endl;
		target->game->dmgTextBox.push_back(
			make_pair(
				to_string(damage),
				make_pair(SDL_Rect{ xColumn, 256, 16, 16 }, 0)
			)
		);
	}

	Mix_Chunk* hurtSound;

	if (target != target->game->player) {
		hurtSound = Mix_LoadWAV("assets/audio/enemyHurt.wav");
	}
	else {
		hurtSound = Mix_LoadWAV("assets/audio/hurt.wav");
	}
	int channel = target->game->getFreeChannel();
	Mix_Volume(channel, 50);
	Mix_PlayChannel(channel, hurtSound, 0);
	//erase from vector | Credit: Chat gpt
	auto it = find(target->effects.begin(), target->effects.end(), this);
	if (it != target->effects.end()) {
		target->effects.erase(it);  // Remove from vector
		delete this;  // Free the memory
	}
	//ok thanks chat

	return 0;
}
*/
//-------UPDATES END---------//
