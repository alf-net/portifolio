#include <vector>
#include <iostream>
#include "Wall.h"
#include <algorithm>
#include "Game.h"
#include "Entity.h"
#include "math.h"
#include "Chunk.h"

using namespace std;

class Player;
class Game;
class Entity;

inline Wall::Wall() {
	i = 0;
	j = 0;
	name = "Wall";
	num = 4;
	height = 64;
	yBottom = 0;
	left = 0;
	right = 0;
	dx = 0;
	dy = 0;
	unique = false;
	open = false;
	collides = true;
	//cout << num << endl;
}

int Wall::update() {
	return 0;
}

int Wall::setRay(double px, double py, double& rx, double& ry, double ra, bool& h) {
	//general format for walls that modify ry rx
	if (h) {
		//modify rx and ry
	}
	else {
		//modify rx and ry
	}
	return 0;
}

Wall* Wall::clone() const
{
	return nullptr;
}

void Wall::updateTexture() {
	//updates texture height to match wall height, and scales the texture to fit the new height
	SDL_Surface* tempSurface = SDL_CreateRGBSurface(0, 64, this->height, 32, 0, 0, 0, 0);
	for (int i = 0; i < this->height; i += 64) {
		if (i >= this->height) {
			break;
		}
		SDL_Rect srcRect = { 0, 0, 64, 64 };
		SDL_Rect dstRect = { 0, i, 64, 64};
		SDL_BlitScaled(this->surface, &srcRect, tempSurface, &dstRect);
	}

	SDL_FreeSurface(this->surface);
	this->surface = tempSurface;
}

//TESTWALL
TestWall::TestWall() {
	name = "TestWall";
	SDL_FreeSurface(this->surface);
	this->surface = SDL_LoadBMP("assets/textures/redwhitechecker.bmp");
	num = 4;
	height = 64 + 32;

	this->updateTexture();
}

FloatingWall::FloatingWall() {
	name = "FloatingWall";
	yBottom = 64;
	height = 32;

	SDL_FreeSurface(this->surface);
	this->surface = SDL_LoadBMP("assets/textures/redwhitechecker.bmp");

	this->updateTexture();

	num = 4;
}

//BRICKWALL
BrickWall::BrickWall() {
	name = "BrickWall";
	SDL_FreeSurface(surface);
	surface = SDL_LoadBMP("assets/textures/bricks.bmp");
	num = 2;
	height = 64;
}

//Wall* BrickWall::clone() const
//{
//	return new BrickWall();
//}

//THINWALL
ThinWall::ThinWall() {
	name = "ThinWall";
	SDL_FreeSurface(surface);
	surface = SDL_LoadBMP("assets/textures/bricks.bmp");
	num = 2;
	left = 0;
	leftLimit = 0;
	rightLimit = 0;
	right = 0;
	halfGapWidth = 0;
	open = false;
	unique = true;
	//return;
}

int ThinWall::update() {
	if ((floor(game->player->x / 64) == j)
		&& (floor(game->player->y / 64) >= i - 2)
		&& (floor(game->player->y / 64) <= i + 2)) {
		open = true;
	}
	else open = false;

	if (open && (halfGapWidth < 32)) {
		halfGapWidth += 1;
	}
	else if (!open && (halfGapWidth > 0)) {
		halfGapWidth -= 4;
	}
	return 0;
}

int ThinWall::setRay(double px, double py, double& rx, double& ry, double ra, bool& h) {
	// tile bounds in world coordinates

	double tileLeftX = j * 64.0;
	double tileRightX = tileLeftX + 64.0;
	double tileTopY = i * 64.0;
	double tileBottomY = tileTopY + 64.0;

	// reset deltas
	dx = 0;
	dy = 0;

	// Horizontal intersection: ray hit a horizontal grid line (so wall spans along X)
	if (h) {
		// bounds check for horizontal neighbors: use chunkSize for j
		if (j - 1 >= 0 && j + 1 < game->chunkSize &&
			game->wallIndexes[i][j - 1] != -1 &&
			game->wallIndexes[i][j + 1] != -1) {

			// horizontal fence span: X limits are tileLeftX..tileRightX
			left = tileLeftX;
			right = tileRightX;

			// small step along Y (up if angle < PI else down)
			dy = (ra < M_PI) ? -32.0 : 32.0;
			// compute corresponding dx using tangent; preserve sign convention used elsewhere
			// Avoid division by zero when ray is exactly vertical: tan(ra) infinite -> dx -> 0
			double tanRa = tan(ra);
			if (fabs(tanRa) < 1e-9) {
				dx = 0.0;
			}
			else {
				dx = -(dy) / tanRa;
			}
		}
		else {
			// Not part of a horizontal fence run: treat as blocking for this orientation
			return 1;
		}
	}
	else { // Vertical intersection: ray hit a vertical grid line (so wall spans along Y)
		if (i - 1 >= 0 && i + 1 < game->chunkSize &&
			game->wallIndexes[i - 1][j] != -1 &&
			game->wallIndexes[i + 1][j] != -1) {

			// vertical fence span: Y limits are tileTopY..tileBottomY
			left = tileTopY;   // reuse left/right to represent Y-limits for vertical branch
			right = tileBottomY;

			// small step along X: choose left or right based on angle quadrant
			dx = (ra < (3.0 * M_PI / 2.0) && ra >(M_PI / 2.0)) ? -32.0 : 32.0;

			// CORRECTED: compute dy from dx (no division)
			dy = -(dx)*tan(ra);
		}
		else {
			return 1;
		}
	}

	// apply the offset to the ray intersection point
	rx += dx;
	ry += dy;

	// ensure rx/ry stay within the map bounds (in pixels)
	double maxX = static_cast<double>(game->mapWidth) * 64.0 - 1.0;
	double maxY = static_cast<double>(game->mapHeight) * 64.0 - 1.0;
	if (rx < 0.0) rx = 0.0;
	if (ry < 0.0) ry = 0.0;
	if (rx > maxX) rx = maxX;
	if (ry > maxY) ry = maxY;

	return 0;
}

//Wall* ThinWall::clone() const {
//	return new ThinWall();
//}



//MOSSYWALL
MossyWall::MossyWall() {
	name = "MossyWall";
	SDL_FreeSurface(surface);
	left = 0;
	right = 0;
	surface = SDL_LoadBMP("assets/textures/mossystone.bmp"); //"assets/mossystone.bmp"
	num = 2;
	height = 128;
}

//Wall* MossyWall::clone() const
//{
//	return new MossyWall();
//}

//GLASSWALL
GlassWall::GlassWall() {
	name = "GlassWall";
	SDL_FreeSurface(surface);
	left = 0;
	right = 0;
	surface = SDL_LoadBMP("assets/textures/glass.bmp");
	num = 2;
}

//Wall* GlassWall::clone() const
//{
//	return new GlassWall();
//}

//SpaceShipWindow
SpaceShipWindow::SpaceShipWindow() {
	name = "SpaceShipWindow";
	SDL_FreeSurface(surface);
	left = 0;
	right = 0;
	surface = SDL_LoadBMP("assets/textures/spaceshipwindow.bmp");
	num = 2;
}

//Wall* SpaceShipWindow::clone() const
//{
//	return new SpaceShipWindow();
//}

//STONEWALL
StoneWall::StoneWall() {
	name = "StoneWall";
	SDL_FreeSurface(surface);
	left = 0;
	right = 0;
	surface = SDL_LoadBMP("assets/textures/StoneWall.bmp");
	num = 2;
	height = 256 - 32;
}

//Wall* StoneWall::clone() const
//{
//	return new StoneWall();
//}

//GATEWALL
GateWall::GateWall() {
	name = "GateWall";
	SDL_FreeSurface(surface);
	left = 0;
	right = 0;
	surface = SDL_LoadBMP("assets/textures/GateWall.bmp");
	num = 2;
	height = 128;
	open = false;
	unique = true;
	yBottom = 0;

}


int GateWall::update() {
	///*
	int leftShift = 0;
	int rightShift = 0;

	//for (int k = -1; true; k--) {
	//	int wallIndex = game->wallIndexes[i][j + k];

	//	if (wallIndex != -1) {
	//		if (game->wallObjects[wallIndex]->name != name) {
	//			leftShift = k + 1;
	//			break;
	//		}
	//	}
	//}

	//for (int k = 1; true; k++) {
	//	if (game->wallObjects[game->wallIndexes[i][j + k]]->name != name) {
	//		rightShift = k-1;
	//		break;
	//	}
	//}
	
	if (((floor(game->player->x / 64) >= j + leftShift)
		&& floor(game->player->x / 64) <= j + rightShift
		&& (floor(game->player->y / 64) >= i - 2)
		&& (floor(game->player->y / 64) <= i + 2))
		) {
		open = true;
	}
	else open = false;

	//*/
	if (open && yBottom < 128) {
		yBottom += 1;
	}
	else if (!open && yBottom > 0) {
		yBottom -= 3;
	}

	if (yBottom > 64) {
		collides = false;
	}
	else {
		collides = true;
	}

	return 0;
}


int GateWall::setRay(double px, double py, double& rx, double& ry, double ra, bool& h) {
	constexpr double tileSize = 64.0;
	constexpr double halfTile = tileSize / 2.0;
	constexpr double epsilon = 1e-9;
	(void)px;
	(void)py;

	if (game == nullptr) {
		return 1;
	}

	// i/j are map tile coordinates.  hasWallAt accepts world pixel coordinates
	// in x/y order, so never pass chunk-local row/column indices to it.
	const double tileX = j * tileSize;
	const double tileY = i * tileSize;
	dx = 0;
	dy = 0;

	// The ray caster uses screen coordinates, where positive Y points down.
	const double rayX = cos(ra);
	const double rayY = -sin(ra);
	double offsetX = 0.0;
	double offsetY = 0.0;

	if (h) {
		// A horizontal fence run continues through its left and right neighbors.
		if (!game->hasWallAt(static_cast<int>(tileX - tileSize), static_cast<int>(tileY)) ||
			!game->hasWallAt(static_cast<int>(tileX + tileSize), static_cast<int>(tileY)) ||
			fabs(rayY) < epsilon) {
			return 1;
		}

		left = tileX;
		right = tileX + tileSize;
		const double distanceToFence = halfTile / fabs(rayY);
		offsetX = rayX * distanceToFence;
		offsetY = rayY * distanceToFence;
	}
	else {
		// A vertical fence run continues through its upper and lower neighbors.
		if (!game->hasWallAt(static_cast<int>(tileX), static_cast<int>(tileY - tileSize)) ||
			!game->hasWallAt(static_cast<int>(tileX), static_cast<int>(tileY + tileSize)) ||
			fabs(rayX) < epsilon) {
			return 1;
		}

		left = tileY;
		right = tileY + tileSize;
		const double distanceToFence = halfTile / fabs(rayX);
		offsetX = rayX * distanceToFence;
		offsetY = rayY * distanceToFence;
	}

	// Apply the unrounded values.  dx/dy are integral legacy fields and must
	// not be used for this calculation or their truncation leaves visible gaps.
	rx += offsetX;
	ry += offsetY;

	// ensure rx/ry stay within the map bounds (in pixels)
	double maxX = static_cast<double>(game->mapWidth) * 64.0 - 1.0;
	double maxY = static_cast<double>(game->mapHeight) * 64.0 - 1.0;
	if (rx < 0.0) rx = 0.0;
	if (ry < 0.0) ry = 0.0;
	if (rx > maxX) rx = maxX;
	if (ry > maxY) ry = maxY;

	return 0;
}

//FENCEWALL
FenceWall::FenceWall() {
	name = "FenceWall";
	SDL_FreeSurface(surface);
	left = 0;
	right = 0;
	surface = SDL_LoadBMP("assets/textures/fence.bmp");
	num = 2;
	height = 64;
	open = false;
	unique = true;
	yBottom = 0;
}

int FenceWall::setRay(double px, double py, double& rx, double& ry, double ra, bool& h) {
	constexpr double tileSize = 64.0;
	constexpr double halfTile = tileSize / 2.0;
	constexpr double epsilon = 1e-9;
	(void)px;
	(void)py;

	if (game == nullptr) {
		return 1;
	}

	// i/j are map tile coordinates.  hasWallAt accepts world pixel coordinates
	// in x/y order, so never pass chunk-local row/column indices to it.
	const double tileX = j * tileSize;
	const double tileY = i * tileSize;
	dx = 0;
	dy = 0;

	// The ray caster uses screen coordinates, where positive Y points down.
	const double rayX = cos(ra);
	const double rayY = -sin(ra);
	double offsetX = 0.0;
	double offsetY = 0.0;

	if (h) {
		// A horizontal fence run continues through its left and right neighbors.
		if (!game->hasWallAt(static_cast<int>(tileX - tileSize), static_cast<int>(tileY)) ||
			!game->hasWallAt(static_cast<int>(tileX + tileSize), static_cast<int>(tileY)) ||
			fabs(rayY) < epsilon) {
			return 1;
		}

		left = tileX;
		right = tileX + tileSize;
		const double distanceToFence = halfTile / fabs(rayY);
		offsetX = rayX * distanceToFence;
		offsetY = rayY * distanceToFence;
	}
	else {
		// A vertical fence run continues through its upper and lower neighbors.
		if (!game->hasWallAt(static_cast<int>(tileX), static_cast<int>(tileY - tileSize)) ||
			!game->hasWallAt(static_cast<int>(tileX), static_cast<int>(tileY + tileSize)) ||
			fabs(rayX) < epsilon) {
			return 1;
		}

		left = tileY;
		right = tileY + tileSize;
		const double distanceToFence = halfTile / fabs(rayX);
		offsetX = rayX * distanceToFence;
		offsetY = rayY * distanceToFence;
	}

	// Apply the unrounded values.  dx/dy are integral legacy fields and must
	// not be used for this calculation or their truncation leaves visible gaps.
	rx += offsetX;
	ry += offsetY;

	// ensure rx/ry stay within the map bounds (in pixels)
	double maxX = static_cast<double>(game->mapWidth) * 64.0 - 1.0;
	double maxY = static_cast<double>(game->mapHeight) * 64.0 - 1.0;
	if (rx < 0.0) rx = 0.0;
	if (ry < 0.0) ry = 0.0;
	if (rx > maxX) rx = maxX;
	if (ry > maxY) ry = maxY;

	return 0;
}

//BUILDING
BuildingWall::BuildingWall(int type) {
	name = "BuildingWall";
	SDL_FreeSurface(surface);

	//surface = SDL_LoadBMP("assets/tefloorSurface.bmp");

	switch (type) {
	case 0:
		surface = SDL_LoadBMP("assets/textures/metal.bmp");
		height = 64 * 16;

		break;
	case 1:
		surface = SDL_LoadBMP("assets/textures/building.bmp");//game->loadTexture("assets/building.bmp");

		height = 64 * 14;
		break;
	case 2:
		surface = SDL_LoadBMP("assets/textures/building1.bmp");
		height = 64 * 12;
		break;
	case 3:
		surface = SDL_LoadBMP("assets/textures/building2.bmp");
		height = 64 * 10;
		break;
	case 4:
		surface = SDL_LoadBMP("assets/textures/glass.bmp");
		height = 64 * 8;
		break;
	case 5:
		surface = SDL_LoadBMP("assets/textures/grass.bmp");
		height = 64 * 8;
		break;
	case 6:
		surface = SDL_LoadBMP("assets/textures/water.bmp");
		height = 64 * 8;
		break;
	}

	surface = SDL_ConvertSurfaceFormat(surface, SDL_PIXELFORMAT_RGBA8888, 0);

	SDL_Surface* tempSurface = SDL_CreateRGBSurface(0, 64, height, 32, 0, 0, 0, 0);
	for (i = 0; i < height; i+=64) {
		SDL_Rect dstRect = { 0, i, 64, 64 };
		SDL_BlitScaled(surface, NULL, tempSurface, &dstRect);
	}

	SDL_FreeSurface(surface);
	surface = tempSurface;

	//SDL_FreeSurface(tempSurface);
}

//SkyWall
SkyWall::SkyWall(int type) {
	name = "SkyWall";
	SDL_FreeSurface(surface);

	surface = SDL_ConvertSurfaceFormat(SDL_LoadBMP("assets/textures/bricks.bmp"), SDL_PIXELFORMAT_RGBA8888, 0);
	height = (64 * 18);
	collides = false;
	yBottom = -height;

	//switch (type) {
	//case 0:
	//	surface = SDL_LoadBMP("assets/metal.bmp");
	//	height = 64 * 16;

	//	break;
	//case 1:
	//	surface = SDL_LoadBMP("assets/lightning.bmp");
	//	height = 64 * 14;
	//	break;
	//case 2:
	//	surface = SDL_LoadBMP("assets/emerald.bmp");
	//	height = 64 * 12;
	//	break;
	//case 3:
	//	surface = SDL_LoadBMP("assets/flesh.bmp");
	//	height = 64 * 10;
	//	break;
	//}

	SDL_Surface* tempSurface = SDL_CreateRGBSurface(0, 64, height, 32, 0, 0, 0, 0);
	for (i = 0; i < height; i += 64) {
		SDL_Rect dstRect = { 0, i, 64, 64 };
		SDL_BlitScaled(surface, NULL, tempSurface, &dstRect);
	}

	SDL_FreeSurface(surface);
	surface = tempSurface;

	//SDL_FreeSurface(tempSurface);
}

//AnimatedWall
AnimatedWall::AnimatedWall() {

}

int AnimatedWall::update() {
	return 0;
}
