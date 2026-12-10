#pragma once

#include <windows.h>

void HookDeathMsg(HMODULE clientDll);

struct currentGameCamera {
	double origin[3];
	double angles[3];
	float time;
};

extern currentGameCamera g_CurrentGameCamera;
