#pragma once
#ifndef __SLICE_H__
#define __SLICE_H__

#include <iostream>
#include <vector>
#include <SDL.h>

class Slice {
public:
	int dist;
	int screenPos;
	int shade;
	SDL_Surface* srcSurface;
	SDL_Rect srcRect;
	SDL_Rect dstRect;

	Slice();
	Slice(int d, int x, int s, SDL_Surface* surf, SDL_Rect src, SDL_Rect dst);
};

#endif