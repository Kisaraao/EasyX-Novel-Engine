#pragma once
#include <iostream>
#include <easyX.h>
#include "Scene.h"
#include "Scene Manager.h"

#include "Button Manager.h"

#include "Timer.h"

#define button_width 628
#define button_height 85
#define button_spacing 50

extern SceneManager scene_manager;

extern Atlas uiAtlas;
extern Atlas backgroundAtlas;
extern Atlas cgAtlas;
extern Atlas effectAtlas;
extern Atlas characterAtlas;

extern bool Running;

extern LOGFONT lf_48;
extern LOGFONT lf_32;
extern LOGFONT lf_24;

class Menu_Scene : public Scene
{
public:
	Menu_Scene() = default;
	~Menu_Scene() = default;

	void loadFont() {
		//lf_32.lfQuality = ANTIALIASED_QUALITY;

		lf_48.lfHeight = 48;
		lf_48.lfWeight = FW_NORMAL;
		wcscpy_s(lf_48.lfFaceName, L"Î¢ÈíÑÅºÚ");
		lf_48.lfWeight = FW_BOLD;
		lf_48.lfQuality = ANTIALIASED_QUALITY;

		lf_32.lfHeight = 32;
		lf_32.lfWeight = FW_NORMAL;
		wcscpy_s(lf_32.lfFaceName, L"Î¢ÈíÑÅºÚ");
		lf_32.lfWeight = FW_BOLD;
		lf_32.lfQuality = ANTIALIASED_QUALITY;

		lf_24.lfHeight = 24;
		lf_24.lfWeight = FW_NORMAL;
		wcscpy_s(lf_24.lfFaceName, L"Î¢ÈíÑÅºÚ");
		lf_24.lfWeight = FW_BOLD;
		lf_24.lfQuality = ANTIALIASED_QUALITY;
	}

	void on_enter() override {
		loadFont();
		loadCharacterAtlas(characterAtlas);
		loadUiAtlas(uiAtlas);
		loadEffectAtlas(effectAtlas, Window_Width, Window_Height);

		setbkmode(TRANSPARENT);

		int option_count = 2;
		int total_height = button_height * option_count + button_spacing * (option_count - 1);
		int start_y = getheight() / 2 - total_height / 2 - 50 + button_height * 1 + button_spacing * 1;
		settextstyle(&lf_32);
		button_manager.AddNewButton((getwidth() - button_width) / 2, start_y, (getwidth() - button_width) / 2 + button_width, start_y + button_height, L"¿ªÊ¼ÓÎÏ·", 0);
		start_y = getheight() / 2 - total_height / 2 - 50 + button_height * 2 + button_spacing * 2;
		button_manager.AddNewButton((getwidth() - button_width) / 2, start_y, (getwidth() - button_width) / 2 + button_width, start_y + button_height, L"ÍË³öÓÎÏ·", 1);
	}

	void on_input(const ExMessage& msg) override {
		button_manager.CheckCol(msg, true);

		button_manager.getList()[0]->SetClickedCallBack([]() {
			scene_manager.switchTo(SceneManager::SceneType::Select);
			});

		button_manager.getList()[1]->SetClickedCallBack([]() {
			Running = false;
			});
	}

	void on_update(float delta) override {
	}

	void on_draw() override {
		putimage_alpha(0, 0, uiAtlas.get("bg"));

		button_manager.onDraw();

		putimage_alpha((getwidth() - uiAtlas.get("logo")->getwidth()) / 2, 25, uiAtlas.get("logo"));
	}

	void on_exit() override {
	}

private:
	ButtonManager button_manager;
};