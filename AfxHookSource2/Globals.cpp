#define NOMINMAX
#include "Globals.h"
#include <sstream>
#include <iomanip> 
#include <algorithm>
#include <bitset>

void ErrorBox(char const * messageText) {
	MessageBoxA(0, messageText, "Error - AfxHookSource2", MB_OK|MB_ICONERROR);
}

void ErrorBox() {
	ErrorBox("Something went wrong.");
}

// feel free to move it in more appropriate place
namespace afxUtils {
	std::string createTable(std::vector<std::vector<std::string>>& rows, char* delimiter, char* emptyRowDelimiter) {
		std::vector<size_t> columnWidths(rows[0].size(), 0);
		
		int totalWidth = 0;
		int delimiterLength = delimiter ? strlen(delimiter) : 0;

		if(!emptyRowDelimiter) emptyRowDelimiter = " ";

		for (auto& row : rows) {
			if (row.empty()) continue;
			for (size_t i = 0; i < row.size(); ++i) {
				if (i >= columnWidths.size()) {
					columnWidths.resize(i + 1, 0);
				}
                size_t oldWidth = columnWidths[i];
                columnWidths[i] = std::max(columnWidths[i], row[i].size());
                totalWidth += columnWidths[i] - oldWidth;
			}
		}

		totalWidth += delimiterLength * (columnWidths.size() - 1);

		std::ostringstream stream;

		for (auto& row : rows) {
			if (row.empty()){
				stream << std::setw(totalWidth) << std::setfill('=') << "" << std::endl;
				continue;
			}
			for (size_t i = 0; i < row.size(); ++i) {
				stream << std::left << std::setw(columnWidths[i]) << std::setfill(' ') << row[i];
				if (i < row.size() - 1) {
					stream << delimiter;
				}
			}
			stream << std::endl;
		}

		return stream.str();
	};

	std::vector<std::string> splitString (const std::string& str, const std::string& delimiter)
	{
		std::vector<std::string> result;
		if (delimiter.empty()) {
			result.push_back(str);
			return result;
		}

		size_t start = 0;
		size_t end;
		while ((end = str.find(delimiter, start)) != std::string::npos) {
			result.emplace_back(str.substr(start, end - start));
			start = end + delimiter.length();
		}

		result.emplace_back(str.substr(start));

		return result;
	}

	std::string rgbaToHex(std::string str, std::string delim)
	{
		std::string result = "";
		auto array = splitString(str, delim);

		if (array.size() != 4) 
		{
			std::string arrayValue;
			for (int i = 0; i < array.size(); ++i)
			{
				arrayValue.append(array[i]); 
				if (i < array.size() - 1) arrayValue.append(delim);
			};
			advancedfx::Warning(
				"Error: cannot parse %s\n"
				"Expected 4 values.\n"
				, arrayValue.c_str()
			);

			return result; 
		};
		
		for (std::string item : array)
		{
			int val = -1;
			try { val = std::stoi(item); } catch (...) { };

			if (val < 0 || val > 255) 
			{
				advancedfx::Warning(
					"Error: cannot parse %s\n"
					"Expected a number between 0 and 255 (inclusive).\n"
					, item.c_str()
				);

				result = "";
				return result; 
			};

			std::stringstream stream;
			stream << std::setfill('0') << std::setw(2) << std::hex << val;
			result.append(stream.str());
		};
		
		return result;
	};

	// string length must be 8
	uint32_t hexStrToInt(std::string str)
	{
		if (str.length() != 8) return 0;

		uint32_t result = 0;
		std::stringstream stream;
		// backwards due to endianness
		stream << std::hex << str.substr(6, 2) << str.substr(4, 2) << str.substr(2, 2) << str.substr(0, 2);
		stream >> result;

		return result;
	}

	uint32_t rgbaToHex(RGBA& color) {
		return	((uint32_t)(color.a) << 24) | 
				((uint32_t)(color.b) << 16) |
				((uint32_t)(color.g) << 8)  | 
				 (uint32_t)(color.r);
	}

	std::string stringToLowerCase(const char* s) {
		std::string out(s);
		std::transform(out.begin(), out.end(), out.begin(), [](u_char c) { return (char)(std::tolower(c)); });
		return out;
	}
};
