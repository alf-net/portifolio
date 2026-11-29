#include <vector>
#include <iostream>
#include "Floor.h"
#include <algorithm>
#include "Game.h"
#include "Entity.h"

using namespace std;

class Player;
class Game;
class Entity;

inline Floor::Floor() {
	i = 0;
	j = 0;
	name = "Floor";
	num = 4;
	height = 0;
	left = 0;
	right = 0;
	dx = 0;
	dy = 0;
	unique = false;
	//cout << num << endl;
}

int Floor::update() {
	return 0;
}

Floor* Floor::clone() const
{
	return nullptr;
}

//TESTFloor
TestFloor::TestFloor() {
	name = "TestFloor";
	SDL_FreeSurface(surface);
	surface = SDL_LoadBMP("assets/textures/redwhitechecker.bmp");
	height = -256;
}

//BRICKFloor
BrickFloor::BrickFloor() {
	name = "BrickFloor";
	SDL_FreeSurface(surface);
	surface = SDL_LoadBMP("assets/textures/bricks.bmp");
	height = 0;
}

CeramicFloor::CeramicFloor() {
	name = "CeramicFloor";
	SDL_FreeSurface(surface);
	surface = SDL_LoadBMP("assets/textures/bricks.bmp");
	height = 0;
}

GrassFloor::GrassFloor() {
	name = "GrassFloor";
	SDL_FreeSurface(surface);
	surface = SDL_LoadBMP("assets/textures/grass.bmp");
	height = 0;
}

StoneFloor::StoneFloor() {
	name = "StoneFloor";
	SDL_FreeSurface(surface);
	surface = SDL_LoadBMP("assets/textures/walkstone.bmp");
	height = 0;
}

CityFloor::CityFloor() {
	name = "CityFloor";
	SDL_FreeSurface(surface);
	surface = SDL_LoadBMP("assets/textures/bricks.bmp");
	height = 0;
}

SkyFloor::SkyFloor() {
	name = "SkyFloor";
	SDL_FreeSurface(surface);
	surface = SDL_LoadBMP("assets/textures/pink.bmp");
	height = 100;
}
