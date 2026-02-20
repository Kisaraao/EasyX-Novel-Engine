#pragma once
#include <iostream>
#include <easyX.h>
#include <vector>
#include <unordered_map>
#include <string>
#include <filesystem>
#include "ImageUtils.h"

class Atlas
{
public:
	Atlas() = default;

	~Atlas() {
		for (const auto& pair : image_list) {
			delete pair.second;  // 释放每个IMAGE对象
		}
		image_list.clear();
	}

	bool load(const std::string& name = "", LPCTSTR path = nullptr, int width = 0, int height = 0) {
		// 检查是否已存在
		auto it = image_list.find(name);
		if (it != image_list.end()) {
			delete it->second;
			it->second = nullptr;
		}

		IMAGE* img = new IMAGE();
		loadimage(img, path, width, height);

		image_list[name] = img;
		return true;
	}

	bool unload(const std::string& name) {
		auto it = image_list.find(name);
		if (it != image_list.end()) {
			delete it->second;
			image_list.erase(it);
			return true;
		}
		return false;
	}

	IMAGE* get(const std::string& name) {
		//find()返回的是迭代器
		auto it = image_list.find(name);  // 1. 查找
		if (it != image_list.end()) {     // 2. 检查是否找到
			return it->second;            // 3. 返回图片指针
		}
		return nullptr;
	}

	bool contains(const std::string& name) const {
		return image_list.find(name) != image_list.end();
	}

	void clear() {
		for (const auto& pair : image_list) {
			delete pair.second;
		}
		image_list.clear();
	}

private:
	std::unordered_map<std::string, IMAGE*> image_list;
};

inline void loadCharacterAtlas(Atlas& atlas) {
	//png needed
	//atlas.load("potato", L"img/character/potato.png");

	atlas.load("yhb_clam", L"img/character/yhb_clam.png");
	atlas.load("yhb_happy", L"img/character/yhb_happy.png");
	atlas.load("yhb_happy_evil", L"img/character/yhb_happy_evil.png");
	atlas.load("yhb_disgusted", L"img/character/yhb_disgusted.png");
	atlas.load("yhb_dark", L"img/character/yhb_dark.png");

	atlas.load("wqy", L"img/character/wqy.png");
	atlas.load("zzy", L"img/character/zzy.png");
	atlas.load("zzy_clam", L"img/character/zzy_clam.png");
}

inline void loadUiAtlas(Atlas& atlas) {
	//png needed
	atlas.load("black", L"img/ui/black.png", 1600, 900);
	atlas.load("speaker_box", L"img/ui/speaker_box.png", 475 / 2, 247);
	atlas.load("dialog_box", L"img/ui/dialog_box.png");
	atlas.load("logo", L"img/ui/logo.png");
	atlas.load("option_box", L"img/ui/option_box.png");
	atlas.load("option_box_hover", L"img/ui/option_box_hover.png");
	atlas.load("bg", L"img/bg/beside_building.jpg", 1600, 900);
}

inline void loadEffectAtlas(Atlas& atlas, int width = 0, int height = 0) {
	//png needed
	atlas.load("black_full", L"img/effect/black_full.png", width, height);
	atlas.load("black", L"img/effect/black.png", width, height);
	atlas.load("shadow", L"img/effect/shadow.png", width, height);
	atlas.load("white", L"img/effect/white.png", width, height);
	atlas.load("red", L"img/effect/red.png", width, height);
	atlas.load("blood", L"img/effect/blood.png", width, height);
}