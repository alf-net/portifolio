#pragma once
#ifndef BIOME_H
#define BIOME_H

#include <string>
#include <vector>
#include "SDL.h"

class Game;
class Entity;

struct Biome {
	Game* game = nullptr;
	std::string name = "Biome";
	double intensity = 1.0;
	double difficulty = 1.0;
	SDL_Surface* floorSurface = nullptr;
	std::vector<Entity*> entities = {};
	double shadeFactor = 0;
	SDL_Surface* bgSurface = nullptr;

};


#endif