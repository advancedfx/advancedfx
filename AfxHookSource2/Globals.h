#pragma once
#include <Windows.h>
#include "../shared/binutils.h"
#include "../shared/MirvInput.h"
#include "WrpConsole.h"

#define STRINGIZE(x) STRINGIZE2(x)
#define STRINGIZE2(x) #x
#define MkErrStr(file,line) "Problem in " file ":" STRINGIZE(line)

extern void ErrorBox(char const * messageText);

extern void ErrorBox();

namespace afxUtils {
	struct RGBA {
		uint8_t r;
		uint8_t g;
		uint8_t b;
		uint8_t a;
	};
	std::string createTable(std::vector<std::vector<std::string>>& rows, char* delimiter, char* emptyRowDelimiter);
	std::vector<std::string> splitString(const std::string& str, const std::string& delimiter);
	std::string rgbaToHex(std::string str, std::string delim);
	uint32_t hexStrToInt(std::string str);
	uint32_t rgbaToHex(RGBA& color);
	std::string stringToLowerCase(const char* s);
}
