#include "Slice.h"

Slice::Slice() {
	dist = 0;
	screenPos = 0;
	shade = 0;
	srcSurface = nullptr;
	srcRect = { 0, 0, 0, 0 };
	dstRect = { 0, 0, 0, 0 };
}

Slice::Slice(int d, int x, int s, SDL_Surface* surf, SDL_Rect src, SDL_Rect dst) {
	dist = d;
	//std::cout << dist << std::endl;
	screenPos = x;
	shade = s;
	srcSurface = surf;
	srcRect = src;
	dstRect = dst;
}