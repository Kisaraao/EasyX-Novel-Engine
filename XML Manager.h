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

class XMLManager
{
public:

	struct paraChar {
		std::string image;
		Vector2 pos;
	};
	struct paraOption {
		std::string content;
		int next;
	};
	struct ParagraphData {
		std::string type;
		int id;
		std::string background;
		std::string cg;
		std::string scene_name;
		std::array<std::string, 5> chunk_list;
		std::string bgm;
		std::array<paraOption, 10> option_list;
		std::array<paraChar, 10> char_list;
		std::string identity;
		std::string speaker;
		std::string content;
		std::string effect;
		std::string filter;
		int next;
	};

	XMLManager() = default;
	~XMLManager() = default;

	void loadXML(const std::string& path) {
		pugi::xml_document doc;
		doc.load_file(path.c_str());
		para_list.clear();
		int index = 0;
		for (pugi::xml_node& node : doc.child("Script").children("Dialogue"))
		{
			ParagraphData p;
			p.type = node.attribute("type").as_string("");
			p.id = node.attribute("id").as_int();
			p.filter = node.attribute("filter").as_string("");
			p.next = node.attribute("next").as_int(-1);

			p.effect = node.child("Effect").text().as_string("");

			if (!node.child("Audio").empty())
			{
				//chunk
				if (!node.child("Audio").children("Chunk").empty())
				{
					int chunk_index = 0;
					for (pugi::xml_node& chunk : node.child("Audio").children("Chunk"))
					{
						p.chunk_list[chunk_index] = chunk.text().as_string("");
						++chunk_index;
					}
				}
				//bgm
				if (!node.child("Audio").child("Bgm").empty())
				{
					p.bgm = node.child("Audio").child("Bgm").text().as_string("");
				}
			}

			if (p.type == "Option")
			{
				if (!node.child("Option").empty())
				{
					int option_index = 0;
					for (pugi::xml_node& op : node.child("Option").children("Button"))
					{
						p.option_list[option_index].next = op.attribute("next").as_int();
						p.option_list[option_index].content = op.text().as_string("");
						++option_index;
					}
				}
			}
			else {
				if (p.type != "Nar")
				{
					p.identity = node.child("Identity").text().as_string("");
					p.speaker = node.child("Speaker").text().as_string("");

					if (p.type == "Chat")
					{
						if (!node.child("Character").empty())
						{
							int character_index = 0;
							for (pugi::xml_node& ch : node.child("Character").children("Char"))
							{
								p.char_list[character_index].image = ch.attribute("img").as_string("");
								p.char_list[character_index].pos.x = ch.attribute("x").as_int(0);
								p.char_list[character_index].pos.y = ch.attribute("y").as_int(0);
								++character_index;
							}
						}
						p.scene_name = node.child("Background").attribute("name").as_string();
						p.background = node.child("Background").text().as_string("");
					}
					else
					{
						p.scene_name = node.child("Cg").attribute("name").as_string();
						p.cg = node.child("Cg").text().as_string("");
					}
				}

				std::string raw_content = node.child("Content").text().as_string("");
				p.content = replaceBackslashN(raw_content);
			}

			para_list.push_back(std::move(p));

			++index;
		}
	}

	bool hasNextParagraph(int current_para) {
		return current_para < para_list.size() - 1;
	}

	std::vector<ParagraphData> para_list;

private:
};