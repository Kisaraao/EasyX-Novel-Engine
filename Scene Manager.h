#pragma once
#include <iostream>
#include <easyX.h>
#include "Scene.h"

extern Scene* menu_scene;
extern Scene* select_scene;
extern Scene* game_scene;
extern Scene* battle_scene;

class SceneManager
{
public:
	SceneManager() = default;
	~SceneManager() = default;

	enum SceneType
	{
		Menu,
		Select,
		Game
	};

	void set_current_scene(Scene* scene) {
		current_scene = scene;
		current_scene->on_enter();
	}

	void switchTo(SceneType type) {
		current_scene->on_exit();
		switch (type)
		{
		case SceneManager::Menu:
			current_scene = menu_scene;
			break;
		case SceneManager::Select:
			current_scene = select_scene;
			break;
		case SceneManager::Game:
			current_scene = game_scene;
			break;
		default:
			break;
		}
		current_scene->on_enter();
	}

	void onUpdate(float delta) {
		current_scene->on_update(delta);
	}

	void onDraw() {
		current_scene->on_draw();
	}

	void onInput(const ExMessage& msg) {
		current_scene->on_input(msg);
	}
private:
	Scene* current_scene = nullptr;
};