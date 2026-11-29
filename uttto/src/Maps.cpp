#pragma once
#include <SDL.h>
#include "Wall.h"
#include "Floor.h"
#include "Maps.h"
#include <string>
#include <vector>
#include <map>
#include "Chunk.h"
#include "Biome.h"
#include "Game.h"
using namespace std;

static bool operator<(SDL_Color& color1, SDL_Color& color2) {
	if (color1.a < color2.a) {
		return true;
	}
}

bool compareSDLColors(SDL_Color* c1, SDL_Color* c2) {
	if (c1 == nullptr || c2 == nullptr) { return false; }
	if ((c1->r == c2->r) && (c1->g == c2->g) && (c1->b == c2->b)) {
		return true;
	}
	return false;
}

map<string, MapObj*> InitializeMapObjects() {
	cout << "initializing map objects..." << endl;
	map<string, MapObj*> m;

	//DEFINE COLORS
	SDL_Color* nullColor = new SDL_Color{ 0, 0, 0, 0 };
	SDL_Color* red = new SDL_Color{ 255, 0, 0, 255 };
	SDL_Color* green = new SDL_Color{ 0, 255, 0, 255 };
	SDL_Color* blue = new SDL_Color{ 0, 0, 255, 255 };
	SDL_Color* purple = new SDL_Color{ 0, 0, 100, 255 };
	SDL_Color* yellow = new SDL_Color{ 255, 255, 0, 255 };
	SDL_Color* orange = new SDL_Color{ 255, 160, 0, 255 };
	SDL_Color* cyan = new SDL_Color{ 100, 255, 255 };

	//DEFINE WALLS
	TestWall* testWall = new TestWall();
	BrickWall* brickWall = new BrickWall();
	MossyWall* mossyWall = new MossyWall();
	GateWall* gateWall = new GateWall();
	FenceWall* fenceWall = new FenceWall();
	BuildingWall* building0 = new BuildingWall();
	BuildingWall* building1 = new BuildingWall(1);
	BuildingWall* building2 = new BuildingWall(2);
	BuildingWall* building3 = new BuildingWall(3);
	SkyWall* skyWall = new SkyWall();
	//AnimatedWall* animatedWall = new AnimatedWall;

	//DEFINE FLOORS
	TestFloor* testFloor = new TestFloor();
	BrickFloor* brickFloor = new BrickFloor();
	CeramicFloor* ceramicFloor = new CeramicFloor();
	GrassFloor* grassFloor = new GrassFloor();
	StoneFloor* stoneFloor = new StoneFloor();
	CityFloor* cityFloor = new CityFloor();
	SkyFloor* skyFloor = new SkyFloor();
	//AnimatedFloor* animatedFloor = new AnimatedFloor();

	//DEFINE CEILING
	//Ceiling* testCeiling = new TestCeiling();
	//Ceiling* ceramicCeiling = new CeramicCeiling();

	//DEFINE ENTITIES
	Barrel* barrel = new Barrel();
	Pillar* pillar = new Pillar();
	Statue* statue = new Statue();
	Fish* fish = new Fish();
	Tree* tree0 = new Tree();
	Tree* tree1 = new Tree( 1);
	Plush* bluePlush = new Plush();
	Plush* redPlush = new Plush( 1);
	Plush* greenPlush = new Plush( 2);
	Machine* machine = new Machine();
	Tongue* tongue = new Tongue();
	Arcade* arcade = new Arcade();
	StopSign* stopSign = new StopSign();
	Horse* horse = new Horse();

	/*
	//for each map, create a map object:
	// define its imgPath
	// define its walldict

	//testMap
	MapObj* testMap = new MapObj();
	testMap->folderPath = "testMap";
	testMap->bgSurfacePath = "sunset.bmp";
	testMap->ceilingVisible = true;
	testMap->ceilingHeight = 128;
	testMap->startX = 16; testMap->startY = 4;
	testMap->wallDict.insert({ red, testWall });
	testMap->wallDict.insert({ green, brickWall });
	testMap->wallDict.insert({ blue, mossyWall });

	testMap->floorDict.insert({ nullptr, ceramicFloor }); //firstfloor can be nullptr because no color key
	ceramicFloor->surface = SDL_LoadBMP("assets/textures/ceramic.bmp");

	//testMap->ceilingDict.insert({ nullptr, ceramicCeiling });

	testMap->entityDict.insert({ red, pillar });
	testMap->entityDict.insert({ yellow, statue });


	//FOREST MAP
	MapObj* forestMap = new MapObj();
	forestMap->folderPath = "forest";
	forestMap->startX = 32; forestMap->startY = 32;

	forestMap->wallDict.insert({ red, mossyWall });
	forestMap->wallDict.insert({ green, brickWall });

	forestMap->floorDict.insert({ nullptr, grassFloor });

	forestMap->entityDict.insert({ red, new Plush( 2)});
	forestMap->entityDict.insert({ green, tree0 });
	forestMap->entityDict.insert({ yellow, tree1 });
	forestMap->entityDict.insert({ blue, fish });
	forestMap->entityDict.insert({ purple, new Mountain(-200 * 64, 0, 0) });
	forestMap->entityDict.insert({ orange, arcade });

	//testMap2
	MapObj* testMap2 = new MapObj();
	testMap2->folderPath = "testMap2";
	testMap2->startX = 16; testMap2->startY = 15;

	testMap2->wallDict.insert({ red, mossyWall });
	testMap2->wallDict.insert({ green, brickWall });

	testMap2->floorDict.insert({ nullptr, grassFloor });

	testMap2->entityDict.insert({ red, redPlush });
	testMap2->entityDict.insert({ green, tree1 });
	testMap2->entityDict.insert({ blue, machine });
	testMap2->entityDict.insert({ purple, new Mountain(-200 * 64, 0, 0) });

	//arenaMap
	MapObj* arenaMap = new MapObj();
	arenaMap->folderPath = "arenaMap";
	arenaMap->bgSurfacePath = "skybox4.bmp";
	arenaMap->shadeFactor = 0.5;
	arenaMap->startX = 8; arenaMap->startY = 8;

	arenaMap->wallDict.insert({ red, mossyWall });
	arenaMap->wallDict.insert({ green, fenceWall });
	arenaMap->wallDict.insert({ yellow, gateWall });

	arenaMap->floorDict.insert({ nullptr, grassFloor });

	arenaMap->biomes[0]->name = "Arena Biome";
	arenaMap->biomes[0]->entities = { redPlush, greenPlush, fish, new Tree( 0), new Tree( 1)};

	Tongue* newTongue = new Tongue();
	newTongue->unlockX = 10; newTongue->unlockY = 4;

	arenaMap->entityDict.insert({ red, redPlush });
	arenaMap->entityDict.insert({ green, tree1 });
	arenaMap->entityDict.insert({ blue, tree0 });
	arenaMap->entityDict.insert({ yellow, newTongue });
	arenaMap->entityDict.insert({ orange, fish });
	arenaMap->entityDict.insert({ purple, new Mountain(-64*120, -64*120, 0) });

	//castleMap
	MapObj* castleMap = new MapObj();
	castleMap->folderPath = "castleMap";
	castleMap->ceilingVisible = true;
	castleMap->ceilingHeight = 128;
	castleMap->startX = 8; castleMap->startY = 8;

	castleMap->wallDict.insert({ red, mossyWall });
	castleMap->wallDict.insert({ green, gateWall });

	castleMap->floorDict.insert({ nullptr, grassFloor });
	castleMap->floorDict.insert({ red, stoneFloor });

	castleMap->entityDict.insert({ red, bluePlush });
	castleMap->entityDict.insert({ green, tree1 });
	castleMap->entityDict.insert({ blue, tree0 });
	castleMap->entityDict.insert({ purple, new Mountain(-200 * 64, 0, 0) });
	castleMap->entityDict.insert({ yellow, tongue });
	castleMap->entityDict.insert({ orange, pillar });

	//cityMap
	MapObj* cityMap = new MapObj();
	cityMap->folderPath = "cityMap";
	cityMap->startX = 26; cityMap->startY = 106;

	cityMap->wallDict.insert({ yellow, building0 });
	cityMap->wallDict.insert({ red, building1 });
	cityMap->wallDict.insert({ green, building2 });
	cityMap->wallDict.insert({ blue, building3 });
	cityMap->wallDict.insert({ orange, new BuildingWall(6) });

	cityMap->floorDict.insert({ nullptr, brickFloor });
	brickFloor->surface = SDL_LoadBMP("assets/textures/stone.bmp");
	cityMap->floorDict.insert({ red, stoneFloor });
	cityMap->floorDict.insert({ green, grassFloor });

	cityMap->entityDict.insert({ red, new Plush( 2)});
	cityMap->entityDict.insert({ green, tree1 });
	cityMap->entityDict.insert({ blue, new Horse()});
	cityMap->entityDict.insert({ purple, new Mountain(-200 * 64, 0, 0) });
	cityMap->entityDict.insert({ yellow, tongue });
	cityMap->entityDict.insert({ orange, new Fish()});
	cityMap->entityDict.insert({ cyan, new StopSign() });

	//skyMap
	MapObj* skyMap = new MapObj();
	skyMap->folderPath = "skyMap";
	skyMap->bgSurfacePath = "skybox9.bmp";
	skyMap->startX = 32; skyMap->startY = 8;

	//skyMap->wallDict.insert({ yellow, building0 });
	skyMap->wallDict.insert({ red, skyWall });
	//skyMap->wallDict.insert({ green, building2 });
	//skyMap->wallDict.insert({ blue, building3 });

	skyMap->floorDict.insert({ nullptr, skyFloor });
	skyMap->floorDict.insert({ red, stoneFloor });

	skyMap->entityDict.insert({ red, new Plush( 1)});
	skyMap->entityDict.insert({ green, new Plush( 2) });
	skyMap->entityDict.insert({ blue, new Xeno()});

	skyMap->biomes[0]->entities.push_back(tree1);
	skyMap->biomes[0]->entities.push_back(new Plush());

	//mazeMap
	MapObj* mazeMap = new MapObj();
	mazeMap->folderPath = "mazeMap";
	mazeMap->startX = 15; mazeMap->startY = 28;

	mazeMap->wallDict.insert({ red, new BrickWall()});

	mazeMap->floorDict.insert({ nullptr, new StoneFloor()});

	mazeMap->entityDict.insert({ red, new Plush( 2)});
	mazeMap->entityDict.insert({ green, new Tree( 0)});

	mazeMap->ceilingVisible = true;
	mazeMap->ceilingHeight = 64;

	//labMap
	MapObj* labMap = new MapObj();
	labMap->folderPath = "labMap";
	labMap->startX = 64; labMap->startY = 64;

	labMap->wallDict.insert({ red, new BuildingWall(5)});
	labMap->wallDict.insert({ blue, new BuildingWall(4) });

	labMap->floorDict.insert({ nullptr, new GrassFloor() });

	labMap->entityDict.insert({ red, new Tongue() });
	labMap->entityDict.insert({ green, new Tree( 0) });

	ShootProjectile* move = new ShootProjectile(labMap->entityDict.at(red));
	move->damage = 64;
	move->speed = 2;
	move->entityHeight = 32;
	move->yBottom = 32;
	labMap->entityDict.at(red)->moves.clear();
	labMap->entityDict.at(red)->moves.push_back(move);

	labMap->entityDict.at(red)->entityHeight = 64 * 6;
	labMap->entityDict.at(red)->radius = 64 * 2;
	labMap->entityDict.at(red)->speed = 0.3;
	labMap->entityDict.at(red)->health = 10800;
	labMap->entityDict.at(red)->yBottom = 128;

	//labMap
	MapObj* gauntletMap = new MapObj();
	gauntletMap->folderPath = "gauntletMap";
	gauntletMap->ceilingVisible = true;
	gauntletMap->ceilingHeight = 64;
	gauntletMap->startX = 2; gauntletMap->startY = 31;

	gauntletMap->wallDict.insert({ red, new BrickWall()});
	gauntletMap->wallDict.insert({ green, new FenceWall()});

	gauntletMap->floorDict.insert({ nullptr, new GrassFloor() });

	gauntletMap->entityDict.insert({ red, new Ninja() });
	gauntletMap->entityDict.insert({ green, new Wizard() });
	gauntletMap->entityDict.insert({ yellow, new Plush()});
	gauntletMap->entityDict.insert({ blue, new Xeno() });

	Tongue* bigTongue = new Tongue();
	//bigTongue->entityHeight = 64 * 6;
	//bigTongue->radius = 32;
	//bigTongue->speed = 0.3;
	//bigTongue->yBottom = 128;
	//bigTongue->health = 800;

	//bigTongue->moves[0]->damage = 64;

	//ShootProjectile* move = new ShootProjectile(bigTongue);
	//move->damage = 64;
	//move->speed = 2;
	//move->entityHeight = 32;
	//move->yBottom = 32;
	//bigTongue->moves.clear();
	//bigTongue->moves.push_back(move);

	gauntletMap->entityDict.insert({ orange, bigTongue });

	BrickCeiling* skyCeiling = new BrickCeiling();
	skyCeiling->surface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/textures/pink.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
	gauntletMap->ceilingDict.insert({ nullptr, skyCeiling });

	BrickCeiling* brickCeiling = new BrickCeiling();
	brickCeiling->surface = SDL_ConvertSurfaceFormat(brickCeiling->surface, SDL_PIXELFORMAT_RGBA8888, 0);
	gauntletMap->ceilingDict.insert({ red, brickCeiling});

	//winter map
	MapObj* winterMap = new MapObj();
	winterMap->folderPath = "winterMap";
	winterMap->bgSurfacePath = "skybox3.bmp";
	winterMap->startX = 8; winterMap->startY = 8;

	winterMap->wallDict.insert({ red, new BrickWall() });
	winterMap->wallDict.insert({ green, new FenceWall() });

	GrassFloor* snowFloor = new GrassFloor();
	snowFloor->surface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/textures/snow.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
	winterMap->floorDict.insert({ nullptr, snowFloor });

	winterMap->entityDict.insert({ red, new Penguin() });
	winterMap->entityDict.insert({ yellow, new Chicken() });
	Tree* christmasTree = new Tree( 0);
	christmasTree->surface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/christmasTree.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
	christmasTree->srcWidth = christmasTree->surface->w;
	christmasTree->srcHeight = christmasTree->surface->h;

	winterMap->entityDict.insert({ green, christmasTree });
	winterMap->entityDict.insert({ blue, new Tank()});

	winterMap->biomes[0]->entities.push_back(christmasTree);
	winterMap->biomes[0]->entities.push_back(new Penguin());
	*/

	MapObj* overworldMap = new MapObj();
	overworldMap->folderPath = "overworldMap";
	overworldMap->bgSurfacePath = "skybox5.bmp";
	overworldMap->startX = 0; overworldMap->startY = 0;

	Wall* wall1 = new TestWall();
	wall1->height = 64 + 32;
	FloatingWall* floatingWall= new FloatingWall();
	floatingWall->height = 32;
	floatingWall->yBottom = 64;

	floatingWall->collides = false;

	BrickCeiling* testCeiling = new BrickCeiling();
	testCeiling->surface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/textures/redwhitechecker.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
	testCeiling->height = 64 + 32;

	overworldMap->wallObjects = { wall1, floatingWall };
	overworldMap->ceilingObjects = { testCeiling };

	overworldMap->floorDict.insert({ nullptr, grassFloor }); //firstfloor can be nullptr because no color key

	overworldMap->biomes = initializeBiomes();

	cout << SDL_GetError() << endl;

	m.insert({ "overworldMap", overworldMap });

	//m.insert({ "testMap", testMap });
	//m.insert({ "forest", forestMap});
	//m.insert({ "testMap2", testMap2 });
	//m.insert({ "arenaMap", arenaMap });
	//m.insert({ "castleMap", castleMap });
	//m.insert({"cityMap", cityMap});
	//m.insert({ "skyMap", skyMap });
	//m.insert({ "mazeMap", mazeMap });
	//m.insert({ "labMap", labMap });
	//m.insert({ "gauntletMap", gauntletMap });
	//m.insert({ "winterMap", winterMap });

	cout << m.size() << " mapObjects initialized" << endl;

	return m;
};

static std::vector<Biome*> initializeBiomes() {
	Biome* defaultBiome = new Biome();
	defaultBiome->name = "Overworld Biome";
	defaultBiome->bgSurface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/skyboxes/skybox5.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
	defaultBiome->shadeFactor = 0.75;
	defaultBiome->entities = { new Plush( 1), new Fish(), new Tree( 0), new Tree( 1) };
	defaultBiome->floorSurface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/textures/grass.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);

	Biome* desertBiome = new Biome();
	desertBiome->name = "Desert Biome";
	desertBiome->bgSurface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/skyboxes/skybox.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
	desertBiome->shadeFactor = 0.25;
	Tree* cactus = new Tree( 0);
	cactus->surface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/cactus.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
	cactus->srcWidth = cactus->surface->w;
	cactus->srcHeight = cactus->surface->h;
	cactus->entityHeight = 64 + rand() % 32;
	desertBiome->entities = { new Plush( 2), new Tongue(), cactus, cactus, cactus, new Tree( 1) };
	desertBiome->floorSurface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/textures/sand.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);

	//WATER BIOME
	Biome* waterBiome = new Biome();
	waterBiome->bgSurface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/skyboxes/skybox2.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
	waterBiome->shadeFactor = 0.05;
	waterBiome->name = "Water Biome";
	waterBiome->entities = { new Fish() };
	waterBiome->floorSurface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/textures/water.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);

	//Volcano Biome
	Biome* volcanoBiome = new Biome();
	volcanoBiome->bgSurface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/skyboxes/skybox5.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
	volcanoBiome->shadeFactor = 0.1;
	volcanoBiome->name = "Volcano Biome";
	volcanoBiome->entities = { new Plush( 2) };
	volcanoBiome->floorSurface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/textures/fire1.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);

	//Metal Biome
	Biome* metalBiome = new Biome();
	metalBiome->bgSurface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/skyboxes/skybox6.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
	metalBiome->shadeFactor = 0.5;
	metalBiome->name = "Metal Biome";
	metalBiome->entities = { new Machine(), new Tank(), new Xeno()};
	metalBiome->floorSurface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/textures/metal.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);

	for (int i = 0; i < 4; i++) {
		Biome* newBiome = new Biome();
		for (int j = 0; j < 4; j++) {
			newBiome->entities.push_back(new Plush(rand() % 3));
		}
	}

	vector<Biome*> biomes = { defaultBiome, desertBiome, waterBiome, volcanoBiome, metalBiome };
	return biomes;
}
