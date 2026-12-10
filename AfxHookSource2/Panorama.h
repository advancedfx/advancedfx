#pragma once

#include <windows.h>
#include <cstdint>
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
	}

	namespace Panorama {
		unsigned char* GetHudPanel();
		short MakeSymbol(int type, const char* name);

		unsigned char* FindChildInLayoutFile(unsigned char* parentPanel, const char* idToFind);
		std::vector<unsigned char*> FindChildrenInLayoutFileByClassName(unsigned char* parentPanel, const char* classNameToFind);
		void PrintChildren(const char* parentId);
	}
};

void SetDeathNoticeBorderColor(uint32_t value);
void SetDeathNoticeBackgroundColor(uint32_t value);
void SetDeathNoticeLocalBackgroundColor(uint32_t value);
void SetDeathNoticeCTColor(uint32_t value);
void SetDeathNoticeTColor(uint32_t value);

void SetHudReticleWashColorT(uint32_t value);
void SetHudReticleWashColorCT(uint32_t value);
