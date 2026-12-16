#pragma once

#include <windows.h>
#include <cstdint>
#include <string>
#include <vector>
#include "addresses.h"

#include "../deps/release/prop/cs2/sdk_src/public/tier1/utlvector.h"

void HookPanoramaClient(HMODULE clientDll);
void HookPanorama(HMODULE panoramaDll);

struct CUIPanel;

namespace CS2 {
	namespace Panorama {
		CUIPanel* GetRootPanel(const char* name = "CSGOHud");
		short MakeSymbol(int type, const char* name);

		std::vector<CUIPanel*> FindPanels(CUIPanel* rootPanel, const char* id, const char* className, const std::vector<std::string>& cssClasses);
		std::vector<CUIPanel*> FindPanels(const std::vector<CUIPanel*>& rootPanels, const char* id, const char* className, const std::vector<std::string>& cssClasses);

		const SOURCESDK::CS2::CUtlVector<CUIPanel*> * getPanelChildren(CUIPanel* panel);

	}
};

void SetDeathNoticeBorderColor(uint32_t value);
void SetDeathNoticeBackgroundColor(uint32_t value);
void SetDeathNoticeLocalBackgroundColor(uint32_t value);
void SetDeathNoticeCTColor(uint32_t value);
void SetDeathNoticeTColor(uint32_t value);

void SetHudReticleWashColorT(uint32_t value);
void SetHudReticleWashColorCT(uint32_t value);
