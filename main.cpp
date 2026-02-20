#include <iostream>
#include <easyX.h>
#include <Windows.h>

#define Window_Width 1600
#define Window_Height 900
#define FPS 144

#include "Atlas.h"
#include "Vector2.h"
#include "Camera.h"

#include "Scene.h"
#include "Scene Manager.h"
#include "Menu Scene.h"
#include "Select Scene.h"
#include "Game Scene.h"

bool Running = true;

std::string choose_path;

Camera camera;
SceneManager scene_manager;

Scene* menu_scene = nullptr;
Scene* select_scene = nullptr;
Scene* game_scene = nullptr;

#include "Character Manager.h"
#include "Background Manager.h"
#include "Printer Manager.h"

Atlas uiAtlas;
Atlas effectAtlas;
Atlas characterAtlas;
Atlas cgAtlas;
Atlas backgroundAtlas;

LOGFONT lf_48 = { 0 };
LOGFONT lf_32 = { 0 };
LOGFONT lf_24 = { 0 };

int main() {
	initgraph(Window_Width, Window_Height, EX_SHOWCONSOLE);

	HWND hwnd = GetHWnd();

	int screen_width = GetSystemMetrics(SM_CXSCREEN);   // 用户屏幕宽度
	int screen_height = GetSystemMetrics(SM_CYSCREEN);  // 用户屏幕高度

	MoveWindow(
		hwnd,
		(screen_width - Window_Width) / 2,
		(screen_height - Window_Height) / 2 - screen_height * 0.03,
		Window_Width,
		Window_Height,
		false
	);

	ExMessage msg;

	menu_scene = new Menu_Scene();
	select_scene = new Select_Scene();
	game_scene = new Game_Scene();

	scene_manager.set_current_scene(menu_scene);

	DWORD last_time = GetTickCount();

	camera.reset();

	BeginBatchDraw();
	while (Running)
	{
		DWORD current_time = GetTickCount();
		float delta = (current_time - last_time) / 1000.0f;
		last_time = current_time;

		if (delta > 0.1f) { delta = 0.1f; }	//限制delta避免过大（防卡顿）

		//处理交互	processEvent
		while (peekmessage(&msg))
		{
			scene_manager.onInput(msg);
		}

		// 更新游戏逻辑（传入delta） onUpdate
		scene_manager.onUpdate(delta);

		//渲染
		cleardevice();

		scene_manager.onDraw();

		FlushBatchDraw();

		DWORD frame_time = GetTickCount() - current_time;
		if (frame_time < 1000 / FPS)
		{
			Sleep(1000 / FPS - frame_time);
		}
	}
	EndBatchDraw();
	closegraph();
	return 0;
}