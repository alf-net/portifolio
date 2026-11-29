#pragma once
#include <SDL.h>
#include "Wall.h"
#include "Floor.h"
#include "Ceiling.h"
#include "Entity.h"
#include <map>
#include <string>
#include <vector>
#include "Biome.h"
using namespace std;

class Wall;
class Floor;
class Ceiling;
class Entity;
struct Biome;

struct MapObj {
	int startX = 0;
	int startY = 0;
	double startAngle = 0;
	string folderPath = "";
	string wallPath = "";
	string floorPath = "";
	string ceilingPath = "";
	string entityPath = "";
	SDL_Surface* wallLayoutSurface = nullptr;
	SDL_Surface* floorLayoutSurface = nullptr;
	SDL_Surface* ceilingLayoutSurface = nullptr;
	SDL_Surface* entityLayoutSurface = nullptr;
	map<SDL_Color*, Wall*> wallDict;
	map<SDL_Color*, Floor*> floorDict;
	map<SDL_Color*, Ceiling*> ceilingDict;
	map < SDL_Color*, Entity*> entityDict;
	vector<vector<int>> mapIndexes;
	bool ceilingVisible = false;
	double ceilingHeight = 0;
	string bgSurfacePath = "sunset.bmp";
	double shadeFactor = 1.0;
	vector<Biome*> biomes = {new Biome()};
	int mapTileWidth = 0;
	int mapTileHeight = 0;
	//vector<vector<int>> floorIndexes;

	vector<Wall*> wallObjects;
	vector<Floor*> floorObjects;
	vector<Ceiling*> ceilingObjects;
	vector<Entity*> entityObjects;
};

bool compareSDLColors(SDL_Color* c1, SDL_Color* c2);

map<string, MapObj*> InitializeMapObjects();

static std::vector<Biome*> initializeBiomes();