#include "stdafx.h"

#include "addresses.h"
#include "Globals.h"

#include "../shared/binutils.h"

#include <string>
#include <vector>

using namespace Afx::BinUtils;

AFXADDR_DEF(cs2_engine_HostStateRequest_Start)
AFXADDR_DEF(cs2_engine_CRenderService_OnClientOutput)
AFXADDR_DEF(cs2_engine_CNetworkGameClient_ProcessServerInfo)
AFXADDR_DEF_INVALID(cs2_engine_CSVCMsg_ServerInfo_is_hltv_offset)
AFXADDR_DEF_INVALID(cs2_engine_CSVCMsg_ServerInfo_player_slot_offset)
AFXADDR_DEF_INVALID(cs2_engine_CNetworkGameClient_m_nPlayerSlot_offset)
AFXADDR_DEF_INVALID(cs2_engine_CNetworkGameClient_m_bIsHLTV_offset)
AFXADDR_DEF(cs2_engine_PacketEntitiesFilter_FilterMessage)

AFXADDR_DEF_INVALID(cs2_scenesystem_CSceneSystem_WaitForRenderingToComplete_vtable_idx)
AFXADDR_DEF_INVALID(cs2_scenesystem_CSceneSystem_FrameUpdate_vtable_idx)
AFXADDR_DEF(cs2_scenesystem_InitDrawingData)
AFXADDR_DEF(cs2_scenesystem_DrawSceneData)
AFXADDR_DEF(cs2_scenesystem_DrawCurrentPrimitives)
AFXADDR_DEF_INVALID(cs2_scenesystem_CSceneView_GetName_vtable_idx)
AFXADDR_DEF_INVALID(cs2_scenesystem_CSceneObjectDesc_GetName_vtable_idx)
AFXADDR_DEF(cs2_scenesystem_CBaseSceneObjectDesc_vtable)
AFXADDR_DEF(cs2_scenesystem_CAnimatableSceneObjectDesc_vtable)
AFXADDR_DEF(cs2_scenesystem_CAggregateSceneObjectDesc_vtable)
AFXADDR_DEF(cs2_scenesystem_CSkyBoxObjectDesc_vtable)
AFXADDR_DEF(cs2_scenesystem_C6FaceSkyboxObjectDesc_vtable)
AFXADDR_DEF(cs2_scenesystem_CProjectedDecalSceneObjectDesc_vtable)
AFXADDR_DEF(cs2_scenesystem_CreateRenderContextPtr1)
AFXADDR_DEF(cs2_scenesystem_CreateRenderContextPtr2)
AFXADDR_DEF_INVALID(cs2_scenesystem_CSceneLayer_m_nFlags_offset)
AFXADDR_DEF_INVALID(cs2_scenesystem_CSceneLayer_m_pszViewPass_offset)
AFXADDR_DEF_INVALID(cs2_scenesystem_CSceneObject_m_pDesc_offset)
AFXADDR_DEF_INVALID(cs2_scenesystem_CSceneObject_m_hEntity_offset)
AFXADDR_DEF_INVALID(cs2_scenesystem_CSceneObject_m_pMeshInstance_offset)
AFXADDR_DEF_INVALID(cs2_scenesystem_CMeshInstance_m_ppModel_offset)
AFXADDR_DEF_INVALID(cs2_scenesystem_CModel_m_pszName_offset)

AFXADDR_DEF(cs2_rendersystem_CRenderContextDx11_SoftwareCommandLists_vtable)
AFXADDR_DEF_INVALID(cs2_rendersystem_CRenderContextDx11_SoftwareCommandLists_LockDynamicConstantBuffer_vtable_idx)
AFXADDR_DEF_INVALID(cs2_rendersystem_CRenderContextDx11_SoftwareCommandLists_UnlockDynamicConstantBuffer_vtable_idx)
AFXADDR_DEF_INVALID(cs2_rendersystem_CRenderContextDx11_SoftwareCommandList_Commit_vtable_idx)
AFXADDR_DEF_INVALID(cs2_rendersystem_CRenderContextDx11_SoftwareCommandList_QueueCallback_vtable_idx)

AFXADDR_DEF(cs2_schemasystem_g_SchemaSystem)

AFXADDR_DEF(cs2_filesystem_CFileSystem_Stdio_AddSearchPath)

AFXADDR_DEF(cs2_materialsystem_CMaterial2_FindParam)
AFXADDR_DEF(cs2_materialsystem_CMaterial2_Update)
AFXADDR_DEF(cs2_materialsystem_CMaterialSystem2_FindMaterial)

AFXADDR_DEF_INVALID(cs2_resourcesystem_CResourceSystem_GetMaterials_vtable_idx)
AFXADDR_DEF_INVALID(cs2_resourcesystem_CResourceSystem_PreCache_vtable_idx)
AFXADDR_DEF_INVALID(cs2_resourcesystem_ResourceNameInfo_hash_offset)
AFXADDR_DEF_INVALID(cs2_resourcesystem_ResourceNameInfo_extension_offset)
AFXADDR_DEF_INVALID(cs2_resourcesystem_ResourceBinding_m_nRefCount_offset)

AFXADDR_DEF(cs2_particles_CParticleObjectDesc_vtable)
AFXADDR_DEF_INVALID(cs2_particles_CParticleObject_m_pDefinition_offset)
AFXADDR_DEF_INVALID(cs2_particles_CParticleSystemDefinition_m_pszFilePath_offset)

AFXADDR_DEF_INVALID(cs2_client_CCSGO_HudDeathNotice_lifetime_offset)
AFXADDR_DEF_INVALID(cs2_client_CCSGO_HudDeathNotice_lifetimemod_offset)

AFXADDR_DEF(cs2_client_RenderInitScopeOverlay)

AFXADDR_DEF(cs2_client_CCSGO_HudDeathNotice_HandlePlayerDeath)
AFXADDR_DEF(cs2_client_HashString)
AFXADDR_DEF(cs2_client_GetLocalSteamId)
AFXADDR_DEF_INVALID(cs2_client_CPanel2D_GetClientClass_vtable_idx)
AFXADDR_DEF_INVALID(cs2_client_CUIPanel_GetAttributeString_vtable_idx)
AFXADDR_DEF_INVALID(cs2_client_CUIPanel_SetAttributeString_vtable_idx)
AFXADDR_DEF_INVALID(cs2_client_CUIEngine_MakeSymbol_vtable_idx)
AFXADDR_DEF_INVALID(cs2_client_CUIEngine_FindSymbol_vtable_idx)
AFXADDR_DEF_INVALID(cs2_client_CUIEngine_ResolveSymbol_vtable_idx)
AFXADDR_DEF(cs2_client_g_pUIEngine)

AFXADDR_DEF(cs2_client_CGlowProperty_SetGlowColor)
AFXADDR_DEF(cs2_client_ApplySmokeProps)
AFXADDR_DEF(cs2_client_RenderSmokes)
AFXADDR_DEF(cs2_client_GetParticleManager)
AFXADDR_DEF(cs2_client_DrawStuff)
AFXADDR_DEF(cs2_client_CreateParticle)
AFXADDR_DEF(cs2_client_UpdateParticle)

AFXADDR_DEF(cs2_client_OnFlashMaxAlphaChanged)
AFXADDR_DEF(cs2_client_EOM)
AFXADDR_DEF(cs2_client_SetGlowProps)
AFXADDR_DEF(cs2_client_CGlowProperty_ShouldGlow)
AFXADDR_DEF(cs2_client_C_EnvSky_ForceUpdateSkybox)
AFXADDR_DEF_INVALID(cs2_client_C_EnvSky_UnkPtr_offset)

AFXADDR_DEF(cs2_client_ViewmodelFunc)
AFXADDR_DEF(cs2_client_ViewmodelHandFunc)

AFXADDR_DEF(cs2_client_GetDecoratedPlayerName)
AFXADDR_DEF_INVALID(cs2_client_GetDecoratedPlayerName_GetUserId_vtable_idx)
AFXADDR_DEF(cs2_client_CCSPlayerController_GetPlayerName)

AFXADDR_DEF_INVALID(cs2_client_CEntityInstance_GetClientClass_vtable_idx)
AFXADDR_DEF_INVALID(cs2_client_CEntityInstance_IsPlayerPawn_vtable_idx)
AFXADDR_DEF_INVALID(cs2_client_CEntityInstance_IsPlayerController_vtable_idx)
AFXADDR_DEF_INVALID(cs2_client_CEntityInstance_GetRenderEyeOrigin_vtable_idx)
AFXADDR_DEF_INVALID(cs2_client_CEntityInstance_GetRenderEyeAngles_vtable_idx)
AFXADDR_DEF_INVALID(cs2_client_CGameEntitySystem_OnAddEntity_vtable_idx)
AFXADDR_DEF_INVALID(cs2_client_CGameEntitySystem_OnRemoveEntity_vtable_idx)
AFXADDR_DEF(cs2_client_g_pEntityList)
AFXADDR_DEF(cs2_client_CGameEntitySystem_GetHighestEntityIterator)
AFXADDR_DEF(cs2_client_CGameEntitySystem_GetEntityFromIndex)
AFXADDR_DEF(cs2_client_LookupAttachment)
AFXADDR_DEF(cs2_client_GetAttachment)

AFXADDR_DEF(cs2_client_CGameEventManager_CreateEvent)
AFXADDR_DEF(cs2_client_CGameEventManager_FireEvent)
AFXADDR_DEF(cs2_client_CGameEventManager_FireEventClientSide)
AFXADDR_DEF(cs2_client_CGameEventManager_FreeEvent)

AFXADDR_DEF(cs2_client_CViewRender_SetUpView_IsPlayingDemo)
AFXADDR_DEF(cs2_client_CViewRender_UnkMakeMatrix)
AFXADDR_DEF(cs2_client_GetSplitScreenPlayer)
AFXADDR_DEF(cs2_client_C_CSPlayerPawn_GetRenderEyeAngles)
AFXADDR_DEF_INVALID(cs2_client_C_CSPlayerPawn_m_bIsLocalPlayer_offset)
AFXADDR_DEF(cs2_client_CCSDemoController_InitForDemo)
AFXADDR_DEF(cs2_client_C_CSObserverPawn_vtable)
AFXADDR_DEF(cs2_client_CCSDemoController_Update)
AFXADDR_DEF_INVALID(cs2_client_CCSDemoController_m_pObserverServices_offset)
AFXADDR_DEF_INVALID(cs2_client_CCSDemoController_m_hObservedTarget_offset)
AFXADDR_DEF(cs2_client_GetObserverCrosshair)
AFXADDR_DEF(cs2_client_CCSGO_Scoreboard_Show)
AFXADDR_DEF(cs2_client_g_bIsHLTV)
AFXADDR_DEF_INVALID(cs2_client_CSource2Client_Connect_vtable_idx)
AFXADDR_DEF_INVALID(cs2_client_CSource2Client_Init_vtable_idx)
AFXADDR_DEF_INVALID(cs2_client_CSource2Client_Shutdown_vtable_idx)
AFXADDR_DEF_INVALID(cs2_client_CSource2Client_SetGlobals_vtable_idx)
AFXADDR_DEF_INVALID(cs2_client_CSource2Client_LevelInitPreEntity_vtable_idx)
AFXADDR_DEF_INVALID(cs2_client_CSource2Client_FrameStageNotify_vtable_idx)

AFXADDR_DEF(cs2_client_CSmokeVolumeSceneObjectDesc_vtable)

AFXADDR_DEF_INVALID(cs2_client_CEntityIdentity_m_pClassInfo_offset)
AFXADDR_DEF_INVALID(cs2_client_CEntityIdentity_m_EHandle_offset)
AFXADDR_DEF_INVALID(cs2_client_CEntityIdentity_m_name_offset)
AFXADDR_DEF_INVALID(cs2_client_CEntityIdentity_m_designerName_offset)
AFXADDR_DEF_INVALID(cs2_client_CEntityClass_ppszClassName_offset)
AFXADDR_DEF_INVALID(cs2_client_ClientClass_m_pNetworkName_offset)
AFXADDR_DEF_INVALID(cs2_client_CGlowProperty_pUnkObject_offset)
AFXADDR_DEF_INVALID(cs2_client_SmokeConstantBuffer_size)
AFXADDR_DEF_INVALID(cs2_client_SmokeConstantBuffer_count_offset)
AFXADDR_DEF_INVALID(cs2_client_SmokeConstantBuffer_perSmokeValue_offset)
AFXADDR_DEF_INVALID(cs2_client_CPanel2D_ClientClass_pszName_offset)
AFXADDR_DEF_INVALID(cs2_client_CUIPanel_m_pClientPanel_offset)
AFXADDR_DEF_INVALID(cs2_client_CUIPanel_m_pchID_offset)
AFXADDR_DEF_INVALID(cs2_client_CUIPanel_m_vecChildren_offset)
AFXADDR_DEF_INVALID(cs2_client_CUIPanel_m_PanelStyle_offset)
AFXADDR_DEF_INVALID(cs2_client_CUIPanel_m_vecClasses_offset)
AFXADDR_DEF_INVALID(cs2_client_CViewSetup_m_nWidth_offset)
AFXADDR_DEF_INVALID(cs2_client_CViewSetup_m_nHeight_offset)
AFXADDR_DEF_INVALID(cs2_client_CViewSetup_m_flFov_offset)
AFXADDR_DEF_INVALID(cs2_client_CViewSetup_m_vecOrigin_offset)
AFXADDR_DEF_INVALID(cs2_client_CViewSetup_m_angView_offset)
AFXADDR_DEF_INVALID(cs2_client_CViewRender_ProjectionMatrix_offset)
AFXADDR_DEF_INVALID(cs2_client_CViewRender_WorldToScreenMatrix_offset)

AFXADDR_DEF(cs2_panorama_CLayoutFile_LoadFromFile)
AFXADDR_DEF(cs2_panorama_CStylePropertyForegroundColor_Parse)
AFXADDR_DEF(cs2_panorama_CStylePropertyBackgroundColor_Parse)
AFXADDR_DEF(cs2_panorama_CStylePropertyBorder_Parse)
AFXADDR_DEF(cs2_panorama_CStylePropertyWashColor_Clone)
AFXADDR_DEF(cs2_panorama_CStylePropertyWashColor_Parse)
AFXADDR_DEF(cs2_panorama_CStyleSymbol_Resolve)
AFXADDR_DEF(cs2_panorama_g_StylePropertySymbols)
AFXADDR_DEF(cs2_panorama_CPanelStyle_SetPropertyOwned)
AFXADDR_DEF_INVALID(cs2_panorama_CUIEngine_UIStyleFactory_vtable_idx)
AFXADDR_DEF_INVALID(cs2_panorama_IUIStyleFactory_BRegisteredAlias_vtable_idx)
AFXADDR_DEF_INVALID(cs2_panorama_IUIStyleFactory_GetPropertyNameForAlias_vtable_idx)
AFXADDR_DEF_INVALID(cs2_panorama_IUIStyleFactory_CreateStyleProperty_vtable_idx)
AFXADDR_DEF_INVALID(cs2_panorama_IUIStyleFactory_FreeStyleProperty_vtable_idx)
AFXADDR_DEF_INVALID(cs2_panorama_IUIStyleFactory_GetSortedPropertyAndAliasNames_vtable_idx)
AFXADDR_DEF_INVALID(cs2_panorama_CStyleProperty_Parse_vtable_idx)
AFXADDR_DEF_INVALID(cs2_panorama_CStyleProperty_GetDescription_vtable_idx)
AFXADDR_DEF_INVALID(cs2_panorama_CPanelStyle_ClearProperty_vtable_idx)
AFXADDR_DEF_INVALID(cs2_panorama_CPanelStyle_ClearAllProperties_vtable_idx)
AFXADDR_DEF_INVALID(cs2_panorama_CUIPanel_ApplyStyles_vtable_idx)
AFXADDR_DEF_INVALID(cs2_panorama_CUIPanel_AfterStylesApplied_vtable_idx)
AFXADDR_DEF_INVALID(cs2_panorama_CUIPanel_MarkLayoutDirty_vtable_idx)
AFXADDR_DEF_INVALID(cs2_panorama_CStylePropertyForegroundColor_m_Color_offset)
AFXADDR_DEF_INVALID(cs2_panorama_CStylePropertyBackgroundColor_m_Color_offset)
AFXADDR_DEF_INVALID(cs2_panorama_CStylePropertyBorder_m_rgColor_offset)
AFXADDR_DEF_INVALID(cs2_panorama_CStylePropertyWashColor_m_Color_offset)
AFXADDR_DEF_INVALID(cs2_panorama_CUIEngine_m_vecWindows_offset)
AFXADDR_DEF_INVALID(cs2_panorama_CTopLevelWindow_m_listRootPanels_offset)
AFXADDR_DEF_INVALID(cs2_panorama_CTopLevelWindow_m_sName_offset)

AFXADDR_DEF(cs2_engine_AdvanceTime)
AFXADDR_DEF(cs2_engine_AdvanceTime_remainder_offset)
AFXADDR_DEF(cs2_engine_AdvanceTime_tick_interval_offset)
AFXADDR_DEF(cs2_engine_AdvanceTime_host_framerate_offset_offset)
AFXADDR_DEF(cs2_engine_AdvanceTime_mode_offset)
AFXADDR_DEF(cs2_client_CServerVoice_OnVoiceData)
AFXADDR_DEF(cs2_client_CServerVoice_Clear)

namespace {

MemRange GetTextRange(AfxAddr dll) {
	ImageSectionsReader imageSectionsReader((HMODULE)dll);
	if (!imageSectionsReader.Eof())
		return imageSectionsReader.GetMemRange();

	ErrorBox(MkErrStr(__FILE__, __LINE__));
	return MemRange(0, 0);
}

/// <returns>Start of the first match or 0 if not found.</returns>
AfxAddr FindPattern(MemRange textRange, char const * pattern) {
	MemRange result = FindPatternString(textRange, pattern);
	return result.IsEmpty() ? 0 : result.Start;
}

/// <summary>Resolves a RIP relative target (e.g. of a CALL, JMP, LEA or MOV).</summary>
/// <param name="dispOfs">Offset of the int32 displacement from addr.</param>
/// <param name="instrEndOfs">Offset of the end of the instruction from addr.</param>
AfxAddr ResolveRel32(AfxAddr addr, size_t dispOfs, size_t instrEndOfs) {
	return addr + instrEndOfs + *(int32_t*)(addr + dispOfs);
}

AfxAddr ResolveVtableIdx32(AfxAddr addr, size_t dispOfs) {
	return *(uint32_t*)(addr + dispOfs) / sizeof(void*);
}

AfxAddr ResolveDisp32(AfxAddr addr, size_t dispOfs) {
	return *(uint32_t*)(addr + dispOfs);
}

AfxAddr ResolveDisp8(AfxAddr addr, size_t dispOfs) {
	return *(uint8_t*)(addr + dispOfs);
}

/// <returns>Function at index of the vtable of mangledClass or 0 if the vtable is not found.</returns>
AfxAddr FindVtableFn(AfxAddr dll, char const * mangledClass, size_t index) {
	if (void ** vtable = (void **)FindClassVtable((HMODULE)dll, mangledClass, 0, 0))
		return (AfxAddr)vtable[index];
	return 0;
}

/// <summary>Collects addresses that could not be found in a DLL and reports them.</summary>
/// <remarks>Each missing address is printed as a warning to the console right away.
///   Required ones are also collected and shown in a single error box when Report() is called.</remarks>
class CMissingAddrs {
public:
	CMissingAddrs(char const * dllName) : m_DllName(dllName) {
	}

	void Add(char const * name, bool required = true) {
		advancedfx::Warning("AFXERROR: Could not find %s in %s.\n", name, m_DllName);
		if (required) m_Required.emplace_back(name);
	}

	void Report() {
		if (m_Required.empty()) return;

		std::string text = "Could not find the following in ";
		text += m_DllName;
		text += " (probably due to a game update), related features will not work:\n";
		for (char const * name : m_Required) {
			text += "\n";
			text += name;
		}
		ErrorBox(text.c_str());
	}

private:
	char const * m_DllName;
	std::vector<char const *> m_Required;
};

} // namespace {

#define ADDR_MISSING(name) missing.Add(#name, true)
#define ADDR_MISSING_OPTIONAL(name) missing.Add(#name, false)

void Addresses_InitEngine2Dll(AfxAddr engine2Dll)
{
	MemRange textRange = GetTextRange(engine2Dll);
	CMissingAddrs missing("engine2.dll");

	{
		// if ((*(char *)(pdVar6 + 4) == '\0') && (*(char *)(param_1 + 299) == '\0')) {
		// if ((*(longlong *)(param_1 + 0x130) == 0) || (DAT_18072fd70 == '\0')) {
		//   pdVar15 = (double *)(param_1 + 0xf0); // cs2_engine_AdvanceTime_remainder_offset
		//   dVar17 = *pdVar15 + *pdVar6;
		//   dVar22 = (double)*(float *)(param_1 + 0x140); // cs2_engine_AdvanceTime_tick_interval_offset
		//   ..............
		//   iVar11 = *(int *)(param_1 + 0x160); // cs2_engine_AdvanceTime_mode_offset
		//   if ((iVar11 == 0) || ((iVar11 != 1 && (iVar11 != 2)))) {
		//     *(double *)(param_1 + 0x100) = *pdVar15;
		//     *(undefined8 *)(param_1 + 0x108) = *(undefined8 *)(param_1 + 0xf8);
		//     if (*(char *)(DAT_1809b15f8 + 0x58) != '\0') {
		//       Msg("%g (%g): AdvanceTime ticks this frame %d, sim remain: %g\n",param_3,param_4,
		//           *(undefined4 *)(param_1 + 0xf8),dVar17);
		//     }
		//     bVar5 = true;
		//   }
		MemRange result = FindPatternString(textRange, "48 8B C4 F2 0F 11 50 18 F2 0F 11 48 10 55 57 41 55 41 57");
		if (!result.IsEmpty() && textRange.End - result.Start >= 0x400) {
			MemRange body(result.Start, result.Start + 0x400);

			MemRange match1 = FindPatternString(body, "F3 0F 10 9F ?? ?? ?? ?? 48 8D 9F ?? ?? ?? ?? F2 0F 10 13");
			if (!match1.IsEmpty()) {
				AFXADDR_SET(cs2_engine_AdvanceTime_tick_interval_offset, *(int32_t*)(match1.Start + 4));
				AFXADDR_SET(cs2_engine_AdvanceTime_remainder_offset, *(int32_t*)(match1.Start + 11));
			}

			MemRange match2 = FindPatternString(body, "8B 8F ?? ?? ?? ?? 85 C9 0F 84 ?? ?? ?? ?? 41 2B CD");
			if (!match2.IsEmpty()) {
				AFXADDR_SET(cs2_engine_AdvanceTime_mode_offset, *(int32_t*)(match2.Start + 2));
			}
		}

		// Inside first function call in function above
		MemRange result2 = FindPatternString(textRange, "F3 0F 10 8F ?? ?? ?? ?? 48 89 AC 24 ?? ?? ?? ?? 44 0F 4E F0 41 0F 2E C8");
		if (!result.IsEmpty() && !result2.IsEmpty() 
			&& AFXADDR_GET(cs2_engine_AdvanceTime_tick_interval_offset) && AFXADDR_GET(cs2_engine_AdvanceTime_remainder_offset)
			&& AFXADDR_GET(cs2_engine_AdvanceTime_mode_offset)) {
			AFXADDR_SET(cs2_engine_AdvanceTime_host_framerate_offset_offset, *(int32_t*)(result2.Start + 4));
			AFXADDR_SET(cs2_engine_AdvanceTime, result.Start);
		} else {
			ADDR_MISSING(cs2_engine_AdvanceTime);
			ADDR_MISSING(cs2_engine_AdvanceTime_host_framerate_offset_offset);
			ADDR_MISSING(cs2_engine_AdvanceTime_mode_offset);
			ADDR_MISSING(cs2_engine_AdvanceTime_remainder_offset);
			ADDR_MISSING(cs2_engine_AdvanceTime_tick_interval_offset);
		}
	}

    /*  cs2_engine_HostStateRequest_Start
        The function in question references this string: "HostStateRequest::Start(HSR_QUIT)\n"
                                FUN_180217fc0                                   XREF[4]:     FUN_18021a010:18021a18e(c),
                                                                                            1805ba12c(*), 1805ba13c(*),
                                                                                            18091557c(*)
        180217fc0 40 53           PUSH       RBX
        180217fc2 48 83 ec 40     SUB        RSP,0x40
        180217fc6 8b 01           MOV        EAX,dword ptr [RCX]
        180217fc8 48 8b d9        MOV        RBX,RCX
        180217fcb c6 41 18 01     MOV        byte ptr [RCX + 0x18],0x1
        180217fcf 83 f8 02        CMP        EAX,0x2
        180217fd2 74 07           JZ         LAB_180217fdb
        180217fd4 83 f8 04        CMP        EAX,0x4
        180217fd7 75 21           JNZ        LAB_180217ffa
        180217fd9 eb 0d           JMP        LAB_180217fe8
        [....]
        180218037 84 c0           TEST       AL,AL
        180218039 74 18           JZ         LAB_180218053
        18021803b 8b 0d f7        MOV        ECX,dword ptr [DAT_1808ec238]
                    41 6d 00
        180218041 4c 8d 05        LEA        R8,[s_HostStateRequest::Start(HSR_QUIT_1805648   = "HostStateRequest::Start(HSR_Q
                    d8 c7 34 00
        180218048 ba 02 00        MOV        EDX,0x2
                    00 00
        18021804d ff 15 fd        CALL       qword ptr [->TIER0.DLL::LoggingSystem_Log]       = 005e034a
                    17 25 00
        [....]
    */
    {
		MemRange result = FindPatternString(textRange, "40 53 48 83 ec 40 8b 01 48 8b d9 c6 41 18 01 83 f8 02 74 07 83 f8 04 75 21 eb 0d");
		if (!result.IsEmpty()) AFXADDR_SET(cs2_engine_HostStateRequest_Start, result.Start);
		else ADDR_MISSING(cs2_engine_HostStateRequest_Start);
    }

	// mirv_pov (MirvPov.cpp)
	//
	// references "CL:  CNetworkGameClient::ProcessServerInfo\n".
	{
		AfxAddr addr = FindVtableFn(engine2Dll, ".?AVCNetworkGameClient@@", 101);
		// after log and before CALL  CNetworkGameClientBase::vfunction102 (101 index)
		AfxAddr match = addr ? FindPattern(MemRange(addr, addr + 0x80), "0F B6 87 ?? ?? ?? ?? 48 8B D7 48 8B CB 88 83 ?? ?? ?? ?? E8") : 0;
		if (match) {
			AFXADDR_SET(cs2_engine_CNetworkGameClient_ProcessServerInfo, addr);
			AFXADDR_SET(cs2_engine_CSVCMsg_ServerInfo_is_hltv_offset, ResolveDisp32(match, 3));
			AFXADDR_SET(cs2_engine_CNetworkGameClient_m_bIsHLTV_offset, ResolveDisp32(match, 15));

			// follow CALL  CNetworkGameClientBase::vfunction102
			AfxAddr baseAddr = ResolveRel32(match, 20, 24);
			AfxAddr addr2 = FindPattern(MemRange(baseAddr, baseAddr + 0x400), "45 8B 85 ?? ?? ?? ?? 48 8D 15 ?? ?? ?? ?? 49 8B CE FF 15");
			// KeyValues::SetInt(pKVar8,"player",*(int *)((longlong)param_1 + 0x9c));
			if (addr2 && 0 == strcmp((const char*)ResolveRel32(addr2, 10, 14), "player")) {
				AFXADDR_SET(cs2_engine_CSVCMsg_ServerInfo_player_slot_offset, ResolveDisp32(addr2, 3));
			} else ADDR_MISSING(cs2_engine_CSVCMsg_ServerInfo_player_slot_offset);
		} else {
			ADDR_MISSING(cs2_engine_CNetworkGameClient_ProcessServerInfo);
			ADDR_MISSING(cs2_engine_CSVCMsg_ServerInfo_is_hltv_offset);
			ADDR_MISSING(cs2_engine_CNetworkGameClient_m_bIsHLTV_offset);
			ADDR_MISSING(cs2_engine_CSVCMsg_ServerInfo_player_slot_offset);
		}
	}

	// *param_1 = *(undefined4 *)(DAT_1809afb70 + 0xf8 + (longlong)param_2 * 0x18);
	// return param_1;
	{
		AfxAddr addr = FindVtableFn(engine2Dll, ".?AVCEngineClient@@", 34);
		AfxAddr match = addr ? FindPattern(MemRange(addr, addr + 0x40), "48 8D 0C 40 41 8B 84 C9 ?? ?? ?? ??") : 0;
		if (match) AFXADDR_SET(cs2_engine_CNetworkGameClient_m_nPlayerSlot_offset, ResolveDisp32(match, 8));
		else ADDR_MISSING(cs2_engine_CNetworkGameClient_m_nPlayerSlot_offset);
	}

	// the only function in it's vtable 
	// references "Expecting to drop next net message to be of type %u, but next message was type %u!?  Not dropped\n"
	if (AfxAddr addr = FindVtableFn(engine2Dll, ".?AVPacketEntitiesFilter@@", 0)) {
		AFXADDR_SET(cs2_engine_PacketEntitiesFilter_FilterMessage, addr);
	} else ADDR_MISSING(cs2_engine_PacketEntitiesFilter_FilterMessage);

    /*  cs2_engine_CRenderService_OnClientOutput

        To find search for references to the strings given bellow.

                 24 18
       1801e5715 55              PUSH       RBP
       1801e5716 56              PUSH       RSI
       1801e5717 57              PUSH       RDI
       1801e5718 41 54           PUSH       R12
       1801e571a 41 56           PUSH       R14
       1801e571c 48 83 ec 70     SUB        RSP,0x70
       1801e5720 48 8d 05        LEA        RAX,[s_C:\buildworker\csgo_rel_win64\bu_18055a   = "C:\\buildworker\\csgo_rel_win
                 49 53 37 00
       1801e5727 48 c7 44        MOV        qword ptr [RSP + local_68[8]],0x19d
                 24 38 9d
                 01 00 00
       1801e5730 48 89 44        MOV        qword ptr [RSP + local_68[0]],RAX=>s_C:\buildw   = "C:\\buildworker\\csgo_rel_win
                 24 30
       1801e5735 4c 8d 44        LEA        R8=>local_48,[RSP + 0x50]
                 24 50
       1801e573a 0f 10 44        MOVUPS     XMM0,xmmword ptr [RSP + local_68[0]]
                 24 30
       1801e573f 48 8d 05        LEA        RAX,[s_OnClientOutput_18055a7c8]                 = "OnClientOutput"
                 82 50 37 00
       1801e5746 4c 8b f2        MOV        R14,RDX
       1801e5749 48 89 44        MOV        qword ptr [RSP + local_58],RAX=>s_OnClientOutp   = "OnClientOutput"
                 24 40
       1801e574e 48 8d 15        LEA        RDX,[PTR_s_Client_Rendering_1805f1050]           = 18055aab8
                 fb b8 40 00
       1801e5755 f2 0f 10        MOVSD      XMM1,qword ptr [RSP + local_58]
                 4c 24 40
       1801e575b 48 8b f1        MOV        RSI,RCX
       1801e575e 48 8d 0d        LEA        RCX,[s_RenderService::OnClientOutput_18055aa48]  = "RenderService::OnClientOutput"
                 e3 52 37 00
       1801e5765 f2 0f 11        MOVSD      qword ptr [RSP + local_38],XMM1=>s_OnClientOut   = "OnClientOutput"
                 4c 24 60
       1801e576b 33 ff           XOR        EDI,EDI
       1801e576d 0f 29 44        MOVAPS     xmmword ptr [RSP + local_48[0]],XMM0=>DAT_1805
                 24 50
       1801e5772 ff 15 f8        CALL       qword ptr [->TIER0.DLL::VProfScopeHelper<0,0>:   = 005e0b32
                 3e 28 00
       1801e5778 48 8b 96        MOV        RDX,qword ptr [RSI + 0x1c0]
                 c0 01 00 00
    */
	{
		// 49 c7 43 b0 xx xx 00 00 is a source line number (VProf scope), it changes with engine updates.
		MemRange result = FindPatternString(textRange, "4c 8b dc 49 89 5b 10 49 89 6b 18 49 89 73 20 57 41 56 41 57 48 83 ec 70 49 c7 43 b0 ?? ?? 00 00");
		if (!result.IsEmpty()) AFXADDR_SET(cs2_engine_CRenderService_OnClientOutput, result.Start);
		else ADDR_MISSING(cs2_engine_CRenderService_OnClientOutput);
	}

	missing.Report();
}

void Addresses_InitSceneSystemDll(AfxAddr sceneSystemDll) {

    /*cs2_scenesystem_CSceneSystem_WaitForRenderingToComplete_vtable_idx

       To find the right function search for references to strings:
       - "WaitForRenderingToComplete".
    */
    AFXADDR_SET(cs2_scenesystem_CSceneSystem_WaitForRenderingToComplete_vtable_idx, 26);

    /*cs2_scenesystem_CSceneSystem_FrameUpdate_vtable_idx

       To find the right function search for references to strings:
       - "FrameUpdate"
       - "CSceneSystem::FrameUpdate"
       - "Invalid width/height for ScratchTarget, Size=%i, Width=%i/Height=%i"
    */
    AFXADDR_SET(cs2_scenesystem_CSceneSystem_FrameUpdate_vtable_idx, 74);

	MemRange textRange = GetTextRange(sceneSystemDll);
	CMissingAddrs missing("scenesystem.dll");

	// See the notes in HookSceneSystem (SceneSystem.cpp) on how to find these.

	// The drawing data flags byte moved (0x230 -> 0x250 in 2026-09-23 build), so it's wildcarded in the patterns below.
	if (AfxAddr addr = FindPattern(textRange, "48 89 5c 24 08 48 89 6c 24 10 48 89 74 24 18 57 41 54 41 55 41 56 41 57 48 81 ec ?? ?? 00 00 0f b6 81 ?? ?? 00 00 48 8b d9 4c 8b fa"))
		AFXADDR_SET(cs2_scenesystem_InitDrawingData, addr);
	else ADDR_MISSING(cs2_scenesystem_InitDrawingData);

	if (AfxAddr addr = FindPattern(textRange, "48 89 5c 24 20 55 48 83 ec 30 f6 81 ?? ?? 00 00 40"))
		AFXADDR_SET(cs2_scenesystem_DrawSceneData, addr);
	else ADDR_MISSING(cs2_scenesystem_DrawSceneData);

	if (AfxAddr addr = FindPattern(textRange, "4c 8b dc 53 48 81 ec d0 00 00 00 83 79 30 01 48 8b d9 0f 8c ?? ?? ?? ?? 48 8b 49 20 48 8d 15 ?? ?? ?? ??"))
		AFXADDR_SET(cs2_scenesystem_DrawCurrentPrimitives, addr);
	else ADDR_MISSING(cs2_scenesystem_DrawCurrentPrimitives);

	// See DebugSceneData function notes in HookSceneSystem (SceneSystem.cpp).
	AFXADDR_SET(cs2_scenesystem_CSceneView_GetName_vtable_idx, 0);
	AFXADDR_SET(cs2_scenesystem_CSceneObjectDesc_GetName_vtable_idx, 0);

	// See DebugSceneData function notes in HookSceneSystem (SceneSystem.cpp).
	AFXADDR_SET(cs2_scenesystem_CSceneLayer_m_nFlags_offset, 0x48);
	AFXADDR_SET(cs2_scenesystem_CSceneLayer_m_pszViewPass_offset, 0x4b8);
	AFXADDR_SET(cs2_scenesystem_CSceneObject_m_pDesc_offset, 0x18);

	// Found by looking for known index values (e.g. of C4 model) in the lower 15 bit or the full handle would work too (32 bit):
	// Also 8b 80 ?? ?? 00 00 8b c8 81 e1 ff 7f 00 00 83 f8 ff
	// a little above "%ix%i %s:%i (%d)" with " [RE-RENDER: different object flags requested]"
	// see following
	// if (*(uint *)(*plVar27 + 0xc0) != 0xffffffff) {
	//     uVar13 = *(uint *)(*plVar27 + 0xc0) & 0x7fff;
	// }
	AFXADDR_SET(cs2_scenesystem_CSceneObject_m_hEntity_offset, 0xC0);

	// Model name of a base / animatable scene object: poi(poi(poi(pSceneObject+0x10)+0x8)+0x8)
	AFXADDR_SET(cs2_scenesystem_CSceneObject_m_pMeshInstance_offset, 0x10);
	AFXADDR_SET(cs2_scenesystem_CMeshInstance_m_ppModel_offset, 0x8);
	AFXADDR_SET(cs2_scenesystem_CModel_m_pszName_offset, 0x8);

	// Scene object descriptors:
	// vtable[0] - GetDesc()
	// vtable[1] - DrawArray()
	// vtable[3] - DrawSingle()
	if (AfxAddr addr = FindClassVtable((HMODULE)sceneSystemDll, ".?AVCBaseSceneObjectDesc@@", 0, 0))
		AFXADDR_SET(cs2_scenesystem_CBaseSceneObjectDesc_vtable, addr);
	else ADDR_MISSING(cs2_scenesystem_CBaseSceneObjectDesc_vtable);

	if (AfxAddr addr = FindClassVtable((HMODULE)sceneSystemDll, ".?AVCAnimatableSceneObjectDesc@@", 0, 0))
		AFXADDR_SET(cs2_scenesystem_CAnimatableSceneObjectDesc_vtable, addr);
	else ADDR_MISSING(cs2_scenesystem_CAnimatableSceneObjectDesc_vtable);

	if (AfxAddr addr = FindClassVtable((HMODULE)sceneSystemDll, ".?AVCAggregateSceneObjectDesc@@", 0, 0))
		AFXADDR_SET(cs2_scenesystem_CAggregateSceneObjectDesc_vtable, addr);
	else ADDR_MISSING(cs2_scenesystem_CAggregateSceneObjectDesc_vtable);

	if (AfxAddr addr = FindClassVtable((HMODULE)sceneSystemDll, ".?AVCSkyBoxObjectDesc@@", 0, 0))
		AFXADDR_SET(cs2_scenesystem_CSkyBoxObjectDesc_vtable, addr);
	else ADDR_MISSING(cs2_scenesystem_CSkyBoxObjectDesc_vtable);

	if (AfxAddr addr = FindClassVtable((HMODULE)sceneSystemDll, ".?AVC6FaceSkyboxObjectDesc@@", 0, 0))
		AFXADDR_SET(cs2_scenesystem_C6FaceSkyboxObjectDesc_vtable, addr);
	else ADDR_MISSING(cs2_scenesystem_C6FaceSkyboxObjectDesc_vtable);

	if (AfxAddr addr = FindClassVtable((HMODULE)sceneSystemDll, ".?AVCProjectedDecalSceneObjectDesc@@", 0, 0))
		AFXADDR_SET(cs2_scenesystem_CProjectedDecalSceneObjectDesc_vtable, addr);
	else ADDR_MISSING(cs2_scenesystem_CProjectedDecalSceneObjectDesc_vtable);

	// Second reference to "WARNING: Trying to create a CRenderContextPtr without a valid context.\n" (fn with 4+1 params)
	if (AfxAddr addr = FindPattern(textRange, "40 53 56 57 48 83 ec 20 49 8b 00 49 8b d8 48 8b f9 45 33 c0 48 8b cb 49 8b f1 ff 90 e8 01 00 00"))
		AFXADDR_SET(cs2_scenesystem_CreateRenderContextPtr1, addr);
	else ADDR_MISSING(cs2_scenesystem_CreateRenderContextPtr1);

	// See FUN_18004aff0 doc/notes_cs2/sc_dump_lists.txt.
	// First reference to "WARNING: Trying to create a CRenderContextPtr without a valid context.\n" (fn with 3+1 params)
	if (AfxAddr addr = FindPattern(textRange, "40 55 53 57 48 8D 6C 24 ?? 48 81 EC ?? ?? ?? ?? 80 65 ?? ?? 33 C0"))
		AFXADDR_SET(cs2_scenesystem_CreateRenderContextPtr2, addr);
	else ADDR_MISSING(cs2_scenesystem_CreateRenderContextPtr2);

	missing.Report();
}

void Addresses_InitRenderSystemDx11Dll(AfxAddr renderSystemDx11Dll) {
	CMissingAddrs missing("rendersystemdx11.dll");

	// See MirvColors.cpp "g_Original_renderSmokes"
	//     buf = (**(code **)(*param_2 + 0x100))(param_2, 0x9c0, &data);   // Lock, returns a handle
	//     ... loop
	//     (**(code **)(*param_2 + 0x108))(param_2, buf, 0x9c0);           // Unlock, gets the handle
	if (AfxAddr addr = FindClassVtable((HMODULE)renderSystemDx11Dll, ".?AVCRenderContextDx11_SoftwareCommandLists@@", 0, 0))
		AFXADDR_SET(cs2_rendersystem_CRenderContextDx11_SoftwareCommandLists_vtable, addr);
	else ADDR_MISSING(cs2_rendersystem_CRenderContextDx11_SoftwareCommandLists_vtable);
	AFXADDR_SET(cs2_rendersystem_CRenderContextDx11_SoftwareCommandLists_LockDynamicConstantBuffer_vtable_idx, 32);
	AFXADDR_SET(cs2_rendersystem_CRenderContextDx11_SoftwareCommandLists_UnlockDynamicConstantBuffer_vtable_idx, 33);

	AFXADDR_SET(cs2_rendersystem_CRenderContextDx11_SoftwareCommandList_Commit_vtable_idx, 11);
	AFXADDR_SET(cs2_rendersystem_CRenderContextDx11_SoftwareCommandList_QueueCallback_vtable_idx, 142);

	missing.Report();
}

void Addresses_InitSchemaSystemDll(AfxAddr schemaSystemDll) {
	MemRange textRange = GetTextRange(schemaSystemDll);
	CMissingAddrs missing("schemasystem.dll");

	// 18000d8a7 48  89  05       MOV        qword ptr [DAT_180076730 ],RAX
	//           82  8e  06  00
	// 18000d8ae 4c  8d  0d       LEA        R9,[s_schema_list_bindings_<substring>_1800548   = "schema_list_bindings <substri
	//           0b  70  04  00
	// 18000d8b5 33  c0           XOR        EAX ,EAX
	// 18000d8b7 48  c7  05       MOV        qword ptr [DAT_18007675c ],0xc80000
	//           9a  8e  06
	//           00  00  00
	if (AfxAddr addr = FindPattern(textRange, "48 89 05 ?? ?? ?? ?? 4C 8D 0D ?? ?? ?? ?? 33 C0 48 C7 05"))
		AFXADDR_SET(cs2_schemasystem_g_SchemaSystem, ResolveRel32(addr, 3, 7));
	else ADDR_MISSING(cs2_schemasystem_g_SchemaSystem);

	missing.Report();
}

void Addresses_InitFileSystemStdioDll(AfxAddr fileSystemStdioDll) {
	CMissingAddrs missing("filesystem_stdio.dll");

	if (AfxAddr addr = FindVtableFn(fileSystemStdioDll, ".?AVCFileSystem_Stdio@@", 31))
		AFXADDR_SET(cs2_filesystem_CFileSystem_Stdio_AddSearchPath, addr);
	else ADDR_MISSING(cs2_filesystem_CFileSystem_Stdio_AddSearchPath);

	missing.Report();
}

void Addresses_InitMaterialSystem2Dll(AfxAddr materialSystem2Dll) {
	MemRange textRange = GetTextRange(materialSystem2Dll);
	CMissingAddrs missing("materialsystem2.dll");

	// 1 xref, called in the middle of 23 function of vtable for CMaterialSystem2
	//
	// LAB_18003d0a1                                   XREF[1]:     18003d077 (j)
	// 18003d0a1 49  8b  d4       MOV        RDX ,R12
	// 18003d0a4 48  8b  cd       MOV        RCX ,RBP
	// 18003d0a7 e8  84  4d       CALL       FUN_180011e30 <------
	//           fd  ff
	// 18003d0ac 4c  8b  e8       MOV        R13 ,RAX
	// 18003d0af 4c  8b  fd       MOV        R15 ,RBP
	// 18003d0b2 48  85  c0       TEST       RAX ,RAX
	// 18003d0b5 0f  84  16       JZ         LAB_18003d1d1
	//           01  00  00
	// 18003d0bb 0f  10  44       MOVUPS     XMM0 ,xmmword ptr [RSP  + local_38[0] ]
	//           24  30
	// 18003d0c0 c6  40  38  00    MOV        byte ptr [RAX  + 0x38 ],0x0
	// 18003d0c4 0f  11  00       MOVUPS     xmmword ptr [RAX ],XMM0
	// 18003d0c7 8b  86  68       MOV        EAX ,dword ptr [RSI  + 0x568 ]
	//           05  00  00
	// 18003d0cd 89  44  24  78    MOV        dword ptr [RSP  + local_res10 ],EAX
	// 18003d0d1 3b  86  78       CMP        EAX ,dword ptr [RSI  + 0x578 ]
	//           05  00  00
	//
	if (AfxAddr addr = FindPattern(textRange, "E8 ?? ?? ?? ?? 4C 8B E8 4C 8B FD 48 85 C0"))
		AFXADDR_SET(cs2_materialsystem_CMaterial2_FindParam, ResolveRel32(addr, 1, 5));
	else ADDR_MISSING(cs2_materialsystem_CMaterial2_FindParam);

	// function call in 30 function of vtable for CMaterial
	if (AfxAddr addr = FindPattern(textRange, "f6 41 ?? 04 ?? ?? e8 ?? ?? ?? ?? 80 63 ?? fb"))
		AFXADDR_SET(cs2_materialsystem_CMaterial2_Update, ResolveRel32(addr, 7, 11));
	else ADDR_MISSING(cs2_materialsystem_CMaterial2_Update);

	// calls 80th function for CResourceSystem, and has 0x74616d76
	// The 80th for CResourceSystem has following strings:
	// "WARNING: %s resource '%s' (%016llX) requested but is not in the system. (Missing from from a manifest?)\n"
	// "ERROR: %s resource '%s' (%016llX) requested is not loaded and may have been deleted.\n"
	if (AfxAddr addr = FindVtableFn(materialSystem2Dll, ".?AVCMaterialSystem2@@", 14))
		AFXADDR_SET(cs2_materialsystem_CMaterialSystem2_FindMaterial, addr);
	else ADDR_MISSING(cs2_materialsystem_CMaterialSystem2_FindMaterial);

	missing.Report();
}

void Addresses_InitResourceSystemDll(AfxAddr resourceSystemDll) {
	// In materialsystem2.dll see below in func with
	// "NOTE: Use mat_print_materials instead, and then click on the hyperlink for a given material. That will call this concommand with the correctly formatted argument.\n"
	// (**(code **)(*ResourceSystem + 0x128))(ResourceSystem,0x74616d76,local_198, 7);
	AFXADDR_SET(cs2_resourcesystem_CResourceSystem_GetMaterials_vtable_idx, 32);

	// "Resource \"%s\" was explicitly loaded with a blocking load.\n"
	// There are 2 precache functions in vtable next to each other, this is first one
	AFXADDR_SET(cs2_resourcesystem_CResourceSystem_PreCache_vtable_idx, 40);

	// Resource name info passed to PreCache (0xE0 bytes, starts with a CBufferString),
	// see where func is called with "FixupResourceName: Illegal full path passed in (\"%s\")!\n" in client.dll.
	AFXADDR_SET(cs2_resourcesystem_ResourceNameInfo_hash_offset, 0xD0);
	AFXADDR_SET(cs2_resourcesystem_ResourceNameInfo_extension_offset, 0xD8);

	// Reference count of a resource binding (e.g. CMaterial2 ** returned by cs2_materialsystem_CMaterialSystem2_FindMaterial).
	AFXADDR_SET(cs2_resourcesystem_ResourceBinding_m_nRefCount_offset, 0x20);
}

void Addresses_InitParticlesDll(AfxAddr particlesDll) {
	CMissingAddrs missing("particles.dll");

	if (AfxAddr addr = FindClassVtable((HMODULE)particlesDll, ".?AVCParticleObjectDesc@@", 0, 0))
		AFXADDR_SET(cs2_particles_CParticleObjectDesc_vtable, addr);
	else ADDR_MISSING(cs2_particles_CParticleObjectDesc_vtable);

	// pSceneObject + 0x10 -> object of ".?AVCParticleSystemDefinition@@"
	// poi(poi(poi(poi(poi(pSceneObject+0x10)+0x90)))-8)+c --> ".?AVC_OP_RopeSpringConstraint@@"
	// poi(poi(pSceneObject+0x10)+0x250) --> // particles/entity/path_particle_cable_static.vpcf
	AFXADDR_SET(cs2_particles_CParticleObject_m_pDefinition_offset, 0x10);
	AFXADDR_SET(cs2_particles_CParticleSystemDefinition_m_pszFilePath_offset, 0x250);

	missing.Report();
}

void Addresses_InitClientDll(AfxAddr clientDll) {
	MemRange textRange = GetTextRange(clientDll);
	CMissingAddrs missing("client.dll");

	/*  cs2_client_CCSGO_HudDeathNotice_lifetime_offset
	    cs2_client_CCSGO_HudDeathNotice_lifetimemod_offset

	    In the end of g_Original_handlePlayerDeath function (see DeatMsg.cpp):

            FUN_180e05690(lVar11,DAT_182413994,*(undefined4 *)(PTR_DAT_18208ed60 + 0x30));
            FUN_180e05690(lVar11,DAT_18241399c,*(undefined4 *)(param_1 + 0x78));
            if ((cVar4 == '\0') && ((char)uVar19 == '\0')) {
            uVar5 = 0x3f800000;
            }
            else {
            uVar5 = *(undefined4 *)(param_1 + 0x7c);
            }
            FUN_180e05690(lVar11,DAT_1824139a4,uVar5);
            return;
	*/
	{
		MemRange result = FindPatternString(textRange, "F3 0F 10 53 ?? E8 ?? ?? ?? ?? 45 84 E4 75 0F 40 84 F6 75 ?? F3 0F 10 15 ?? ?? ?? ?? EB 05 F3 0F 10 53 ??");
		if (!result.IsEmpty()) {
			AFXADDR_SET(cs2_client_CCSGO_HudDeathNotice_lifetime_offset, ResolveDisp8(result.Start, 4));
			AFXADDR_SET(cs2_client_CCSGO_HudDeathNotice_lifetimemod_offset, ResolveDisp8(result.Start, 34));
		}
		else {
			ADDR_MISSING(cs2_client_CCSGO_HudDeathNotice_lifetime_offset);
			ADDR_MISSING(cs2_client_CCSGO_HudDeathNotice_lifetimemod_offset);
		}
	}

      /*    cs2_client_RenderInitScopeOverlay

            The function is called in the render pipleline function that refrences strings such as "Create PerViewConstantBufferCsgo_t",
            "intermediate_depth_rt", "intermediate_color_rt", somewhat after the string ref "Engine2/RenderingPipeline/AmbientOcclusionProxies"
            in a pattern that looks like this:

            _local_1ed8 = ZEXT816(0);
            pfVar23 = (float *)FUN_18036dc30(local_1e60,local_e98,0x978903ad,local_1ed8);
            fVar2 = *pfVar23;
            FUN_1811d0100(local_14d8);
            if ((local_1ce7 == '\0') && (lVar24 = FUN_180c7d0d0(), lVar24 != 0)) {
                  FUN_1808e2410(lVar24,local_14d8); // This is the RenderScopeOverlay function we want to hook.
            }
            ppcVar22 = (code **)0x0


            void FUN_1808e2410(longlong *param_1,undefined4 *param_2)
            {
                  // ...
                  local_res10[0] = 0x3f800000;
                  local_res18[0] = 0;
                  FUN_18075e050(local_res8,*(undefined4 *)(param_1[2] + 0x38));
                  // ...
            }
      */
	{
		MemRange result = FindPatternString(textRange, "48 8b c4 53 57 48 83 ec 68 48 8b fa 44 0f 29 40 b8");
		if (!result.IsEmpty()) AFXADDR_SET(cs2_client_RenderInitScopeOverlay, result.Start);
		else ADDR_MISSING(cs2_client_RenderInitScopeOverlay);
	}

	//
	// mirv_deathmsg (DeathMsg.cpp)

	// can be found with strings like "attacker" and "userid", etc. it basically takes all info from player_death event, called by rbanch in a function that references "player_death", "realtime_passthrough"
	if (AfxAddr addr = FindPattern(textRange, "48 89 4C 24 ?? 55 53 41 54 41 57 48 8D AC 24 ?? ?? ?? ?? 48 81 EC ?? ?? ?? ?? 48 8B 02"))
		AFXADDR_SET(cs2_client_CCSGO_HudDeathNotice_HandlePlayerDeath, addr);
	else ADDR_MISSING(cs2_client_CCSGO_HudDeathNotice_HandlePlayerDeath);

	// called in multiple places with strings like "userid", "attacker", etc. as first argument, length as second argument and length XOR 0x31415926
	// e.g. in function above too
	if (AfxAddr addr = FindPattern(textRange, "48 83 EC 28 45 8B D0 4C 8B C9 48 83 FA 04 0F 82 ?? ?? ?? ?? 0F B6 09 48 89 5C 24 20 8D 41 BF 3C 19 77 03 80 C1 20"))
		AFXADDR_SET(cs2_client_HashString, addr);
	else ADDR_MISSING(cs2_client_HashString);

	// snippet from function handlePlayerDeath above
	//   if (*(char *)(lVar17 + 0xb8) == '\0') {
	//     uVar18 = FUN_1808a1a00();
	//
	//     iVar10 = FUN_1808af610(uVar18); // the one we need called here, it returns local steamid, function has 2 xrefs
	//									   // later there is check if attackersteamid is equal to local one
	//
	//     if (((iVar10 != 0) && (plVar14 != (longlong *)0x0)) &&
	//        (piVar13 = (int *)FUN_18056a170(plVar14,&uStackX_20), *piVar13 == iVar10)) {
	//       bVar4 = true;
	//     }
	//   }
	if (AfxAddr addr = FindPattern(textRange, "40 53 48 83 EC ?? 8B 51 ?? 48 8B D9 83 FA FF 0F 84 ?? ?? ?? ?? 4C 8B 0D ?? ?? ?? ??"))
		AFXADDR_SET(cs2_client_GetLocalSteamId, addr);
	else ADDR_MISSING(cs2_client_GetLocalSteamId);

	// In case it breaks see nearby functions in vtable, it just returns DAT.
	AFXADDR_SET(cs2_client_CPanel2D_GetClientClass_vtable_idx, 61);

	// Panorama (credit https://github.com/danielkrupinski/Osiris)

	/* In the middle of big function with MULTIPLE (3+) references to "Attempted to cast panel '%s' to type '%s'" and multiple to "file://{images}/%s.png":
        }
LAB_1809a7daf:
        if (DAT_181fc46d8 != (longlong *)0x0) {
          local_230 = FUN_1809bf960; <-- next 2 sigs in this one!!!
          local_238 = lVar12;
          (**(code **)(*DAT_181fc46d8 + 0x120))(DAT_181fc46d8,DAT_181c51f4c,plVar11,&local_238);
        }
      }
LAB_1809a7de1
	*/
	/*
                             LAB_1809bf9e6                                   XREF[1]:     1809bf9d9(j)
       1809bf9e6 48 8b 4f 08     MOV        RCX,qword ptr [RDI + 0x8]
       1809bf9ea 4c 8d 05        LEA        R8,[DAT_1814ed000]
                 0f d6 b2 00
       1809bf9f1 0f b7 12        MOVZX      EDX=>DAT_181e808b8,word ptr [RDX]
       1809bf9f4 48 8b 01        MOV        RAX,qword ptr [RCX]
       1809bf9f7 ff 90 d0        CALL       qword ptr [RAX + 0x8d0]
                 08 00 00
       1809bf9fd 48 8b f0        MOV        RSI,RAX
       1809bfa00 48 85 c0        TEST       RAX,RAX
	*/
	if (AfxAddr addr = FindPattern(textRange, "48 8b 4f 08 4c 8d 05 ?? ?? ?? ?? 0f b7 12 48 8b 01 ff 90 ?? ?? ?? ?? 48 8b f0 48 85 c0"))
		AFXADDR_SET(cs2_client_CUIPanel_GetAttributeString_vtable_idx, ResolveVtableIdx32(addr, 19));
	else ADDR_MISSING(cs2_client_CUIPanel_GetAttributeString_vtable_idx);

	/*
                             LAB_1809bfa6a                                   XREF[1]:     1809bfa5d(j)
       1809bfa6a 48 8b 4f 08     MOV        RCX,qword ptr [RDI + 0x8]
       1809bfa6e 4c 8d 05        LEA        R8,[DAT_1814ed000]
                 8b d5 b2 00
       1809bfa75 0f b7 13        MOVZX      EDX,word ptr [RBX]=>DAT_181e808b8
       1809bfa78 48 8b 01        MOV        RAX,qword ptr [RCX]
       1809bfa7b ff 90 00        CALL       qword ptr [RAX + 0x900]
                 09 00 00
       1809bfa81 b0 01           MOV        AL,0x1
       1809bfa83 e9 1a ff        JMP        LAB_1809bf9a2
                 ff ff
	*/
	if (AfxAddr addr = FindPattern(textRange, "48 8b 4f 08 4c 8d 05 ?? ?? ?? ?? 0f b7 13 48 8b 01 ff 90 ?? ?? ?? ?? b0 01 e9 ?? ?? ?? ??"))
		AFXADDR_SET(cs2_client_CUIPanel_SetAttributeString_vtable_idx, ResolveVtableIdx32(addr, 19));
	else ADDR_MISSING(cs2_client_CUIPanel_SetAttributeString_vtable_idx);

	// "Can\'t call Panorama Symbol constructor outside panorama.dll until UIEngine is i nitialized! Symbol: %s"
	// these are one after each other
	if (AfxAddr addr = FindPattern(textRange, "48 8B 01 4C 8B C3 BA ?? ?? ?? ?? FF 90 ?? ?? ?? ?? 48 8B 5C 24 ?? 66 89 07")) {
		AfxAddr makeSymbolIdx = ResolveVtableIdx32(addr, 13);
		AFXADDR_SET(cs2_client_CUIEngine_MakeSymbol_vtable_idx, makeSymbolIdx);
		AFXADDR_SET(cs2_client_CUIEngine_FindSymbol_vtable_idx, makeSymbolIdx + 1);
		AFXADDR_SET(cs2_client_CUIEngine_ResolveSymbol_vtable_idx, makeSymbolIdx + 2);
	}
	else ADDR_MISSING(cs2_client_CUIEngine_MakeSymbol_vtable_idx);

	// function has CreatePanelWithCurrentContext string
	// engine is DAT that param_1 assigned to
	if (AfxAddr addr = FindPattern(textRange, "48 89 78 ?? 48 89 0D ?? ?? ?? ??"))
		AFXADDR_SET(cs2_client_g_pUIEngine, ResolveRel32(addr, 7, 11));
	else ADDR_MISSING(cs2_client_g_pUIEngine);

	//
	// mirv_colors (MirvColors.cpp)

	// called with offset to m_Glow of C_BaseModelEntity as first argument
	// Since 2026-09-23 the color is compared as one dword (cmp [rcx], edx) instead of 4 byte compares.
	if (AfxAddr addr = FindPattern(textRange, "40 53 48 83 EC 20 48 8B D9 48 83 C1 40 39 11 74 02 89 11 E8 ?? ?? ?? ?? 48 8B 4B 18 48 85 C9"))
		AFXADDR_SET(cs2_client_CGlowProperty_SetGlowColor, addr);
	else ADDR_MISSING(cs2_client_CGlowProperty_SetGlowColor);

	// can be found with offsets to m_vSmokeColor and m_vSmokeDetonationPos
	if (AfxAddr addr = FindPattern(textRange, "40 53 48 83 EC ?? 8B 91 ?? ?? ?? ?? 48 8B D9 85 D2 75"))
		AFXADDR_SET(cs2_client_ApplySmokeProps, addr);
	else ADDR_MISSING(cs2_client_ApplySmokeProps);

	//   has "SmokeRenderer", "LockDynamicConstantBuffer failed in %s", "Unable to render more than %d smokes.\n"
	//   see also 1 fn in ".?AVCSmokeVolumeSceneObjectDesc@@" vtable, it's in the last else block
	if (AfxAddr addr = FindPattern(textRange, "48 89 54 24 ?? 55 57 41 54 48 8D AC 24 ?? ?? ?? ?? 48 81 EC ?? ?? ?? ?? 48 8B 05 ?? ?? ?? ??"))
		AFXADDR_SET(cs2_client_RenderSmokes, addr);
	else ADDR_MISSING(cs2_client_RenderSmokes);

	// can be found close to functions below before calling them
	if (AfxAddr addr = FindPattern(textRange, "48 8B 05 ?? ?? ?? ?? C3 CC CC CC CC CC CC CC CC 48 89 5C 24 10 57"))
		AFXADDR_SET(cs2_client_GetParticleManager, addr);
	else ADDR_MISSING(cs2_client_GetParticleManager);

	// next three functions can be found with "particles/entity/spectator_utility_trail.vpcf" or with offsets to m_nSnapshotTrajectoryEffectIndex, etc.
	if (AfxAddr addr = FindPattern(textRange, "40 55 53 48 8D 6C 24 ?? 48 81 EC ?? ?? ?? ?? 80 B9"))
		AFXADDR_SET(cs2_client_DrawStuff, addr);
	else ADDR_MISSING(cs2_client_DrawStuff);

	if (AfxAddr addr = FindPattern(textRange, "4C 8B DC 53 48 81 EC ?? ?? ?? ?? F2 0F 10 05"))
		AFXADDR_SET(cs2_client_CreateParticle, addr);
	else ADDR_MISSING(cs2_client_CreateParticle);

	if (AfxAddr addr = FindPattern(textRange, "48 89 5C 24 ?? 48 89 74 24 ?? 57 48 83 EC ?? F3 0F 10 1D ?? ?? ?? ?? 41 8B F8 8B DA 4C 8D 05"))
		AFXADDR_SET(cs2_client_UpdateParticle, addr);
	else ADDR_MISSING(cs2_client_UpdateParticle);

	//
	// MirvCommands.cpp

	// near "OnFlashMaxAlphaChanged"
	// checks for m_flFlashMaxAlpha in param_2 and sets it to param_3 if it's not the same
	if (AfxAddr addr = FindPattern(textRange, "F3 41 0F 10 08 F3 0F 10 82 ?? ?? ?? ?? 0F 2E C1 7A ?? 74 ??"))
		AFXADDR_SET(cs2_client_OnFlashMaxAlphaChanged, addr);
	else ADDR_MISSING(cs2_client_OnFlashMaxAlphaChanged);

	// called in func with "cs_win_panel_match", "cs_game_disconnected", "cs_match_end_restart","nextlevel_changed","hltv_replay" in the end inside if statement
	// has strings "team_intro_end", "hide_deathpanel"
	if (AfxAddr addr = FindPattern(textRange, "48 8B C4 88 50 ?? 55 41 56 48 8B EC 48 83 EC ?? 80 79 ?? 00 4C 8B F1"))
		AFXADDR_SET(cs2_client_EOM, addr);
	else ADDR_MISSING(cs2_client_EOM);

	// See where spec_show_xray is checked, has offsets to glowProperty
	// Also called first in 242 vtable function for C_BaseModelEntity and other 100+ entities with m_Glow (CGlowProperty)
	if (AfxAddr addr = FindPattern(textRange, "48 89 5C 24 ?? 57 48 83 EC ?? 48 8B 05 ?? ?? ?? ?? 48 8B D9 F3 0F 10 41"))
		AFXADDR_SET(cs2_client_SetGlowProps, addr);
	else ADDR_MISSING(cs2_client_SetGlowProps);

	// C_BaseModelEntity vtable 242 it should have 2 function calls with m_Glow (CGlowProperty)
	// go to second function call, there go to first function call
	// that function should return m_bGlowing of CGlowProperty
	if (AfxAddr addr = FindPattern(textRange, "E8 ?? ?? ?? ?? 45 33 F6 84 C0 0F 84"))
		AFXADDR_SET(cs2_client_CGlowProperty_ShouldGlow, ResolveRel32(addr, 1, 5));
	else ADDR_MISSING(cs2_client_CGlowProperty_ShouldGlow);

	// Has offset to material of skybox (other members too), pCSceneSystem and it's function to update skybox.
	//
	// Could be found if you see callstack for function of vtable for CSceneSystem (currently 39th)
	// To trigger update just skip demo backwards or load level.
	//
	// Also it's referenced in 10th vtable function of C_EnvSky (we are getting it from there)
	//
	// 1801c02cb 48  8b  0d       MOV        RCX, qword ptr [DAT_182025518] // CSceneSystem
	//           46  52  e6  01
	// 1801c02d2 48  8d  55  30   LEA        RDX => local_res8, [RBP + 0x30]
	// 1801c02d6 48  8b  01       MOV        RAX, qword ptr [RCX]
	// 1801c02d9 4c  8b  88       MOV        R9, qword ptr [RAX + 0x138] // 39th function of CSceneSystem
	//           38  01  00  00
	// 1801c02e0 48  8b  87       MOV        RAX, qword ptr [RDI + 0xec0] // offset to m_hSkyMaterial of C_EnvSky
	//           c0  0e  00  00
	// 1801c02e7 48  89  45  30   MOV        qword ptr [RBP + local_res8], RAX
	// 1801c02eb 41  ff  d1       CALL       R9
	if (AfxAddr addr = FindPattern(textRange, "33 DB 48 8D 05 ?? ?? ?? ?? 48 8B CF 48 89 44 24 ??"))
		AFXADDR_SET(cs2_client_C_EnvSky_ForceUpdateSkybox, ResolveRel32(addr, 5, 9));
	else ADDR_MISSING(cs2_client_C_EnvSky_ForceUpdateSkybox);

	// Must hit the lea inside ForceUpdateSkybox (C_EnvSky pointer field, 0x10E8 in 2026-09-23 build).
	// The shorter "48 8D B3 ?? ?? ?? ?? 48 8B 0E" first matches an unrelated function there (offset 0x118).
	if (AfxAddr addr = FindPattern(textRange, "48 8D B3 ?? ?? ?? ?? 48 8B 0E 48 85 C9"))
		AFXADDR_SET(cs2_client_C_EnvSky_UnkPtr_offset, *(uint32_t*)(addr + 3));
	else ADDR_MISSING(cs2_client_C_EnvSky_UnkPtr_offset);

	//
	// mirv_viewmodel (ViewModel.cpp)

	// This function references the cvars viewmodel_offset_x, viewmodel_offset_y, viewmodel_offset_z, viewmodel_offset_fov (usually 3rd reference).
	// can be also found with 00 00 88 42 (68.0 in float), which is max limit for fov
	// there are 2 similiar functions, make sure to test if it breakes again to not confuse them
	if (AfxAddr addr = FindPattern(textRange, "48 89 5C 24 ?? 48 89 6C 24 ?? 48 89 74 24 ?? 57 48 83 EC ?? 49 8B E8 48 8B F2 48 8B F9 E8 ?? ?? ?? ??"))
		AFXADDR_SET(cs2_client_ViewmodelFunc, addr);
	else ADDR_MISSING(cs2_client_ViewmodelFunc);

	// vtable byte offset 0xac8 for "C_CSGO_TeamPreviewModel" class (4th from end.).
	// This function is called right after the first call to cs2_client_ViewmodelFunc function.
	if (AfxAddr addr = FindPattern(textRange, "40 53 48 83 EC ?? 80 B9 ?? ?? ?? ?? ?? 48 8B D9 0F 84 ?? ?? ?? ?? 48 8B 89 ?? ?? ?? ?? 48 85 C9 75"))
		AFXADDR_SET(cs2_client_ViewmodelHandFunc, addr);
	else ADDR_MISSING(cs2_client_ViewmodelHandFunc);

	//
	// mirv_replace_name (ReplaceName.cpp)

	// references "<failure>"
	if (AfxAddr addr = FindPattern(textRange, "40 55 53 41 54 41 55 41 56 41 57 48 8d ac 24 ?? ?? ?? ?? 48 81 ec ?? ?? ?? ?? 4c 8b ea 4c 8b e1 45 84 c9 75 24 44 8b 4a 04 41 f7 c1 ff ff ff 3f"))
		AFXADDR_SET(cs2_client_GetDecoratedPlayerName, addr);
	else ADDR_MISSING(cs2_client_GetDecoratedPlayerName);

	// Called on the This of cs2_client_GetDecoratedPlayerName.
	AFXADDR_SET(cs2_client_GetDecoratedPlayerName_GetUserId_vtable_idx, 7);

	// fn has 3rd reference to string "WWWWWWWWWWWWWWWW"
	// vtable index was 226 before 2026-09-23 build
	if (AfxAddr addr = FindVtableFn(clientDll, ".?AVCCSPlayerController@@", 230))
		AFXADDR_SET(cs2_client_CCSPlayerController_GetPlayerName, addr);
	else ADDR_MISSING(cs2_client_CCSPlayerController_GetPlayerName);

	//
	// Entities (ClientEntitySystem.cpp)

	// GetClientClass function.
	// find it by searching for 4th full-ptr ref to "C_PlantedC4" subtract sizeof(void*) (0x8) and search function that references this struct.
	// you need to search for raw bytes, GiHidra doesn't seem to find the reference.
	// was 48 before 2026-09-23 build
	AFXADDR_SET(cs2_client_CEntityInstance_GetClientClass_vtable_idx, 49);

	// See cl_ent_text drawing function.
	// was 155 before 2026-09-23 build
	AFXADDR_SET(cs2_client_CEntityInstance_IsPlayerPawn_vtable_idx, 158);

	// See cl_ent_text drawing function. Near "Pawn: (%d) Name: %s".
	// was 156 before 2026-09-23 build
	AFXADDR_SET(cs2_client_CEntityInstance_IsPlayerController_vtable_idx, 159);

	// GetRenderEyeAngles vtable offset minus 1
	// was 170 before 2026-09-23 build
	AFXADDR_SET(cs2_client_CEntityInstance_GetRenderEyeOrigin_vtable_idx, 173);

	// See cl_track_render_eye_angles. Near "Render eye angles: %.7f, %.7f, %.7f\n".
	// was 171 before 2026-09-23 build
	AFXADDR_SET(cs2_client_CEntityInstance_GetRenderEyeAngles_vtable_idx, 174);

	// https://github.com/bruhmoment21/cs2-sdk
	AFXADDR_SET(cs2_client_CGameEntitySystem_OnAddEntity_vtable_idx, 15);
	AFXADDR_SET(cs2_client_CGameEntitySystem_OnRemoveEntity_vtable_idx, 16);

	// "Entities/Client Entity Count"
	if (AfxAddr addr = FindPattern(textRange, "40 55 53 48 8d ac 24 ?? ?? ?? ?? 48 81 ec ?? ?? ?? ?? 48 8b 0d ?? ?? ?? ?? 33 d2 e8 ?? ?? ?? ??")) {
		AFXADDR_SET(cs2_client_g_pEntityList, ResolveRel32(addr, 18 + 3, 18 + 7));
		AFXADDR_SET(cs2_client_CGameEntitySystem_GetHighestEntityIterator, ResolveRel32(addr, 27 + 1, 27 + 5));
	}
	else {
		ADDR_MISSING(cs2_client_g_pEntityList);
		ADDR_MISSING(cs2_client_CGameEntitySystem_GetHighestEntityIterator);
	}

	// see near "no such entity %d\n" called with pEntityList and uint
	// or near "Format: ent_find_index <index>\n" called only with uint and there's pEntityList inside with uint
	if (AfxAddr addr = FindPattern(textRange, "4c 8d 49 10 81 fa fe 7f 00 00"))
		AFXADDR_SET(cs2_client_CGameEntitySystem_GetEntityFromIndex, addr);
	else ADDR_MISSING(cs2_client_CGameEntitySystem_GetEntityFromIndex);

	// these two called one after each other
	// there is only one placed where they are called together
	//
	//                             LAB_1802066cd                                   XREF[1]:     18020660b (j)
	// 1802066cd 8b  4f  6c       MOV        ECX ,dword ptr [RDI  + 0x6c ]
	// 1802066d0 83  e9  01       SUB        ECX ,0x1
	// 1802066d3 0f  84  3d       JZ         LAB_180206816
	//           01  00  00
	// 1802066d9 83  f9  01       CMP        ECX ,0x1
	// 1802066dc 75  4c           JNZ        LAB_18020672a
	// 1802066de 4c  8b  47  30    MOV        R8,qword ptr [RDI  + 0x30 ]
	// 1802066e2 48  8d  95       LEA        RDX =>Stack [0x28 ],[RBP  + 0xc0 ]
	//           c0  00  00  00
	// 1802066e9 48  8b  ce       MOV        RCX ,RSI
	// 1802066ec e8  9f  bf       CALL       FUN_1808c2690                                    undefined FUN_1808c2690()
	//           6b  00
	// 1802066f1 0f  b6  95       MOVZX      EDX ,byte ptr [RBP  + Stack [0x28 ]]
	//           c0  00  00  00
	// 1802066f8 84  d2           TEST       DL,DL
	// 1802066fa 74  29           JZ         LAB_180206725
	// 1802066fc 4c  8d  45  b0    LEA        R8=>local_e8 ,[RBP  + -0x50 ]
	// 180206700 48  8b  ce       MOV        RCX ,RSI
	// 180206703 e8  78  ca       CALL       FUN_1808b3180                                    undefined FUN_1808b3180()
	//
	// to find this place find function with 5 arguments near "Unable to create non-precached breakable%s\n"
	// then in that function find place like this
	//
	//   else if (((*(int *)((longlong)param_4 + 0x6c) == 2) &&
	//          (FUN_1808c2690(param_3,&param_5,param_4[6]), (char)param_5 != '\0')) &&
	//         (FUN_1808b3180(param_3,(char)param_5,&local_e8), cVar2 != '\0')) {
	//   FUN_1815f22b0(param_2,(char)param_5,local_158,&local_108);
	// }
	//
	// first function can be found near "attachment_point" or called with "muzzle_flash" as last arg
	// second function in some places can be found with offset to m_nAttachmentIndex of CEffectData as 2nd arg
	//
	// Since 2026-09-23 the je between the calls is near (0F 84 rel32) instead of short, so the second call is at +27.
	if (AfxAddr addr = FindPattern(textRange, "E8 ?? ?? ?? ?? 0F B6 95 ?? ?? ?? ?? 84 D2 0F 84 ?? ?? ?? ?? 4C 8D 45 B0 48 8B CE E8 ?? ?? ?? ??")) {
		AFXADDR_SET(cs2_client_LookupAttachment, ResolveRel32(addr, 1, 5));
		AFXADDR_SET(cs2_client_GetAttachment, ResolveRel32(addr, 27 + 1, 27 + 5));
	}
	else {
		ADDR_MISSING(cs2_client_LookupAttachment);
		ADDR_MISSING(cs2_client_GetAttachment);
	}

	//
	// Game events (GameEvents.cpp)
	{
		void ** vtable = (void **)FindClassVtable((HMODULE)clientDll, ".?AVCGameEventManager@@", 0, 0);
		if (vtable) {
			AFXADDR_SET(cs2_client_CGameEventManager_CreateEvent, (AfxAddr)vtable[6]);
			AFXADDR_SET(cs2_client_CGameEventManager_FireEvent, (AfxAddr)vtable[7]);
			AFXADDR_SET(cs2_client_CGameEventManager_FireEventClientSide, (AfxAddr)vtable[8]);
			AFXADDR_SET(cs2_client_CGameEventManager_FreeEvent, (AfxAddr)vtable[10]);
		}
		else {
			ADDR_MISSING(cs2_client_CGameEventManager_CreateEvent);
			ADDR_MISSING(cs2_client_CGameEventManager_FireEvent);
			ADDR_MISSING(cs2_client_CGameEventManager_FireEventClientSide);
			ADDR_MISSING(cs2_client_CGameEventManager_FreeEvent);
		}
	}

	//
	// main.cpp

	/*
		This is where it checks for engine->IsPlayingDemo() (and afterwards for cl_demoviewoverride (float))
		before under these conditions it is calling CalcDemoViewOverride, so this is in CViewRender::SetUpView:

00007ffa`178e34ec 488b0d05b37e01   mov     rcx, qword ptr [7FFA190CE7F8h]
00007ffa`178e34f3 488b01           mov     rax, qword ptr [rcx]
00007ffa`178e34f6 ff9050010000     call    qword ptr [rax+150h]
00007ffa`178e34fc 0f57ff           xorps   xmm7, xmm7
00007ffa`178e34ff 84c0             test    al, al
00007ffa`178e3501 7457             je      00007FFA178E355A
00007ffa`178e3503 baffffffff       mov     edx, 0FFFFFFFFh
                 ff ff

		Since the 2026-09-23 build the cl_demoviewoverride read after the je is "lea rcx, cvar" (was "mov edx, -1")
		and CViewSetup is held in rbx (mov rbx, rdx at function start), not in r14 anymore.
	*/
	if (AfxAddr addr = FindPattern(textRange, "48 8b 0d ?? ?? ?? ?? 48 8b 01 ff 90 50 01 00 00 0f 57 ff 84 c0 74 ?? 48 8d 0d"))
		AFXADDR_SET(cs2_client_CViewRender_SetUpView_IsPlayingDemo, addr);
	else ADDR_MISSING(cs2_client_CViewRender_SetUpView_IsPlayingDemo);

	if (AfxAddr addr = FindVtableFn(clientDll, ".?AVCViewRender@@", 4))
		AFXADDR_SET(cs2_client_CViewRender_UnkMakeMatrix, addr);
	else ADDR_MISSING(cs2_client_CViewRender_UnkMakeMatrix);

	/*
	   GetSplitScreenPlayer(int):
	   This function is called in GetLocalPlayerController script function in clientDll,
	   go inside of function there and it's called with 0.

       1808541f0 40 53           PUSH       RBX
       1808541f2 48 83 ec 20     SUB        RSP,0x20
       1808541f6 8b 91 9c        MOV        EDX,dword ptr [RCX + 0x9c]
                 00 00 00
       1808541fc 48 8b d9        MOV        RBX,RCX
       1808541ff 83 fa ff        CMP        EDX,-0x1
       180854202 0f 84 27        JZ         LAB_18085432f
                 01 00 00
       180854208 4c 8b 0d        MOV        R9,qword ptr [DAT_1818b7d68]
                 59 3b 06 01
       18085420f 4d 85 c9        TEST       R9,R9
	*/
	if (AfxAddr addr = FindPattern(textRange, "48 83 EC ?? 83 F9 ?? 75 ?? 48 8B 0D ?? ?? ?? ?? 48 8D 54 24 ?? 48 8B 01 FF 90 ?? ?? ?? ?? 8B 08 48 63 C1 48 8D 0D ?? ?? ?? ?? 48 8B 04 C1 48 83 C4 ?? C3"))
		AFXADDR_SET(cs2_client_GetSplitScreenPlayer, addr);
	else ADDR_MISSING(cs2_client_GetSplitScreenPlayer);

	// mirv_pov (MirvPov.cpp)
	//
	{
		AfxAddr vidx = AFXADDR_GET(cs2_client_CEntityInstance_GetRenderEyeAngles_vtable_idx);
		AfxAddr addr = (vidx != AFXADDR_INVALID) ? FindVtableFn(clientDll, ".?AVC_CSPlayerPawn@@", vidx) : 0;
		//  if (((DAT_182536520 == 0) &&
		// (((DAT_18255a0f5 == '\0' || (*(char *)(DAT_18255b370 + 0x58) == '\0')) &&
		// (iVar1 = FUN_1805012c0(&PTR_vftable_1821faf20), iVar1 == 0)))) &&
		// ((*(char *)(param_1 + 0x569) != '\0' || (*(char *)(param_1 + 0x14c5) != '\0')))) { <------
		AfxAddr match = addr ? FindPattern(MemRange(addr, addr + 0x80), "38 83 ?? ?? ?? ?? 75 ?? 38 83 ?? ?? ?? ?? 74") : 0;
		if (match) {
			AFXADDR_SET(cs2_client_C_CSPlayerPawn_GetRenderEyeAngles, addr);
			AFXADDR_SET(cs2_client_C_CSPlayerPawn_m_bIsLocalPlayer_offset, ResolveDisp32(match, 10));
		} else {
			ADDR_MISSING(cs2_client_C_CSPlayerPawn_GetRenderEyeAngles);
			ADDR_MISSING(cs2_client_C_CSPlayerPawn_m_bIsLocalPlayer_offset);
		}
	}

	// See CSource2Client vtable idx 64, it gets CCSDemoController::vftable and then jumps to this function.
	if (AfxAddr addr = FindPattern(textRange, "48 89 5C 24 ?? 48 89 74 24 ?? 57 48 83 EC ?? 48 8B F9 48 8B F2 33 C9 E8 ?? ?? ?? ?? 48 8B D8 48 85 C0 0F 84")) {
		AFXADDR_SET(cs2_client_CCSDemoController_InitForDemo, addr);
	} else ADDR_MISSING(cs2_client_CCSDemoController_InitForDemo);

	if (AfxAddr addr = FindClassVtable((HMODULE)clientDll, ".?AVC_CSObserverPawn@@", 0, 0)) {
		AFXADDR_SET(cs2_client_C_CSObserverPawn_vtable, addr);
	} else ADDR_MISSING(cs2_client_C_CSObserverPawn_vtable);

	// starts with
	// if (*(char *)(param_1 + 0x40) == '\0') {
    // return;
	// }
	// if (*(char *)(param_1 + 0x20) != '\0') {
	{
		AfxAddr addr = FindVtableFn(clientDll, ".?AVCCSDemoController@@", 28);
		// lVar6 = (**(code **)(**(longlong **)(param_1 + 0x30) + 0x108))();
		// uVar7 = *(uint *)(param_1 + 0x6c);
		AfxAddr match = addr ? FindPattern(MemRange(addr, addr + 0x100), "E8 ?? ?? ?? ?? 48 8B 4B ?? 48 8B 01 FF 90 ?? ?? ?? ?? 8B 53 ??") : 0;
		if (match) {
			AFXADDR_SET(cs2_client_CCSDemoController_Update, addr);
			AFXADDR_SET(cs2_client_CCSDemoController_m_pObserverServices_offset, ResolveDisp8(match, 8));
			AFXADDR_SET(cs2_client_CCSDemoController_m_hObservedTarget_offset, ResolveDisp8(match, 20));
		} else {
			ADDR_MISSING(cs2_client_CCSDemoController_Update);
			ADDR_MISSING(cs2_client_CCSDemoController_m_pObserverServices_offset);
			ADDR_MISSING(cs2_client_CCSDemoController_m_hObservedTarget_offset);
		}
	}

	// references "CSGO-y9Qw8-sCzPb-jORFu-ov6L8-GwMXL""
	if (AfxAddr addr = FindPattern(textRange, "48 89 5C 24 ?? 48 89 6C 24 ?? 48 89 74 24 ?? 57 48 83 EC ?? 48 8B FA 48 8B E9 48 85 D2")) {
		AFXADDR_SET(cs2_client_GetObserverCrosshair, addr);
	} else ADDR_MISSING(cs2_client_GetObserverCrosshair);

	// find function that has "Scoreboard: Tried to handle mouse enable binding while hidden."
	// then see xrefs to it, there are only 2 callers
	// it should start like this
	// cVar2 = (**(code **)(*DAT_18255a0d0 + 0x150))();
	// if ((cVar2 == '\0') ||
	if (AfxAddr addr = FindPattern(textRange, "40 53 56 48 83 EC ?? 48 8B F1 48 8B DA 48 8B 0D ?? ?? ?? ?? 48 8B 01 FF 90 ?? ?? ?? ?? 84 C0 74 ?? 80 3D ?? ?? ?? ?? 00 0F 84")) {
		AFXADDR_SET(cs2_client_CCSGO_Scoreboard_Show, addr);
		// CMP byte ptr [DAT_18255a0f5 ],0x0
		AFXADDR_SET(cs2_client_g_bIsHLTV, ResolveRel32(addr, 35, 40));
	} else {
		ADDR_MISSING(cs2_client_CCSGO_Scoreboard_Show);
		ADDR_MISSING(cs2_client_g_bIsHLTV);
	}

	// references "sounds/ServerVoice.vsnd"
	if (AfxAddr addr = FindPattern(textRange, "48 89 4C 24 08 55 53 57 41 54 41 55 41 56 48 8D 6C 24")) {
		AFXADDR_SET(cs2_client_CServerVoice_OnVoiceData, addr);
	} else ADDR_MISSING(cs2_client_CServerVoice_OnVoiceData);

	// starts with 
	// if (0 < DAT_18222a724) {
	// _DAT_18222a720 = 0xffffffff;
	// DAT_18222a724 = 0;
	if (AfxAddr addr = FindVtableFn(clientDll, ".?AVC_ServerVoiceHandlerInit@@", 4)) {
		AFXADDR_SET(cs2_client_CServerVoice_Clear, addr);
	} else ADDR_MISSING(cs2_client_CServerVoice_Clear);

	// Source2Client interface (vtable of the interface returned by client.dll's CreateInterface):
	AFXADDR_SET(cs2_client_CSource2Client_Connect_vtable_idx, 0);
	AFXADDR_SET(cs2_client_CSource2Client_Init_vtable_idx, 3);
	AFXADDR_SET(cs2_client_CSource2Client_Shutdown_vtable_idx, 4);
	AFXADDR_SET(cs2_client_CSource2Client_SetGlobals_vtable_idx, 11);
	AFXADDR_SET(cs2_client_CSource2Client_LevelInitPreEntity_vtable_idx, 35);
	AFXADDR_SET(cs2_client_CSource2Client_FrameStageNotify_vtable_idx, 36);

	//
	// Scene object descriptors (SceneSystem.cpp)

	if (AfxAddr addr = FindClassVtable((HMODULE)clientDll, ".?AVCSmokeVolumeSceneObjectDesc@@", 0, 0))
		AFXADDR_SET(cs2_client_CSmokeVolumeSceneObjectDesc_vtable, addr);
	else ADDR_MISSING(cs2_client_CSmokeVolumeSceneObjectDesc_vtable);

	//
	// Member offsets

	// CEntityIdentity (CEntityInstance::m_pEntity), retrieved from the VSCRIPT entity functions
	// (see "CEntityInstance: Root class for all entities" and CEntityInstance::GetName etc. in ClientEntitySystem.cpp).
	AFXADDR_SET(cs2_client_CEntityIdentity_m_pClassInfo_offset, 0x8);
	AFXADDR_SET(cs2_client_CEntityIdentity_m_EHandle_offset, 0x10);
	AFXADDR_SET(cs2_client_CEntityIdentity_m_name_offset, 0x18);
	AFXADDR_SET(cs2_client_CEntityIdentity_m_designerName_offset, 0x20);
	AFXADDR_SET(cs2_client_CEntityClass_ppszClassName_offset, 0x58);

	// Of the class returned by cs2_client_CEntityInstance_GetClientClass_vtable_idx.
	AFXADDR_SET(cs2_client_ClientClass_m_pNetworkName_offset, 0x10);

	// see where cs2_client_CGlowProperty_ShouldGlow is called, in the block where result of this fn is true
	// if (*(longlong **)(param_1 + 0x18) != (longlong *)0x0) {
	//   lVar7 = (**(code **)(**(longlong **)(param_1 + 0x18) + 0x1a8))();
	// }
	AFXADDR_SET(cs2_client_CGlowProperty_pUnkObject_offset, 0x18);

	// Smoke constant buffer, see cs2_client_RenderSmokes:
	//     buf = (**(code **)(*param_2 + 0x100))(param_2, 0x9c0, &data);   // Lock, returns a handle
	//     *(uint *)(uVar19 + 0x9b0) = uVar20; // before calling 0x108 fn
	//     in the middle of loop (stride 0x10 per smoke):
	//     *(float *)(uVar22 + 0x504 + uVar19) = (3.0 - (fVar35 + fVar35)) * fVar35 * fVar35;
	//     *(float *)(uVar22 + 0x508 + uVar19) = (3.0 - (fVar26 + fVar26)) * fVar26 * fVar26;
	//     *(float *)(uVar22 + 0x50c + uVar19) = (3.0 - (fVar36 + fVar36)) * fVar36 * fVar36;
	AFXADDR_SET(cs2_client_SmokeConstantBuffer_size, 0x9c0);
	AFXADDR_SET(cs2_client_SmokeConstantBuffer_count_offset, 0x9b0);
	AFXADDR_SET(cs2_client_SmokeConstantBuffer_perSmokeValue_offset, 0x508);

	// credit https://github.com/danielkrupinski/Osiris
	AFXADDR_SET(cs2_client_CPanel2D_ClientClass_pszName_offset, 0x8);
	AFXADDR_SET(cs2_client_CUIPanel_m_pClientPanel_offset, 0x8); // CPanel2D *
	AFXADDR_SET(cs2_client_CUIPanel_m_pchID_offset, 0x10);
	AFXADDR_SET(cs2_client_CUIPanel_m_vecChildren_offset, 0x28);
	AFXADDR_SET(cs2_client_CUIPanel_m_PanelStyle_offset, 0x68);
	// find vtable function that has "CUIPanel::RemoveClasses" and go to next one, then see 
	// do {
    //   *(undefined2 *)(local_30 + lVar2 * 2) =
    //        *(undefined2 *)((this->CUIPanel_data).offset_0x158 + lVar2 * 2);
    //   lVar2 = lVar2 + 1;
    // } while (lVar2 < iVar1);
	AFXADDR_SET(cs2_client_CUIPanel_m_vecClasses_offset, 0x158);

	// CViewSetup, see cs2_client_CViewRender_SetUpView_IsPlayingDemo.
	AFXADDR_SET(cs2_client_CViewSetup_m_nWidth_offset, 0x434);
	AFXADDR_SET(cs2_client_CViewSetup_m_nHeight_offset, 0x43C);
	AFXADDR_SET(cs2_client_CViewSetup_m_flFov_offset, 0x498);
	AFXADDR_SET(cs2_client_CViewSetup_m_vecOrigin_offset, 0x4a0);
	AFXADDR_SET(cs2_client_CViewSetup_m_angView_offset, 0x4b8);

	// CViewRender, see cs2_client_CViewRender_UnkMakeMatrix.
	AFXADDR_SET(cs2_client_CViewRender_ProjectionMatrix_offset, 0x218);
	AFXADDR_SET(cs2_client_CViewRender_WorldToScreenMatrix_offset, 0x298);

	missing.Report();
}

void Addresses_InitPanoramaDll(AfxAddr panoramaDll) {
	MemRange textRange = GetTextRange(panoramaDll);
	CMissingAddrs missing("panorama.dll");

	// Refernces "CLayoutFile::LoadFromFile" string.
	// 48 C7 45 D0 xx xx = source line number
	if (AfxAddr addr = FindPattern(textRange, "48 89 5C 24 08 55 56 57 41 54 41 55 41 56 41 57 48 8B EC 48 83 EC 60 48 8D 05 ?? ?? ?? ?? 48 C7 45 D0 ?? ?? 00 00 48"))
		AFXADDR_SET(cs2_panorama_CLayoutFile_LoadFromFile, addr);
	else ADDR_MISSING(cs2_panorama_CLayoutFile_LoadFromFile);

	const size_t CStyleProperty_Clone_vtable_idx = 1;
	const size_t CStyleProperty_Parse_vtable_idx = 6;
	// in the very beginning of else block near "Invalid value for property \'%s\': %s"
	// cVar1 = (**(code **)(*plVar6 + 0x30))(plVar6,bVar13,local_428);
	// if (cVar1 == '\0') {
	AFXADDR_SET(cs2_panorama_CStyleProperty_Parse_vtable_idx, CStyleProperty_Parse_vtable_idx);

	// called in dump_panorama_css_properties, references "=== %s ===\n"
	//   uVar7 = (**(code **)(*plVar4 + 0x60))(plVar4, uVar9 & 0xff);
	AFXADDR_SET(cs2_panorama_CStyleProperty_GetDescription_vtable_idx, 12);

	if (AfxAddr addr = FindVtableFn(panoramaDll, ".?AVCStylePropertyForegroundColor@panorama@@", CStyleProperty_Parse_vtable_idx))
		AFXADDR_SET(cs2_panorama_CStylePropertyForegroundColor_Parse, addr);
	else ADDR_MISSING(cs2_panorama_CStylePropertyForegroundColor_Parse);

	if (AfxAddr addr = FindVtableFn(panoramaDll, ".?AVCStylePropertyBackgroundColor@panorama@@", CStyleProperty_Parse_vtable_idx))
		AFXADDR_SET(cs2_panorama_CStylePropertyBackgroundColor_Parse, addr);
	else ADDR_MISSING(cs2_panorama_CStylePropertyBackgroundColor_Parse);

	if (AfxAddr addr = FindVtableFn(panoramaDll, ".?AVCStylePropertyBorder@panorama@@", CStyleProperty_Parse_vtable_idx))
		AFXADDR_SET(cs2_panorama_CStylePropertyBorder_Parse, addr);
	else ADDR_MISSING(cs2_panorama_CStylePropertyBorder_Parse);

	if (AfxAddr addr = FindVtableFn(panoramaDll, ".?AVCStylePropertyWashColor@panorama@@", CStyleProperty_Clone_vtable_idx))
		AFXADDR_SET(cs2_panorama_CStylePropertyWashColor_Clone, addr);
	else ADDR_MISSING(cs2_panorama_CStylePropertyWashColor_Clone);

	if (AfxAddr addr = FindVtableFn(panoramaDll, ".?AVCStylePropertyWashColor@panorama@@", CStyleProperty_Parse_vtable_idx))
		AFXADDR_SET(cs2_panorama_CStylePropertyWashColor_Parse, addr);
	else ADDR_MISSING(cs2_panorama_CStylePropertyWashColor_Parse);

	// called after parse succeeds, see near "Invalid value for property \'%s\': %s"
	if (AfxAddr addr = FindPattern(textRange, "48 89 5C 24 ?? 55 56 57 48 83 EC ?? 48 8B 41 78 33 DB 48 8B"))
		AFXADDR_SET(cs2_panorama_CPanelStyle_SetPropertyOwned, addr);
	else ADDR_MISSING(cs2_panorama_CPanelStyle_SetPropertyOwned);

	// CUIEngine::UIStyleFactory(), called at the start of dump_panorama_css_properties, references "=== %s ===\n"
	//   factory = (**(code **)(*g_pUIEngine + 0x2d8))();
	AFXADDR_SET(cs2_panorama_CUIEngine_UIStyleFactory_vtable_idx, 91);

	// vtable for CStyleFactoryWrapper is just 7 functions, doubt these would change, but it can be compared to panorama in cs2 1.42.0.1
	AFXADDR_SET(cs2_panorama_IUIStyleFactory_BRegisteredAlias_vtable_idx, 1);
	AFXADDR_SET(cs2_panorama_IUIStyleFactory_GetPropertyNameForAlias_vtable_idx, 2);
	AFXADDR_SET(cs2_panorama_IUIStyleFactory_CreateStyleProperty_vtable_idx, 3);
	AFXADDR_SET(cs2_panorama_IUIStyleFactory_FreeStyleProperty_vtable_idx, 5);
	AFXADDR_SET(cs2_panorama_IUIStyleFactory_GetSortedPropertyAndAliasNames_vtable_idx, 6);

	// Resolve style properties through Panorama's own lookup function. This
	// avoids depending on the private map layout for normal operation while
	// retaining the map below for diagnostics and as a fallback.
	//
	// fn refernces string "panorama::CStyleSymbol::CStyleSymbol" 4 times
	if (AfxAddr addr = FindPattern(textRange, "40 55 56 57 41 54 48 8D 6C 24 ?? 48 81 EC ?? ?? ?? ?? 44 8B 05 ?? ?? ?? ?? 48 8B F9 65 48 8B 04 25 58 00 00 00 45 33 E4 C6 01 FF 48 8B F2"))
		AFXADDR_SET(cs2_panorama_CStyleSymbol_Resolve, addr);
	else ADDR_MISSING_OPTIONAL(cs2_panorama_CStyleSymbol_Resolve);

	// (in function of cs2_panorama_CStyleSymbol_Resolve)
	// before it jumps to error branch for "Need to increase size of static g_StylePropertyRegistrations (MAX_PANORAMA_STYLE_SYMBOLS) before registering more styles, failed on %s"
	/*
		lVar9 = DAT_180510350;
		if ((uVar12 & 0x7fffffff) == 0) {
			lVar9 = lVar13;
		}
		puVar1 = (undefined4 *)((longlong)iVar5 * 0x20 + 0x10 + lVar9);
		*puVar1 = (undefined4)local_68;
		puVar1[1] = local_68._4_4_;
		puVar1[2] = (undefined4)uStack_60;
		puVar1[3] = uStack_60._4_4_;
		local_70 = local_80;
		FUN_180099640(&DAT_180510348,iVar5,local_78); <-- DAT_180510348 is what we are after, since might sometimes be the result of a function called before this one, but right now it's inlined.
		_DAT_18051035c = _DAT_18051035c + 1;
	*/
	// Only required if cs2_panorama_CStyleSymbol_Resolve is not available.
	if (AfxAddr addr = FindPattern(textRange, "0f 10 45 f7 48 8d 0d ?? ?? ?? ?? 41 f7 c0 ff ff ff 7f"))
		AFXADDR_SET(cs2_panorama_g_StylePropertySymbols, ResolveRel32(addr, 7, 11));
	else missing.Add("cs2_panorama_g_StylePropertySymbols", 0 == AFXADDR_GET(cs2_panorama_CStyleSymbol_Resolve));

	// just before "Property setter for CPanelStyle called with empty string as value for %s", look for following:
	// if (bVar13 == bVar9) {
	//     panorama::CPanelStyle::vfunction152(local_res18, bVar13);
	// }
	AFXADDR_SET(cs2_panorama_CPanelStyle_ClearProperty_vtable_idx, 151);
	// Next after after normal clear
	AFXADDR_SET(cs2_panorama_CPanelStyle_ClearAllProperties_vtable_idx, 152);
	// called near "CUIPanel::AddClassesInternal - apply old dirty styles"
	AFXADDR_SET(cs2_panorama_CUIPanel_ApplyStyles_vtable_idx, 72);
	// go into cs2_panorama_CPanelStyle_SetPropertyOwned and then go inside final fn call, then find following
	// 
	// in the very end
	// (**(code **)(**(longlong **)(param_1 + 8) + 0x248)) (*(longlong **)(param_1 + 8),1,cVar4 != '\0',uVar11,0);
	//
	AFXADDR_SET(cs2_panorama_CUIPanel_AfterStylesApplied_vtable_idx, 73);
	// just before that
	// if (bVar1 == DAT_1805e262a) {
    //     (**(code **)(**(longlong **)(param_1 + 8) + 0x298))();
    // }
	AFXADDR_SET(cs2_panorama_CUIPanel_MarkLayoutDirty_vtable_idx, 83);

	// Colors set by the Parse / Clone functions above.
	AFXADDR_SET(cs2_panorama_CStylePropertyForegroundColor_m_Color_offset, 0x20);
	AFXADDR_SET(cs2_panorama_CStylePropertyBackgroundColor_m_Color_offset, 0x20);
	AFXADDR_SET(cs2_panorama_CStylePropertyBorder_m_rgColor_offset, 0x38); // 4 colors
	AFXADDR_SET(cs2_panorama_CStylePropertyWashColor_m_Color_offset, 0x10);

	// 49 fn in vtable for CUIEngine, references "CUIEngine::PaintWindows"
	// (*p_Var6)();
	// (this->CUIEngine_data).field_0x191 = 1;
	// if (0 < (int)(this->CUIEngine_data).offset_0x178) { <--- this one
	//  lVar11 = 0;
	//  do {
	if (AfxAddr addr = FindPattern(textRange, "FF D3 4C 8B BC 24 ?? ?? ?? ?? C6 85 ?? ?? ?? ?? 01 44 39 B5 ?? ?? ?? ??"))
		AFXADDR_SET(cs2_panorama_CUIEngine_m_vecWindows_offset, ResolveDisp32(addr, 20));
	else ADDR_MISSING(cs2_panorama_CUIEngine_m_vecWindows_offset);

	// 59 fn in vtable for CTopLevelWindowSource2, references "CTopLevelWindow - ApplyStyles"
	//
	// if (((this->CTopLevelWindow_data).offset_0x72 & 0x7fff) == 0) {
	//   lVar16 = 0;
	// }
	// else {
	//   lVar16 = (this->CTopLevelWindow_data).offset_0x78;
	// }
	if (AfxAddr addr = FindPattern(textRange, "66 45 3B C2 0F 84 ?? ?? ?? ?? 49 8D 8E ?? ?? ?? ?? BB 01 00 00 00 66 45 85 4E"))
		AFXADDR_SET(cs2_panorama_CTopLevelWindow_m_listRootPanels_offset, ResolveDisp32(addr, 13) - 0x8);
	else ADDR_MISSING(cs2_panorama_CTopLevelWindow_m_listRootPanels_offset);

	// panorama::CTopLevelWindowSource2::CTopLevelWindowSource2 constructor
	// At the end see
	// CUtlString::Set((CUtlString *)&this->CTopLevelWindowSource2_data,param_2);
	// then see offset for CTopLevelWindowSource2_data
    // 18009a974 49  8d  8e       LEA        this ,[R14  + 0x148 ]
    //           48  01  00  00
	//   ...
    // 18009a9e0 ff  15  8a       CALL       qword ptr [->TIER0.DLL::CUtlString::Set ]        = 0053a35a
    //           b0  3a  00
	if (AfxAddr addr = FindPattern(textRange, "C7 43 10 FF FF FF FF 49 8D 8E ?? ?? ?? ??"))
		AFXADDR_SET(cs2_panorama_CTopLevelWindow_m_sName_offset, ResolveDisp32(addr, 10));
	else ADDR_MISSING(cs2_panorama_CTopLevelWindow_m_sName_offset);

	missing.Report();
}
