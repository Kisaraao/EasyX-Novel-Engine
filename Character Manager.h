#pragma once
#include <iostream>
#include <easyX.h>
#include <vector>
#include <memory>
#include "Atlas.h"
#include "Vector2.h"

extern Atlas characterAtlas;

class CharacterManager
{
public:
	CharacterManager() = default;
	~CharacterManager() = default;

	struct role
	{
		POINT pos;
		std::string image_name;
	};

	void addRole(POINT pos, std::string name);

	void clearList();

	void onDraw(const Vector2& vec);

private:
	std::vector<role> characterlist;
};

void CharacterManager::addRole(POINT pos, std::string name) {
	role r;
	r.pos = pos;
	r.image_name = name;
	characterlist.push_back(r);
}

void CharacterManager::clearList() {
	characterlist.clear();
}

void CharacterManager::onDraw(const Vector2& vec) {
	if (!characterlist.empty())
	{
		for (auto ptr : characterlist)
		{
			putimage_alpha(static_cast<int>(ptr.pos.x - vec.x), static_cast<int>(ptr.pos.y - vec.y), characterAtlas.get(ptr.image_name));
		}
	}
}