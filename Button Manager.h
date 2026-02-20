#pragma once
#include <iostream>
#include <easyX.h>
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include "ImageUtils.h"

extern Atlas uiAtlas;

class Button
{
public:
	Button(int x1, int y1, int x2, int y2, std::wstring str, int id) {
		pos1.x = x1;
		pos1.y = y1;
		pos2.x = x2;
		pos2.y = y2;
		Str = str;
		ID = id;
	}
	~Button() = default;

	std::function<void()> OnClicked;

	void SetClickedCallBack(std::function<void()> callback) {
		OnClicked = callback;
	}

	void onDraw() {
		int color;
		settextcolor(RGB(45, 45, 45));
		switch (onhover)
		{
		case false:
			color = WHITE;
			putimage_alpha(
				(pos2.x - pos1.x) / 2 + pos1.x - uiAtlas.get("option_box")->getwidth() / 2 + 2,
				(pos2.y - pos1.y) / 2 + pos1.y - uiAtlas.get("option_box")->getheight() / 2 + 2,
				uiAtlas.get("option_box")
			);
			break;
		case true:
			color = BLACK;
			putimage_alpha(
				(pos2.x - pos1.x) / 2 + pos1.x - uiAtlas.get("option_box")->getwidth() / 2 + 2,
				(pos2.y - pos1.y) / 2 + pos1.y - uiAtlas.get("option_box")->getheight() / 2 + 2,
				uiAtlas.get("option_box_hover")
			);
			break;
		default:
			break;
		}
		outtextxy((pos2.x - pos1.x) / 2 + pos1.x - textwidth(Str.c_str()) / 2 + 2, (pos2.y - pos1.y) / 2 + pos1.y - textheight(Str.c_str()) / 2 + 2, Str.c_str());
		settextcolor(color);
		outtextxy((pos2.x - pos1.x) / 2 + pos1.x - textwidth(Str.c_str()) / 2, (pos2.y - pos1.y) / 2 + pos1.y - textheight(Str.c_str()) / 2, Str.c_str());
	}

	bool ProcessEvent(const ExMessage& msg) {
		if ((msg.x >= pos1.x && msg.x <= pos2.x) && (msg.y >= pos1.y && msg.y <= pos2.y))
		{
			onhover = true;
			if (msg.message == WM_LBUTTONUP)
			{
				OnClicked();
				return true;
			}
			else
			{
				return false;
			}
		}
		else
		{
			onhover = false;
			return false;
		}
	}
	Vector2 pos1;
	Vector2 pos2;
	bool onhover = false;

private:
	std::wstring Str;
	int ID;
};

class ButtonManager
{
public:
	ButtonManager() = default;
	~ButtonManager() = default;

	void AddNewButton(int x1, int y1, int x2, int y2, const std::wstring& str, int id) {
		list.push_back(std::make_unique<Button>(x1, y1, x2, y2, str, id));
	}

	void onDraw() {
		for (auto& button : list)
		{
			button->onDraw();
		}
	}

	// 修改 CheckCol 方法，让它只检测不执行
	bool CheckCol(const ExMessage& msg, bool handleClick = false) {
		for (auto& button : list) {
			if ((msg.x >= button->pos1.x && msg.x <= button->pos2.x) &&
				(msg.y >= button->pos1.y && msg.y <= button->pos2.y)) {
				button->onhover = true;

				if (handleClick && msg.message == WM_LBUTTONUP) {
					button->OnClicked();
					return true;
				}
			}
			else {
				button->onhover = false;
			}
		}
		return false;
	}

	void ClearAll() {
		list.clear();
	}

	std::vector<std::unique_ptr<Button>>& getList() {
		return list;
	}

private:
	std::vector<std::unique_ptr<Button>> list;
};