#pragma once
#include <iostream>
#include <easyx.h>
#include <vector>
#include <memory>
#include "Vector2.h"
#include "Camera.h"
#include "StringUtils.h"
#include "Printer Manager.h"

extern LOGFONT lf_48;
extern LOGFONT lf_32;
extern LOGFONT lf_24;

class LevelBox
{
public:
	LevelBox(const Vector2& pos, int id, bool is_played, const std::string& name, const std::string& desc, const std::string& path) {
		Pos = pos;
		Id = id;
		isPlayed = is_played;
		Name = string_to_wstring(name);
		Desc = string_to_wstring(desc);
		Path = path;

		isHover = false;

		ps.lf = lf_24;

		p.addPrinter(Name, Vector2(Pos.x, Pos.y ), 0, ps);
		p.addPrinter(Desc, Vector2(Pos.x, Pos.y + textheight(L"国") + 10), 0, ps);
	}
	~LevelBox() = default;

	std::function<void()> OnClicked;

	void SetClickedCallBack(std::function<void()> callback) {
		OnClicked = callback;
	}

	void onInput(const ExMessage& msg) {
		if ((msg.x >= Pos.x && msg.x <= Pos.x + box_width) && (msg.y >= Pos.y && msg.y <= Pos.y + box_height))
		{
			isHover = true;
			if (msg.message == WM_LBUTTONUP)
			{
				OnClicked();
			}
		}
		else
		{
			isHover = false;
		}
	}

	void onDraw(const Vector2& cam) {
		if (isHover)
		{
			setfillcolor(LIGHTGRAY);
		}
		else {
			if (!isPlayed)
			{
				setfillcolor(RGB(180,180,0));
			}
			else {
				setfillcolor(RGB(0, 180, 0));
			}
		}
		fillrectangle(Pos.x - cam.x, Pos.y - cam.y, Pos.x - cam.x + box_width, Pos.y - cam.y + box_height);
		settextcolor(BLACK);
		p.onDraw(cam);
	}

	Vector2 getPos() const {
		return Pos;
	}

	const std::string& getPath() const {
		return Path;
	}

	bool getIsPlayed() const {
		return isPlayed;
	}

private:
	Vector2 Pos;
	int Id;
	bool isPlayed;
	std::wstring Name;
	std::wstring Desc;
	std::string Path;

	const int box_width = 200;
	const int box_height = 125;

	bool isHover;

	PrinterManager p;
	printerStyle ps;
};

class SelectBoxManager
{
public:
	SelectBoxManager() = default;
	~SelectBoxManager() = default;

	void addLevel(const Vector2& pos, int id, bool is_played, const std::string& name, const std::string& desc, const std::string& path) {
		list.push_back(std::make_unique<LevelBox>(pos, id, is_played, name, desc, path));
	}

	void onInput(const ExMessage& msg) {
		for (auto& ptr : list)
		{
			ptr->onInput(msg);
		}
	}

	void onDraw(const Vector2& cam) {
		Vector2 l0;
		Vector2 l1;

		// 循环到倒数第二个元素，这样 i+1 就不会越界
		for (size_t i = 0; i < list.size() - 1; ++i) {
			// 绘制当前元素
			list[i]->onDraw(cam);

			// 获取当前元素和下一个元素的位置来画线
			l0 = list[i]->getPos();
			l1 = list[i + 1]->getPos(); // 现在可以安全访问 i+1
			setlinecolor(WHITE);
			line(l0.x, l0.y + 50, l1.x, l1.y + 50);
		}

		for (auto& ptr : list)
		{
			ptr->onDraw(cam);
		}
	}

	std::vector<std::unique_ptr<LevelBox>>& getList() {
		return list;
	}

	void clearAll() {
		for (auto& ptr : list)
		{
			ptr = nullptr;
		}
		list.clear();
	}

private:
	std::vector<std::unique_ptr<LevelBox>> list;
};