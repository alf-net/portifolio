#pragma once
#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include <SDL_events.h>
#include <SDL_keyboard.h>
#include <SDL_keycode.h>
#include <SDL_mouse.h>
#include <SDL_pixels.h>
#include <SDL_stdinc.h>
#include <SDL_surface.h>
#include <SDL_video.h>
#include "Game.h"

using namespace std;

static const string info = "RayEngine V1";

static const int SCREENWIDTH = 216;
static const int SCREENHEIGHT = 216;
static const int WINDOWWIDTH = 760;
static const int WINDOWHEIGHT = 760;

static const double FOV = 90 * (M_PI / 180.0);
static const double THREESIXTY = 2 * M_PI - 0.00001;
static const double PLANEDIST = ((double)SCREENWIDTH / 2.0) / tan(FOV / 2.0);
static const double CAMERAZ = 24;
static const double COSHALFFOV = cos(FOV / 2);
static const double HALFFOV = FOV / 2;
static const int fps = 32;
static const int minFrameTime = 1000 / fps;
static const double mouseSpeed = 0.0025;

const int FORWARDS = 0;
const int BACKWARDS = 1;
const int TURNLEFT = 2;
const int TURNRIGHT = 3;
const int LSTRAFE = 4;
const int RSTRAFE = 5;
const int SHIFT = 6;
const int PAUSED = 7;
const int UP = 8;
const int DOWN = 9;
const int SPACE = 10;
const int TAB = 11;
const int NUM1 = 12;
const int NUM2 = 13;
const int NUM3 = 14;
const int NUM4 = 15;
const int NUM5 = 16;
const int NUM6 = 17;
const int NUM7 = 18;
const int NUM8 = 19;
const int NUM9 = 20;
const int LCLICK = 21;
const int RCLICK = 22;
const double INF = INFINITY;

//PRELOADED IMAGES (AWESOME!!!!!!)
static SDL_Surface* treeSurface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/tree.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
static SDL_Surface* treeSurface2 = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/tree2.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
static SDL_Surface* redPlushSurface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/redPlushSheet.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
static SDL_Surface* greenPlushSurface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/greenPlushSheet.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
static SDL_Surface* bluePlushSurface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/bluePlushSheet.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
static SDL_Surface* fishSurface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/fishSheet.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);

static SDL_Surface* redFireballSurface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/redfireball.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
static SDL_Surface* greenFireballSurface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/greenfireball.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
static SDL_Surface* blueFireballSurface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/entity/bluefireball.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);

static SDL_Surface* grassSurface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/textures/grass.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);

static const int equivalentDoubles(double d1, double d2, double precision = 0.0000001) {
	return ((d1 - d2) < precision && (d2 - d1) < precision);
}

static double fixAngle(double ra) {
	if (equivalentDoubles(ra, 0.000) || equivalentDoubles(ra, M_PI / 2) || equivalentDoubles(ra, M_PI) || equivalentDoubles(ra, M_PI * 1.5) || equivalentDoubles(ra, 2 * M_PI)) {
		ra += 0.00001;
	}

	if (ra > THREESIXTY) {
		ra -= THREESIXTY;
	}
	else if (ra < 0) {
		ra += THREESIXTY;
	}

	return ra;
}

inline int getEvents(SDL_Event e, vector<bool>* inputVec, SDL_Window* window, bool& fullscreen, Game* game) {
	if (e.type == SDL_QUIT) {
		cout << "GOODBYE" << endl;
		return 1;
	}

	else if (e.type == SDL_KEYDOWN) {
		switch (e.key.keysym.sym) {
		case SDLK_TAB:
			(*inputVec)[TAB] = true;
			if (fullscreen) {
				SDL_SetWindowFullscreen(window, 0);
				fullscreen = false;
			}
			else {
				SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN);
				fullscreen = true;
			}
			break;
		case SDLK_LEFT:
			/*cout << "TURN LEFT" << endl;*/
			(*inputVec)[TURNLEFT] = true;
			break;
		case SDLK_RIGHT:
			/*cout << "TURN RIGHT" << endl;*/
			(*inputVec)[TURNRIGHT] = true;
			break;
		case SDLK_w:
			(*inputVec)[FORWARDS] = true;
			break;
		case SDLK_UP:
			(*inputVec)[FORWARDS] = true;
			break;
		case SDLK_s:
			(*inputVec)[BACKWARDS] = true;
			break;
		case SDLK_DOWN:
			(*inputVec)[BACKWARDS] = true;
			break;
		case SDLK_a:
			(*inputVec)[LSTRAFE] = true;
			break;
		case SDLK_d:
			(*inputVec)[RSTRAFE] = true;
			break;
		case SDLK_LSHIFT:
			(*inputVec)[SHIFT] = true;
			break;
		case SDLK_q:
			(*inputVec)[PAUSED] = !(*inputVec)[PAUSED];
			break;
		case SDLK_z:
			// Intentionally left blank: original modified `game->playerHeadZ` which is undefined here.
			//game->player->entityHeight += 8;
			break;
		case SDLK_x:
			// Intentionally left blank: original modified `game->playerHeadZ` which is undefined here.
			//game->player->entityHeight -= 8;
			break;
		case SDLK_SPACE:
			(*inputVec)[SPACE] = true;
			break;
		case SDLK_1:
			(*inputVec)[NUM1] = true;
			break;
		case SDLK_2:
			(*inputVec)[NUM2] = true;
			break;
		case SDLK_3:
			(*inputVec)[NUM3] = true;
			break;
		case SDLK_4:
			(*inputVec)[NUM4] = true;
			break;
		case SDLK_5:
			(*inputVec)[NUM5] = true;
			break;
		case SDLK_6:
			(*inputVec)[NUM6] = true;
			break;
		case SDLK_7:
			(*inputVec)[NUM7] = true;
			break;
		case SDLK_8:
			(*inputVec)[NUM8] = true;
			break;
		case SDLK_9:
			(*inputVec)[NUM9] = true;
			break;
		}
	}
	else if (e.type == SDL_KEYUP) {
		switch (e.key.keysym.sym) {
		case SDLK_TAB:
			(*inputVec)[TAB] = false;
			break;
		case SDLK_LEFT:
			(*inputVec)[TURNLEFT] = false;
			break;
		case SDLK_RIGHT:
			(*inputVec)[TURNRIGHT] = false;
			break;
		case SDLK_w:
			(*inputVec)[FORWARDS] = false;
			break;
		case SDLK_UP:
			(*inputVec)[FORWARDS] = false;
			break;
		case SDLK_s:
			(*inputVec)[BACKWARDS] = false;
			break;
		case SDLK_DOWN:
			(*inputVec)[BACKWARDS] = false;
			break;
		case SDLK_a:
			(*inputVec)[LSTRAFE] = false;
			break;
		case SDLK_d:
			(*inputVec)[RSTRAFE] = false;
			break;
		case SDLK_LSHIFT:
			(*inputVec)[SHIFT] = false;
			break;
		case SDLK_q:
			// Toggle handled on KEYDOWN; no action on KEYUP.
			break;
		case SDLK_SPACE:
			(*inputVec)[SPACE] = false;
			break;
		case SDLK_1:
			(*inputVec)[NUM1] = false;
			break;
		case SDLK_2:
			(*inputVec)[NUM2] = false;
			break;
		case SDLK_3:
			(*inputVec)[NUM3] = false;
			break;
		case SDLK_4:
			(*inputVec)[NUM4] = false;
			break;
		case SDLK_5:
			(*inputVec)[NUM5] = false;
			break;
		case SDLK_6:
			(*inputVec)[NUM6] = false;
			break;
		case SDLK_7:
			(*inputVec)[NUM7] = false;
			break;
		case SDLK_8:
			(*inputVec)[NUM8] = false;
			break;
		case SDLK_9:
			(*inputVec)[NUM9] = false;
			break;
		}
	}
	else if (e.type == SDL_MOUSEBUTTONDOWN) {
		if (e.button.button == SDL_BUTTON_LEFT) {
			(*inputVec)[LCLICK] = true;
		}
		else if (e.button.button == SDL_BUTTON_RIGHT) {
			(*inputVec)[RCLICK] = true;
		}
	}
	else if (e.type == SDL_MOUSEBUTTONUP) {
		if (e.button.button == SDL_BUTTON_LEFT) {
			(*inputVec)[LCLICK] = false;
		}
		else if (e.button.button == SDL_BUTTON_RIGHT) {
			(*inputVec)[RCLICK] = false;
		}
	}

	return 0;
}

#endif