#pragma once
#include <iostream>
#include <easyX.h>
#include <queue>
#include <unordered_map>
#include <vector>
#include <array>
#include <random>

#include "Scene.h"
#include "Scene Manager.h"

#include "Select XML.h"
#include "Select Box.h"

extern Camera camera;
extern SceneManager scene_manager;

extern LOGFONT lf_48;
extern LOGFONT lf_32;
extern LOGFONT lf_24;

extern std::string choose_path;

class Select_Scene : public Scene
{
public:
	Select_Scene() = default;
	~Select_Scene() = default;

	void on_enter() override {
		xml_level.loadXML("script/leader.xml");

		int spacing = 100;

		int index = 0;
		for (auto& ptr : xml_level.list)
		{
			box_manager.addLevel(ptr.pos, ptr.id, ptr.is_played, ptr.name, ptr.desc, ptr.path);
			++index;
		}

		index = 0;
		for (auto& ptr : box_manager.getList())
		{
			box_manager.getList()[index]->SetClickedCallBack([this, index]() {
					choose_path = box_manager.getList()[index]->getPath();
					camera.reset();
					should_clear_boxes = true;
				});
			++index;
		}
	}

	void on_input(const ExMessage& msg) override {
		box_manager.onInput(msg);
	}

	void on_update(float delta) override {
		if (should_clear_boxes) {
			box_manager.clearAll(); // 在 on_update 中清理
			should_clear_boxes = false; // 重置标志
			scene_manager.switchTo(SceneManager::Game);
		}
	}

	void on_draw() override {
		box_manager.onDraw(camera.getPos());
	}

	void on_exit() override {
	}
private:
	XML_Level xml_level;
	SelectBoxManager box_manager;

	bool should_clear_boxes;
};