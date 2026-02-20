#pragma once
#include <iostream>
#include <string>
#define _SILENCE_CXX17_CODECVT_HEADER_DEPRECATION_WARNING
#include <locale>
#include <codecvt>

inline std::wstring string_to_wstring(const std::string& str) {
	std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
	return converter.from_bytes(str);
}

// 最直接的实现，每一步都能看懂
std::string replaceBackslashN(const std::string& input) {
	std::string output;

	// 遍历输入字符串的每个字符
	for (size_t i = 0; i < input.length(); i++) {
		// 检查当前位置是否是 "\n"
		if (input[i] == '\\' && i + 1 < input.length() && input[i + 1] == 'n') {
			// 是 "\n"，添加真正的换行符
			output += '\n';
			i++; // 跳过'n'字符
		}
		else {
			// 不是 "\n"，直接复制字符
			output += input[i];
		}
	}

	return output;
}