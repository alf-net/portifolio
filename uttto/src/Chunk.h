#pragma once
#include "Biome.h"
#ifndef CHUNK_H
#define CHUNK_H

#include <vector>
#include <SDL_rect.h>
using namespace std;

class Wall;
class Entity;

struct Chunk {
    SDL_Rect border = { 0, 0, 0, 0 };
    vector<Entity*> entities = {};
    Biome* biome = nullptr;
    vector<vector<int>> wallIndexes = {};
    vector<vector<int>> ceilingIndexes = {};

};

#endif