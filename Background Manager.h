#pragma once
#include <iostream>
#include <easyX.h>
#include <vector>
#include <memory>
#include "Vector2.h"

class BackgroundManager
{
public:
	BackgroundManager() = default;
	~BackgroundManager() = default;

	void changeBg(const std::string& name) {
		bg_name = name;
	}

	void setPos(const Vector2& vec) {
		pos = vec;
	}

	void onDraw(const Vector2& vec, Atlas& atlas) {
		if (bg_name != "")
		{
			putimage(
				static_cast<int>(pos.x - vec.x),
				static_cast<int>(pos.y - vec.y),
				Window_Width, Window_Height, atlas.get(bg_name), 0, 0);
		}
		else
		{
			//std::cout << "ERROR BackgroundManager bg_name empty." << "\n";
		}
	}

	IMAGE* getIMAGE() {
		return backgroundAtlas.get(bg_name);
	}

private:
	std::string bg_name;
	Vector2 pos;
};