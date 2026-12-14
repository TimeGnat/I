#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <math.h>

using namespace std;

inline vector<string> split(const string& text, char symbol)
{
	vector<string> lines;
	string line;

	for (size_t i = 0; i < text.size(); ++i)
	{
		if (text[i] == symbol)
		{
			lines.push_back(std::move(line));
			line.clear();
		}
		else
		{
			line.push_back(text[i]);
		}
	}

	if (!line.empty())
	{
		lines.push_back(std::move(line));
	}

	return lines;
}


inline const char* to_char(std::string& text)
{
	return text.c_str();
}

inline bool start_with(const string& text, const char& symbol)
{
	return !text.empty() && text.front() == symbol;
}


inline bool end_with(const string& text, const char& symbol)
{
	return !text.empty() && text.back() == symbol;
}



inline bool is_number(std::string_view text)
{
	if (text.empty()) return false;

	size_t start = 0;
	if (text[0] == '-')
	{
		if (text.size() == 1) return false; // Одиночный '-' это оператор, а не число
		start = 1;
	}

	for (size_t i = start; i < text.size(); ++i)
	{
		if (text[i] < '0' || text[i] > '9')
		{
			return false;
		}
	}
	return true;
}

inline int to_int(std::string_view value)
{
	if (!is_number(value)) return 0;

	int number = 0;
	bool is_negative = (value[0] == '-');
	size_t start = is_negative ? 1 : 0;

	for (size_t i = start; i < value.size(); ++i)
	{
		number = number * 10 + (value[i] - '0');
	}

	return is_negative ? -number : number;
}
template <typename T>
inline void prepare_data(int size, std::vector<T>& output) {
	output.reserve(size);
}
