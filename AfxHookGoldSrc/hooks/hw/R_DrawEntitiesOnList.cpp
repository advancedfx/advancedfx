#include "stdafx.h"

#include "R_DrawEntitiesOnList.h"

#include "../../AfxSteamLegacy.h"
#include "../../hl_addresses.h"
#include "../../sv_hitboxes.h"

#include <Windows.h>
#include "../../../shared/AfxDetours.h"

// BEGIN SteamLegacy only
typedef void (*R_DrawEntitiesOnList_t) (void);
R_DrawEntitiesOnList_t g_Old_R_DrawEntitiesOnList = 0;

/**
 * @remarks Some entities might draw outside the logic when using dem_forcehltv
 */
void New_R_DrawEntitiesOnList (void)
{
	g_Old_R_DrawEntitiesOnList();

	Draw_SV_Hitboxes();
}
// END SteamLegacy only


// BEGIN Current only

void * g_Old_R_DrawEntitiesOnList_In = nullptr;
void * g_Old_R_DrawEntitiesOnList_Out = nullptr;

/**
 * @remarks Some entities might draw outside the logic when using dem_forcehltv
 */
void __cdecl On_R_DrawEtitiesOnList_In() {
}

void __declspec(naked) Touring_R_DrawEntitiesOnList_In() {
	__asm push eax
	__asm push ecx
	__asm push edx
	__asm call On_R_DrawEtitiesOnList_In
	__asm pop edx
	__asm pop ecx
	__asm pop eax
	__asm jmp g_Old_R_DrawEntitiesOnList_In
}

/**
 * @remarks Some entities might draw outside the logic when using dem_forcehltv
 */
void __cdecl On_R_DrawEtitiesOnList_Out() {
	Draw_SV_Hitboxes();
}


void __declspec(naked) Touring_R_DrawEntitiesOnList_Out() {
	__asm push eax
	__asm push ecx
	__asm push edx
	__asm call On_R_DrawEtitiesOnList_Out
	__asm pop edx
	__asm pop ecx
	__asm pop eax
	__asm jmp g_Old_R_DrawEntitiesOnList_Out
}

// END Current only


bool Hook_R_DrawEntitiesOnList()
{
	static bool firstRun = true;
	static bool firstResult = true;
	if (!firstRun) return firstResult;
	firstRun = false;

	if(AfxSteamLegacy()) {
		if (AFXADDR_GET(R_DrawEntitiesOnList))
		{
			LONG error = NO_ERROR;

			g_Old_R_DrawEntitiesOnList = (R_DrawEntitiesOnList_t)AFXADDR_GET(R_DrawEntitiesOnList);

			DetourTransactionBegin();
			DetourUpdateThread(GetCurrentThread());
			DetourAttach(&(PVOID&)g_Old_R_DrawEntitiesOnList, New_R_DrawEntitiesOnList);
			error = DetourTransactionCommit();

			if (NO_ERROR != error)
			{
				firstResult = false;
				ErrorBox("Interception failed:\nHook_R_DrawEntitiesOnList");
			}
		}
		else
			firstResult = false;
	} else {
		if (AFXADDR_GET(R_DrawEntitiesOnList_In)
			&& AFXADDR_GET(R_DrawEntitiesOnList_Out)
		) {
			LONG error = NO_ERROR;

			void * R_DrawEntitiesOnList_In_Continue = (void *)(AFXADDR_GET(R_DrawEntitiesOnList_In)+9);

			g_Old_R_DrawEntitiesOnList_In = MdtAllocExecuteableMemory(
				9 // for the original code
				+ 5 // for or JMP back into original code
			);

			Asm32ReplaceWithJmp(&((unsigned char *)g_Old_R_DrawEntitiesOnList_In)[9],5,R_DrawEntitiesOnList_In_Continue);

			MdtMemBlockInfos mbis;
			MdtMemAccessBegin((LPVOID)AFXADDR_GET(R_DrawEntitiesOnList_In),9,&mbis);
			memcpy(g_Old_R_DrawEntitiesOnList_In,(LPCVOID)AFXADDR_GET(R_DrawEntitiesOnList_In),9);
			MdtMemAccessEnd(&mbis);

			void * R_DrawEntitiesOnList_Out_Continue = (void *)(AFXADDR_GET(R_DrawEntitiesOnList_Out)+12);

			g_Old_R_DrawEntitiesOnList_Out = MdtAllocExecuteableMemory(
				12 // for the original XOR and MOV
				+ 5 // for or JMP back into original code
			);

			Asm32ReplaceWithJmp(&((unsigned char *)g_Old_R_DrawEntitiesOnList_Out)[12],5,R_DrawEntitiesOnList_Out_Continue);

			MdtMemAccessBegin((LPVOID)AFXADDR_GET(R_DrawEntitiesOnList_Out),12,&mbis);
			memcpy(g_Old_R_DrawEntitiesOnList_Out,(LPCVOID)AFXADDR_GET(R_DrawEntitiesOnList_Out),12);
			MdtMemAccessEnd(&mbis);

			Asm32ReplaceWithJmp((void*)AFXADDR_GET(R_DrawEntitiesOnList_In),9,Touring_R_DrawEntitiesOnList_In);
			Asm32ReplaceWithJmp((void*)AFXADDR_GET(R_DrawEntitiesOnList_Out),12,Touring_R_DrawEntitiesOnList_Out);

			firstResult = true;
		}
		else
			firstResult = false;
	}

	return firstResult;
}
