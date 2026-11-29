#include <vector>
#include <iostream>
#include "Game.h"
#include "Config.h"
#include "Entity.h"
#include "Wall.h"
#include "Slice.h"
#include <algorithm>
#include "Maps.h"
#include "math.h"
#include <string>
#include "SDL_ttf.h"
#include <cstdlib>
#include <ctime>
#include "Chunk.h"
#include <cstdint>
#include <memory>
#include <unordered_map>
#include <deque>
#include <cstdint>
#include <cmath>
#include <limits>

class Entity;
struct Chunk;

namespace {
    Game::ChunkKey MakeChunkKey(int chunkX, int chunkY) {
        return (static_cast<std::int64_t>(chunkX) << 32) |
            static_cast<std::uint32_t>(chunkY);
    }
}

//walls floor and ceiling CONSTRUCTOR
Game::Game(SDL_Renderer* renderer) {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    frame = 0;
    this->renderer = renderer;
    skipRay = false;
    player = nullptr;
    //entities.push_back(new Player(32, 32, 0, renderer));
    //floorIndexes = {};
    wallIndexes = {};
    //cielingIndexes = {};
    playerHeadZ = CAMERAZ;
    cameraZOffset = 0;
    cameraZ = playerHeadZ + cameraZOffset;
    cameraShake = 0;
    shadeFactor = 1;
    friction = 0.7;
    //dmgTextBox.push_back({ "ONE BILLION", {{0, SCREENHEIGHT/2, 256, 128}, 0} });

    eTheta = 0;
    spriteColumn = 0;

    wallSurface = SDL_LoadBMP("assets/textures/redwhitechecker.bmp");
    floorSurface = SDL_LoadBMP("assets/textures/redwhitechecker.bmp");
    ceilingSurface = SDL_LoadBMP("assets/textures/redwhitechecker.bmp");
    UISurface = SDL_LoadBMP("assets/ui.bmp");

    sliceHeight = 0;
    finalDist = 0; hDist = 0; vDist = 0;
    verticalRayY = 0; verticalRayX = 0; horizontalRayX = 0; horizontalRayY = 0; sliceIndex = 0; shade = 0;
    srcRect = { 1, 1, 1, 1 };
    dstRect = { 1, 1, 1, 1 };
    screenRect = { 0, 0, SCREENWIDTH, SCREENHEIGHT };
    SHADE = true;

    // slice buffer initialization
    sliceBuffer = {};
    undergroundSliceBuffer = {};
    for (int i = 0; i < SCREENWIDTH; i++) {
        sliceBuffer.push_back({});
        undergroundSliceBuffer.push_back({});
    }

    drawWallsCounter = 0;
    floorDist = 0; floorAngle = 0;
    floorX = 0; floorY = 0;
    leftVecX = 0; leftVecY = 0;
    rightVecX = 0; rightVecY = 0;
    hdx = 0; hdy = 0; vdx = 0; vdy = 0; hrx = 0; hry = 0; vrx = 0; vry = 0; ra = 0;
    hmx = 0; hmy = 0; vmx = 0; vmy = 0;
    spriteWidth = 0;
    spriteHeight = 0;
    horizontalUsesY = false;
    verticalUsesX = false;

    pixelColor = SDL_Color();
    pPixel = nullptr;
    pixelData = Uint32();
    for (int i = 0; i < SCREENHEIGHT * SCREENWIDTH; i++) {
        pixels.push_back(0);
        pixels.push_back(0);
        pixels.push_back(0);
    }
    start = 0;

    wallBPP = wallSurface->format->BytesPerPixel;
    floorBPP = floorSurface->format->BytesPerPixel;
    ceilingBPP = ceilingSurface->format->BytesPerPixel;

    //floorLayer includes ceiling
    backgroundLayerTexture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREENWIDTH, SCREENHEIGHT);
    floorLayerTexture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREENWIDTH, SCREENHEIGHT);
    wallLayerTexture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREENWIDTH, SCREENHEIGHT);
    entityLayerTexture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, SCREENWIDTH, SCREENHEIGHT);
    //wallTexture = SDL_CreateTextureFromSurface(renderer, wallSurface);

    surroundingTiles.clear();
    nearestX = 0;
    nearestY = 0;
    nearestDist = 0;

    SDL_SetTextureBlendMode(floorLayerTexture, SDL_BLENDMODE_BLEND);
    SDL_SetTextureBlendMode(wallLayerTexture, SDL_BLENDMODE_BLEND);
    SDL_SetTextureBlendMode(entityLayerTexture, SDL_BLENDMODE_BLEND);
	return;
};

struct DamageText {
    string text = "";
    SDL_Rect rect = {0, 0, 0, 0};
    int frameCounter = 0;
    Entity* entity = nullptr;
};

void Game::loadMap(MapObj* mapFile, Entity* player) {
	cout << "loading map: " << mapFile->folderPath << endl;

    this->mapFile = mapFile;
    //get the right folder paths and load layout surfaces
    mapFile->wallPath = "assets/maps/" + mapFile->folderPath + "/walls.bmp";
    mapFile->floorPath = "assets/maps/" + mapFile->folderPath + "/floor.bmp";
    mapFile->ceilingPath = "assets/maps/" + mapFile->folderPath + "/ceiling.bmp";
    mapFile->entityPath = "assets/maps/" + mapFile->folderPath + "/entities.bmp";

    mapFile->wallLayoutSurface = SDL_LoadBMP(mapFile->wallPath.c_str());
    mapFile->floorLayoutSurface = SDL_LoadBMP(mapFile->floorPath.c_str());
    mapFile->ceilingLayoutSurface = SDL_LoadBMP(mapFile->ceilingPath.c_str());
    mapFile->entityLayoutSurface = SDL_LoadBMP(mapFile->entityPath.c_str());

    backgroundSurface = SDL_ConvertSurfaceFormat(SDL_LoadBMP(("assets/skyboxes/" + mapFile->bgSurfacePath).c_str()), SDL_PIXELFORMAT_RGBA8888, 0);
    backgroundTexture = SDL_CreateTextureFromSurface(renderer, backgroundSurface);

    cout << SDL_GetError() << endl;

    mapWidth = mapFile->wallLayoutSurface->w;
    mapHeight = mapFile->wallLayoutSurface->h;

    nullColor = new SDL_Color({ 0, 0, 0, 0 });
    keyColor = new SDL_Color({ 0, 0, 0 });
    sourceColor = new SDL_Color({ pixelColor.r, pixelColor.g, pixelColor.b, 255 });

    this->ceilingVisible = mapFile->ceilingVisible;
    this->ceilingHeight = mapFile->ceilingHeight;

    wallIndexes = {};
    wallObjects = {};
    ceilingIndexes = {};
    ceilingObjects = {};

	shadeFactor = mapFile->shadeFactor;

    initializeChunks();

    loadWalls(mapFile);
    loadFloors(mapFile);
    loadCeilings(mapFile);
    loadEntities(mapFile);
    //after entities and walls are set, set each game pointer to self

    for (auto wall : wallObjects) {
        wall->game = this;
        wall->surface = SDL_ConvertSurfaceFormat(wall->surface, SDL_PIXELFORMAT_RGBA8888, 0);
    }

    for (auto ceiling : ceilingObjects) {
        ceiling->game = this;
        ceiling->surface = SDL_ConvertSurfaceFormat(ceiling->surface, SDL_PIXELFORMAT_RGBA8888, 0);
    }

    //for (auto e : entities) {
    //    e->game = this;
    //    e->surface = SDL_ConvertSurfaceFormat(e->surface, SDL_PIXELFORMAT_RGBA8888, 0);
    //}

    for (auto floor : floorObjects) {
        floor->game = this;
        floor->surface = SDL_ConvertSurfaceFormat(floor->surface, SDL_PIXELFORMAT_RGBA8888, 0);
    }

    collisions = {};

	//put game global entities into chunks and clear global entities list
    //for (Entity* e : entities) {
    //    addEntity(e);
    //}

    //entities.clear();
   //         for (int k = 0; k < chunkSize && i + k < mapHeight; k++) {
   //             vector<int> row;
   //             for (int l = 0; l < chunkSize && j + l < mapWidth; l++) {
   //                 row.push_back(wallIndexes[i + k][j + l]);
   //             }
   //             chunk.wallIndexes.push_back(row);
   //         }

   //         for (auto wall : wallObjects) {
   //             if (wall->i >= i && wall->i < i + chunkSize && wall->j >= j && wall->j < j + chunkSize) {
   //                 chunk.wallObjects.push_back(wall);
   //             }
			//}

    //search all entities in game and associate with chunks

    cout << endl << "map loaded: " << mapFile->folderPath << endl;

}

void Game::loadWalls(MapObj* mapFile) {
    //wallObjects.clear();
    /*
    for (int i = 0; i < mapFile->wallLayoutSurface->h; ++i) {
        for (int j = 0; j < mapFile->wallLayoutSurface->w; ++j) {
            pPixel =
                static_cast<Uint8*>(mapFile->wallLayoutSurface->pixels) +
                i * mapFile->wallLayoutSurface->pitch +
                j * mapFile->wallLayoutSurface->format->BytesPerPixel;

            const Uint32 layoutPixel = *reinterpret_cast<Uint32*>(pPixel);

            SDL_GetRGB(
                layoutPixel,
                mapFile->wallLayoutSurface->format,
                &pixelColor.r,
                &pixelColor.g,
                &pixelColor.b);

            if (false && compareSDLColors(&pixelColor, nullColor)) {
                continue;
            }

            for (const auto& entry : mapFile->wallDict) {
                if (!compareSDLColors(entry.first, &pixelColor)) {
                    continue;
                }

                Wall* wallTemplate = entry.second;

                if (wallTemplate->unique) {
                    Wall* wall = wallTemplate->clone();
                    wall->i = i;
                    wall->j = j;
                    wall->chunk = nullptr;
                    wallObjects.push_back(wall);
                }
                else {
                    auto existingWall = std::find(
                        wallObjects.begin(),
                        wallObjects.end(),
                        wallTemplate);

                    if (existingWall == wallObjects.end()) {
                        wallTemplate->i = i;
                        wallTemplate->j = j;
                        wallTemplate->chunk = nullptr;
                        wallObjects.push_back(wallTemplate);
                    }
                }

                break;
            }
        }
    }

    */

    for (auto& wall : mapFile->wallObjects) {
        wallObjects.push_back(wall);
    }

    cout << wallObjects.size() << " wallObjects loaded" << endl;
}

void Game::loadFloors(MapObj* mapFile) {
    floorObjects.clear();
    floorObjects.push_back(mapFile->floorDict.at(nullptr));

    for (int i = 0; i < mapFile->floorLayoutSurface->h; i++) {
        floorIndexes.push_back({});

        for (int j = 0; j < mapFile->floorLayoutSurface->w; j++) {
            floorIndexes[i].push_back(0);

            //get pixel color
            pPixel = (Uint8*)mapFile->floorLayoutSurface->pixels + i * mapFile->floorLayoutSurface->pitch + j * mapFile->floorLayoutSurface->format->BytesPerPixel; //src pixel
            pixelData = *(Uint32*)pPixel;
            SDL_GetRGB(pixelData, mapFile->floorLayoutSurface->format, &pixelColor.r, &pixelColor.g, &pixelColor.b);

            if (!compareSDLColors(&pixelColor, nullColor)) {
                for (map<SDL_Color*, Floor*>::iterator it = mapFile->floorDict.begin(); it != mapFile->floorDict.end(); it++) {

                    if (compareSDLColors(it->first, &pixelColor)) {

                        //if not in floorObjects, add it
                        if (find(floorObjects.begin(), floorObjects.end(), it->second) == floorObjects.end()) {
                            floorObjects.push_back(it->second);
                            
                        }

                        

                        floorIndexes[i][j] = find(floorObjects.begin(), floorObjects.end(), it->second) - floorObjects.begin();
                    }
                }
            }
        }
    }

    cout << floorObjects.size() << " floorObjects loaded" << endl;
}

void Game::loadCeilings(MapObj* mapFile) {

    /*
    ceilingObjects.clear();

    if (mapFile->ceilingDict.size() <= 0) {
        return;
    }

    if (mapFile->ceilingDict.find(nullptr) != mapFile->ceilingDict.end()) {
        ceilingObjects.push_back(mapFile->ceilingDict.at(nullptr));
    }

    for (int i = 0; i < mapFile->ceilingLayoutSurface->h; i++) {
        ceilingIndexes.push_back({});

        for (int j = 0; j < mapFile->ceilingLayoutSurface->w; j++) {
            ceilingIndexes[i].push_back(0);

            //get pixel color
            pPixel = (Uint8*)mapFile->ceilingLayoutSurface->pixels + i * mapFile->ceilingLayoutSurface->pitch + j * mapFile->ceilingLayoutSurface->format->BytesPerPixel; //src pixel
            pixelData = *(Uint32*)pPixel;
            SDL_GetRGB(pixelData, mapFile->ceilingLayoutSurface->format, &pixelColor.r, &pixelColor.g, &pixelColor.b);

            if (!compareSDLColors(&pixelColor, nullColor)) {
                for (map<SDL_Color*, Ceiling*>::iterator it = mapFile->ceilingDict.begin(); it != mapFile->ceilingDict.end(); it++) {

                    if (compareSDLColors(it->first, &pixelColor)) {

                        //if not in ceilingObjects, add it
                        if (find(ceilingObjects.begin(), ceilingObjects.end(), it->second) == ceilingObjects.end()) {
                            ceilingObjects.push_back(it->second);
                        }

                        ceilingIndexes[i][j] = find(ceilingObjects.begin(), ceilingObjects.end(), it->second) - ceilingObjects.begin();
                    }
                }
            }
        }
    }
    */

    for (auto& ceilingObject : mapFile->ceilingObjects) {
        this->ceilingObjects.push_back(ceilingObject);
    }
}

void Game::loadEntities(MapObj* mapFile) {

    for (int i = 0; i < mapFile->entityLayoutSurface->h; i++) {

        for (int j = 0; j < mapFile->entityLayoutSurface->w; j++) {

            //get pixel color
            pPixel = (Uint8*)mapFile->entityLayoutSurface->pixels + i * mapFile->entityLayoutSurface->pitch + j * mapFile->entityLayoutSurface->format->BytesPerPixel; //src pixel
            pixelData = *(Uint32*)pPixel;
            SDL_GetRGB(pixelData, mapFile->entityLayoutSurface->format, &pixelColor.r, &pixelColor.g, &pixelColor.b);

            if (!compareSDLColors(&pixelColor, nullColor)) {
                for (map<SDL_Color*, Entity*>::iterator it = mapFile->entityDict.begin(); it != mapFile->entityDict.end(); it++) {

                    if (compareSDLColors(it->first, &pixelColor)) {

                        //matching color and entity
                        Entity* entity = it->second->clone();
                        entity->game = this;
                        entity->y += i*64 + 32;
                        entity->x += j * 64 + 32;
                        addEntity(entity, nullptr); //later all entities will be moved to their chunks

                        for (Move* move : entity->moves) {
                            move->game = this;
                        }
                    }
                }
            }
        }
    }

    //ADD PLAYER
    player->x = mapFile->startX * 64 + 32;
    player->y = mapFile->startY * 64 + 32;
    player->angle = mapFile->startAngle;
    player->game = this;
    addEntity(player);

    this->player = player;

    //PORTAL
    /*
    int portalX;
    int portalY;

    do {
        portalX = rand() % mapWidth;
        portalY = rand() % mapHeight;
    } while (getChunkAt(portalX, portalY)->wallIndexes[portalY][portalX] != -1);

    Entity* portal = new Portal(portalY * 64 + 32, portalX * 64 + 32, mapFile->startAngle);
    addEntity(portal);
    */

    int count = 0;
	for (auto& row : loadedChunks) {
        for (Chunk* chunk : row) {
            for (Entity* e : chunk->entities) {
                count++;
            }
        }
    }
    cout << count << " entities loaded" << endl;
}

void Game::getCollisions() {

    //check if there are few enough entities
	vector<Entity*> boundedEntities = {};
    for (auto& row : loadedChunks) {
        for (Chunk* chunk : row) {
            for (Entity* e : chunk->entities) {
                if (e->collides) {
                    boundedEntities.push_back(e);
                }
            }
        }
    }

    //for (Entity* e : parentsEntities) {
    //    //check if entity center point is in bounds (very lazy and UNRELIABLE!!!!!!!!!!!!!1111111111111111)
    //    if (e->collides &&
    //        e->x >= bound.x && e->x < bound.x + bound.w &&
    //        e->y >= bound.y && e->y <= bound.y + bound.h) {
    //        boundedEntities.push_back(e);
    //    }
    //}


    //if (boundedEntities.size() <= 1) {
    //    return;
    //}

    //if (boundedEntities.size() > 2) {
    //    //if not few enough, do 4 recursive calls, splitting the bound into 4 equal rects
    //    SDL_Rect r1 = { bound.x, bound.y, bound.w / 2, bound.h / 2 };
    //    SDL_Rect r2 = { bound.x + bound.w / 2, bound.y, bound.w / 2, bound.h / 2 };
    //    SDL_Rect r3 = { bound.x, bound.y + bound.h / 2, bound.w / 2, bound.h / 2 };
    //    SDL_Rect r4 = { bound.x + bound.w / 2, bound.y + bound.h / 2, bound.w / 2, bound.h / 2 };

    //    getCollisions(boundedEntities, r1);
    //    getCollisions(boundedEntities, r2);
    //    getCollisions(boundedEntities, r3);
    //    getCollisions(boundedEntities, r4);

    //    return;
    //}


    //I ASSUME this will make it so the code below only runs if there are 2 entities bounded

    //check # of bounded entities
    //int entityCount = 0;
    

    vector<Entity*> entitiesCopy = boundedEntities;
    Entity* entityA;// = entitiesCopy[0];
    Entity* entityB;// = entitiesCopy[1];
    double magnitudeA, magnitudeB, magnitudeTotal;

    for (int i = 0; i < entitiesCopy.size(); i++) {
        entityA = entitiesCopy[i];
        for (int j = 0; j < entitiesCopy.size(); j++) {
            entityB = entitiesCopy[j];

            if (entityA == entityB || entityA == nullptr || entityB == nullptr) {
                continue;
            }

            finalDist = getEntityDist(entityA, entityB);
            if (finalDist < entityA->radius + entityB->radius) {
                //cout << "COLLISION!!!!!!!!!!!!!!!!" << endl;
                //add to collision list
                //collisions.push_back({ entityA, entityB });

                //wait what if we handle it right here
                eTheta = atan2(entityA->y - entityB->y, entityA->x - entityB->x);

                magnitudeTotal = ((entityA->radius + entityB->radius) - finalDist);
                magnitudeA = magnitudeTotal * (entityB->mass / (entityA->mass + entityB->mass));
                magnitudeB = magnitudeTotal * (entityA->mass / (entityB->mass + entityA->mass));

                //fix NAN error
                if (isnan(magnitudeA)) {
                    magnitudeA = magnitudeTotal;
                }
                if (isnan(magnitudeB)) {
                    magnitudeB = magnitudeTotal;
                }

                if (entityA->collides && entityB->collides) {
                    //ENTITY A
                    entityA->xVel += cos(eTheta) * magnitudeA/2;// * (entityB->mass/entityA->mass);
                    entityA->yVel += sin(eTheta) * magnitudeA/2;// * (entityB->mass / entityA->mass);

                    //ENTITY B
                    entityB->xVel += cos(eTheta + M_PI) * magnitudeB/2;// * (entityA->mass / entityB->mass);
                    entityB->yVel += sin(eTheta + M_PI) * magnitudeB/2;// * (entityA->mass / entityB->mass);

                    //insert to collisions
                    collisions.push_back({ entityA, entityB });
                }

                //for (int i = 0; i < entitiesCopy.size(); i++) {
                //    entityA = entitiesCopy[i];
                //    for (int j = 0; j < entitiesCopy.size(); j++) {
                //        entityB = entitiesCopy[j];
                //        //not this entity, and not entities that have been collided with by other entities (indicated by nullptr)
                //        if (entityA == entityB || entityA == nullptr || entityB == nullptr) {
                //            continue;
                //        }

                //        finalDist = sqrt(pow(entityA->y - entityB->y, 2) + pow(entityA->x - entityB->x, 2));
                //        if (finalDist < entityA->radius + entityB->radius) {
                //            //cout << "COLLISION!!!!!!!!!!!!!!!!" << endl;
                //            //add to collision list
                //            //collisions.push_back({ entityA, entityB });

                //            //wait what if we handle it right here
                //            eTheta = atan2(entityA->y - entityB->y, entityA->x - entityB->x);

                //            magnitudeTotal = ((entityA->radius + entityB->radius) - finalDist);
                //            magnitudeA = magnitudeTotal * (entityB->mass/(entityA->mass + entityB->mass));
                //            magnitudeB = magnitudeTotal * (entityA->mass / (entityB->mass + entityA->mass));

                //            //fix NAN error
                //            if (isnan(magnitudeA)) {
                //                magnitudeA = magnitudeTotal;
                //            }
                //            if (isnan(magnitudeB)) {
                //                magnitudeB = magnitudeTotal;
                //            }
                //            entityA->xVel += cos(eTheta) * magnitudeA;// * (entityB->mass/entityA->mass);
                //            entityA->yVel += sin(eTheta) * magnitudeA;// * (entityB->mass / entityA->mass);

                //            entityB->xVel += cos(eTheta + M_PI) * magnitudeB;// * (entityA->mass / entityB->mass);
                //            entityB->yVel += sin(eTheta + M_PI) * magnitudeB;// * (entityA->mass / entityB->mass);

                //            collisions.push_back({ entityA, entityB });

                //            //only one collision per entity
                //            entitiesCopy[i] = nullptr;
                //            entitiesCopy[j] = nullptr;
                //            //return;
                //        }
                //    }
            }
        }
    }
}

vector<vector<int>> Game::getSurroundingTiles(Entity* e) {
    surroundingTiles.clear();
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
                
                surroundingTiles.push_back({});
                surroundingTiles.back().push_back((e->x / 64) + j);
                surroundingTiles.back().push_back((e->y / 64) + i);
        }
    }
    return surroundingTiles;
}

void Game::drawBackground(SDL_Renderer* renderer) {
    SDL_SetRenderTarget(renderer, backgroundLayerTexture);
    pa = player->angle;
    //pa = 0: left of img on center of screen, pa = 2pi-1: right of img on center of screen
    //min x: 0, max x: surf.w-screenwidth
    srcRect = { 0, 0, (int)(backgroundSurface->w), backgroundSurface->h }; //{0, 0, (int)(backgroundSurface->w), backgroundSurface->h};
    dstRect = { (int)(-backgroundSurface->w + (backgroundSurface->w * (pa / THREESIXTY))), 0, backgroundSurface->w, SCREENHEIGHT };
    SDL_RenderCopy(renderer, backgroundLayerTexture, &srcRect, &dstRect);

    if (dstRect.x + dstRect.w < SCREENWIDTH) {
        dstRect.x += dstRect.w;
    }
    SDL_RenderCopy(renderer, backgroundTexture, &srcRect, &dstRect);

    if (dstRect.x > 0) {
        dstRect.x -= dstRect.w;
    }
    SDL_RenderCopy(renderer, backgroundTexture, &srcRect, &dstRect);

}

void Game::drawFloor(SDL_Renderer* renderer) {
    px = player->x;
    py = player->y;
    pa = player->angle;

    double altFloorDist;
    double altCameraZ; //height in relation to lowest floor, changes when detected floor is beneath 0

    //--------------[FLOOR CASTING START]---------------------//
    floorAngle = (M_PI / 2) - ((FOV) / (SCREENHEIGHT));
    for (int row = (SCREENHEIGHT / 2); row < SCREENHEIGHT; row++) { //middle to bottom //row = 241
        altCameraZ = cameraZ;

        //leftmost point
        //dx = cos(pa + (FOV / 2)) * (floorDist);// * ((pa + FOV / 2) < M_PI ? -1 : 1); //NOTE: may be reversed on top (facing up)
        //dy = -sin(pa + (FOV / 2)) * (floorDist); //NOTE: may need to flip
        //leftVecX = px + dx;
        //leftVecY = py + dy;

        ////rightmost point
        //dx = cos(pa - (FOV / 2)) * (floorDist);// * ((pa + FOV / 2) < M_PI/2 || (pa + FOV / 2) > M_PI*1.5 ? 1 : -1);
        //dy = -sin(pa - (FOV / 2)) * (floorDist);
        //rightVecX = px + dx;
        //rightVecY = py + dy;

        //dx = (rightVecX - leftVecX) / SCREENWIDTH;
        //dy = (rightVecY - leftVecY) / SCREENWIDTH;

        //floorX = leftVecX;
        //floorY = leftVecY;

        for (int col = 0; col < SCREENWIDTH; col++) {
			ra = pa + (FOV / 2) - (col * (FOV / SCREENWIDTH));
            double beta = abs(ra - pa);

            floorDist = (tan(floorAngle) * altCameraZ);
            altFloorDist = floorDist;

			double r = row - (SCREENHEIGHT / 2);
            double straightDist = altCameraZ * PLANEDIST / r;
			double d = straightDist / cos(beta);

			floorY = py - sin(ra) * d;
			floorX = px + cos(ra) * d;

            //get pixel start location
            start = (row)*SCREENWIDTH + col; //destination

            if (pixels[start] != 0) {
                continue;
            }

            //set floor texture
            //if ((int)floorY / 64 < 0 || (int)floorY / 64 >= mapHeight || (int)floorX / 64 < 0 || (int)floorX / 64 >= mapWidth) {
            //    floorPtr = (floorObjects[0]);
            //}
            //else {
            //    floorPtr = floorObjects[floorIndexes[(int)floorY / 64][(int)floorX / 64]];
            //}

            double difference = cameraZ - altCameraZ;
            if (difference < 0) { // ray end is above floor height
                //set atlCameraZ
            }

            Chunk* chunk = getChunkAt(floorX, floorY);

            if (chunk != nullptr) {
                floorSurface = chunk->biome->floorSurface;
            }
            else {
                continue;
                floorSurface = grassSurface;
            }

            floorBPP = floorSurface->format->BytesPerPixel;

            //get shade
            if (!SHADE) { shade = 255; }
            else shade = 255 * (altFloorDist/ (1000/shadeFactor));
            if (shade > 255) { shade = 255; }
            else if (shade < 0) { shade = 0; }

            //get floor pixel color
            pPixel = (Uint8*)floorSurface->pixels + abs((int)(floorY) % floorSurface->w) * floorSurface->pitch + abs((int)floorX % floorSurface->w) * floorBPP; //source
            pixelData = *(Uint32*)pPixel;
            SDL_GetRGB(pixelData, floorSurface->format, &pixelColor.r, &pixelColor.g, &pixelColor.b);

            if (!(pixelColor.r == 255 && pixelColor.g == 0 && pixelColor.b == 255)) {
                pixelColor.r *= (1 - (double)shade / 255);
                pixelColor.g *= (1 - (double)shade / 255);
                pixelColor.b *= (1 - (double)shade / 255);



                pixels[start] = (pixelColor.r << 24U) | (pixelColor.g << 16U) | (pixelColor.b << 8U) | 255;
            }

            //empty cieling
            //start = (row - (2 * (row - (SCREENHEIGHT / 2)))) * SCREENWIDTH + col;
            //pixels[start] = (pixelColor.r << 24U) | (pixelColor.g << 16U) | (pixelColor.b << 8U) | 255;

            //floorX += dx;
            //floorY += dy;
        }

        floorAngle -= (FOV) / (SCREENHEIGHT);
    }

    //SDL_SetRenderTarget(renderer, floorLayerTexture);
    //SDL_UpdateTexture(floorLayerTexture, NULL, pixels.data(), SCREENWIDTH * sizeof(Uint32));

    //--------------[FLOOR CASTING END]---------------------//
}

void Game::drawCeiling(SDL_Renderer* renderer) {
    //if (!ceilingVisible) {
    //    return;
    //}
	Chunk* chunk = nullptr;
    double ceilingAngle, ceilingDist, ceilingX, ceilingY;

    px = player->x;
    py = player->y;
    pa = player->angle;

    double altCameraZ = cameraZ; //height in relation to lowest floor, changes when detected floor is beneath 0

    //--------------[CEILING CASTING START]---------------------//
    ceilingAngle = (M_PI / 2) - ((FOV) / (SCREENHEIGHT));
    for (int row = (SCREENHEIGHT / 2); row < SCREENHEIGHT; row++) { //middle to bottom //row = 241
        altCameraZ = 64 + 32 - cameraZ;
        //ceilingDist = (tan(ceilingAngle) * altCameraZ);

        ////leftmost point
        //dx = cos(pa + (FOV / 2)) * (ceilingDist);// *((pa + FOV / 2) < M_PI ? -1 : 1); //NOTE: may be reversed on top (facing up)
        //dy = -sin(pa + (FOV / 2)) * (ceilingDist); //NOTE: may need to flip
        //leftVecX = px + dx;
        //leftVecY = py + dy;

        ////rightmost point
        //dx = cos(pa - (FOV / 2)) * (ceilingDist);// *((pa + FOV / 2) < M_PI / 2 || (pa + FOV / 2) > M_PI * 1.5 ? 1 : -1);
        //dy = -sin(pa - (FOV / 2)) * (ceilingDist);
        //rightVecX = px + dx;
        //rightVecY = py + dy;

        //dx = (rightVecX - leftVecX) / SCREENWIDTH;
        //dy = (rightVecY - leftVecY) / SCREENWIDTH;

        //ceilingX = leftVecX;
        //ceilingY = leftVecY;

        for (int col = 0; col < SCREENWIDTH; col++) {
            ra = pa + (FOV / 2) - (col * (FOV / SCREENWIDTH));
            double beta = abs(ra - pa);

            ceilingDist = (tan(ceilingAngle) * altCameraZ);

            double r = row - (SCREENHEIGHT / 2);
            double straightDist = altCameraZ * PLANEDIST / r;
            double d = straightDist / cos(beta);

            ceilingY = py - sin(ra) * d;
            ceilingX = px + cos(ra) * d;

            //get pixel start location
            start = (row - (2 * (row - (SCREENHEIGHT / 2)))) * SCREENWIDTH + col;

            if (pixels[start] != 0) {
                continue;
            }

            //set floor texture
			chunk = getChunkAt(ceilingX, ceilingY);
			if (chunk == nullptr) {
				continue;
				//move on to next pixel, no ceiling texture
			}
            else {
				//get ceiling texture from ceilingindexes of the chunk
                my = (ceilingY - chunk->border.y) / 64;
                mx = (ceilingX - chunk->border.x) / 64;

				int ceilingIndex = chunk->ceilingIndexes[my][mx];
                if (ceilingIndex > -1) {
                    ceilingPtr = ceilingObjects[ceilingIndex];
                    ceilingSurface = ceilingPtr->surface;
                    ceilingBPP = ceilingSurface->format->BytesPerPixel;

                    altCameraZ = abs(ceilingPtr->height) - cameraZ;
                    ceilingDist = (tan(ceilingAngle) * altCameraZ);
				}
				else {
					//tile has no ceiling texture, move on to next pixel
                    continue;
				}
            }

            //get shade
            if (!SHADE) { shade = 255; }
            else shade = 255 * (ceilingDist / (1000 / shadeFactor));
            if (shade > 255) { shade = 255; }
            else if (shade < 0) { shade = 0; }

            //get floor pixel color
            pPixel = (Uint8*)ceilingSurface->pixels + abs((int)(ceilingY) % ceilingSurface->h) * ceilingSurface->pitch + abs((int)ceilingX % ceilingSurface->w) * ceilingBPP; //source
            pixelData = *(Uint32*)pPixel;
            SDL_GetRGB(pixelData, ceilingSurface->format, &pixelColor.r, &pixelColor.g, &pixelColor.b);

            if (!(pixelColor.r == 255 && pixelColor.g == 0 && pixelColor.b == 255)) {
                pixelColor.r *= (1 - (double)shade / 255);
                pixelColor.g *= (1 - (double)shade / 255);
                pixelColor.b *= (1 - (double)shade / 255);

                pixels[start] = (pixelColor.r << 24U) | (pixelColor.g << 16U) | (pixelColor.b << 8U) | 255;
            }
        }

        ceilingAngle -= (FOV) / (SCREENHEIGHT);
    }

    //SDL_SetRenderTarget(renderer, floorLayerTexture);
    //SDL_UpdateTexture(floorLayerTexture, NULL, pixels.data(), SCREENWIDTH * sizeof(Uint32));

    //--------------[FLOOR CASTING END]---------------------//
}

//start = (row - (2 * (row - (SCREENHEIGHT / 2)))) * SCREENWIDTH + col; //destination

void Game::drawWalls(SDL_Renderer* renderer) {
    pa = player->angle;
    px = player->x;
    py = player->y;
    const auto positiveModulo = [](int value, int divisor) {
        const int remainder = value % divisor;
        return remainder < 0 ? remainder + divisor : remainder;
    };

    ra = pa + (FOV / 2.0); //initial ray
    verticalUsesX = false; horizontalUsesY = false;
    for (int i = 0; i < SCREENWIDTH; i++) {
        ra -= (double)FOV / SCREENWIDTH;
        ra = fixAngle(ra);
        drawWallsCounter = 0;
        facingUp = (ra < M_PI && ra > 0.0);
        facingLeft = (ra > M_PI / 2 && ra < M_PI * 1.5);

        //--HORIZONTAL SETUP--//
        if (facingUp) { //facing up
            hry = floor(py / 64) * 64 - 1;
            hShift = 1;
            hdy = -64;
            hdx = 64 / tan(ra);
        }
        else { // (ra > M_PI && ra > 0) //facing down
            hry = floor(py / 64) * 64 + 64;
            hShift = -1;
            hdy = +64;
            hdx = -64 / tan(ra);
        }
        hrx = px + (py - hry) / tan(ra);
        //--HORIZONTAL SETUP DONE--//

        //--VERTICAL SETUP--//
        if (facingLeft) { //facing left
            vrx = floor(px / 64) * 64 - 1;
            vShift = 1;
            vdx = -64;
            vdy = 64 * tan(ra);
        }
        else { //facing right (ra < M_PI/2 || ra > M_PI * 1.5)
            vrx = floor(px / 64) * 64 + 64;
            vShift = -1;
            vdx = +64;
            vdy = -64 * tan(ra);
        }
        vry = py + (px - vrx) * tan(ra);
        //--VERTICAL SETUP DONE--//

        if (pow(px - hrx, 2) + pow(py - hry, 2) < pow(px - vrx, 2) + pow(py - vry, 2)) {
            //h is closer, first do h, then v
            horizontal = true;
        }
        else {
            horizontal = false;
        }

        doubleBreak = false;
        int raySteps = 0;
        constexpr int maxRaySteps = 128;
        while (raySteps++ < maxRaySteps) { //increment current ray each loop
            if (sliceBuffer[i].size() >= 32) {
                break;
            }

            if (horizontal) {
                rx = hrx;
                ry = hry;// +(facingUp ? eps : -eps);//(-hShift * shiftOn);
            }
            else {
                rx = vrx;// +(facingLeft ? -eps : eps); //(-vShift * shiftOn);
                ry = vry;
            }

            // floor is required here: casting a negative fractional ray position
            // truncates toward zero and selects the chunk on the wrong side.
            const int worldX = (int)floor(rx);
            const int worldY = (int)floor(ry);
            Chunk* chunk = getChunkAt(worldX, worldY);
            if (chunk == nullptr) break;

            // Calculate tile indices relative to the selected chunk.  The old
            // modulo correction turned -1 into chunkSize + 1, selecting tile 0
            // instead of the last tile of a negative-coordinate chunk.
            mx = (worldX - chunk->border.x) / 64;
            my = (worldY - chunk->border.y) / 64;
            if (mx < 0 || my < 0 || my >= chunk->wallIndexes.size() ||
                mx >= chunk->wallIndexes[my].size()) {
                break;
            }

            if (wallObjects.size() > 0 && chunk->wallIndexes[my][mx] > -1) {
                Wall* wall = wallObjects[chunk->wallIndexes[my][mx]];
                //modifies the ray and returns what you should do with it, 0 -> add it to sliceindex[i], 1 - ignore it
                repeatCode = wall->setRay(px, py, rx, ry, ra, horizontal);
                if (true) {//(ry < my * 64 + 64 && ry >= my * 64 && rx < mx * 64 + 64 && rx >= mx * 64) {
                    //perfect ray destination, setup slice info

                    //GET WALLSURFACE
                    wallSurface = wall->surface;

                    finalDist = sqrt(pow(px - rx, 2) + pow(py - ry, 2));
                    finalDist *= cos(ra - pa);

                    //get slice height
                    sliceHeight = static_cast<int>((wall->height / finalDist) *PLANEDIST);
                    const int wallOffset = positiveModulo(horizontal ? static_cast<int>(floor(rx)) : static_cast<int>(floor(ry)), 64);
                    sliceIndex = (wallSurface->w * wallOffset) / 64;

                    //show wall slice
                    if (!SHADE) { shade = 0; }
                    else { shade = 255 * (finalDist / 1000 * shadeFactor); }//bigger if farther away
                    shade *= horizontal ? 1.25 : 1;
                    //shade correction
                    if (shade > 255) { shade = 255; }
                    else if (shade < 0) { shade = 0; }
                    srcRect = { sliceIndex, 0, 1, wall->surface->h };

                    dstRect = { i, SCREENHEIGHT / 2 + ((int)(((cameraZ - wall->yBottom) / finalDist) * PLANEDIST)) - sliceHeight, 1, sliceHeight }; //destination rect //SCREENHEIGHT / 2 - sliceHeight / 2

                    //0: add the slice to index, break to go to next ray
                    switch (repeatCode) {
                    case 0:
                        if (wall->yBottom < 0) {
                            undergroundSliceBuffer[i].push_back(new Slice(finalDist, sliceIndex, shade, wallSurface, srcRect, dstRect));
                        }
                        else {
                            sliceBuffer[i].push_back(new Slice(finalDist, sliceIndex, shade, wallSurface, srcRect, dstRect));
                        }
                        break;
                    case 1:
                        break;
                    }
                }
            }

            //if (i == SCREENWIDTH / 2) { printf("hrx: %.2f \nhry: %.2f \nvrx: %.2f \nvry: %.2f \nrxy: %.2f, %.5f \n\n____________\n\n", hrx / 64, hry / 64, vrx / 64, vry / 64, rx / 64, ry / 64); }

            if (horizontal) {
                //increment horizontal
                hrx += hdx;
                hry += hdy;

                //caught up with vertical ray?
                if (pow(px - hrx, 2) + pow(py - hry, 2) > pow(px - vrx, 2) + pow(py - vry, 2)) {
                    //horizontal passed vertical, go into vertical mode
                    horizontal = false;
                }
            }
            else {
                vrx += vdx;
                vry += vdy;
                if (pow(px - hrx, 2) + pow(py - hry, 2) < pow(px - vrx, 2) + pow(py - vry, 2)) {
                    //vertical passed horizontal, go into horizontal mode
                    horizontal = true;
                }
            }

            if (doubleBreak) { break; }
        }//end of while

        if (raySteps >= maxRaySteps) {
            static bool reportedRayGuard = false;
            if (!reportedRayGuard) {
                reportedRayGuard = true;
                std::cerr << "drawWalls stopped a ray after " << maxRaySteps
                          << " steps; check the debug panel for the render stage."
                          << std::endl;
            }
        }
    }
}

void Game::drawEntities(SDL_Renderer*, Chunk* chunk) {
    vector<Entity*> entities = chunk->entities;
    if (entities.size() < 1) {
        return;
    }

    //------------[SPRITE CASTING START]-------------//
    pa = player->angle;
    px = player->x;
    py = player->y;

    eTheta = 0;
    spriteColumn = 0;

    //--[sort entitys on zDist]--//
    for (int i = 0; i < entities.size(); i++) {
        entities[i]->zDist = getEntityDist(player, entities[i]);
    }

    if (entities.size() > 1) { //only sort if n>1
        while (true) {
            bool sorted = true;
            for (int i = 1; i < entities.size() - 1; i++) {
                if ((entities[i]->zDist > (entities[i + 1]->zDist))) { //swap left (farther away/largerZdist)  with right (closer/smallerZdist)
                    std::swap(entities[i], entities[i + 1]);
                    sorted = false;
                }
            }
            if (sorted) {
                break;
            }
        }
    }

    //entities is sorted from closest -> farthest so run first few entities
    for (int i = 0; i < entities.size(); i++) {

        if (entities[i]->zDist > 10000) {
            continue;
        }
        //get angle of object relative to 0, 0 using atan2, then subtract player angle and add 180
        eTheta = -(atan2(entities[i]->y - py, entities[i]->x - px)) - pa + M_PI;

        eTheta = fixAngle(eTheta);
        
        //skip entity if not in view
        if (eTheta > M_PI * 1.5 - M_PI / 8 || eTheta < M_PI / 2 + M_PI / 8) {
            continue;
        }

        //spriteColumn = position of entity center (x position on screen)
        spriteColumn = SCREENWIDTH * (1 - ((eTheta - (M_PI - HALFFOV)) / ((M_PI + HALFFOV) - (M_PI - HALFFOV)))); //what

        finalDist = abs(entities[i]->zDist * cos(clamp(eTheta, M_PI - HALFFOV, M_PI + HALFFOV))); //perpendicular distance
        if (!std::isfinite(finalDist) || finalDist <= 0.0001) {
            continue;
        }

        if (entities[i]->flashCounter > 0) {
            shade = 255;
            entities[i]->flashCounter -= 1;
        }
        else {
            if (!SHADE) { shade = 0; }
            else { shade = 255 * ((entities[i]->zDist / 2) / 1024 * shadeFactor) * entities[i]->shadeMultiplier; } //bigger if farther away
            //shade correction
            if (shade > 255) { shade = 255; }
            else if (shade < 0) { shade = 0; }
        }

        // Keep projections bounded. A sprite at or extremely near the camera
        // can otherwise produce a huge destination rectangle and stall the
        // browser while the slice buffer is rasterized.
        const double projectedHeight = (entities[i]->entityHeight / finalDist) * PLANEDIST;
        if (!std::isfinite(projectedHeight) || projectedHeight <= 0) {
            continue;
        }
        spriteHeight = static_cast<int>(std::clamp(
            projectedHeight, 1.0, static_cast<double>(SCREENHEIGHT * 4)));
        const double projectedWidth = static_cast<double>(entities[i]->srcWidth) *
            (static_cast<double>(spriteHeight) /
             std::max(1, entities[i]->srcHeight));
        if (!std::isfinite(projectedWidth) || projectedWidth <= 0) {
            continue;
        }
        spriteWidth = std::clamp(
            projectedWidth, 1.0, static_cast<double>(SCREENWIDTH * 4));

        //if entity were a cube slice touching the floor, what would bottom be?
        dstRect = { spriteColumn - spriteWidth / 2, SCREENHEIGHT / 2 + ((int)(((cameraZ*2 + entities[i]->yBottom) / finalDist) * PLANEDIST) / 2) - spriteHeight, spriteWidth, spriteHeight };

        //loop over columns and add slices of entity
        const long long rawXEnd = static_cast<long long>(dstRect.x) + dstRect.w;
        const int xStart = std::max(0, dstRect.x);
        const int xEnd = static_cast<int>(std::min<long long>(SCREENWIDTH, rawXEnd));
        for (int x = xStart; x < xEnd; x++) {
            if (sliceBuffer[x].size() < 5128) {
                sliceBuffer[x].push_back(new Slice(finalDist,
                    //x position
                    (int)(((double)(x - dstRect.x) / dstRect.w) * entities[i]->srcWidth) + (entities[i]->srcWidth * entities[i]->spriteColumn),
                    shade,
                    entities[i]->surface, //full sheet
                    { 0, entities[i]->spriteRow * entities[i]->srcHeight, 1, entities[i]->srcHeight }, //source rect
                    { x, dstRect.y, 1, spriteHeight }) //destination
                );
            }
        }

    }
}

void Game::updateEntities() {
    for (auto& row : loadedChunks) {
        for (Chunk* chunk : row) {
            for (int i = 0; i < chunk->entities.size(); i++) {
                chunk->entities[i]->angle = fixAngle(chunk->entities[i]->angle);
                chunk->entities[i]->update();
            }
        }
	}
}

void Game::updateWalls() {
    for (int i = 0; i < wallObjects.size(); i++) {
        wallObjects[i]->update();
    }
}

void Game::updateEffects() {
	//for (auto& row : loadedChunks) {
	//	for (Chunk* chunk : row) {
	//		auto& entities = chunk->entities;
	//		for (int i = 0; i < entities.size(); i++) {
	//			for (int j = 0; j < entities[i]->effects.size(); j++) {
	//				entities[i]->effects[j]->update();
	//			}
	//		}
	//	}
	//}

    //update moves too
    for (Move* move : moveBuffer) {
        if (move->update() == 1) {
            auto it = find(moveBuffer.begin(), moveBuffer.end(), move);
            if (it != moveBuffer.end()) {
                moveBuffer.erase(it);  // Remove from vector
            }
        }
    }
}

void Game::drawDamageText(SDL_Renderer* renderer, SDL_Texture* UITexture) {
    int frameLimit = 48;
    //update damage texts here
    for (auto it = damageTexts.begin(); it != damageTexts.end(); ) {
        DamageText* tb = *it;

        // render tb
        double eTheta = (-atan2(player->y - tb->entity->y, player->x - tb->entity->x)) - player->angle;// +M_PI;
        eTheta = fixAngle(eTheta);
        int xColumn = SCREENWIDTH * (1 - ((eTheta - (M_PI - HALFFOV)) / ((M_PI + HALFFOV) - (M_PI - HALFFOV)))); //what

        int size = 16 * (1 - tb->entity->zDist / 512);

        tb->frameCounter++;

        tb->rect = { xColumn - size / 2, (int)((double)SCREENHEIGHT / 2 - ((pow(tb->frameCounter, 0.75) / frameLimit) * (double)SCREENHEIGHT / 2)), size, size };

        //
        unsigned char opacity = (unsigned char)clamp(255.0 - (255.0 * (double)(tb->frameCounter-2) / frameLimit), 0.0, 255.0);
        SDL_Surface* textSurface = TTF_RenderText_Solid(damageFont, tb->text.c_str(),
            { 255,0,0, opacity });
        SDL_Texture* textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
        SDL_SetRenderTarget(renderer, UITexture);
        SDL_RenderCopy(renderer, textTexture, nullptr, &tb->rect);

        //repeat with shadow
        textSurface = TTF_RenderText_Solid(damageFont, tb->text.c_str(),
            { 255,255,255, opacity });
        textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
        SDL_SetRenderTarget(renderer, UITexture);

        tb->rect.x += 1;
        tb->rect.y += 1;
        SDL_RenderCopy(renderer, textTexture, nullptr, &tb->rect);

        SDL_FreeSurface(textSurface);
        SDL_DestroyTexture(textTexture);

        if (tb->frameCounter > frameLimit) {

            it = damageTexts.erase(it); // returns next iterator
            delete tb;
        }
        else {
            ++it;
        }
    }
}

bool Game::hasWallCollision(Entity* e) {
    if (e == nullptr || e->radius < 0) return false;

    constexpr double tileSize = 64.0;
    const int minTileX = static_cast<int>(floor((e->x - e->radius) / tileSize));
    const int maxTileX = static_cast<int>(floor((e->x + e->radius) / tileSize));
    const int minTileY = static_cast<int>(floor((e->y - e->radius) / tileSize));
    const int maxTileY = static_cast<int>(floor((e->y + e->radius) / tileSize));
    const double radiusSquared = e->radius * e->radius;

    // Test every tile whose wall could overlap the entity's circular bounds.
    for (int j = minTileY; j <= maxTileY; ++j) {
        for (int i = minTileX; i <= maxTileX; ++i) {
            // hasWallAt accepts world coordinates, not tile indices.
            Wall* wall = hasWallAt(static_cast<int>(i * tileSize), static_cast<int>(j * tileSize));
            if (wall == nullptr || !wall->collides) continue;

            const double nearestX = clamp(e->x, i * tileSize, (i + 1) * tileSize);
            const double nearestY = clamp(e->y, j * tileSize, (j + 1) * tileSize);
            const double deltaX = nearestX - e->x;
            const double deltaY = nearestY - e->y;

            // Include equality: touching a wall is a collision.
            if (deltaX * deltaX + deltaY * deltaY <= radiusSquared) {
                // This is intentionally latched: projectile updates consume this flag later.
                e->hasWallCollision = true;
                return true;
            }
        }
    }

    return false;
}

void Game::applyEntityVelocity() {
    //test
    //Entity* e = new Barrel(352, 352, 0);
    //surroundingTiles = getSurroundingTiles(e);
    //cout << surroundingTiles.size() << endl;
    //return;

    for (auto& row : loadedChunks) {
        for (Chunk* chunk : row) {
            auto& entities = chunk->entities;
            for (int i = 0; i < entities.size(); i++) {

                entities[i]->xVel += entities[i]->xAcc;
                entities[i]->yVel += entities[i]->yAcc;

                //simulates friction
                //entities[i]->velMag = sqrt(pow(entities[i]->xVel, 2) + pow(entities[i]->yVel, 2));
                //cout << velMag << endl;

                entities[i]->xVel *= friction;
                entities[i]->yVel *= friction;
                //if (entities[i]->velMag > 100) {
                //    entities[i]->xVel -= entities[i]->xAcc;
                //    entities[i]->yVel -= entities[i]->yAcc; //limits you to 10 velmag i think
                //}
                // i need a minute to think about this
                // 
                //if (abs(entities[i]->xVel) < 0.000001) { entities[i]->xVel = 0; }
                //if (abs(entities[i]->yVel) < 0.000001) { entities[i]->yVel = 0; }

                if (abs(entities[i]->xVel) <= 0.00001 || abs(entities[i]->yVel) <= 0.00001) { continue; }

                //update x and check for wall collisions
                entities[i]->x += entities[i]->xVel;
                if (entities[i]->collides && hasWallCollision(entities[i])) {
                    entities[i]->x -= entities[i]->xVel * 1.0001;
                    entities[i]->xVel = 0;
                }

                entities[i]->y += entities[i]->yVel;
                if (entities[i]->collides && hasWallCollision(entities[i])) {
                    entities[i]->y -= entities[i]->yVel - 0.0001;
                    entities[i]->yVel = 0;
                }
            }
        }
    }
}

void Game::drawSliceOnPixels(Slice* slice) {
    if (!slice || !slice->srcSurface) return;
    if (slice->srcSurface->format->palette != NULL) {
        return;
    }

    SDL_Surface* src = slice->srcSurface;
    srcRect = slice->srcRect;
    dstRect = slice->dstRect;
    if (dstRect.w <= 0 || dstRect.h <= 0) return;
    int srcColumn = slice->screenPos; // this is the source X column passed into the Slice
    shade = slice->shade;

    // Clip the vertical loop before iterating. This keeps a very tall but
    // mostly off-screen projection from turning into millions of skipped
    // iterations in WebAssembly.
    const int firstK = std::max(0, -dstRect.y);
    const int lastK = std::min(dstRect.h, SCREENHEIGHT - dstRect.y);
    if (firstK >= lastK) return;

    // assume 32-bit surfaces (4 bytes per pixel)
    for (int k = firstK; k < lastK; k++) {
        int screenY = dstRect.y + k;

        start = screenY * SCREENWIDTH + dstRect.x; // pixel position on screen y, x
        if (start < 0 || start >= static_cast<int>(pixels.size())) continue;
        if (pixels[start] != 0) {
            continue;
        }

        // Map destination row k -> source Y within srcRect (scale/stretch)
        int mappedSrcY = srcRect.y + (k * srcRect.h) / std::max(1, dstRect.h);
        int mappedSrcX = srcColumn; // column already computed when slice was created

        // clamp to surface bounds
        mappedSrcX = std::clamp(mappedSrcX, 0, src->w - 1);
        mappedSrcY = std::clamp(mappedSrcY, 0, src->h - 1);

        // read pixel (fast path for 32-bit surfaces)
        pPixel = (Uint8*)src->pixels + mappedSrcY * src->pitch + mappedSrcX * src->format->BytesPerPixel;
        Uint32 pixelData = *(Uint32*)pPixel;
        SDL_GetRGB(pixelData, src->format, &pixelColor.r, &pixelColor.g, &pixelColor.b);

        // magenta = transparent
        if (pixelColor.r == 255 && pixelColor.g == 0 && pixelColor.b == 255) {
            continue;
        }

        if (shade < 0) {
            pixelColor.r = 255;
            pixelColor.g = 255;
            pixelColor.b = 255;
        }
        else {
            pixelColor.r = static_cast<Uint8>(pixelColor.r * (1.0 - (double)shade / 255.0));
            pixelColor.g = static_cast<Uint8>(pixelColor.g * (1.0 - (double)shade / 255.0));
            pixelColor.b = static_cast<Uint8>(pixelColor.b * (1.0 - (double)shade / 255.0));
        }

        pixels[start] = (pixelColor.r << 24U) | (pixelColor.g << 16U) | (pixelColor.b << 8U) | (shade < 0 ? 125 : 255);
    }
    return;
}

void Game::sortSlices(int i) {
    std::sort(sliceBuffer[i].begin(), sliceBuffer[i].end(), [](Slice* s1, Slice* s2) {
        return s1->dist < s2->dist;
        }
    );

    std::sort(undergroundSliceBuffer[i].begin(), undergroundSliceBuffer[i].end(), [](Slice* s1, Slice* s2) {
        return s1->dist < s2->dist;
        }
    );
}

int Game::getFreeChannel()
{
    int channelCount = Mix_AllocateChannels(-1);

    for (int channel = 0; channel < channelCount; channel++)
    {
        if (Mix_Playing(channel) == 0)
            return channel;
    }

    return -1;
}

void Game::removeEntity(Entity* e, vector<Entity*>* entities = nullptr) {
    //vector<Entity*>* entitiesPtr = entities;
    //if (entitiesPtr == nullptr) {
    //    Chunk* chunk = this->getChunkAt(e->x,e->y);
    //    if (chunk == nullptr) {
    //        return;
    //    }
    //    entitiesPtr = &chunk->entities;
    //}

    vector<Entity*>* entitiesPtr = &e->chunk->entities;
    if (entitiesPtr == nullptr) {
        Chunk* chunk = this->getChunkAt(e->x, e->y);
        if (chunk == nullptr) {
            return;
        }
        entitiesPtr = &chunk->entities;
    }

    auto it = find(entitiesPtr->begin(), entitiesPtr->end(), e);
    if (it != entitiesPtr->end()) {
        //cout << "TRYING TO REMOVE: " << e->name << endl;
        entitiesPtr->erase(it);  // Remove from vector
        if (entities == nullptr) {
            delete e;  // Free the memory
            e = nullptr;
        }
    }
}

double Game::getEntityDist(Entity* e1, Entity* e2) {
    double dist = getDist(e1->x, e1->y, e2->x, e2->y);
    return dist;
}

double Game::getDist(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x1 - x2, 2) + pow(y1 - y2, 2));
}

int Game::manageChunks() {
    if (player == nullptr || chunkSize <= 0) {
        return -1;
    }

    const int radius = std::max(0, static_cast<int>(simulationRadius));
    const int playerChunkX = static_cast<int>(
        std::floor(player->x / chunkSize));
    const int playerChunkY = static_cast<int>(
        std::floor(player->y / chunkSize));

    const int wantedMinX = playerChunkX - radius;
    const int wantedMinY = playerChunkY - radius;
    const int wantedSpan = radius * 2 + 1;

    if (!loadedChunks.empty() &&
        loadedChunkOffsetX == -wantedMinX &&
        loadedChunkOffsetY == -wantedMinY &&
        static_cast<int>(loadedChunks.size()) == wantedSpan &&
        static_cast<int>(loadedChunks.front().size()) == wantedSpan) {
        return 0;
    }

    loadedChunks.clear();
    loadedChunkOffsetX = -wantedMinX;
    loadedChunkOffsetY = -wantedMinY;

    for (int chunkY = playerChunkY - radius;
        chunkY <= playerChunkY + radius;
        ++chunkY) {
        std::deque<Chunk*> loadedRow;

        for (int chunkX = playerChunkX - radius;
            chunkX <= playerChunkX + radius;
            ++chunkX) {
            loadedRow.push_back(getOrCreateChunk(chunkX, chunkY));
        }

        loadedChunks.push_back(std::move(loadedRow));
    }

    Chunk* playerChunk = loadedChunks[radius][radius];

    shadeFactor = playerChunk->biome->shadeFactor;
	backgroundSurface = playerChunk->biome->bgSurface;
	backgroundTexture = SDL_CreateTextureFromSurface(renderer, backgroundSurface);

    if (playerChunk == nullptr) {
        return -1; // Or generate/register the requested chunk here.
    }

    if (player->chunk != nullptr && player->chunk != playerChunk) {
        auto& previousEntities = player->chunk->entities;
        previousEntities.erase(
            std::remove(
                previousEntities.begin(),
                previousEntities.end(),
                player),
            previousEntities.end());
    }

    auto& playerEntities = playerChunk->entities;
    if (std::find(
        playerEntities.begin(),
        playerEntities.end(),
        player) == playerEntities.end()) {
        playerEntities.push_back(player);
    }

    player->chunk = playerChunk;
    return 0;
}

void Game::addEntity(Entity* e, Chunk* chunk) {
    if (e == nullptr) {
        return;
    }

    if (chunk == nullptr) {
        const int chunkX = static_cast<int>(
            std::floor(e->x / chunkSize));
        const int chunkY = static_cast<int>(
            std::floor(e->y / chunkSize));

        chunk = getOrCreateChunk(chunkX, chunkY);
    }

    if (chunk == nullptr) {
        return;
    }

    e->game = this;
    e->surface = SDL_ConvertSurfaceFormat(
        e->surface,
        SDL_PIXELFORMAT_RGBA8888,
        0);

    e->chunk = chunk;
    chunk->entities.push_back(e);
}


/*
Chunk* Game::getChunkAt(int x, int y) {
    if (chunkSize <= 0 || storedChunks.empty()) {
        return nullptr;
    }

    int worldChunkX = x / chunkSize;
    int worldChunkY = y / chunkSize;

    if (x < 0 && x % chunkSize != 0) {
        --worldChunkX;
    }

    if (y < 0 && y % chunkSize != 0) {
        --worldChunkY;
    }

    worldChunkX += storedChunkOffsetX;
    worldChunkY += storedChunkOffsetY;

    if (worldChunkY < 0 ||
        worldChunkY >= static_cast<int>(storedChunks.size())) {
        return nullptr;
    }

    const auto& row = storedChunks[worldChunkY];
    if (worldChunkX < 0 ||
        worldChunkX >= static_cast<int>(row.size())) {
        return nullptr;
    }

    return row[worldChunkX];
}
*/

void Game::initializeChunks() {
    cout << "initializing chunk cache..." << endl;

    // loadedChunks contains non-owning pointers into storedChunks.
    loadedChunks.clear();

    // unique_ptr releases cached Chunk instances automatically.
    storedChunks.clear();

    // Retained only for compatibility with existing code. Sparse lookup does
    // not use these offsets.
    storedChunkOffsetX = 0;
    storedChunkOffsetY = 0;
    loadedChunkOffsetX = 0;
    loadedChunkOffsetY = 0;

    if (chunkSize <= 0) {
        cout << "Unable to initialize chunks: invalid chunk size." << endl;
        return;
    }

    // Chunks are now created only by getOrCreateChunk().
    if (player != nullptr) {
        manageChunks();
    }
}

void Game::initializeGame(string mapStr, SDL_Renderer* renderer, SDL_Window* window) {
    this->renderer = renderer;
    this->window = window;

    vector<bool> inputVec(23, false);
    this->inputs = &inputVec;

    this->player = new Player( renderer);
    
    map<string, MapObj*> maps = InitializeMapObjects();
    this->mapFile = maps[mapStr];
    
    loadMap(maps[mapStr], nullptr);
}

Wall* Game::hasWallAt(int x, int y) {
	Chunk* chunk = getChunkAt(x, y);
	if (chunk == nullptr) return nullptr;
    if (chunk->wallIndexes.empty() || chunk->wallIndexes[0].empty()) return nullptr;
    int i = (x - chunk->border.x) / 64;
    int j = (y - chunk->border.y) / 64;
    if (i < 0 || j < 0 || i >= chunk->wallIndexes[0].size() || j >= chunk->wallIndexes.size()) {
		return nullptr;
	}
	int wallIndex = chunk->wallIndexes[j][i];
	if (wallIndex < 0 || wallIndex >= wallObjects.size()) {
		return nullptr;
	}
	Wall* wall = wallObjects[wallIndex];
	return wall;
}

Chunk* Game::findChunk(int chunkX, int chunkY) {
    const auto iterator = storedChunks.find(MakeChunkKey(chunkX, chunkY));

    return iterator == storedChunks.end()
        ? nullptr
        : iterator->second.get();
}

Chunk* Game::getChunkAt(int x, int y) {
    if (chunkSize <= 0) {
        return nullptr;
    }

    const int chunkX = static_cast<int>(
        std::floor(static_cast<double>(x) / chunkSize));
    const int chunkY = static_cast<int>(
        std::floor(static_cast<double>(y) / chunkSize));

    return findChunk(chunkX, chunkY);
}

Chunk* Game::getOrCreateChunk(int chunkX, int chunkY) {
    int start = SDL_GetTicks();
    if (Chunk* existingChunk = findChunk(chunkX, chunkY)) {
        return existingChunk;
    }

    if (chunkSize <= 0 || mapFile == nullptr) {
        return nullptr;
    }

    const int tilesPerSide = std::max(1, chunkSize / 64);
    const int mapPixelWidth = std::max(0, mapWidth * 64);
    const int mapPixelHeight = std::max(0, mapHeight * 64);

    const int chunkPixelX = chunkX * chunkSize;
    const int chunkPixelY = chunkY * chunkSize;

    auto chunk = std::make_unique<Chunk>();

    chunk->wallIndexes = std::vector<std::vector<int>>(
        tilesPerSide,
        std::vector<int>(tilesPerSide, -1));

    chunk->ceilingIndexes = std::vector<std::vector<int>>(
        tilesPerSide,
        std::vector<int>(tilesPerSide, -1));

    chunk->border = {
        chunkPixelX,
        chunkPixelY,
        std::min(chunkSize, std::max(0, mapPixelWidth - chunkPixelX)),
        std::min(chunkSize, std::max(0, mapPixelHeight - chunkPixelY))
    };

    double dist = getDist(chunk->border.x, chunk->border.y, 0, 0);

    int biomeSelector = getBiomeIndex(chunk->border.x, chunk->border.y, mapFile->biomes.size()-1);

	chunk->biome = mapFile->biomes[biomeSelector];

    int entityCount = chunk->biome->entities.size();

    int selection = (32 * (int)(32 / log(dist + 64))); //lowers with distance

    for (int i = 0; i < rand() % 4; i++) {

        int y = rand() % (tilesPerSide - 3);
        int x = rand() % (tilesPerSide - 3);

        if (rand() % selection <= 2) {
            chunk->wallIndexes[y][x] = 0;
            chunk->wallIndexes[y][x+1] = 0;
            chunk->wallIndexes[y][x+2] = 0;
            chunk->wallIndexes[y][x + 3] = 0;

            chunk->wallIndexes[y+1][x] = 0;
            //chunk->wallIndexes[y+1][x+1] = 1;
            //chunk->wallIndexes[y+1][x+2] = 1;
            chunk->wallIndexes[y+1][x + 3] = 0;

            chunk->wallIndexes[y+2][x] = 0;
            //chunk->wallIndexes[y+2][x + 1] = 1;
            //chunk->wallIndexes[y+2][x + 2] = 1;
            chunk->wallIndexes[y+2][x + 3] = 0;

            chunk->ceilingIndexes[y + 1][x + 1] = 0;
            chunk->ceilingIndexes[y + 1][x + 2] = 0;

            chunk->ceilingIndexes[y + 2][x + 1] = 0;
            chunk->ceilingIndexes[y + 2][x + 2] = 0;
        }
        else if (entityCount > 0 && rand() % (1 + (int)16 * (int)(16 / log(dist + 512))) <= 2) {
            Entity* e = chunk->biome->entities[rand() % entityCount]->clone();
            e->x = chunk->border.x + x * 64 + 32;
            e->y = chunk->border.y + y * 64 + 32;
            addEntity(e, chunk.get());
        }
    }

    /*
    if (mapFile->wallLayoutSurface != nullptr) {
        const int firstTileX = chunkX * tilesPerSide;
        const int firstTileY = chunkY * tilesPerSide;

        for (int localY = 0; localY < tilesPerSide; ++localY) {
            const int mapTileY = firstTileY + localY;

            if (mapTileY < 0 || mapTileY >= mapFile->wallLayoutSurface->h) {
                continue;
            }

            for (int localX = 0; localX < tilesPerSide; ++localX) {
                const int mapTileX = firstTileX + localX;

                if (mapTileX < 0 || mapTileX >= mapFile->wallLayoutSurface->w) {
                    continue;
                }

                for (size_t wallIndex = 0;
                    wallIndex < wallObjects.size();
                    ++wallIndex) {
                    Wall* wall = wallObjects[wallIndex];

                    if (wall != nullptr &&
                        wall->i == mapTileY &&
                        wall->j == mapTileX) {
                        chunk->wallIndexes[localY][localX] =
                            static_cast<int>(wallIndex);
                        break;
                    }
                }
            }
        }
    }
    */

    Chunk* result = chunk.get();

    storedChunks.emplace(
        MakeChunkKey(chunkX, chunkY),
        std::move(chunk));

	//cout << "Chunk created at (" << chunkX << ", " << chunkY << ") in "
	//	<< (SDL_GetTicks() - start) << " ms." << endl;
    return result;
}

int Game::getBiomeIndex(int x, int y, int k) {
	//CREDIT - Stolen using chat gpt from: https://gamedev.stackexchange.com/questions/129073/how-to-generate-biomes-using-perlin-noise
    constexpr int BIOME_SIZE = 64*512; // Average region width
    constexpr uint64_t SEED = 1;

    auto hash = [](uint64_t n) -> uint64_t {
        n += 0x9e3779b97f4a7c15ULL;
        n = (n ^ (n >> 30)) * 0xbf58476d1ce4e5b9ULL;
        n = (n ^ (n >> 27)) * 0x94d049bb133111ebULL;
        return n ^ (n >> 31);
        };

    auto random01 = [](uint64_t n) -> double {
        return (n >> 11) * (1.0 / 9007199254740992.0);
        };

    int64_t cellX = (int64_t)std::floor((double)x / BIOME_SIZE);
    int64_t cellY = (int64_t)std::floor((double)y / BIOME_SIZE);

    double closest = std::numeric_limits<double>::max();
    int biomeIndex = 0;

    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            int64_t gx = cellX + dx;
            int64_t gy = cellY + dy;

            uint64_t h = hash(
                SEED ^
                hash((uint64_t)gx) ^
                hash((uint64_t)gy + 0x12345678ULL)
            );

            double px = (gx + 0.25 + 0.5 * random01(hash(h + 1))) * BIOME_SIZE;
            double py = (gy + 0.25 + 0.5 * random01(hash(h + 2))) * BIOME_SIZE;

            double dist = (x - px) * (x - px) +
                (y - py) * (y - py);

            if (dist < closest) {
                closest = dist;
                biomeIndex = (int)(hash(h + 3) % ((uint64_t)k + 1));
            }
        }
    }

    return biomeIndex;
}
