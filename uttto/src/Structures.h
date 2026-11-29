#pragma once
#ifndef STRUCTURE_H
#define STRUCTURE_H

#include <string>
#include <vector>
#include "Wall.h"

struct Structure {
	std::string name = "Structure";
	std::vector<Wall*> wallObjects = {};
	std::vector<std::vector<int>> wallIndexes = {};
	std::vector<Entity*> entityObjects = {};
	int width = 0;
	int height = 0;
	Structure() {}
	Structure(std::string name, std::vector<std::vector<int>> wallIndexes) {
		this->name = name;
		this->wallIndexes = wallIndexes;
		this->height = wallIndexes.size();
		this->width = (height > 0) ? wallIndexes[0].size() : 0;
	}
};

#endif