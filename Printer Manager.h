#pragma once
#include <iostream>
#include <easyX.h>
#include <vector>
#include <string>
#include "Vector2.h"

struct printerStyle {
	LOGFONT lf = {};  // 清零初始化
	COLORREF textColor = WHITE;  // 默认白色
	COLORREF shadowColor = BLACK;      // 默认黑色阴影
	bool centered = false;                    // 默认不居中
	Vector2 shadowOffset = { 2, 1 };            // 默认阴影偏移
	bool useShadow = true;     // 是否启用阴影
};

class Printer
{
public:
	Printer(const std::wstring& str, Vector2 pos, float Speed, const printerStyle& ps) {
		timer = 0.0f;
		speed = Speed;
		settextstyle(&PS.lf);
		charHeight = textheight(L"国");
		PS = ps;

		int line_count = std::count(str.begin(), str.end(), L'\n') + 1;

		p_line line;
		int str_begin = 0;
		int str_end;
		for (size_t i = 0; i < line_count; i++)
		{
			if (i == line_count - 1)
			{
				str_end = str.length() - str_begin;
			}
			else {
				str_end = str.find(L"\n", str_begin) - str_begin;
			}
			line.str = str.substr(str_begin, str_end);
			str_begin = str.find(L"\n", str_begin) + 1;
			line.pos.x = pos.x;
			line.pos.y = pos.y + i * (charHeight + 10);
			if (speed == 0)
			{
				line.index = line.str.length();
			}
			else
			{
				line.index = 0;
			}
			print_list.push_back(line);
		}
		current_line = 0;
	}
	~Printer() = default;

	struct p_line {
		std::wstring str;
		COLORREF Fontcolor;
		Vector2 pos;
		int index;
	};

	void onUpdate(float delta) {
		settextstyle(&PS.lf);
		int index = 0;
		for (auto& ptr : print_list)
		{
			if (index == current_line)
			{
				if (ptr.index < ptr.str.length())
				{
					timer += delta;
					while (timer >= speed)
					{
						timer -= speed;
						ptr.index++;
					}
				}
				else if (current_line < print_list.size())
				{
					current_line++;
				}
			}
			++index;
		}
	}

	void onDraw(const Vector2& vec) {
		settextstyle(&PS.lf);
		
		auto prt = [vec](p_line& ptr, Vector2 offset, bool mid) {
				if (mid)
				{
					outtextxy(
						static_cast<int>(ptr.pos.x - textwidth(ptr.str.substr(0, ptr.index).c_str()) / 2 + offset.x - vec.x),
						static_cast<int>(ptr.pos.y - textheight(ptr.str.substr(0, ptr.index).c_str()) / 2 + offset.y - vec.y),
						ptr.str.substr(0, ptr.index).c_str()
					);
				}
				else {
					outtextxy(
						static_cast<int>(ptr.pos.x + offset.x - vec.x),
						static_cast<int>(ptr.pos.y + offset.y - vec.y),
						ptr.str.substr(0, ptr.index).c_str()
					);
				}
			};

		int index = 0;
		for (auto ptr : print_list)
		{
			if (PS.useShadow)
			{
				settextcolor(PS.shadowColor);
				prt(ptr, PS.shadowOffset, PS.centered);
			}
			settextcolor(PS.textColor);
			prt(ptr, Vector2(0, 0), PS.centered);
			++index;
		}
	}

	bool IsPrintDone() {
		// 应该检查是否所有行都显示完了
		return current_line >= print_list.size() &&
			(print_list.empty() || print_list.back().index >= print_list.back().str.length());
	}

	void doneStrProcess() {
		// 立即完成所有行的显示
		for (auto& line : print_list) {
			line.index = line.str.length();
		}
		current_line = print_list.size();
		speed = 0;
	}

private:
	std::vector<p_line> print_list;

	int current_line;

	printerStyle PS;

	int charHeight;

	float timer;
	float speed;
};

class PrinterManager
{
public:
	PrinterManager() = default;
	~PrinterManager() = default;

	void addPrinter(const std::wstring& str, Vector2 pos, float speed, const printerStyle& ps = {}) {
		list.push_back(std::make_unique<Printer>(str, pos, speed, ps));
	}

	void onUpdate(float delta){
		for (auto& ptr : list)
		{
			if (!ptr->IsPrintDone()) {
				ptr->onUpdate(delta);
			}
		}
	}

	void onDraw(const Vector2& vec) {
		for (auto& ptr : list)
		{
			ptr->onDraw(vec);
		}
	}

	bool IsPrintDone(int num) const {
		return list[num]->IsPrintDone();
	}

	void doneStrProcess(int num) {
		list[num]->doneStrProcess();
	}

	void clearList() {
		list.clear();
	}

	bool empty() {
		return list.empty();
	}

private:
	std::vector<std::unique_ptr<Printer>> list;
};