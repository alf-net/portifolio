#pragma once
#ifndef GAME_H
#define GAME_H

#include <iostream>
#include <deque>
#include <vector>
#include <SDL.h>
#include <string>
#include "SDL_ttf.h"
#include <cstdint>
#include <memory>
#include <unordered_map>

using namespace std;

struct SDL_Renderer; // forward declaration

class Entity;
class Wall;
class Floor;
class Ceiling;
class Slice;
class Move;
struct Chunk;
struct DamageText;
class MapObj;

class Game {
public:
	//crap
	MapObj* mapFile = nullptr;

	//misc
	SDL_Color* keyColor = nullptr;
	SDL_Color* sourceColor = nullptr;
	SDL_Color* nullColor = nullptr;
	vector<bool>* inputs = nullptr;
	SDL_Window* window = nullptr;
	vector<vector<Entity*>> collisions = {};
	vector<Move*> moveBuffer = {};

	using ChunkKey = std::int64_t;

	std::unordered_map<ChunkKey, std::unique_ptr<Chunk>> storedChunks = {};
	std::deque<std::deque<Chunk*>> loadedChunks = {};

	//vector<Chunk*> storedChunks = {};
	//vector<Chunk*> loadedChunks = {};
	int chunkSize = 64 * 8;
#ifdef __EMSCRIPTEN__
	// The browser only needs nearby chunks for the 216px raycast view. Keeping
	// the native radius of 8 would eagerly allocate a 17x17 chunk grid.
	double simulationRadius = 3;
#else
	double simulationRadius = 8;
#endif

	int storedChunkOffsetX = 0;
	int storedChunkOffsetY = 0;
	int loadedChunkOffsetX = 0;
	int loadedChunkOffsetY = 0;

	TTF_Font* textFont = TTF_OpenFont("assets/fonts/PIXEARG_.TTF", 128);
	TTF_Font* damageFont = TTF_OpenFont("assets/fonts/upheavtt.ttf", 64);
	vector <DamageText*> damageTexts = {};

	SDL_Renderer* renderer = nullptr;

	//STRINGS
	//std::string wallSheetPath;
	//std::string floorSheetPath;
	//std::string ceilingSheetPath;

	//DECLARE SURFACES/TEXTURES
	SDL_Surface* backgroundSurface = nullptr;
	SDL_Surface* wallSurface = nullptr;
	SDL_Surface* floorSurface = nullptr;
	SDL_Surface* ceilingSurface = nullptr;
	SDL_Surface* UISurface = nullptr;

	SDL_Texture* backgroundTexture = nullptr;
	SDL_Texture* wallTexture = nullptr;

	SDL_Texture* backgroundLayerTexture = nullptr;
	SDL_Texture* floorLayerTexture = nullptr;
	SDL_Texture* ceilingLayerTexture = nullptr;
	SDL_Texture* wallLayerTexture = nullptr;
	SDL_Texture* entityLayerTexture = nullptr;

	//GRAPHICS VARIABLES
	SDL_Color pixelColor = {};
	Uint8* pPixel = nullptr;
	Uint32 pixelData = 0;
	Uint8 wallBPP = 0;
	Uint8 floorBPP = 0;
	Uint8 ceilingBPP = 0;
	vector<Uint32> pixels = {};
	int start = 0;

	//map data
	std::vector<std::vector<int>> wallIndexes = {}; //2d list of wall object indexes
	std::vector<std::vector<int>> floorIndexes = {};
	std::vector<std::vector<int>> ceilingIndexes = {};
	std::vector<Wall*> wallObjects = {};
	std::vector<Floor*> floorObjects = {};
	std::vector<Ceiling*> ceilingObjects = {};

	Floor* floorPtr = nullptr;
	Ceiling* ceilingPtr = nullptr;
	Wall* ptrToAdd = nullptr;


	std::vector<std::vector<Slice*>> sliceBuffer = {};
	std::vector<std::vector<Slice*>> undergroundSliceBuffer = {};
	std::vector<std::vector<int>> floors = {};
	std::vector<std::vector<int>> ceilings = {};
	//std::vector<Entity*> entities = {};

	//RAYCASTING VARIABLES
	int aCounter = 0;
	int frame = 0;
	bool skipRay = false;
	double eTheta = 0;
	double  pa = 0;
	double px = 0;
	double py = 0;
	int spriteColumn = 0;
	bool SHADE, facingUp, facingLeft;
	double eps = 0;
	int mapWidth = 0;
	int mapHeight = 0;
	int sliceHeight;
	double finalDist = 0; 
	double hDist = 0; 
	double vDist = 0; 
	double cameraZ = 0; 
	double playerHeadZ = 0; 
	double cameraZOffset = 0; 
	double cameraShake = 0;
	double friction = 0;
	int verticalRayY = 0;
	int verticalRayX = 0; 
	int horizontalRayX = 0; 
	int horizontalRayY = 0;
	int sliceIndex = 0;
	int shade = 0;
	SDL_Rect srcRect = {0, 0, 0, 0};
	SDL_Rect dstRect = {0, 0, 0, 0};
	int drawWallsCounter = 0;
	SDL_Rect screenRect = { 0, 0, 0, 0 };
	int entityLimit = 0;
	string codeText = "";
	double shadeFactor = 0.1;
	Entity* player = nullptr;
	static constexpr int MAX_CHANNELS = 128;
	std::vector<Entity*> channelOwners;



	//dictionary-like
	vector<string> codeKeys;
	vector<int> indexValues;

	//floor stuff
	double floorDist, floorAngle, floorX, floorY, leftVecX, leftVecY, rightVecX, rightVecY = 0;
	double hdx, hdy, hrx, hry, ra, vdx, vdy, vrx, vry, dx, dy, rx, ry, vShift, hShift, wallDist = 0;
	int hmx, hmy, vmx, vmy, my, mx = 0;
	int spriteWidth, spriteHeight, ceilingHeight = 0;
	int repeatCodeH, repeatCodeV, repeatCode; //for use in setray
	int rayStartX, rayStartY, initHitHX, initHitHY, initHitVX, initHitVY;
	bool doubleBreak, ceilingVisible, horizontalUsesY, verticalUsesX, horizontal = false;

	vector<vector<int>> surroundingTiles;
	double nearestX, nearestY, nearestDist;

	Game(SDL_Renderer* renderer);

	void loadMap(MapObj* mapFile, Entity* player);
	void loadWalls(MapObj* mapFile);
	void loadFloors(MapObj* mapFile);
	void loadCeilings(MapObj* mapFile);
	void loadEntities(MapObj* mapFile);
	vector<vector<int>> getSurroundingTiles(Entity* e);
	bool hasWallCollision(Entity* e);
	void updateEntities();
	void updateWalls();
	void updateEffects();
	void drawDamageText(SDL_Renderer* renderer, SDL_Texture* UITexture);
	void applyEntityVelocity();
	void drawBackground(SDL_Renderer* renderer);
	void drawFloor(SDL_Renderer* renderer);
	void drawCeiling(SDL_Renderer* renderer);
	void drawWalls(SDL_Renderer* renderer);
	void drawEntities(SDL_Renderer* renderer, Chunk* chunk);
	void drawSliceOnPixels(Slice* slice);
	void sortSlices(int i);
	int getFreeChannel();
	void getCollisions();
	void removeEntity(Entity* e, vector<Entity*>* entities);
	double getEntityDist(Entity* e1, Entity* e2);
	double getDist(double x1, double y1, double x2, double y2);
	int manageChunks();
	void addEntity(Entity* e, Chunk* chunk = nullptr);
	Chunk* getChunkAt(int x, int y);
	void initializeChunks();
	void initializeGame(string mapStr, SDL_Renderer* renderer, SDL_Window* window);
	Wall* hasWallAt(int x, int y);
	Chunk* findChunk(int chunkX, int chunkY);
	Chunk* getOrCreateChunk(int chunkX, int chunkY);
	int getBiomeIndex(int x, int y, int k);
	void updateTexture(Wall* wall);
};

#endif
