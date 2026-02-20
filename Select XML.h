#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <easyX.h>
#include <vector>
#include <array>
#include "Vector2.h"
#include "pugixml.hpp"
#include "Character Manager.h"
#include "StringUtils.h"

class XML_Level
{
public:

	struct Level
	{
		Vector2 pos;
		int id;
		bool is_played;
		std::string name;
		std::string desc;
		std::string path;
	};

	XML_Level() = default;
	~XML_Level() = default;

	void loadXML(const std::string& path) {
		pugi::xml_document doc;
		doc.load_file(path.c_str());
		list.clear();
		int index = 0;
		for (pugi::xml_node& node : doc.child("Leader").children("Script"))
		{
			Level l;

			l.pos.x = node.attribute("x").as_int();
			l.pos.y = node.attribute("y").as_int();

			l.id = node.attribute("id").as_int();
			l.is_played = node.attribute("played").as_bool();
			l.name = node.child("Name").text().as_string();
			l.desc = node.child("Desc").text().as_string();
			l.path = node.child("Path").text().as_string();

			list.push_back(std::move(l));
			++index;
		}
	}

	std::vector<Level> list;

private:
};