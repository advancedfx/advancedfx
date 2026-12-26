#include "MirvCommands.h"
#include "ClientEntitySystem.h"

#include "../shared/StringTools.h"

#include "SceneSystem.h"
#include "SchemaSystem.h"
#include "addresses.h"

#include "../deps/release/prop/AfxHookSource/SourceSdkShared.h"
#include "../deps/release/prop/cs2/sdk_src/public/cdll_int.h"

#include <algorithm>

extern SOURCESDK::CS2::ISource2EngineToClient * g_pEngineToClient;

bool g_bHookedMirvCommands = false;

float g_fNoFlashAmount = 0.0f;

bool g_bEndOfMatchEnabled = true;
bool g_bEndOfMatchPauseEnabled = false;

MirvGlow g_MirvGlow;
extern void deathMsgPlayers_PrintHelp_Console();

typedef void (__fastcall *g_Original_EOM_t)(u_char* param_1, uint64_t param_2);
g_Original_EOM_t g_Original_EOM = nullptr;

void __fastcall new_EOM(u_char* param_1, uint64_t param_2) {
	if (g_bEndOfMatchEnabled) return g_Original_EOM(param_1, param_2);
}

void mirvEndOfMatch_Console(advancedfx::ICommandArgs* args) {
	const auto arg0 = args->ArgV(0);
	int argc = args->ArgC();

	if(2 <= argc)
	{
		const auto arg1 = args->ArgV(1);
		if(!_stricmp(arg1,"pause")) {
			if(3 <= argc) {
				if (!g_pEngineToClient) {
					advancedfx::Warning("Cannot set demo pause-at-end: engine interface is unavailable.\n");
					return;
				}
				SOURCESDK::CS2::IDemoFile * pDemoPlayer = g_pEngineToClient->GetDemoFile();
				if (!pDemoPlayer) {
					advancedfx::Warning("Cannot set demo pause-at-end: demo player is unavailable.\n");
					return;
				}
				g_bEndOfMatchPauseEnabled = 0 != atoi(args->ArgV(2));
				pDemoPlayer->SetPauseAtEnd(g_bEndOfMatchPauseEnabled);
				return;
			}

			advancedfx::Message(
				"%s pause <0|1> - Enable (1) / disable (0) demo pause at the end of playback. (default: 0)\n"
				"Last set value: %d\n"
				, arg0, g_bEndOfMatchPauseEnabled
			);
			return;
		} else {
			g_bEndOfMatchEnabled = 0 != atoi(arg1);
			return;
		}
	}

	advancedfx::Message(
		"%s <0|1> - Enable (1) / disable (0) end of match scene (default: 1).\n"
		"%s pause - Enable (1) / disable (0) demo pause at the end of playback. (default: 0)\n"
		"Current value (match scene): %d\n"
		, arg0, arg0, g_bEndOfMatchEnabled
	);
}

CON_COMMAND(mirv_endofmatch, "Disables end of match scene.")
{
	mirvEndOfMatch_Console(args);
}

CON_COMMAND_COMPLETER(mirv_endofmatch)
{
	advancedfx::CompletionContext ctx = advancedfx::ParseCompletionContext(args, rawLine);
	if (ctx.ActiveArg == 1) {
		advancedfx::SuggestCandidates(ctx, 1, { "0", "1", "pause" }, outSuggestions);
	} else if (ctx.ActiveArg == 2 && args->ArgC() >= 2 && 0 == _stricmp(args->ArgV(1), "pause")) {
		advancedfx::SuggestCandidates(ctx, 2, { "0", "1" }, outSuggestions);
	}
}

typedef void (__fastcall *g_Original_OnFlashMaxAlphaChanged_t)(u_char* param_1, u_char* param_2, float* param_3);
g_Original_OnFlashMaxAlphaChanged_t g_Original_OnFlashMaxAlphaChanged = nullptr;

void __fastcall new_OnFlashMaxAlphaChanged(u_char* param_1, u_char* param_2, float* param_3) {	
	if (g_fNoFlashAmount == 0.0f) return g_Original_OnFlashMaxAlphaChanged(param_1, param_2, param_3);

	auto newMaxAlpha = *param_3 * (1.0f - g_fNoFlashAmount);
	*param_3 = newMaxAlpha;

	return g_Original_OnFlashMaxAlphaChanged(param_1, param_2, param_3);
}

void mirvNoFlash_Console(advancedfx::ICommandArgs* args) {
	const auto arg0 = args->ArgV(0);
	int argc = args->ArgC();

	if (2 == argc)
	{
		g_fNoFlashAmount = std::clamp((float)atof(args->ArgV(1)), 0.0f, 1.0f);
		return;
	}

	advancedfx::Message(
		"%s <f> - Set the amount of noflash effect in 0.0 - 1.0 range.\n"
		"Where 0 means no reduction = default game behaviour.\n"
		"0.25 = reduce flash by 25%% percent.\n"
		"1 = remove flash completely.\n"
		"Current value: %f\n"
		, arg0, g_fNoFlashAmount 
	);

}

CON_COMMAND(mirv_noflash, "Disables flash overlay.")
{
	mirvNoFlash_Console(args);
}

CON_COMMAND_COMPLETER(mirv_noflash)
{
	advancedfx::CompletionContext ctx = advancedfx::ParseCompletionContext(args, rawLine);
	advancedfx::SuggestCandidates(ctx, 1, { "0", "0.5", "1" }, outSuggestions);
}

///////////////////////////////////////////////////////////////////////////////

bool g_bMirvFovEnabled = false;
float g_fMirvFovValue = 90.0;
float g_bMirvFovHandleZoom = true;
float g_fMirvFovMinUnzoomedFov = 90.0;

extern float GetLastCameraFov();

bool MirvFovOverride(float &fov) {
	if(g_bMirvFovEnabled) {
		if(!g_bMirvFovHandleZoom || g_fMirvFovMinUnzoomedFov <= fov) {
			fov = g_fMirvFovValue;
			return true;
		}
	}
	return false;
}

CON_COMMAND(mirv_fov,"allows overriding FOV (Field Of View) of the camera")
{
	int argc = args->ArgC();

	if(2 <= argc)
	{
		char const * arg1 = args->ArgV(1);

		if(!_stricmp(arg1,"default"))
		{
			g_bMirvFovEnabled = false;
			return;
		}
		else
		if(!_stricmp(arg1,"handleZoom"))
		{
			if(3 <= argc)
			{
				const char * arg2 = args->ArgV(2);

				if(!_stricmp(arg2, "enabled"))
				{
					if(4 <= argc)
					{
						const char * arg3 = args->ArgV(3);

						g_bMirvFovHandleZoom = 0 != atoi(arg3);
						return;
					}

					advancedfx::Message(
						"Usage:\n"
						"mirv_fov handleZoom enabled 0|1 - Enable (1), disable (0).\n"
						"Current value: %s\n",
						g_bMirvFovHandleZoom ? "1" : "0"
					);
					return;
				}
				else
				if(!_stricmp(arg2, "minUnzoomedFov"))
				{
					if(4 <= argc)
					{
						const char * arg3 = args->ArgV(3);

						if(!_stricmp(arg3, "current"))
						{
							g_fMirvFovMinUnzoomedFov = GetLastCameraFov();
							return;
						}
						else if(StringIsEmpty(arg3) || !StringIsAlphas(arg3))
						{
							g_fMirvFovMinUnzoomedFov = atof(arg3);
							return;
						}
					}

					advancedfx::Message(
						"Usage:\n"
						"mirv_fov handleZoom minUnzoomedFov current - Set current fov as threshold.\n"
						"mirv_fov handleZoom minUnzoomedFov <f> - Set floating point value <f> as threshold.\n"
						"Current value: %f\n",
						g_fMirvFovMinUnzoomedFov
					);
					return;
				}
			}

			advancedfx::Message(
				"Usage:\n"
				"mirv_fov handleZoom enabled [...] - Whether to enable zoom handling (if enabled mirv_fov is only active if it's not below minUnzoomedFov (not zoomed)).\n"
				"mirv_fov handleZoom minUnzoomedFov [...] - Zoom detection threshold.\n"
			);
			return;
		}
		if(StringIsEmpty(arg1) || !StringIsAlphas(arg1))
		{
			g_bMirvFovEnabled = true;
			g_fMirvFovValue = atof(arg1);
			return;
		}
	}

	advancedfx::Message(
		"Usage:\n"
		"mirv_fov <f> - Override fov with given floating point value <f>.\n"
		"mirv_fov default - Revert to the game's default behaviour.\n"
		"mirv_fov handleZoom [...] - Handle zooming (e.g. AWP in CS:GO).\n"
	);
	{
		advancedfx::Message("Current value: ");

		if(!g_bMirvFovEnabled)
			advancedfx::Message("default (currently: %f)\n", GetLastCameraFov());
		else
			advancedfx::Message("%f\n", g_fMirvFovValue);
	}
}

CON_COMMAND_COMPLETER(mirv_fov)
{
	using namespace advancedfx;
	CompletionContext ctx = ParseCompletionContext(args, rawLine);
	const int argc = args->ArgC();

	if (ctx.ActiveArg == 1) {
		SuggestCandidates(ctx, 1, { "default", "handleZoom" }, outSuggestions);
	} else if (argc >= 2 && 0 == _stricmp(args->ArgV(1), "handleZoom")) {
		if (ctx.ActiveArg == 2) {
			SuggestCandidates(ctx, 2, { "enabled", "minUnzoomedFov" }, outSuggestions);
		} else if (ctx.ActiveArg == 3 && argc >= 3) {
			const char* arg2 = args->ArgV(2);
			if (0 == _stricmp(arg2, "enabled")) {
				SuggestCandidates(ctx, 3, { "0", "1" }, outSuggestions);
			} else if (0 == _stricmp(arg2, "minUnzoomedFov")) {
				SuggestCandidates(ctx, 3, { "current" }, outSuggestions);
			}
		}
	}
}

bool shouldGlowProjectile(const char* className, int team) {
	if (team != 2 && team != 3) return true;

	bool shouldGlow = true;
	std::string teamStr = team == 2 ? "t" : "ct";

	if (!_stricmp(className, "smokegrenade_projectile")) {
		shouldGlow = g_MirvGlow.nades["smokes"][teamStr];

	} else if (!_stricmp(className, "hegrenade_projectile")) {
		shouldGlow = g_MirvGlow.nades["grenades"][teamStr];

	} else if (!_stricmp(className, "flashbang_projectile")) {
		shouldGlow = g_MirvGlow.nades["flashbangs"][teamStr];

	} else if (!_stricmp(className, "molotov_projectile")) {
		shouldGlow = g_MirvGlow.nades["molotovs"][teamStr];

	} else if (!_stricmp(className, "decoy_projectile")) {
		shouldGlow = g_MirvGlow.nades["decoys"][teamStr];
	}

	return shouldGlow;
}

typedef void (__fastcall *g_Original_setGlowProps_t)(u_char* glowProperty, int param_2, float param_3);
g_Original_setGlowProps_t g_Original_setGlowProps = nullptr;

void new_setGlowProps (u_char* glowProperty, int param_2, float param_3) {
	SOURCESDK::CS2::Cvar_s * handle_show_xray = SOURCESDK::CS2::g_pCVar->GetCvar(SOURCESDK::CS2::g_pCVar->FindConVar("spec_show_xray", false).Get());

	if (handle_show_xray != nullptr && handle_show_xray->m_Value.m_bValue == true) {
		auto shouldGlow = true;
		CEntityInstance* resolvedPlayerPawn = 0;

		auto ent = (CEntityInstance*)(glowProperty - g_clientDllOffsets.C_BaseModelEntity.m_Glow);
		auto name = ent->GetClassName();
		auto team = ent->GetTeam();
		auto handle = ent->GetHandle();

		if (handle.IsValid() && g_MirvGlow.entities.find(handle.ToInt()) != g_MirvGlow.entities.end()) {
			shouldGlow = g_MirvGlow.entities[handle.ToInt()];
		} else if (StringEndsWith(name, "_projectile") && (team == 2 || team == 3)) {
			shouldGlow = shouldGlowProjectile(name, team);
		} else if (ent->IsPlayerPawn()) {
			resolvedPlayerPawn = ent;
		} else {
			auto ownerHandle = SOURCESDK::CS2::CEntityHandle::CEntityHandle(*(uint32_t*)((u_char*)ent + g_clientDllOffsets.C_BaseEntity.m_hOwnerEntity));
			if (ownerHandle.IsValid()) {
				auto ownerEnt = (CEntityInstance*)g_GetEntityFromIndex(*g_pEntityList,ownerHandle.GetEntryIndex());
				if (0 != ownerEnt && ownerEnt->IsPlayerPawn()) {
					resolvedPlayerPawn = ownerEnt;
				}
			} else {
				auto sceneNode = *(u_char**)(ent + g_clientDllOffsets.C_BaseEntity.m_pGameSceneNode);
				auto parentNode = *(u_char**)(sceneNode + g_clientDllOffsets.CGameSceneNode.m_pParent);
				if (0 != parentNode) {
					auto parentEnt = *(CEntityInstance**)(parentNode + g_clientDllOffsets.CGameSceneNode.m_pOwner);
					if (0 != parentEnt && parentEnt->IsPlayerPawn()) {
						resolvedPlayerPawn = parentEnt;
					}
				};
			}
		}

		if (0 != resolvedPlayerPawn) {
			auto controllerHandle = resolvedPlayerPawn->GetPlayerControllerHandle();
			if (controllerHandle.IsValid()) {
				if(auto controller = (CEntityInstance*)g_GetEntityFromIndex(*g_pEntityList,controllerHandle.GetEntryIndex())) {
					auto steamId = controller->GetSteamId();

					if (g_MirvGlow.players.find(steamId) != g_MirvGlow.players.end()) shouldGlow = g_MirvGlow.players[steamId];
				}
			}
		}

		if (!shouldGlow) return g_Original_setGlowProps(glowProperty, 0, param_3);
	}

	return g_Original_setGlowProps(glowProperty, param_2, param_3);
}

typedef bool (__fastcall * org_shouldGlow_t)(u_char* glowProperty);
org_shouldGlow_t org_shouldGlow = nullptr;

bool new_shouldGlow(u_char* glowProperty) {
	auto result = org_shouldGlow(glowProperty);
	if (0 == *(u_char**)(glowProperty + AFXADDR_GET(cs2_client_CGlowProperty_pUnkObject_offset))) return result;

	auto ent = (CEntityInstance*)(glowProperty - g_clientDllOffsets.C_BaseModelEntity.m_Glow);
	auto handle = ent->GetHandle();

	if (handle.IsValid() && g_MirvGlow.entities.find(handle.ToInt()) != g_MirvGlow.entities.end()) {
		result = g_MirvGlow.entities[handle.ToInt()];
	}

	return result;
}

CON_COMMAND(mirv_glow, "Manage glow drawing.")
{
    int argC = args->ArgC();
    const char * arg0 = args->ArgV(0);

    if (2 <= argC) {
        const char * arg1 = args->ArgV(1);
        if (!_stricmp("projectiles", arg1)) {
            if (3 <= argC) {
                auto arg2 = afxUtils::stringToLowerCase(args->ArgV(2));

				if (g_MirvGlow.nades.find(arg2) != g_MirvGlow.nades.end()) {
					if (4 <= argC) {
						auto arg3 = afxUtils::stringToLowerCase(args->ArgV(3));
						auto nade = g_MirvGlow.nades[arg2];
						if (nade.find(arg3) != nade.end()) {
							if (5 <= argC) {
								g_MirvGlow.nades[arg2][arg3] = 0 != atoi(args->ArgV(4));
								return;
							}
							advancedfx::Message(
								"%s %s %s %s 0|1\n"
								"Current Value: %s\n"
								, arg0, arg1, arg2.c_str(), arg3.c_str(), nade[arg3] ? "1" : "0"
							);
							return;
						}
					}

					advancedfx::Message(
						"%s %s %s T  0|1 - Enable (1) / disable (0) glow for T %s.\n"
						"%s %s %s CT 0|1 - Enable (1) / disable (0) glow for CT %s.\n"
						, arg0, arg1, arg2.c_str(), arg1
						, arg0, arg1, arg2.c_str(), arg1
					);
					return;
				}
            }

			advancedfx::Message(
				"%s %s smokes     T  0|1 - Enable (1) / disable (0) glow for T smokes.\n"
				"%s %s smokes     CT 0|1 - Enable (1) / disable (0) glow for CT smokes.\n"
				"%s %s grenades   T  0|1 - Enable (1) / disable (0) glow for T grenades.\n"
				"%s %s grenades   CT 0|1 - Enable (1) / disable (0) glow for CT grenades.\n"
				"%s %s flashbangs T  0|1 - Enable (1) / disable (0) glow for T flashbangs.\n"
				"%s %s flashbangs CT 0|1 - Enable (1) / disable (0) glow for CT flashbangs.\n"
				"%s %s molotovs   T  0|1 - Enable (1) / disable (0) glow for T molotovs.\n"
				"%s %s molotovs   CT 0|1 - Enable (1) / disable (0) glow for CT molotovs.\n"
				"%s %s decoys     T  0|1 - Enable (1) / disable (0) glow for T decoys.\n"
				"%s %s decoys     CT 0|1 - Enable (1) / disable (0) glow for CT decoys.\n"
				, arg0, arg1
				, arg0, arg1
				, arg0, arg1
				, arg0, arg1
				, arg0, arg1
				, arg0, arg1
				, arg0, arg1
				, arg0, arg1
				, arg0, arg1
				, arg0, arg1
			);
			return;
        } else if (!_stricmp("players", arg1)) {
            if (3 <= argC) {
                const char * arg2 = args->ArgV(2);
                if (!_stricmp("set", arg2) && 5 <= argC) {
                    const char * arg3 = args->ArgV(3);
                    if(StringIBeginsWith(arg3,"x")) arg3++;
                    g_MirvGlow.players[strtoull(arg3,nullptr,10)] = 0 != atoi(args->ArgV(4));
                    return;
                }
                else if (!_stricmp("remove", arg2) && 4 <= argC) {
                    const char * arg3 = args->ArgV(3);
                    if(StringIBeginsWith(arg3,"x")) arg3++;                    
                    g_MirvGlow.players.erase(strtoull(arg3,nullptr,10));
                    return;
                }
                else if (!_stricmp("print", arg2)) {
                    for(auto it = g_MirvGlow.players.begin(); it != g_MirvGlow.players.end(); it++) {
                        advancedfx::Message("x%llu: %i\n",it->first,it->second ? 1 : 0);
                    }
                    return;
                }                
                else if (!_stricmp("help", arg2)) {
                    deathMsgPlayers_PrintHelp_Console();
					return;
				}
            }
			advancedfx::Message(
				"%s %s set x<ullXuid> 0|1 - Enable (1) / disable (0) glow for given player.\n"
				"%s %s remove x<ullXuid> - Remove entry from list.\n"
				"%s %s print - Print entries.\n"
				"%s %s help - Print players info.\n"
				, arg0, arg1
				, arg0, arg1
				, arg0, arg1
				, arg0, arg1
			);
            return;
        } else if (!_stricmp("entities", arg1)) {
            if (3 <= argC) {
                const char * arg2 = args->ArgV(2);
                if (!_stricmp("set", arg2) && 5 <= argC) {
                    auto arg3 = (uint32_t)strtoul(args->ArgV(3), nullptr, 10);
                    g_MirvGlow.entities[arg3] = 0 != atoi(args->ArgV(4));
                    return;
                }
                else if (!_stricmp("remove", arg2) && 4 <= argC) {
                    auto arg3 = (uint32_t)strtoul(args->ArgV(3), nullptr, 10);
                    g_MirvGlow.entities.erase(arg3);
                    return;
                }
                else if (!_stricmp("print", arg2)) {
                    for(auto it = g_MirvGlow.entities.begin(); it != g_MirvGlow.entities.end(); it++) {
                        advancedfx::Message("%u: %i\n",it->first,it->second ? 1 : 0);
                    }
                    return;
                }                
            }
			advancedfx::Message(
				"%s %s set <uHandle> 0|1 - Enable (1) / disable (0) glow for given entity.\n"
				"%s %s remove <uHandle> - Remove entry from list.\n"
				"%s %s print - Print entries.\n"
				"Tip: use mirv_listentities to get handles.\n"
				, arg0, arg1
				, arg0, arg1
				, arg0, arg1
			);
            return;
        }
    }

    advancedfx::Message(
        "%s projectiles [...] - Control glow per projectiles.\n"
		"%s players [...] - Control glow per player.\n"
		"%s entities [...] - Control glow per entity.\n"
        , arg0
        , arg0
        , arg0
    );
}

CON_COMMAND_COMPLETER(mirv_glow)
{
	using namespace advancedfx;
	CompletionContext ctx = ParseCompletionContext(args, rawLine);
	const int argc = args->ArgC();

	if (ctx.ActiveArg == 1) {
		SuggestCandidates(ctx, 1, { "projectiles", "players", "entities" }, outSuggestions);
		return;
	}
	if (argc < 2) return;
	const char* arg1 = args->ArgV(1);

	if (0 == _stricmp(arg1, "projectiles")) {
		if (ctx.ActiveArg == 2) {
			SuggestCandidates(ctx, 2, { "smokes", "grenades", "flashbangs", "molotovs", "decoys" }, outSuggestions);
		} else if (ctx.ActiveArg == 3) {
			SuggestCandidates(ctx, 3, { "T", "CT" }, outSuggestions);
		} else if (ctx.ActiveArg == 4) {
			SuggestCandidates(ctx, 4, { "0", "1" }, outSuggestions);
		}
	} else if (0 == _stricmp(arg1, "players")) {
		if (ctx.ActiveArg == 2) {
			SuggestCandidates(ctx, 2, { "set", "remove", "print", "help" }, outSuggestions);
		} else if (argc >= 3) {
			const char* arg2 = args->ArgV(2);
			if (0 == _stricmp(arg2, "remove") && ctx.ActiveArg == 3) {
				std::vector<std::string> ids;
				for (const auto& kv : g_MirvGlow.players) ids.push_back("x" + std::to_string(kv.first));
				SuggestCandidates(ctx, 3, ids, outSuggestions);
			} else if (0 == _stricmp(arg2, "set") && ctx.ActiveArg == 4) {
				SuggestCandidates(ctx, 4, { "0", "1" }, outSuggestions);
			}
		}
	} else if (0 == _stricmp(arg1, "entities")) {
		if (ctx.ActiveArg == 2) {
			SuggestCandidates(ctx, 2, { "set", "remove", "print" }, outSuggestions);
		} else if (argc >= 3) {
			const char* arg2 = args->ArgV(2);
			if (0 == _stricmp(arg2, "remove") && ctx.ActiveArg == 3) {
				std::vector<std::string> ids;
				for (const auto& kv : g_MirvGlow.entities) ids.push_back(std::to_string(kv.first));
				SuggestCandidates(ctx, 3, ids, outSuggestions);
			} else if (0 == _stricmp(arg2, "set") && ctx.ActiveArg == 4) {
				SuggestCandidates(ctx, 4, { "0", "1" }, outSuggestions);
			}
		}
	}
}

typedef void* (__fastcall * ForceUpdateSkybox_t)(void* This);
extern ForceUpdateSkybox_t org_ForceUpdateSkybox;

bool getAddressesFromClient() {
	if (0 == AFXADDR_GET(cs2_client_OnFlashMaxAlphaChanged)
		|| 0 == AFXADDR_GET(cs2_client_EOM)
		|| 0 == AFXADDR_GET(cs2_client_SetGlowProps))
		return false;

	g_Original_OnFlashMaxAlphaChanged = (g_Original_OnFlashMaxAlphaChanged_t)AFXADDR_GET(cs2_client_OnFlashMaxAlphaChanged);
	g_Original_EOM = (g_Original_EOM_t)AFXADDR_GET(cs2_client_EOM);
	g_Original_setGlowProps = (g_Original_setGlowProps_t)AFXADDR_GET(cs2_client_SetGlowProps);

	// Optional, hooked when available:
	org_shouldGlow = (org_shouldGlow_t)AFXADDR_GET(cs2_client_CGlowProperty_ShouldGlow);
	org_ForceUpdateSkybox = (ForceUpdateSkybox_t)AFXADDR_GET(cs2_client_C_EnvSky_ForceUpdateSkybox);

	return true;
}

void HookMirvCommands(HMODULE clientDll) {
	if (g_bHookedMirvCommands) return;

	if (!getAddressesFromClient()) return;

	DetourTransactionBegin();
    DetourUpdateThread(GetCurrentThread());

	DetourAttach(&(PVOID&)g_Original_OnFlashMaxAlphaChanged, new_OnFlashMaxAlphaChanged);
	DetourAttach(&(PVOID&)g_Original_EOM, new_EOM);
	DetourAttach(&(PVOID&)g_Original_setGlowProps, new_setGlowProps);
	if (org_shouldGlow) DetourAttach(&(PVOID&)org_shouldGlow, new_shouldGlow);
	if (org_ForceUpdateSkybox) DetourAttach(&(PVOID&)org_ForceUpdateSkybox, new_ForceUpdateSkybox);

	if(NO_ERROR != DetourTransactionCommit()) {
		ErrorBox("Failed to detour MirvCommands functions.");
		return;
	}

	g_bHookedMirvCommands = true;
};

