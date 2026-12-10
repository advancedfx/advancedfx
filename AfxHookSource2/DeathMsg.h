#pragma once

#include <windows.h>
#include "addresses.h"

void HookDeathMsg(HMODULE clientDll);
void HookPanorama(HMODULE panoramaDll);

struct currentGameCamera {
	double origin[3];
	double angles[3];
	float time;
};

extern currentGameCamera g_CurrentGameCamera;

namespace CS2 {
// https://github.com/danielkrupinski/Osiris
	namespace PanoramaUIPanel {
		// See addresses.h for the member offsets.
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
};
