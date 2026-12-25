#include "stdafx.h"

#include "Panorama.h"
#include "WrpConsole.h"
#include "Globals.h"
#include "addresses.h"

#include "../deps/release/Detours/src/detours.h"
#include "../deps/release/prop/cs2/sdk_src/public/tier1/utllinkedlist.h"
#include "../deps/release/prop/cs2/sdk_src/public/tier1/utlmap.h"
#include "../deps/release/prop/cs2/sdk_src/public/tier1/utlstring.h"
#include "../shared/StringTools.h"

#include <cstring>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

// credit https://github.com/danielkrupinski/Osiris
// for some of the panorama related code

typedef uint8_t CStyleSymbol;

struct CStyleProperty {
	const char* GetDescription(CStyleSymbol sym) {
		typedef const char* (__fastcall *fn_t)(void* This, CStyleSymbol sym);
		return ((fn_t)(*(void***)this)[AFXADDR_GET(cs2_panorama_CStyleProperty_GetDescription_vtable_idx)])(this, sym);
	}

	bool ParseValue (CStyleSymbol symbol, const char* value) {
		typedef bool (__fastcall * fn_t)(void * This, CStyleSymbol symbol, const char* value);
		return ((fn_t)(*(void***)this)[AFXADDR_GET(cs2_panorama_CStyleProperty_Parse_vtable_idx)])(this, symbol, value);
	}
};

typedef void (__fastcall * g_CPanelStyleSetPropertyOwned_t)(void * This, void * property);
typedef void (__fastcall * g_CPanelStyleClearProperty_t)(void * This, uint8_t symbol);
typedef void (__fastcall * g_CPanelStyleClearAllProperties_t)(void * This);
typedef void (__fastcall * g_CUIPanelApplyStyles_t)(void * This, bool applyChildren);
typedef void (__fastcall * g_CUIPanelAfterStylesApplied_t)(void * This, bool changed, uint8_t repaintLevel, bool children, bool applyChildStyles);
typedef void (__fastcall * g_CUIPanelMarkLayoutDirty_t)(void * This);

g_CPanelStyleSetPropertyOwned_t g_CPanelStyleSetPropertyOwned = nullptr;

bool g_PanoramaHooked = false;

u_char* g_pDeathNotice_BorderColor = nullptr;
u_char* g_pDeathNotice_BackgroundColor = nullptr;
u_char* g_pDeathNotice_LocalBackgroundColor = nullptr;
u_char* g_pDeathNotice_CTColor = nullptr;
u_char* g_pDeathNotice_TColor = nullptr;

struct IUIStyleFactory {
	bool BRegisteredAlias(CStyleSymbol sym) {
		typedef bool (__fastcall *fn_t)(void* This, CStyleSymbol sym);
		return ((fn_t)(*(void***)this)[AFXADDR_GET(cs2_panorama_IUIStyleFactory_BRegisteredAlias_vtable_idx)])(this, sym);
	}

	CStyleSymbol GetPropertyNameForAlias(CStyleSymbol sym) {
		typedef CStyleSymbol* (__fastcall *fn_t)(void* This, CStyleSymbol* out, CStyleSymbol sym);
		CStyleSymbol result = 0xFF;
		((fn_t)(*(void***)this)[AFXADDR_GET(cs2_panorama_IUIStyleFactory_GetPropertyNameForAlias_vtable_idx)])(this, &result, sym);
		return result;
	}

	CStyleProperty* CreateStyleProperty(CStyleSymbol sym) {
		typedef CStyleProperty* (__fastcall *fn_t)(void* This, CStyleSymbol sym);
		return ((fn_t)(*(void***)this)[AFXADDR_GET(cs2_panorama_IUIStyleFactory_CreateStyleProperty_vtable_idx)])(this, sym);
	}

	void FreeStyleProperty(CStyleProperty* prop) {
		typedef void (__fastcall *fn_t)(void* This, CStyleProperty* prop);
		((fn_t)(*(void***)this)[AFXADDR_GET(cs2_panorama_IUIStyleFactory_FreeStyleProperty_vtable_idx)])(this, prop);
	}

	const SOURCESDK::CS2::CUtlVector<SOURCESDK::CS2::CUtlString>& GetSortedPropertyAndAliasNames() {
		typedef const SOURCESDK::CS2::CUtlVector<SOURCESDK::CS2::CUtlString>* (__fastcall *fn_t)(void* This);
		return *((fn_t)(*(void***)this)[AFXADDR_GET(cs2_panorama_IUIStyleFactory_GetSortedPropertyAndAliasNames_vtable_idx)])(this);
	}
};

struct IUIEngine {
	IUIEngine** ppEngine = nullptr;

	IUIEngine* get() const {
		return ppEngine ? *ppEngine : nullptr;
	}

	IUIStyleFactory* GetUIStyleFactory() {
		auto engine = get();
		if (!engine) return nullptr;
		if (AFXADDR_INVALID == AFXADDR_GET(cs2_panorama_CUIEngine_UIStyleFactory_vtable_idx)) return nullptr;

		typedef IUIStyleFactory* (__fastcall *fn_t)(void* This);
		return ((fn_t)(*(void***)engine)[AFXADDR_GET(cs2_panorama_CUIEngine_UIStyleFactory_vtable_idx)])(engine);
		
	}

	const SOURCESDK::CS2::CUtlVector<u_char*> * GetWindows() {
		auto engine = get();
		if (!engine) return nullptr;
		const auto vecWindowsOffset = AFXADDR_GET(cs2_panorama_CUIEngine_m_vecWindows_offset);
		if (AFXADDR_INVALID == vecWindowsOffset) return nullptr;

		const auto windows = (const SOURCESDK::CS2::CUtlVector<u_char*>*)((u_char*)engine + vecWindowsOffset);
		return windows;
	}

	short MakeSymbol(int type, const char* name) {
		auto engine = get();
		if (!engine) return -1;
		if (AFXADDR_INVALID == AFXADDR_GET(cs2_client_CUIEngine_MakeSymbol_vtable_idx)) return -1;

		typedef short(__fastcall *fn_t)(void* This, int type, const char* name);
		return ((fn_t)(*(void***)engine)[AFXADDR_GET(cs2_client_CUIEngine_MakeSymbol_vtable_idx)])(engine, type, name);
	}

	short FindSymbol(int type, const char* name) {
		auto engine = get();
		if (!engine) return -1;
		if (AFXADDR_INVALID == AFXADDR_GET(cs2_client_CUIEngine_FindSymbol_vtable_idx)) return -1;

		typedef short(__fastcall *fn_t)(void* This, int type, const char* name);
		return ((fn_t)(*(void***)engine)[AFXADDR_GET(cs2_client_CUIEngine_FindSymbol_vtable_idx)])(engine, type, name);
	}

	const char* ResolveSymbol(int type, short symbol) {
		auto engine = get();
		if (!engine || -1 == symbol) return "";
		if (AFXADDR_INVALID == AFXADDR_GET(cs2_client_CUIEngine_ResolveSymbol_vtable_idx)) return nullptr;

		typedef const char*(__fastcall *fn_t)(void* This, int type, short symbol);
		return ((fn_t)(*(void***)engine)[AFXADDR_GET(cs2_client_CUIEngine_ResolveSymbol_vtable_idx)])(engine, type, symbol);
	}
} g_pUIEngine;

struct CPanel2D {
	const char* getClassName() {
		void * pClientClass = ((void * (__fastcall *)(void *)) (*(void***)this)[AFXADDR_GET(cs2_client_CPanel2D_GetClientClass_vtable_idx)]) (this);

		if(pClientClass) {
			return *(const char**)((unsigned char*)pClientClass + AFXADDR_GET(cs2_client_CPanel2D_ClientClass_pszName_offset));
		}

		return nullptr;
	}
};

struct StylePropertySymbolMap {
    typedef uint8_t* (__fastcall *Resolve_t)(uint8_t* out, const char* stylePropertyName);

    CStyleSymbol findSymbol(const char* stylePropertyName) {
        if (resolve) {
            uint8_t result = 0xFF;
            resolve(&result, stylePropertyName);
            return result;
        }

        if (!symbols) return 0xFF;

		for (int i = 0; i < symbols->numElements; ++i) {
            if (std::strcmp(symbols->memory[i].key.Get(), stylePropertyName) == 0)
                return symbols->memory[i].value;
        }

        return 0xFF;
    }

    Resolve_t resolve = nullptr;
    SOURCESDK::CS2::CUtlMap<SOURCESDK::CS2::CUtlString, uint8_t>* symbols = nullptr;
} g_PanoramaStylePropertySymbols;

void helpStyles_Console(const char* styleName) {
	auto factory = g_pUIEngine.GetUIStyleFactory();
	if (!factory) {
		advancedfx::Warning("AFXWARNING: Panorama style factory is unavailable.\n");
		return;
	}

	if (nullptr != styleName) {
		auto symbol = g_PanoramaStylePropertySymbols.findSymbol(styleName);
		CStyleProperty* property = symbol == 0xFF ? nullptr : factory->CreateStyleProperty(symbol);
		if (!property) {
			advancedfx::Warning("Unknown style property '%s'.\n", styleName);
			return;
		}

		const char* desc = property->GetDescription(symbol);
		if (nullptr != desc) {
			advancedfx::Message("%s\n", desc);
		} else {
			advancedfx::Message("No description available\n");
		}

		factory->FreeStyleProperty(property);
		return;
	}

	const auto& names = factory->GetSortedPropertyAndAliasNames();
	std::unordered_map<CStyleSymbol, const char*> symbolNames;

	for (int i = 0; i < names.Count(); ++i) {
		const char* name = names[i].Get();
		if (!name) continue;
		auto symbol = g_PanoramaStylePropertySymbols.findSymbol(name);
		if (symbol != 0xFF) symbolNames[symbol] = name;
	}

	for (int i = 0; i < names.Count(); ++i) {
		const char* name = names[i].Get();
		if (!name) continue;

		auto symbol = g_PanoramaStylePropertySymbols.findSymbol(name);
		if (factory->BRegisteredAlias(symbol)) {
			auto parent = factory->GetPropertyNameForAlias(symbol);
			auto it = symbolNames.find(parent);
			const char* parentName = it != symbolNames.end() ? it->second : "?";
			advancedfx::Message("%i/%i: %s (alias to %s)\n", i, symbol, name, parentName);
		} else {
			advancedfx::Message("%i/%i: %s\n", i, symbol, name);
		}
	}
}

struct CUIPanel {
	const char* getId () {
		return *(char**)(((u_char*)this) + AFXADDR_GET(cs2_client_CUIPanel_m_pchID_offset));
	}

	CPanel2D* getPanel2D () {
		return *(CPanel2D**)(((u_char*)this) + AFXADDR_GET(cs2_client_CUIPanel_m_pClientPanel_offset));
	}

	const SOURCESDK::CS2::CUtlVector<CUIPanel*> * getChildren() {
		return (SOURCESDK::CS2::CUtlVector<CUIPanel*>*)((u_char*)(this) + AFXADDR_GET(cs2_client_CUIPanel_m_vecChildren_offset));
	}

	u_char* getStyle() {
		return ((u_char*)this) + AFXADDR_GET(cs2_client_CUIPanel_m_PanelStyle_offset);
	}

	const SOURCESDK::CS2::CUtlVector<short>* getCssClassesSymbols () {
		return (const SOURCESDK::CS2::CUtlVector<short>*)(((u_char*)this) + AFXADDR_GET(cs2_client_CUIPanel_m_vecClasses_offset));
	}

	std::string getCssClassesString() {
		const auto classes = this->getCssClassesSymbols();
		int count = classes->Count();
		if (count <= 0 || !classes->Base()) return "";

		std::string out;
		for (int i = 0; i < count; ++i) {
			const char* name = g_pUIEngine.ResolveSymbol(0, (*classes)[i]);
			if (nullptr == name) continue;
			if (!out.empty()) out.push_back(' ');
			out.append(name);
		}

		return out;
	}

	bool setStyle(const char* name, const char* value) {
		auto factory = g_pUIEngine.GetUIStyleFactory();
		if (!factory || !g_CPanelStyleSetPropertyOwned) {
			advancedfx::Warning("Cannot set style.\n");
			return false;
		}

		auto symbol = g_PanoramaStylePropertySymbols.findSymbol(name);
		CStyleProperty* property = symbol == 0xFF ? nullptr : factory->CreateStyleProperty(symbol);

		if (!property) {
			advancedfx::Warning("Unknown style property '%s'.\n", name);
			return false;
		}

		if (!property->ParseValue(symbol, value)) {
			factory->FreeStyleProperty(property);
			advancedfx::Warning("Invalid value for style property '%s': %s\n", name, value);
			return false;
		}

		g_CPanelStyleSetPropertyOwned(this->getStyle(), property);
		return true;
	}

	bool clearStyle(const char* name) {
		auto symbol = g_PanoramaStylePropertySymbols.findSymbol(name);

		if (symbol == 0xFF) {
			advancedfx::Warning("Unknown style property '%s'.\n", name);
			return false;
		}

		if (auto factory = g_pUIEngine.GetUIStyleFactory()) {
			if (factory->BRegisteredAlias(symbol)) {
				auto parentSym = factory->GetPropertyNameForAlias(symbol);
				if (parentSym != 0xFF) symbol = parentSym;
			}
		}

		void* style = this->getStyle();
		((g_CPanelStyleClearProperty_t)(*(void***)style)[AFXADDR_GET(cs2_panorama_CPanelStyle_ClearProperty_vtable_idx)])(style, symbol);
		applyStyles();
		return true;
	}

	void clearAllStyles() {
		void* style = this->getStyle();
		((g_CPanelStyleClearAllProperties_t)(*(void***)style)[AFXADDR_GET(cs2_panorama_CPanelStyle_ClearAllProperties_vtable_idx)])(style);
		applyStyles();
	}

	void applyStyles() {
		((g_CUIPanelApplyStyles_t)(*(void***)this)[AFXADDR_GET(cs2_panorama_CUIPanel_ApplyStyles_vtable_idx)])(this, true);

		// Clearing already removes the computed property, so ApplyStyles sees no change and doesn't repaint.
		// Mirror what SetProperty does at the end: repaint and recompute the panel's cached "has property" flags.
		((g_CUIPanelAfterStylesApplied_t)(*(void***)this)[AFXADDR_GET(cs2_panorama_CUIPanel_AfterStylesApplied_vtable_idx)])(this, true, 0, true, false);

		// Mark layout dirty (sets panel+0x228 |= 3).
		((g_CUIPanelMarkLayoutDirty_t)(*(void***)this)[AFXADDR_GET(cs2_panorama_CUIPanel_MarkLayoutDirty_vtable_idx)])(this);
	}
};

namespace CS2 {
namespace Panorama {
	std::vector<CUIPanel*> GetRootPanels(const char* windowName) {
		std::vector<CUIPanel*> result;

		const auto rootPanelsOffset = AFXADDR_GET(cs2_panorama_CTopLevelWindow_m_listRootPanels_offset);
		const auto nameOffset = AFXADDR_GET(cs2_panorama_CTopLevelWindow_m_sName_offset);

		if (AFXADDR_INVALID == rootPanelsOffset || AFXADDR_INVALID == nameOffset) {
			return result;
		}

		const bool shouldMatchAll = (nullptr == windowName || '\0' == windowName[0] || 0 == _stricmp(windowName, "all"));

		const auto windows = g_pUIEngine.GetWindows();
		if (nullptr == windows) return result;

		int count = windows->Count();
		if (count <= 0 || !windows->Base()) return result;

		for (int i = 0; i < count; ++i) {
			u_char* win = (*windows)[i];
			if (!win) continue;

			if (!shouldMatchAll) {
				auto name = ((const SOURCESDK::CS2::CUtlString*)(win + nameOffset))->Get();
				if (!name || 0 != _stricmp(name, windowName)) continue;
			}

			const auto& list = *(const SOURCESDK::CS2::CUtlLinkedList<CUIPanel*>*)(win + rootPanelsOffset);
			if (!list.IsValid()) continue;

			for (auto idx = list.Head(); idx != list.InvalidIndex(); idx = list.Next(idx)) {
				auto panel = list[idx];
				if (panel && std::find(result.begin(), result.end(), panel) == result.end()) {
					result.emplace_back(panel);
				}
			}
		}

		return result;
	}

	CUIPanel* GetRootPanel(const char* name) {
		auto panels = GetRootPanels(name);
		return panels.empty() ? nullptr : panels[0];
	}

	short MakeSymbol(int type, const char* name) {
		return g_pUIEngine.MakeSymbol(type, name);
	}


	bool panelMatchesFilter(CUIPanel* panel, const char* id, const char* className, const std::vector<short>& cssClassSyms) {
		if (nullptr == panel) return false;

		// id + className both should match
		if (nullptr != id) {
			const auto panelId = panel->getId();
			if (nullptr == panelId || 0 != strcmp(panelId, id)) return false;
		}

		if (nullptr != className) {
			auto panel2D = panel->getPanel2D();
			auto panelClassName = panel2D ? panel2D->getClassName() : nullptr;
			if (nullptr == panelClassName || 0 != strcmp(panelClassName, className)) return false;
		}

		// should match all requested classes
		if (!cssClassSyms.empty()) {
			const auto classes = panel->getCssClassesSymbols();
			auto count = classes->Count();
			if (count <= 0 || !classes->Base()) return false;

			for (auto sym : cssClassSyms) {
				if (-1 == sym) return false;

				auto found = false;
				for (int i = 0; i < count; ++i) {
					if ((*classes)[i] == sym) { found = true; break; }
				}
				if (!found) return false;
			}
		}

		return true;
	}

	void findPanelsRecursive(CUIPanel* panel, const char* id, const char* className, const std::vector<short>& cssClassSyms, std::vector<CUIPanel*>& res) {
		if (nullptr == panel) return;

		if (panelMatchesFilter(panel, id, className, cssClassSyms)) {
			if (std::find(res.begin(), res.end(), panel) == res.end()) {
				res.emplace_back(panel);
			}
		}

		auto children = panel->getChildren();
		auto count = children->Count();
		if (0 >= count || !children->Base()) return;

		for (int i = 0; i < count; ++i) {
			findPanelsRecursive((*children)[i], id, className, cssClassSyms, res);
		}
	}

	std::vector<CUIPanel*> FindPanels(CUIPanel* rootPanel, const char* id, const char* className, const std::vector<std::string>& cssClasses) {
		if (!rootPanel) return {};
		return FindPanels(std::vector<CUIPanel*>{rootPanel}, id, className, cssClasses);
	}

	std::vector<CUIPanel*> FindPanels(const std::vector<CUIPanel*>& rootPanels, const char* id, const char* className, const std::vector<std::string>& cssClasses) {
		std::vector<CUIPanel*> res;
		if (rootPanels.empty()) return res;

		std::vector<short> cssClassSyms;
		for (const auto& cls : cssClasses) {
			short sym = g_pUIEngine.FindSymbol(0, cls.c_str());
			if (-1 == sym) return res;
			cssClassSyms.emplace_back(sym);
		}

		for (auto rootPanel : rootPanels) {
			findPanelsRecursive(rootPanel, id, className, cssClassSyms, res);
		}

		return res;
	}

	const SOURCESDK::CS2::CUtlVector<CUIPanel*> * getPanelChildren(CUIPanel* panel) {
		if (!panel) return nullptr;
		return panel->getChildren();
	}

	void PrintPanelInfo(CUIPanel* panel, const char* prefix) {
		if (!panel) return;

		const auto panelId = panel->getId();
		auto panel2D = panel->getPanel2D();
		if (!panelId && !panel2D) return;

		auto cssClasses = panel->getCssClassesString();

		advancedfx::Message("%s%s / %s / %s\n",
			prefix,
			panel2D ? panel2D->getClassName() : "null",
			panelId ? panelId : "null",
			cssClasses.c_str()
		);
	}

	void PrintPanelChildren(CUIPanel* panel) {
		if (!panel) return;

		PrintPanelInfo(panel, "");

		auto children = panel->getChildren();
		auto count = children->Count();
		if (0 >= count || !children->Base()) {
			advancedfx::Message("\t(no children)\n");
			return;
		}

		for (int i = 0; i < count; ++i) {
			PrintPanelInfo((*children)[i], "\t");
		}
	}
}
}

void SetDeathNoticeBorderColor(uint32_t value) {
	if (nullptr != g_pDeathNotice_BorderColor) {
		*(uint32_t*)(g_pDeathNotice_BorderColor + AFXADDR_GET(cs2_panorama_CStylePropertyBorder_m_rgColor_offset) + 4*0) = value;
		*(uint32_t*)(g_pDeathNotice_BorderColor + AFXADDR_GET(cs2_panorama_CStylePropertyBorder_m_rgColor_offset) + 4*1) = value;
		*(uint32_t*)(g_pDeathNotice_BorderColor + AFXADDR_GET(cs2_panorama_CStylePropertyBorder_m_rgColor_offset) + 4*2) = value;
		*(uint32_t*)(g_pDeathNotice_BorderColor + AFXADDR_GET(cs2_panorama_CStylePropertyBorder_m_rgColor_offset) + 4*3) = value;
	}
}

void SetDeathNoticeBackgroundColor(uint32_t value) {
	if (nullptr != g_pDeathNotice_BackgroundColor) {
		*(uint32_t*)(g_pDeathNotice_BackgroundColor + AFXADDR_GET(cs2_panorama_CStylePropertyBackgroundColor_m_Color_offset)) = value;
	}
}

void SetDeathNoticeLocalBackgroundColor(uint32_t value) {
	if (nullptr != g_pDeathNotice_LocalBackgroundColor) {
		*(uint32_t*)(g_pDeathNotice_LocalBackgroundColor + AFXADDR_GET(cs2_panorama_CStylePropertyBackgroundColor_m_Color_offset)) = value;
	}
}

void SetDeathNoticeCTColor(uint32_t value) {
	if (nullptr != g_pDeathNotice_CTColor) {
		*(uint32_t*)(g_pDeathNotice_CTColor + AFXADDR_GET(cs2_panorama_CStylePropertyForegroundColor_m_Color_offset)) = value;
	}
}

void SetDeathNoticeTColor(uint32_t value) {
	if (nullptr != g_pDeathNotice_TColor) {
		*(uint32_t*)(g_pDeathNotice_TColor + AFXADDR_GET(cs2_panorama_CStylePropertyForegroundColor_m_Color_offset)) = value;
	}
}

typedef int (__fastcall * Panorama_CLayoutFile_LoadFromFile_t)(void * This, const char * pFilePath, unsigned char _unk02);
typedef unsigned char (__fastcall * Panorama_CStyleProperty_Parse_t)(void * This, void* _unk01, const char * pValueStr);
typedef void (__fastcall * Panorama_CStyleProperty_Clone_t)(void * This, void * pTarget);

bool g_b_In_Panorama_CLayoutFile_LoadFromFile = false;
bool g_b_In_Panorama_CLayoutFile_LoadFromFile_HudReticle = false;

Panorama_CLayoutFile_LoadFromFile_t g_Org_Panorama_CLayoutFile_LoadFromFile = nullptr;
Panorama_CStyleProperty_Parse_t g_Org_Panorama_CStylePropertyForegroundColor_Parse = nullptr;
Panorama_CStyleProperty_Parse_t g_Org_Panorama_CStylePropertyBackgroundColor_Parse = nullptr;
Panorama_CStyleProperty_Parse_t g_Org_Panorama_CStylePropertyBorder_Parse = nullptr;

Panorama_CStyleProperty_Parse_t g_Org_Panorama_CStylePropertyWashColor_Parse = nullptr;
Panorama_CStyleProperty_Clone_t g_Org_Panorama_CStylePropertyWashColor_Clone = nullptr;

std::set<u_char*> g_pHudReticle_WashColor_T;
std::set<u_char*> g_pHudReticle_WashColor_CT;

void SetHudReticleWashColorT(uint32_t value) {
	for(auto it= g_pHudReticle_WashColor_T.begin(); it != g_pHudReticle_WashColor_T.end(); it++) {
		*(uint32_t*)(*it + AFXADDR_GET(cs2_panorama_CStylePropertyWashColor_m_Color_offset)) = value;
	}
}

void SetHudReticleWashColorCT(uint32_t value) {
	for(auto it= g_pHudReticle_WashColor_CT.begin(); it != g_pHudReticle_WashColor_CT.end(); it++) {
		*(uint32_t*)(*it + AFXADDR_GET(cs2_panorama_CStylePropertyWashColor_m_Color_offset)) = value;
	}
}

int __fastcall My_Panorama_CLayoutFile_LoadFromFile(void * This, const char * pFilePath, unsigned char _unk02) {
	if(0 == strcmp("panorama\\layout\\hud\\huddeathnotice.xml",pFilePath)) {
		g_b_In_Panorama_CLayoutFile_LoadFromFile = true;
		int result = g_Org_Panorama_CLayoutFile_LoadFromFile(This,pFilePath,_unk02);
		g_b_In_Panorama_CLayoutFile_LoadFromFile = false;
		return result;
	}

	if(0 == strcmp("panorama\\layout\\hud\\hudreticle.xml",pFilePath)) {
		g_pHudReticle_WashColor_T.clear();
		g_pHudReticle_WashColor_CT.clear();
		g_b_In_Panorama_CLayoutFile_LoadFromFile_HudReticle = true;
		int result = g_Org_Panorama_CLayoutFile_LoadFromFile(This,pFilePath,_unk02);
		g_b_In_Panorama_CLayoutFile_LoadFromFile_HudReticle = false;
		return result;
	}

	return g_Org_Panorama_CLayoutFile_LoadFromFile(This,pFilePath,_unk02);
}

unsigned char __fastcall My_Panorama_CStylePropertyForegroundColor_Parse(void * This, void* _unk01, const char * pValueStr) {
	unsigned char result = g_Org_Panorama_CStylePropertyForegroundColor_Parse(This,_unk01,pValueStr);
	if(g_b_In_Panorama_CLayoutFile_LoadFromFile) {
		if(0 == strcmp(pValueStr,"#6f9ce6")) {
			g_pDeathNotice_CTColor = (u_char*)This;
		}
		else if(0 == strcmp(pValueStr,"#eabe54")) {
			g_pDeathNotice_TColor = (u_char*)This;
		}
	}
	return result;
}

unsigned char __fastcall My_Panorama_CStylePropertyBackgroundColor_Parse(void * This, void* _unk01, const char * pValueStr) {
	unsigned char result = g_Org_Panorama_CStylePropertyBackgroundColor_Parse(This,_unk01,pValueStr);
	if(g_b_In_Panorama_CLayoutFile_LoadFromFile) {
		if(0 == strcmp(pValueStr,"#000000a0")) {
			g_pDeathNotice_BackgroundColor = (u_char*)This;
		}
		else if(0 == strcmp(pValueStr,"#000000e7")) {
			g_pDeathNotice_LocalBackgroundColor = (u_char*)This;
		}
	}
	return result;
}

unsigned char __fastcall My_Panorama_CStylePropertyBorder_Parse(void * This, void* _unk01, const char * pValueStr) {
	unsigned char result = g_Org_Panorama_CStylePropertyBorder_Parse(This,_unk01,pValueStr);
	if(g_b_In_Panorama_CLayoutFile_LoadFromFile) {
		if(0 == strcmp(pValueStr,"2px solid #e10000")) {
			g_pDeathNotice_BorderColor = (u_char*)This;
		}
	}
	return result;
}

unsigned char __fastcall My_Panorama_CStylePropertyWashColor_Parse(void * This, void* _unk01, const char * pValueStr) {
	unsigned char result = g_Org_Panorama_CStylePropertyWashColor_Parse(This,_unk01,pValueStr);
	if(g_b_In_Panorama_CLayoutFile_LoadFromFile_HudReticle) {
		if(0 == strcmp(pValueStr,"rgb(150, 200, 250)")) {
			g_pHudReticle_WashColor_CT.emplace((u_char*)This);
		}
		else if(0 == strcmp(pValueStr,"#eabe54")) {
			g_pHudReticle_WashColor_T.emplace((u_char*)This);
		}
	}
	return result;
}

void __fastcall My_Panorama_CStylePropertyWashColor_Clone(void * This, void * pTarget) {
	g_Org_Panorama_CStylePropertyWashColor_Clone(This, pTarget);
	if(g_b_In_Panorama_CLayoutFile_LoadFromFile_HudReticle) {
		auto itCT = g_pHudReticle_WashColor_CT.find((u_char*)This);
		if(itCT != g_pHudReticle_WashColor_CT.end()) {
			g_pHudReticle_WashColor_CT.emplace((u_char*)pTarget);
		}
		auto itT = g_pHudReticle_WashColor_T.find((u_char*)This);
		if(itT != g_pHudReticle_WashColor_T.end()) {
			g_pHudReticle_WashColor_T.emplace((u_char*)pTarget);
		}
	}
}

bool getPanoramaAddrs() {
	if (0 == AFXADDR_GET(cs2_panorama_CLayoutFile_LoadFromFile)
		|| 0 == AFXADDR_GET(cs2_panorama_CStylePropertyForegroundColor_Parse)
		|| 0 == AFXADDR_GET(cs2_panorama_CStylePropertyBackgroundColor_Parse)
		|| 0 == AFXADDR_GET(cs2_panorama_CStylePropertyBorder_Parse)
		|| 0 == AFXADDR_GET(cs2_panorama_CStylePropertyWashColor_Clone)
		|| 0 == AFXADDR_GET(cs2_panorama_CStylePropertyWashColor_Parse)
		|| (0 == AFXADDR_GET(cs2_panorama_CStyleSymbol_Resolve) && 0 == AFXADDR_GET(cs2_panorama_g_StylePropertySymbols))
		|| 0 == AFXADDR_GET(cs2_panorama_CPanelStyle_SetPropertyOwned))
		return false;

	g_Org_Panorama_CLayoutFile_LoadFromFile = (Panorama_CLayoutFile_LoadFromFile_t)AFXADDR_GET(cs2_panorama_CLayoutFile_LoadFromFile);
	g_Org_Panorama_CStylePropertyForegroundColor_Parse = (Panorama_CStyleProperty_Parse_t)AFXADDR_GET(cs2_panorama_CStylePropertyForegroundColor_Parse);
	g_Org_Panorama_CStylePropertyBackgroundColor_Parse = (Panorama_CStyleProperty_Parse_t)AFXADDR_GET(cs2_panorama_CStylePropertyBackgroundColor_Parse);
	g_Org_Panorama_CStylePropertyBorder_Parse = (Panorama_CStyleProperty_Parse_t)AFXADDR_GET(cs2_panorama_CStylePropertyBorder_Parse);
	g_Org_Panorama_CStylePropertyWashColor_Clone = (Panorama_CStyleProperty_Clone_t)AFXADDR_GET(cs2_panorama_CStylePropertyWashColor_Clone);
	g_Org_Panorama_CStylePropertyWashColor_Parse = (Panorama_CStyleProperty_Parse_t)AFXADDR_GET(cs2_panorama_CStylePropertyWashColor_Parse);

	g_PanoramaStylePropertySymbols.resolve = (StylePropertySymbolMap::Resolve_t)AFXADDR_GET(cs2_panorama_CStyleSymbol_Resolve);
	g_PanoramaStylePropertySymbols.symbols = (SOURCESDK::CS2::CUtlMap<SOURCESDK::CS2::CUtlString, uint8_t>*)AFXADDR_GET(cs2_panorama_g_StylePropertySymbols);

	g_CPanelStyleSetPropertyOwned = (g_CPanelStyleSetPropertyOwned_t)AFXADDR_GET(cs2_panorama_CPanelStyle_SetPropertyOwned);

	return true;
}

void HookPanoramaClient(HMODULE clientDll)
{
	if (AFXADDR_INVALID == AFXADDR_GET(cs2_client_CUIPanel_GetAttributeString_vtable_idx)
		|| AFXADDR_INVALID == AFXADDR_GET(cs2_client_CUIPanel_SetAttributeString_vtable_idx)
		|| AFXADDR_INVALID == AFXADDR_GET(cs2_client_CUIEngine_MakeSymbol_vtable_idx)
		|| 0 == AFXADDR_GET(cs2_client_g_pUIEngine))
		return;

	g_pUIEngine.ppEngine = (IUIEngine**)AFXADDR_GET(cs2_client_g_pUIEngine);
}


void HookPanorama(HMODULE panoramaDll)
{
	if (g_PanoramaHooked) return;

	if (!getPanoramaAddrs()) return;

	DetourTransactionBegin();
	DetourUpdateThread(GetCurrentThread());

	DetourAttach(&(PVOID&)g_Org_Panorama_CLayoutFile_LoadFromFile, My_Panorama_CLayoutFile_LoadFromFile);
	DetourAttach(&(PVOID&)g_Org_Panorama_CStylePropertyForegroundColor_Parse, My_Panorama_CStylePropertyForegroundColor_Parse);
	DetourAttach(&(PVOID&)g_Org_Panorama_CStylePropertyBackgroundColor_Parse, My_Panorama_CStylePropertyBackgroundColor_Parse);
	DetourAttach(&(PVOID&)g_Org_Panorama_CStylePropertyBorder_Parse, My_Panorama_CStylePropertyBorder_Parse);
	DetourAttach(&(PVOID&)g_Org_Panorama_CStylePropertyWashColor_Clone, My_Panorama_CStylePropertyWashColor_Clone);
	DetourAttach(&(PVOID&)g_Org_Panorama_CStylePropertyWashColor_Parse, My_Panorama_CStylePropertyWashColor_Parse);

	if(NO_ERROR != DetourTransactionCommit()) {
		ErrorBox("Failed to detour panorama functions.");
		return;
	}

	g_PanoramaHooked = true;
}

struct Style_Console {
	std::string name;
	std::string value;
};

struct PanelFilter_Console {
	std::string id = "";
	std::string className = "";
	std::vector<std::string> cssClasses;

	bool empty() const {
		return id.empty() && className.empty() && cssClasses.empty();
	}
};

struct PanelQuery_Console {
	std::string scope = "CSGOHud";
	bool hasScope = false;
	PanelFilter_Console panel;
	PanelFilter_Console parent;

	bool tryParseArg(const char* arg) {
		if (StringIBeginsWith(arg, "scope=")) {
			scope = arg + strlen("scope=");
			hasScope = true;
			return true;
		}
		if (StringIBeginsWith(arg, "panelId=")) {
			if (panel.id.empty()) panel.id = arg + strlen("panelId=");
			return true;
		}
		if (StringIBeginsWith(arg, "panelClassName=")) {
			if (panel.className.empty()) panel.className = arg + strlen("panelClassName=");
			return true;
		}
		if (StringIBeginsWith(arg, "panelCssClass=")) {
			auto items = afxUtils::splitString(arg + strlen("panelCssClass="), ",");
			panel.cssClasses.insert(panel.cssClasses.end(), items.begin(), items.end());
			return true;
		}
		if (StringIBeginsWith(arg, "parentId=")) {
			if (parent.id.empty()) parent.id = arg + strlen("parentId=");
			return true;
		}
		if (StringIBeginsWith(arg, "parentClassName=")) {
			if (parent.className.empty()) parent.className = arg + strlen("parentClassName=");
			return true;
		}
		if (StringIBeginsWith(arg, "parentCssClass=")) {
			auto items = afxUtils::splitString(arg + strlen("parentCssClass="), ",");
			parent.cssClasses.insert(parent.cssClasses.end(), items.begin(), items.end());
			return true;
		}
		return false;
	}
};

std::vector<CUIPanel*> resolvePanels_Console(const PanelQuery_Console& query) {
	auto rootPanels = CS2::Panorama::GetRootPanels(query.scope.c_str());
	if (rootPanels.empty()) {
		advancedfx::Warning("Root panel not found for scope '%s'\n", query.scope.c_str());
		return {};
	}

	std::vector<CUIPanel*> searchFrom;

	if (!query.parent.empty()) {
		auto parentPanels = CS2::Panorama::FindPanels(
			rootPanels,
			query.parent.id.empty() ? nullptr : query.parent.id.c_str(),
			query.parent.className.empty() ? nullptr : query.parent.className.c_str(),
			query.parent.cssClasses
		);

		if (parentPanels.empty()) {
			advancedfx::Warning("Could not find matching parent panel.\n");
			return {};
		}

		for (auto parentPanel : parentPanels) {
			auto children = parentPanel->getChildren();
			auto count = children->Count();
			if (0 >= count || !children->Base()) continue;

			for (int i = 0; i < count; ++i) {
				auto child = (*children)[i];
				if (child && std::find(searchFrom.begin(), searchFrom.end(), child) == searchFrom.end()) {
					searchFrom.emplace_back(child);
				}
			}
		}
	} else {
		searchFrom = rootPanels;
	}

	auto targetPanels = CS2::Panorama::FindPanels(
		searchFrom,
		query.panel.id.empty() ? nullptr : query.panel.id.c_str(),
		query.panel.className.empty() ? nullptr : query.panel.className.c_str(),
		query.panel.cssClasses
	);

	if (targetPanels.empty()) {
		advancedfx::Warning("Could not find matching panel.\n");
	}

	return targetPanels;
}

void helpChildren_Console(advancedfx::ICommandArgs * args) {
	int argc = args->ArgC();

	PanelQuery_Console query;

	for (int i = 1; i < argc; ++i) {
		const char * argI = args->ArgV(i);
		if (!query.tryParseArg(argI)) {
			advancedfx::Warning("Unknown option: %s\n", argI);
			return;
		}
	}

	if (query.panel.empty()) {
		if (!query.parent.empty() || !query.hasScope) {
			advancedfx::Warning("panelId / panelClassName / panelCssClass cannot be empty.\n");
			return;
		}

		auto rootPanels = CS2::Panorama::GetRootPanels(query.scope.c_str());
		if (rootPanels.empty()) {
			advancedfx::Warning("Root panel not found for scope '%s'\n", query.scope.c_str());
			return;
		}

		advancedfx::Message("ClientClass / PanelId / CssClasses:\n");
		for (auto panel : rootPanels) {
			CS2::Panorama::PrintPanelInfo(panel, "");
		}
		return;
	}

	auto targetPanels = resolvePanels_Console(query);
	if (targetPanels.empty()) return;

	advancedfx::Message("ClientClass / PanelId / CssClasses:\n");
	for (auto panel : targetPanels) {
		CS2::Panorama::PrintPanelChildren(panel);
	}
}

void applyStyleProperty_Console(advancedfx::ICommandArgs * args) {
	int argc = args->ArgC();

	PanelQuery_Console query;
	std::vector<Style_Console> styles;

	bool resetAll = false;
	std::vector<std::string> resetStyles;

	for (int i = 1; i < argc; ++i)
	{
		const char * argI = args->ArgV(i);
		if (0 == _stricmp(argI, "reset"))
		{
			resetAll = true;
		}
		else if (StringIBeginsWith(argI, "reset="))
		{
			auto items = afxUtils::splitString(argI + strlen("reset="), ",");
			resetStyles.insert(resetStyles.end(), items.begin(), items.end());
		}
		else if (query.tryParseArg(argI))
		{
		}
		else if (const char * value = strchr(argI, '='))
		{
			styles.emplace_back(Style_Console{std::string(argI, value), value + 1});
		}
		else
		{
			advancedfx::Warning("Expected <property>=<value>, got: %s\n", argI);
			return;
		}
	}

	if (query.panel.empty()) {
		advancedfx::Warning("panelId / panelClassName / panelCssClass cannot be empty.\n");
		return;
	}

	if (styles.empty() && !resetAll && resetStyles.empty()) {
		advancedfx::Warning("Did not match any style property.\n");
		return;
	}

	auto targetPanels = resolvePanels_Console(query);
	if (targetPanels.empty()) return;

	if (resetAll) {
		for (auto panel : targetPanels) {
			((CUIPanel*)panel)->clearAllStyles();
		}
	}

	for (auto & name : resetStyles) {
		for (auto panel : targetPanels) {
			if (!((CUIPanel*)panel)->clearStyle(name.c_str())) break;
		}
	}

	for (auto & style : styles) {
		for (auto panel : targetPanels) {
			if (!((CUIPanel*)panel)->setStyle(style.name.c_str(), style.value.c_str())) break;
		}
	}
}

CON_COMMAND(mirv_panorama, "")
{
	const auto arg0 = args->ArgV(0);
	int argc = args->ArgC();

	if (2 <= argc)
	{
		const char * arg1 = args->ArgV(1);

		if (0 == _stricmp("panelStyle", arg1)) {
			if (3 <= argc) {
				advancedfx::CSubCommandArgs subArgs(args, 2);
				applyStyleProperty_Console(&subArgs);
			} else {
				advancedfx::Message(
					"%s %s <option> <option>\n"
					"Where <option> at least 2 arguments are required: panelId or className or cssClass and property to set.\n"
					"%s %s:\n"
					"\tscope=<str> - Root window scope to search in (default: CSGOHud; use 'all' to search all windows, see 'help scopes' subcommand).\n"
					"\tpanelId=<str>\n"
					"\tpanelClassName=<str>\n"
					"\tpanelCssClass=<str> | <str1>,<str2>...\n"
					"\tparentId=<str> - Optional parent panel filter by id.\n"
					"\tparentClassName=<str> - Optional parent panel filter by className.\n"
					"\tparentCssClass=<str> | <str1>,<str2>... - Optional parent panel filter by cssClass.\n"
					"\t<property>=<value> - Any Panorama CSS property, value as in a .css files. Quote it if it contains spaces.\n"
					"\treset - Remove all styles set from code.\n"
					"\treset=<property> | <property1>,<property2>... - Remove only the listed styles set from code.\n"
					"Resets are applied before setting new values.\n"
					"Examples:\n"
					"%s %s panelId=trueview_row opacity=0 background-color=blue\n"
					"%s %s panelId=trueview_row reset=opacity // Reset only opacity\n"
					"%s %s panelId=trueview_row reset opacity=0 // Reset all and set opacity\n"
					"%s %s panelClassName=HudPerfStatsBasics opacity=0\n"
					"%s %s panelClassName=CSGOHudHintText panelCssClass=low-priority \"border=2px solid red\"\n"
					"%s %s parentId=HudDemoController panelId=Contents \"background-color=gradient(linear, 0% 0%, 100% 100%, from(rgba(0, 50, 100, 0.5)), to(rgba(0, 10, 30, 1)))\"\n"
					"Warning: if matching by className or cssClass the style would be applied to all instances.\n"
					, arg0, arg1
					, arg0, arg1
					, arg0, arg1
					, arg0, arg1
					, arg0, arg1
					, arg0, arg1
					, arg0, arg1
					, arg0, arg1
				);
			}
			return;
		}
		else if (0 == _stricmp("help", arg1)) {
			if (3 <= argc) {
				const char * arg2 = args->ArgV(2);
				if (0 == _stricmp("styles", arg2)) {
					helpStyles_Console(4 <= argc ? args->ArgV(3) : nullptr);
					return;
				}
				else if (0 == _stricmp("scopes", arg2)) {
					const auto nameOffset = AFXADDR_GET(cs2_panorama_CTopLevelWindow_m_sName_offset);
					if (AFXADDR_INVALID == nameOffset) return;

					const auto windows = g_pUIEngine.GetWindows();
					if (nullptr == windows) return;

					int count = windows->Count();
					if (count <= 0 || !windows->Base()) return;

					advancedfx::Message("Available scopes:\n");
					for (int i = 0; i < count; ++i) {
						u_char* win = (*windows)[i];
						if (!win) continue;
						auto name = ((const SOURCESDK::CS2::CUtlString*)(win + nameOffset))->Get();
						advancedfx::Message("%s\n", name);
					}
					
					return;
				}
				else if (0 == _stricmp("children", arg2)) {
					if (4 <= argc) {
						advancedfx::CSubCommandArgs subArgs(args, 3);
						helpChildren_Console(&subArgs);
					} else {
						advancedfx::Message(
							"%s %s %s <option> [<option> ...]\n"
							"Prints children of matching panel(s).\n"
							"At least one of panelId, panelClassName, panelCssClass, or scope is required (parent filters require a panel filter).\n"
							"%s %s %s:\n"
							"\tscope=<str> - Root window scope to search in (default: CSGOHud; use 'all' to search all windows, see 'help scopes' subcommand).\n"
							"\tpanelId=<str>\n"
							"\tpanelClassName=<str>\n"
							"\tpanelCssClass=<str> | <str1>,<str2>...\n"
							"\tparentId=<str> - Optional parent panel filter by id.\n"
							"\tparentClassName=<str> - Optional parent panel filter by className.\n"
							"\tparentCssClass=<str> | <str1>,<str2>... - Optional parent panel filter by cssClass.\n"
							"Examples:\n"
							"%s %s %s scope=CSGOHud panelId=Hud\n"
							"%s %s %s panelId=HudBottomCenter\n"
							"%s %s %s parentId=HudBottomCenter panelCssClass=HudBottomCenter--float\n"
							, arg0, arg1, arg2
							, arg0, arg1, arg2
							, arg0, arg1, arg2
							, arg0, arg1, arg2
							, arg0, arg1, arg2
						);
					}
					return;
				}
			}
			advancedfx::Message(
				"%s help styles - List available panorama style properties.\n"
				"%s help styles <property> - Print description for a specific style property.\n"
				"%s help scopes - List available scopes.\n"
				"%s help children [...] - Print children of specified panel(s).\n"
				, arg0, arg0, arg0, arg0
			);
			return;
		}
	}

	advancedfx::Message(
		"%s panelStyle [...] - Set or reset style for specific panorama panel.\n"
		"%s help [...] - Print help.\n"
		, arg0
		, arg0
	);
}

CON_COMMAND_COMPLETER(mirv_panorama)
{
	using namespace advancedfx;
	CompletionContext ctx = ParseCompletionContext(args, rawLine);
	const int argc = args->ArgC();

	if (ctx.ActiveArg == 1) {
		SuggestCandidates(ctx, 1, { "panelStyle", "help" }, outSuggestions);
		return;
	}
	if (argc < 2) return;
	const char* arg1 = args->ArgV(1);

	auto suggestFilterKeys = [&](int startArg, bool includeReset) {
		auto hasPrefix = [&](const char* key) {
			size_t len = strlen(key);
			for (int i = startArg; i < ctx.ActiveArg && i < argc; ++i) {
				const char* v = args->ArgV(i);
				if (v && 0 == _strnicmp(v, key, len)) return true;
			}
			return false;
		};
		std::vector<std::string> opts;
		for (const char* k : { "scope=", "panelId=", "panelClassName=", "panelCssClass=", "parentId=", "parentClassName=", "parentCssClass=" }) {
			if (!hasPrefix(k)) opts.push_back(k);
		}
		if (includeReset) {
			opts.push_back("reset");
			opts.push_back("reset=");
		}
		SuggestCandidates(ctx, ctx.ActiveArg, opts, outSuggestions);
	};

	if (0 == _stricmp(arg1, "panelStyle") && ctx.ActiveArg >= 2) {
		suggestFilterKeys(2, true);
	} else if (0 == _stricmp(arg1, "help")) {
		if (ctx.ActiveArg == 2) {
			SuggestCandidates(ctx, 2, { "styles", "scopes", "children" }, outSuggestions);
		} else if (ctx.ActiveArg >= 3 && argc >= 3 && 0 == _stricmp(args->ArgV(2), "children")) {
			suggestFilterKeys(3, false);
		}
	}
}
