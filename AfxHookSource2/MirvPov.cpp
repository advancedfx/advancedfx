#include "MirvPov.h"
#include "ClientEntitySystem.h"
#include "SchemaSystem.h"
#include "Globals.h"
#include "addresses.h"

#include "../shared/StringTools.h"
#include "../deps/release/Detours/src/detours.h"

void* g_pNetworkGameClient = nullptr;
void* g_pDemoController = nullptr;

struct MirvPov {
	int index = -1;
	int resolvedIndex = -1;
	uint64_t steamId = 0;

	bool active = false;

	bool engineHooked = false;
	bool clientHooked = false;
} g_MirvPov;


CEntityInstance* GetLocalPlayerPawn() {
	if (!g_ClientDll_GetSplitScreenPlayer || !g_pEntityList || !*g_pEntityList || !g_GetEntityFromIndex) {
		return nullptr;
	}

	auto pController = g_ClientDll_GetSplitScreenPlayer(0);
	if (!pController) return nullptr;

	auto hPawn = pController->GetPlayerPawnHandle();
	if (!hPawn.IsValid()) return nullptr;

	return (CEntityInstance*)g_GetEntityFromIndex(*g_pEntityList, hPawn.GetEntryIndex());
}

typedef bool(__fastcall* ProcessServerInfo_t)(void* This, void* pMsg);
ProcessServerInfo_t g_Orig_ProcessServerInfo = nullptr;

bool __fastcall new_ProcessServerInfo(void* This, void* pMsg) {
	g_pNetworkGameClient = This;
	g_pDemoController = nullptr;

	g_MirvPov.active = false;
	g_MirvPov.resolvedIndex = -1;

	if (g_MirvPov.index >= 0 || g_MirvPov.steamId != 0) {
		u_char* pIsHltv = (u_char*)pMsg + AFXADDR_GET(cs2_engine_CSVCMsg_ServerInfo_is_hltv_offset);
		int32_t* pPlayerSlot = (int32_t*)((u_char*)pMsg + AFXADDR_GET(cs2_engine_CSVCMsg_ServerInfo_player_slot_offset));

		if (0 != *pIsHltv) {
			*pIsHltv = 0;
			g_MirvPov.active = true;

			if (g_MirvPov.index >= 0) {
				*pPlayerSlot = g_MirvPov.index;
				g_MirvPov.resolvedIndex = g_MirvPov.index;
			} else {
				*pPlayerSlot = -1;
			}
		}
	}

	return g_Orig_ProcessServerInfo(This, pMsg);
}

typedef bool(__fastcall* PacketEntitiesFilter_t)(void* This, void* pMsg, void* unk3);
PacketEntitiesFilter_t g_Orig_PacketEntitiesFilter = nullptr;

bool __fastcall new_PacketEntitiesFilter(void* This, void* pMsg, void* unk3) {
	if (g_MirvPov.active && g_pNetworkGameClient) {
		u_char* pIsHltv = (u_char*)g_pNetworkGameClient + AFXADDR_GET(cs2_engine_CNetworkGameClient_m_bIsHLTV_offset);
		u_char oldVal = *pIsHltv;
		*pIsHltv = 1;
		bool res = g_Orig_PacketEntitiesFilter(This, pMsg, unk3);
		*pIsHltv = oldVal;
		return res;
	}

	return g_Orig_PacketEntitiesFilter(This, pMsg, unk3);
}

typedef void*(__fastcall* GetRenderEyeAngles_t)(void* This, float* outAngles);
GetRenderEyeAngles_t g_Orig_GetRenderEyeAngles = nullptr;

void* __fastcall new_GetRenderEyeAngles(void* This, float* outAngles) {
	if (g_MirvPov.active && nullptr != This && This == GetLocalPlayerPawn()) {
		u_char* pPredictable = (u_char*)This + g_clientDllOffsets.C_BaseEntity.m_bPredictable;
		u_char* pIsLocalPlayer = (u_char*)This + AFXADDR_GET(cs2_client_C_CSPlayerPawn_m_bIsLocalPlayer_offset);

		u_char oldPredictable = *pPredictable;
		u_char oldIsLocalPlayer = *pIsLocalPlayer;

		*pPredictable = 0;
		*pIsLocalPlayer = 0;

		void* result = g_Orig_GetRenderEyeAngles(This, outAngles);

		*pPredictable = oldPredictable;
		*pIsLocalPlayer = oldIsLocalPlayer;

		return result;
	}

	return g_Orig_GetRenderEyeAngles(This, outAngles);
}

typedef void(__fastcall* DemoController_InitForDemo_t)(void* This, void* pDemoInfo);
DemoController_InitForDemo_t g_Orig_DemoController_InitForDemo = nullptr;

static void *& DemoObserverServices(void * controller) {
	auto offset = AFXADDR_GET(cs2_client_CCSDemoController_m_pObserverServices_offset);
	return *reinterpret_cast<void **>(static_cast<unsigned char *>(controller) + offset);
}

void __fastcall new_DemoController_InitForDemo(void* This, void* pDemoInfo) {
	if (g_MirvPov.active) {
		// Init may be deferred until a player spawns. The previous demo's
		// observer service is already invalid, including for Panorama queries.
		DemoObserverServices(This) = nullptr;
		auto pPawn = GetLocalPlayerPawn();
		if (!pPawn) {
			g_pDemoController = This;
			return;
		}

		// fix demoui (shift+f2)
		auto pVtableSlot = (void**)pPawn;
		auto origVtable = *pVtableSlot;
		*pVtableSlot = (void*)AFXADDR_GET(cs2_client_C_CSObserverPawn_vtable);
		g_Orig_DemoController_InitForDemo(This, pDemoInfo);
		*pVtableSlot = origVtable;
		// A player pawn only impersonates an observer during initialization.
		DemoObserverServices(This) = nullptr;
		return;
	}

	g_Orig_DemoController_InitForDemo(This, pDemoInfo);
}

typedef void(__fastcall* DemoController_Update_t)(void* This);
DemoController_Update_t g_Orig_DemoController_Update = nullptr;

void __fastcall new_DemoController_Update(void* This) {
	if (g_MirvPov.active && !DemoObserverServices(This)) {
		auto pPawn = GetLocalPlayerPawn();
		auto pObservedTargetHandle = (uint32_t*)((u_char*)This + AFXADDR_GET(cs2_client_CCSDemoController_m_hObservedTarget_offset));
		*pObservedTargetHandle = pPawn ? (uint32_t)pPawn->GetHandle().ToInt() : SOURCESDK_CS2_INVALID_EHANDLE_INDEX;
		return;
	}

	g_Orig_DemoController_Update(This);
}

typedef bool(__fastcall* GetObserverCrosshair_t)(void* This, void* pPawn);
GetObserverCrosshair_t g_Orig_GetObserverCrosshair = nullptr;

bool __fastcall new_GetObserverCrosshair(void* This, void* pPawn) {
	if (g_MirvPov.active && g_ClientDll_GetSplitScreenPlayer) {
		if (auto pController = g_ClientDll_GetSplitScreenPlayer(0)) {
			// fix for "cl_show_observer_crosshair 2"
			auto pPawnHandle = (uint32_t*)((u_char*)pController + g_clientDllOffsets.CBasePlayerController.m_hPawn);
			auto oldHandle = *pPawnHandle;
			*pPawnHandle = SOURCESDK_CS2_INVALID_EHANDLE_INDEX;
			auto res = g_Orig_GetObserverCrosshair(This, pPawn);
			*pPawnHandle = oldHandle;
			return res;
		}
	}

	return g_Orig_GetObserverCrosshair(This, pPawn);
}

typedef void(__fastcall* Scoreboard_Show_t)(void* This, void* pPanel);
Scoreboard_Show_t g_Orig_Scoreboard_Show = nullptr;

void __fastcall new_Scoreboard_Show(void* This, void* pPanel) {
	if (g_MirvPov.active) {
		auto pIsHltv = (u_char*)AFXADDR_GET(cs2_client_g_bIsHLTV);
		u_char oldVal = *pIsHltv;
		*pIsHltv = 1;
		g_Orig_Scoreboard_Show(This, pPanel);
		*pIsHltv = oldVal;
		return;
	}

	g_Orig_Scoreboard_Show(This, pPanel);
}

void MirvPov_OnFrameStageNotify() {
	if (!g_MirvPov.active) return;

	if (g_MirvPov.index >= 0 && g_MirvPov.resolvedIndex != g_MirvPov.index) {
		g_MirvPov.resolvedIndex = g_MirvPov.index;
		auto pPlayerSlot = (int32_t*)((u_char*)g_pNetworkGameClient + AFXADDR_GET(cs2_engine_CNetworkGameClient_m_nPlayerSlot_offset));
		*pPlayerSlot = g_MirvPov.resolvedIndex;
	} else if (g_MirvPov.steamId != 0 && g_pEntityList && *g_pEntityList && g_GetEntityFromIndex) {
		auto pCur = (g_MirvPov.resolvedIndex >= 0) 
			? (CEntityInstance*)g_GetEntityFromIndex(*g_pEntityList, g_MirvPov.resolvedIndex + 1) 
			: nullptr;

		if (!pCur || !pCur->IsPlayerController() || pCur->GetSteamId() != g_MirvPov.steamId) {
			g_MirvPov.resolvedIndex = -1;

			for (int i = 1; i <= 64; ++i) {
				auto pEnt = (CEntityInstance*)g_GetEntityFromIndex(*g_pEntityList, i);
				if (!pEnt || !pEnt->IsPlayerController() || pEnt->GetSteamId() != g_MirvPov.steamId) continue;

				g_MirvPov.resolvedIndex = i - 1;
				*(int32_t*)((u_char*)g_pNetworkGameClient + AFXADDR_GET(cs2_engine_CNetworkGameClient_m_nPlayerSlot_offset)) = g_MirvPov.resolvedIndex;
				break;
			}
		}
	}

	auto pPawn = GetLocalPlayerPawn();
	if (!pPawn) return;

	// fix empty hud blur, when buy menu opens
	*((u_char*)pPawn + g_clientDllOffsets.C_CSPlayerPawn.m_bIsBuyMenuOpen) = 0;

	// retry until local pawn is resolved
	if (g_pDemoController) {
		void* pDemoController = g_pDemoController;
		g_pDemoController = nullptr;
		new_DemoController_InitForDemo(pDemoController, nullptr);
	}
}

void MirvPov_InitEngine2() {
	if (g_MirvPov.engineHooked) return;

	if (0 == AFXADDR_GET(cs2_engine_CNetworkGameClient_ProcessServerInfo)
		|| AFXADDR_INVALID == AFXADDR_GET(cs2_engine_CSVCMsg_ServerInfo_player_slot_offset)
		|| AFXADDR_INVALID == AFXADDR_GET(cs2_engine_CNetworkGameClient_m_nPlayerSlot_offset)
		|| 0 == AFXADDR_GET(cs2_engine_PacketEntitiesFilter_FilterMessage)) 
	{
		return;
	}

	g_Orig_ProcessServerInfo = (ProcessServerInfo_t)AFXADDR_GET(cs2_engine_CNetworkGameClient_ProcessServerInfo);
	g_Orig_PacketEntitiesFilter = (PacketEntitiesFilter_t)AFXADDR_GET(cs2_engine_PacketEntitiesFilter_FilterMessage);

	DetourTransactionBegin();
	DetourUpdateThread(GetCurrentThread());
	DetourAttach(&(PVOID&)g_Orig_ProcessServerInfo, new_ProcessServerInfo);
	DetourAttach(&(PVOID&)g_Orig_PacketEntitiesFilter, new_PacketEntitiesFilter);

	if (NO_ERROR != DetourTransactionCommit()) {
		g_Orig_ProcessServerInfo = nullptr;
		g_Orig_PacketEntitiesFilter = nullptr;
		ErrorBox("Failed to detour mirv_pov engine2 functions.");
		return;
	}

	g_MirvPov.engineHooked = true;
}

void MirvPov_InitClient() {
	if (g_MirvPov.clientHooked) return;

	if (0 == AFXADDR_GET(cs2_client_C_CSPlayerPawn_GetRenderEyeAngles)
		|| 0 == AFXADDR_GET(cs2_client_CCSDemoController_InitForDemo)
		|| 0 == AFXADDR_GET(cs2_client_C_CSObserverPawn_vtable)
		|| 0 == AFXADDR_GET(cs2_client_CCSDemoController_Update)
		|| AFXADDR_INVALID == AFXADDR_GET(cs2_client_CCSDemoController_m_pObserverServices_offset)
		|| AFXADDR_INVALID == AFXADDR_GET(cs2_client_CCSDemoController_m_hObservedTarget_offset)
		|| 0 == AFXADDR_GET(cs2_client_GetObserverCrosshair)
		|| 0 == AFXADDR_GET(cs2_client_CCSGO_Scoreboard_Show)) 
	{
		return;
	}

	g_Orig_GetRenderEyeAngles = (GetRenderEyeAngles_t)AFXADDR_GET(cs2_client_C_CSPlayerPawn_GetRenderEyeAngles);
	g_Orig_DemoController_InitForDemo = (DemoController_InitForDemo_t)AFXADDR_GET(cs2_client_CCSDemoController_InitForDemo);
	g_Orig_DemoController_Update = (DemoController_Update_t)AFXADDR_GET(cs2_client_CCSDemoController_Update);
	g_Orig_GetObserverCrosshair = (GetObserverCrosshair_t)AFXADDR_GET(cs2_client_GetObserverCrosshair);
	g_Orig_Scoreboard_Show = (Scoreboard_Show_t)AFXADDR_GET(cs2_client_CCSGO_Scoreboard_Show);

	DetourTransactionBegin();
	DetourUpdateThread(GetCurrentThread());
	DetourAttach(&(PVOID&)g_Orig_GetRenderEyeAngles, new_GetRenderEyeAngles);
	DetourAttach(&(PVOID&)g_Orig_DemoController_InitForDemo, new_DemoController_InitForDemo);
	DetourAttach(&(PVOID&)g_Orig_DemoController_Update, new_DemoController_Update);
	DetourAttach(&(PVOID&)g_Orig_GetObserverCrosshair, new_GetObserverCrosshair);
	DetourAttach(&(PVOID&)g_Orig_Scoreboard_Show, new_Scoreboard_Show);

	if (NO_ERROR != DetourTransactionCommit()) {
		g_Orig_GetRenderEyeAngles = nullptr;
		g_Orig_DemoController_InitForDemo = nullptr;
		g_Orig_DemoController_Update = nullptr;
		g_Orig_GetObserverCrosshair = nullptr;
		g_Orig_Scoreboard_Show = nullptr;
		ErrorBox("Failed to detour mirv_pov client functions.");
		return;
	}

	g_MirvPov.clientHooked = true;
}

CON_COMMAND(mirv_pov, "Forces a POV on a CSTV demo.") {
	const char* arg0 = args->ArgV(0);

	if (!g_MirvPov.engineHooked || !g_MirvPov.clientHooked) {
		advancedfx::Warning("%s: missing hooks\n", arg0);
		return;
	}

	int argc = args->ArgC();
	if (2 <= argc)
	{
		const char* arg1 = args->ArgV(1);

		if (0 == strcmp(arg1, "-1"))
		{
			g_MirvPov.index = -1;
			g_MirvPov.steamId = 0;
			return;
		}

		if (StringBeginsWith(arg1, "x"))
		{
			uint64_t steamId = strtoull(arg1 + 1, 0, 10);
			if (0 == steamId) {
				advancedfx::Warning("Invalid SteamID64 '%s'. Expected x<SteamID64>, e.g. x76561198106931330\n", arg1);
				return;
			}

			g_MirvPov.index = -1;
			g_MirvPov.steamId = steamId;
			return;
		}

		int val = atoi(arg1);
		if (val < 0 || val > 63) {
			advancedfx::Warning("Invalid value '%s'. Expected -1, userid (0..63), or x<SteamID64>.\n", arg1);
			return;
		}

		g_MirvPov.index = val;
		g_MirvPov.steamId = 0;
		return;
	}

	advancedfx::Message(
		"%s -1 | userid (0..63) | x<SteamID64> - Forces POV to the given player. Must be set before loading a demo. Use -1 to disable.\n"
		"Load demo and use \"mirv_deathmsg help players\" to get player's userid / steamId.\n"
		, arg0
	);

	if (g_MirvPov.steamId != 0) {
		advancedfx::Message("Current target: x%llu\n", g_MirvPov.steamId);
	} else if (g_MirvPov.index >= 0) {
		advancedfx::Message("Current value: userid %i\n", g_MirvPov.index);
	} else {
		advancedfx::Message("Current value: -1\n");
	}
}
