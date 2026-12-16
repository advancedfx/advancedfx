#pragma once

#include <windows.h>
#include <cstdint>
#include <string>
#include <vector>
#include "addresses.h"

void HookPanoramaClient(HMODULE clientDll);
void HookPanorama(HMODULE panoramaDll);

namespace CS2 {
// https://github.com/danielkrupinski/Osiris
	namespace PanoramaUIPanel {
		inline AfxAddr panelId() {
			return AFXADDR_GET(cs2_client_CUIPanel_m_pchID_offset);
		}
		inline AfxAddr children() {
			return AFXADDR_GET(cs2_client_CUIPanel_m_vecChildren_offset);
		}
		inline AfxAddr panelStyle() {
			return AFXADDR_GET(cs2_client_CUIPanel_m_PanelStyle_offset);
		}
		inline AfxAddr classes() {
			return AFXADDR_GET(cs2_client_CUIPanel_m_vecClasses_offset);
		}
	}

	namespace Panorama {
		std::vector<u_char*> GetRootPanels(const char* windowName = nullptr);
		u_char* GetRootPanel(const char* name = "CSGOHud");
		short MakeSymbol(int type, const char* name);
		short FindSymbol(int type, const char* name);
		const char* ResolveSymbol(int type, short symbol);

		std::vector<u_char*> FindPanels(u_char* rootPanel, const char* id, const char* className, const std::vector<std::string>& cssClasses);
		std::vector<u_char*> FindPanels(const std::vector<u_char*>& rootPanels, const char* id, const char* className, const std::vector<std::string>& cssClasses);
	}
};

void SetDeathNoticeBorderColor(uint32_t value);
void SetDeathNoticeBackgroundColor(uint32_t value);
void SetDeathNoticeLocalBackgroundColor(uint32_t value);
void SetDeathNoticeCTColor(uint32_t value);
void SetDeathNoticeTColor(uint32_t value);

void SetHudReticleWashColorT(uint32_t value);
void SetHudReticleWashColorCT(uint32_t value);
