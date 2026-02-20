#pragma once
#include <iostream>
#include <easyX.h>
#include <queue>
#include <unordered_map>
#include <vector>
#include <array>

#include "Scene.h"
#include "Scene Manager.h"

#include "XML Manager.h"
#include "Character Manager.h"
#include "Background Manager.h"
#include "Printer Manager.h"
#include "Audio Manager.h"
#include "Button Manager.h"

#define button_width 628
#define button_height 85
#define button_spacing 50

extern Camera camera;
extern SceneManager scene_manager;

extern Atlas uiAtlas;
extern Atlas effectAtlas;

extern Atlas backgroundAtlas;
extern Atlas cgAtlas;

extern LOGFONT lf_48;
extern LOGFONT lf_32;
extern LOGFONT lf_24;

extern std::string choose_path;

class Game_Scene : public Scene
{
public:
	Game_Scene() = default;
	~Game_Scene() = default;

	void on_enter() override {
		xml_manager.loadXML(choose_path);

		current_paragraph = 0;

		ps_identity.lf = lf_32;
		ps_speaker.lf = lf_48;
		ps_content.lf = lf_24;

		background_manager.setPos(Vector2(
			(getwidth() - Window_Width * 0.8) / 2,
			(getheight() - Window_Height * 0.8) / 2
		));

		cg_manager.setPos(Vector2(
			(getwidth() - Window_Width * 0.8) / 2,
			(getheight() - Window_Height * 0.8) / 2
		));

		for (auto& ptr : xml_manager.para_list)
		{
			if (!ptr.background.empty())
			{
				if (!backgroundAtlas.contains(ptr.background))
				{
					std::wstring path = string_to_wstring("img/bg/" + ptr.background + ".jpg");
					backgroundAtlas.load(ptr.background, path.c_str(), Window_Width * 0.8, Window_Height * 0.8);
				}
			}
		}
		for (auto& ptr : xml_manager.para_list)
		{
			if (!ptr.cg.empty())
			{
				if (!cgAtlas.contains(ptr.cg))
				{
					std::wstring path = string_to_wstring("img/cg/" + ptr.cg + ".jpg");
					cgAtlas.load(ptr.cg, path.c_str(), Window_Width * 0.8, Window_Height * 0.8);
				}
			}
		}
		for (auto& ptr : xml_manager.para_list)
		{
			if (!ptr.char_list.empty())
			{
				for (auto& ch : ptr.char_list)
				{
					if (!characterAtlas.contains(ch.image))
					{
						std::wstring path = string_to_wstring("img/character/" + ch.image + ".png");
						characterAtlas.load(ch.image, path.c_str());
					}
				}
			}
		}

		updateScene();
	}

	void on_input(const ExMessage& msg) override {
		button_manager.CheckCol(msg, false);

		if (msg.message == WM_LBUTTONUP || (msg.vkcode == ' ' && msg.message == WM_KEYUP)) {
			// 先检查按钮碰撞
			if (xml_manager.para_list[current_paragraph].type == "Option") {
				if (button_manager.CheckCol(msg, true)) return;
			}

			// 如果不是按钮点击，处理其他输入
			if (!content_manager.IsPrintDone(0))
			{
				content_manager.doneStrProcess(0);
				return;
			}
			
			if (xml_manager.hasNextParagraph(current_paragraph))
			{
				if (xml_manager.para_list[current_paragraph].next != -1)
				{
					current_paragraph = xml_manager.para_list[current_paragraph].next;
				}
				else if (xml_manager.para_list[current_paragraph].type != "Option")
				{
					current_paragraph++;
					if (xml_manager.para_list[current_paragraph].effect == "shake") { camera.shake(50, 0.2f); }
				}
				is_faded = false;
				para_trigger = true;
			}
			else
			{
				scene_manager.switchTo(SceneManager::SceneType::Menu);
			}
		}
	}

	void on_update(float delta) override {
		if (is_fading)
		{
			if (is_fading_in)
			{
				fade_alpha -= static_cast<BYTE>(fade_speed);
				if (fade_alpha <= target_alpha)
				{
					fade_alpha = target_alpha;
					is_fading = false;
				}
			}
			else {
				fade_alpha += static_cast<BYTE>(fade_speed);
				if (fade_alpha >= target_alpha)
				{
					fade_alpha = target_alpha;
					is_fading = false;
				}
			}
			if (fade_alpha >= 250)
			{
				fade_alpha = 255;
			}
		}

		if (para_trigger)
		{
			updateScene();
		}

		static_ui_manager.onUpdate(delta);
		content_manager.onUpdate(delta);

		camera.onUpdate(delta);
	}

	void on_draw() override {
		auto func = [this]() {
			putimage_alpha(0, 0, effectAtlas.get("shadow"));
			handleFilter();

			putimage_alpha(
				static_cast<int>((getwidth() - uiAtlas.get("dialog_box")->getwidth()) / 2 - camera.getPos().x),
				static_cast<int>(getheight() - uiAtlas.get("dialog_box")->getheight() * 1.2 - camera.getPos().y),
				uiAtlas.get("dialog_box")
			);

			if (!static_ui_manager.empty())
			{
				putimage_alpha(
					5,
					static_cast<int>(getheight() - uiAtlas.get("speaker_box")->getheight() * 1.2 - camera.getPos().y),
					uiAtlas.get("speaker_box")
				);

				static_ui_manager.onDraw(camera.getPos());
			}
			content_manager.onDraw(camera.getPos());
			};

		std::string type = xml_manager.para_list[current_paragraph].type;

		if (type == "Option")
		{
			func();
			putimage_alpha(0, 0, uiAtlas.get("black"), 200);
			button_manager.onDraw();
		}
		else if (type != "Nar") {
			if (type == "Chat")
			{
				background_manager.onDraw(camera.getPos(),backgroundAtlas);
				character_manager.onDraw(camera.getPos());
			}
			else {
				cg_manager.onDraw(camera.getPos(),cgAtlas);
			};
			func();
		}
		else
		{
			content_manager.onDraw(camera.getPos());
		}

		putimage_alpha(0, 0, uiAtlas.get("black"), fade_alpha);
	}

	void on_exit() override {
		audio_manager.stopBgm();
		audio_manager.clearList();
		backgroundAtlas.clear();
		cgAtlas.clear();
		characterAtlas.clear();
	}

	void updateScene() {
		if (is_fading) {
			return; // 如果正在淡入淡出，忽略本次更新请求
		}
		else
		{
			std::string type = xml_manager.para_list[current_paragraph].type;
			ps_content.centered = false;

			handleAudio();

			if (type == "Option")
			{
				// 处理 option
				handleOptions();
			}
			else if (type != "Nar") {
				static_ui_manager.clearList();
				handleStaticUi();
				if (type == "Chat")
				{
					handleChar();
					handleBg();
				}
				else {
					handleCg();
				}
				handleContent(getwidth() - getwidth() * 0.82, getheight() - getheight() / 3.5);
			}
			else
			{
				ps_content.centered = true;
				handleContent(getwidth() / 2, getheight() / 2 - 45, 1);
			}

			para_trigger = false;

			audio_manager.setSfxVolume(48);
			audio_manager.playAllLoadedChunk();
		}
	}

	void handleBg() {
		//bg
		if (!xml_manager.para_list[current_paragraph].background.empty())
		{
			fadeTo(255, 0);
			background_manager.changeBg(xml_manager.para_list[current_paragraph].background);
		}
	}
	void handleCg() {
		//cg
		if (!xml_manager.para_list[current_paragraph].cg.empty())
		{
			fadeTo(255, 0);
			cg_manager.changeBg(xml_manager.para_list[current_paragraph].cg);
		}
	}
	void handleAudio() {
		//chunk
		if (!xml_manager.para_list[current_paragraph].chunk_list.empty())
		{
			const auto& current_chunk_array = xml_manager.para_list[current_paragraph].chunk_list;
			audio_manager.clearList();
			for (auto ptr : current_chunk_array)
			{
				audio_manager.addChunk(ptr);
			}
		}

		//bgm
		if (!xml_manager.para_list[current_paragraph].bgm.empty())
		{
			audio_manager.setBgmVolume(24);
			audio_manager.setBgm(xml_manager.para_list[current_paragraph].bgm);
		}
	}
	void handleOptions() {
		//options
		const auto& current_btn_array = xml_manager.para_list[current_paragraph].option_list;

		button_manager.ClearAll();
		int index = 0;
		for (auto ptr : current_btn_array)
		{
			if (!ptr.content.empty())
			{
				int start_y = 50 + index * button_height + index * button_spacing;
				button_manager.AddNewButton(
					static_cast<int>(getwidth() / 2 - 325 - camera.getPos().x),
					static_cast<int>(start_y - camera.getPos().y),
					static_cast<int>(getwidth() / 2 + 325 - camera.getPos().x),
					static_cast<int>(start_y + button_height - camera.getPos().y),
					string_to_wstring(ptr.content).c_str(),
					index
				);
				++index;
			}
		}
		// 在设置新回调前先清除旧回调
		for (auto& btn : button_manager.getList()) {
			btn->SetClickedCallBack(nullptr);
		}
		index = 0;
		for (auto& ptr : button_manager.getList())
		{
			button_manager.getList()[index]->SetClickedCallBack([this, index]() {
				current_paragraph = xml_manager.para_list[current_paragraph].option_list[index].next;
				is_faded = false;
				para_trigger = true;
				button_manager.ClearAll();
				});
			++index;
		}
	}
	void handleChar() {
		//character
		const auto& current_char_array = xml_manager.para_list[current_paragraph].char_list;
		
		character_manager.clearList();

		POINT pos;
		for (size_t i = 0; i < current_char_array.size(); ++i)
		{
			if (!current_char_array[i].image.empty()) {
				pos.x = current_char_array[i].pos.x;
				pos.y = current_char_array[i].pos.y;
				std::string img = current_char_array[i].image;
				character_manager.addRole(pos, img);
			}
		}
	}

	void handleStaticUi() {
		static_ui_manager.clearList();

		//identity
		if (!xml_manager.para_list[current_paragraph].identity.empty())
		{
			std::wstring identity = string_to_wstring(xml_manager.para_list[current_paragraph].identity);

			Vector2 pos;
			pos.x = getwidth() - getwidth() * 0.98;

			settextstyle(&ps_identity.lf);

			pos.y = getheight() * 0.75;

			static_ui_manager.addPrinter(identity, pos, 0, ps_identity);
		}

		//speaker
		if (!xml_manager.para_list[current_paragraph].speaker.empty())
		{
			std::wstring speaker = string_to_wstring(xml_manager.para_list[current_paragraph].speaker);

			Vector2 pos;
			pos.x = getwidth() - getwidth() * 0.98;

			settextstyle(&ps_speaker.lf);
			
			pos.y = getheight() * 0.69;

			static_ui_manager.addPrinter(speaker, pos, 0, ps_speaker);
		}
	}
	void handleContent(int x, int y, int flag = 0) {
		//content
		if (!xml_manager.para_list[current_paragraph].content.empty())
		{
			content_manager.clearList();
			std::wstring content = string_to_wstring(xml_manager.para_list[current_paragraph].content);
			settextstyle(&ps_content.lf);
			Vector2 pos;
			pos.x = x;
			pos.y = y;
			content_manager.addPrinter(content, pos, 0.03f, ps_content);
		}
		else
		{
			std::cout << "ERROR Paragraph doesn't include Content." << "\n";
		}
	}

	void handleFilter() {
		//filter
		if (!xml_manager.para_list[current_paragraph].filter.empty())
		{
			putimage_alpha(
				static_cast<int>(0 - camera.getPos().x),
				static_cast<int>(0 - camera.getPos().y),
				effectAtlas.get(xml_manager.para_list[current_paragraph].filter));
		}
	}

	void fadeTo(float begin_alpha, float end_alpha) {
		if (!is_faded)
		{
			target_alpha = end_alpha;
			if (begin_alpha < end_alpha)
			{
				is_fading_in = false;
				
			}
			else
			{
				is_fading_in = true;
			}
			fade_alpha = begin_alpha;
			is_fading = true;
			is_faded = true;
		}
	}

private:
	printerStyle ps_identity;
	printerStyle ps_speaker;
	printerStyle ps_content;

	BackgroundManager background_manager;
	BackgroundManager cg_manager;

	CharacterManager character_manager;

	XMLManager xml_manager;

	PrinterManager content_manager;
	PrinterManager static_ui_manager;

	ButtonManager button_manager;

	AudioManager audio_manager;

	bool para_trigger = true;

	int current_paragraph;

	bool is_faded = false;
	bool is_fading = false;
	bool is_fading_in;
	float target_alpha;
	BYTE fade_alpha = 0;
	float fade_speed = 15;

	Timer t;
};