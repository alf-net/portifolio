#include <vector>
#include <iostream>
#include "Ceiling.h"
#include <algorithm>
#include "Game.h"
#include "Entity.h"

using namespace std;

class Player;
class Game;
class Entity;

inline Ceiling::Ceiling() {
	i = 0;
	j = 0;
	name = "Ceiling";
	game = nullptr;
	num = 4;
	height = 0;
	left = 0;
	right = 0;
	dx = 0;
	dy = 0;
	unique = false;
	//cout << num << endl;
}

int Ceiling::update() {
	return 0;
}

Ceiling* Ceiling::clone() const
{
	return nullptr;
}

//TESTCEILING
TestCeiling::TestCeiling() {
	name = "TestCeiling";
	SDL_FreeSurface(surface);
	surface = SDL_LoadBMP("assets/textures/redwhitechecker.bmp");
	height = -128;
}

//BRICKCeiling
BrickCeiling::BrickCeiling() {
	name = "BrickCeiling";
	SDL_FreeSurface(surface);
	surface = SDL_LoadBMP("assets/textures/bricks.bmp");
	height = 64;
}

CeramicCeiling::CeramicCeiling() {
	name = "CeramicCeiling";
	SDL_FreeSurface(surface);
	surface = SDL_LoadBMP("assets/textures/ceramic.bmp");
	height = 128;
}

GrassCeiling::GrassCeiling() {
	name = "GrassCeiling";
	SDL_FreeSurface(surface);
	surface = SDL_LoadBMP("assets/textures/grass.bmp");
	height = 0;
}
