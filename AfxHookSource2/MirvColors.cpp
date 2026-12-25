#include "MirvColors.h"
#include "ClientEntitySystem.h"
#include "SchemaSystem.h"
#include "MirvTime.h"
#include "MirvCommands.h"
#include "addresses.h"
#include "../shared/StringTools.h"

bool g_bHookedMirvColors = false;
extern u_char* g_pHudReticle_WashColor_T;
extern u_char* g_pHudReticle_WashColor_CT;

std::vector<AfxBasicColor> afxBasicColors = {
	{ "red",		{ 255, 0, 0, 255 }		},
	{ "green",		{ 0, 255, 0, 255 }		},
	{ "blue",		{ 0, 0, 255, 255 }		},
	{ "yellow",		{ 255, 255, 0, 255 }	},
	{ "cyan",		{ 0, 255, 255, 255 }	},
	{ "magenta",	{ 255, 0, 255, 255 }	},
	{ "white",		{ 255, 255, 255, 255 }	},
	{ "black",		{ 0, 0, 0, 255 }		},
	{ "90black",	{ 0, 0, 0, 230 }		},
	{ "75black",	{ 0, 0, 0, 191 }		},
	{ "50black",	{ 0, 0, 0, 128 }		},
	{ "25black",	{ 0, 0, 0, 64 }			},
	{ "10black",	{ 0, 0, 0, 25 }			},
	{ "transparent",{ 0, 0, 0, 0 }			},
};

const afxUtils::RGBA TdefaultColor = { 0xE0, 0xAF, 0x56, 0xFF };
const afxUtils::RGBA CTdefaultColor = { 0x72, 0x9B, 0xDD, 0xFF };
const afxUtils::RGBA TdefaultWashColor = { 0xEA, 0xBE, 0x54, 0xFF };
const afxUtils::RGBA CTdefaultWashColor = { 0x96, 0xC8, 0xFA, 0xFF };

struct ParticleData {
	float a1;
	float a2;
	float a3;
};

bool MyColor::setColor(const char* arg) {
	if (nullptr == arg) return false;
	if (0 == _stricmp("default", arg))
	{
		use = false;
		value = defaultValue;
		return true;
	}

	for (int i = 0; i < 8; i++)
	{
		if (0 == _stricmp(afxBasicColors[i].name, arg))
		{
			use = true;
			userValue = arg;
			value = afxBasicColors[i].value;

			return true;
		}
	}
	return false;
}

bool MyColor::setColor(advancedfx::ICommandArgs* args) {
	auto argc = args->ArgC();

	if (4 == argc)
	{
		std::string str = "";
		str.append(args->ArgV(1));
		str.append(" ");
		str.append(args->ArgV(2));
		str.append(" ");
		str.append(args->ArgV(3));

		use = true;
		userValue = str.c_str();
		value = { 
			(uint8_t)atoi(args->ArgV(1)),
			(uint8_t)atoi(args->ArgV(2)),
			(uint8_t)atoi(args->ArgV(3)),
			255
		};
		return true;
	}

	if (5 == argc)
	{
		std::string str = "";
		str.append(args->ArgV(1));
		str.append(" ");
		str.append(args->ArgV(2));
		str.append(" ");
		str.append(args->ArgV(3));
		str.append(" ");
		str.append(args->ArgV(4));

		use = true;
		userValue = str.c_str();
		value = { 
			(uint8_t)atoi(args->ArgV(1)),
			(uint8_t)atoi(args->ArgV(2)),
			(uint8_t)atoi(args->ArgV(3)),
			(uint8_t)atoi(args->ArgV(4))
		};
		return true;
	}

	return false;
};

struct MirvColors {
	struct Glow {
		MyColor Tcolor = { TdefaultColor, TdefaultColor };
		MyColor CTcolor = { CTdefaultColor, CTdefaultColor };
	} glow;

	struct Trails {
		MyColor Tcolor = { TdefaultColor, TdefaultColor };
		MyColor CTcolor = { CTdefaultColor, CTdefaultColor };
		float width = 1.0f;
	} trails;

	struct Smokes {
		MyColor Tcolor = { { 0xB4, 0x81, 0x32, 0 }, { 0xB4, 0x81, 0x32, 0 } };
		MyColor CTcolor = { { 0x4B, 0x7F, 0x9B, 0 }, { 0x4B, 0x7F, 0x9B, 0 } };
	} smokes;

	struct TeamIdOverhead {
		MyColor Tcolor = { TdefaultWashColor, TdefaultWashColor };
		MyColor CTcolor = { CTdefaultWashColor, CTdefaultWashColor };
	} teamIdOverhead;
} g_MirvColors;

void SetHudReticleWashColorT(uint32_t value);
void SetHudReticleWashColorCT(uint32_t value);

void applyTeamIdOverheadColors () {
	{
		auto value = afxUtils::rgbaToHex(
			g_MirvColors.teamIdOverhead.CTcolor.use 
				? g_MirvColors.teamIdOverhead.CTcolor.value 
				: g_MirvColors.teamIdOverhead.CTcolor.defaultValue
			);

		SetHudReticleWashColorCT(value);
	}

	{
		auto value = afxUtils::rgbaToHex(
			g_MirvColors.teamIdOverhead.Tcolor.use 
				? g_MirvColors.teamIdOverhead.Tcolor.value 
				: g_MirvColors.teamIdOverhead.Tcolor.defaultValue
			);

		SetHudReticleWashColorT(value);
	}
}

typedef void (__fastcall *g_Original_setGlowColor_t)(u_char* glowProperty, uint32_t color);
g_Original_setGlowColor_t g_Original_setGlowColor = nullptr;

void __fastcall new_setGlowColor(u_char* glowProperty, uint32_t color) {

	// alpha is dynamic there
	if (
		(afxUtils::rgbaToHex(g_MirvColors.glow.Tcolor.defaultValue) & 0x00FFFFFF) == (color & 0x00FFFFFF)
	)
	{ 
		// there is some weird issue when its 0
		if (g_MirvColors.glow.Tcolor.use) {
			if (g_MirvColors.glow.Tcolor.value.r == 0)
				g_MirvColors.glow.Tcolor.value.r = 1;
			if (g_MirvColors.glow.Tcolor.value.g == 0)
				g_MirvColors.glow.Tcolor.value.g = 1;
			if (g_MirvColors.glow.Tcolor.value.b == 0)
				g_MirvColors.glow.Tcolor.value.b = 1;
			if (g_MirvColors.glow.Tcolor.value.a == 0)
				g_MirvColors.glow.Tcolor.value.a = 1;

			color = afxUtils::rgbaToHex(g_MirvColors.glow.Tcolor.value); 
		}
	} 
	else if (
		(afxUtils::rgbaToHex(g_MirvColors.glow.CTcolor.defaultValue) & 0x00FFFFFF) == (color & 0x00FFFFFF)
	) 
	{ 
		if (g_MirvColors.glow.CTcolor.use) {
			if (g_MirvColors.glow.CTcolor.value.r == 0)
				g_MirvColors.glow.CTcolor.value.r = 1;
			if (g_MirvColors.glow.CTcolor.value.g == 0)
				g_MirvColors.glow.CTcolor.value.g = 1;
			if (g_MirvColors.glow.CTcolor.value.b == 0)
				g_MirvColors.glow.CTcolor.value.b = 1;
			if (g_MirvColors.glow.CTcolor.value.a == 0)
				g_MirvColors.glow.CTcolor.value.a = 1;

			color = afxUtils::rgbaToHex(g_MirvColors.glow.CTcolor.value); 
		}
	}

	g_Original_setGlowColor(glowProperty, color);
}

typedef void (__fastcall *g_Original_setSmokeProps_t)(CEntityInstance* param_1);
g_Original_setSmokeProps_t g_Original_setSmokeProps = nullptr;

void __fastcall new_setSmokeProps(CEntityInstance* param_1) {
	auto team = param_1->GetTeam();
	auto smokeColor = (ParticleData*)(param_1 + g_clientDllOffsets.C_SmokeGrenadeProjectile.m_vSmokeColor);

	if (team == 2 && g_MirvColors.smokes.Tcolor.use)
	{
		smokeColor->a1 = (float)g_MirvColors.smokes.Tcolor.value.r;
		smokeColor->a2 = (float)g_MirvColors.smokes.Tcolor.value.g;
		smokeColor->a3 = (float)g_MirvColors.smokes.Tcolor.value.b;
	} 
	else if (team == 3 && g_MirvColors.smokes.CTcolor.use) 
	{
		smokeColor->a1 = (float)g_MirvColors.smokes.CTcolor.value.r;
		smokeColor->a2 = (float)g_MirvColors.smokes.CTcolor.value.g;
		smokeColor->a3 = (float)g_MirvColors.smokes.CTcolor.value.b;
	}

	g_Original_setSmokeProps(param_1);
}

thread_local bool g_bInSmokeRender = false;
thread_local void* g_SmokeCbHandle = nullptr;
thread_local void* g_SmokeCbData = nullptr;

// See cs2_client_SmokeConstantBuffer_* in addresses.cpp.

void MirvColors_OnLockDynamicConstantBuffer(void *handle, void **data, uint32_t size) {
	if (!g_bInSmokeRender || size != AFXADDR_GET(cs2_client_SmokeConstantBuffer_size) || handle == nullptr || data == nullptr) return;
	g_SmokeCbHandle = handle;
	g_SmokeCbData = *data;
}

void MirvColors_OnUnlockDynamicConstantBuffer(void *handle, uint32_t size) {
	if (!g_bInSmokeRender || size != AFXADDR_GET(cs2_client_SmokeConstantBuffer_size) || handle == nullptr || handle != g_SmokeCbHandle) return;

	u_char* cb = (u_char*)g_SmokeCbData;
	g_SmokeCbHandle = nullptr;
	g_SmokeCbData = nullptr;

	int count = *(int*)(cb + AFXADDR_GET(cs2_client_SmokeConstantBuffer_count_offset));
	// See near "Unable to render more than %d smokes.\n"
	if (count < 0 || count > 0x10) count = 0;

	for (int i = 0; i < count; i++) {
		*(float*)(cb + AFXADDR_GET(cs2_client_SmokeConstantBuffer_perSmokeValue_offset) + i * 0x10) = 0.0f;
	}
}

typedef void (__fastcall * g_Original_renderSmokes_t)(void * param_1, void * param_2, void * param_3, void * param_4, void* param_5, void * param_6);
g_Original_renderSmokes_t g_Original_renderSmokes = nullptr;

void __fastcall new_renderSmokes(void* param_1, void* param_2, void* param_3, void* param_4, void* param_5, void* param_6) {
	if (!(g_MirvColors.smokes.Tcolor.use || g_MirvColors.smokes.CTcolor.use)) {
		return g_Original_renderSmokes(param_1, param_2, param_3, param_4, param_5, param_6);
	}

	g_SmokeCbHandle = nullptr;
	g_SmokeCbData = nullptr;
	g_bInSmokeRender = true;
	g_Original_renderSmokes(param_1, param_2, param_3, param_4, param_5, param_6);
	g_bInSmokeRender = false;
}

typedef u_char* (__fastcall *g_Original_getParticleManager_t)(void);
g_Original_getParticleManager_t g_Original_getParticleManager = nullptr;

typedef int* (__fastcall *g_Original_createParticle_t)(u_char* CGameParticleManager, int* idx, const char* name, int param_4, int64_t param_5, int64_t param_6, int64_t param_7, int64_t param_8);
g_Original_createParticle_t g_Original_createParticle = nullptr;

typedef void (__fastcall *g_Original_updateParticle_t)(u_char* CGameParticleManager, int idx, int param_3, ParticleData* data, int param_5);
g_Original_updateParticle_t g_Original_updateParticle = nullptr;

typedef void (__fastcall *g_Original_drawStuff_t)(CEntityInstance* param_1, char param_2);
g_Original_drawStuff_t g_Original_drawStuff = nullptr;

void __fastcall new_drawStuff(CEntityInstance* param_1, char param_2) {
	SOURCESDK::CS2::Cvar_s * handle_show_xray = SOURCESDK::CS2::g_pCVar->GetCvar(SOURCESDK::CS2::g_pCVar->FindConVar("spec_show_xray", false).Get());
	auto canCreateGrenadeTrail = *(bool*)((u_char*)param_1 + g_clientDllOffsets.C_BaseCSGrenadeProjectile.m_bCanCreateGrenadeTrail);

	if (handle_show_xray == nullptr || handle_show_xray->m_Value.m_bValue == false || canCreateGrenadeTrail == false) {
		g_Original_drawStuff(param_1, param_2);
		return;
	}

	auto name = param_1->GetClassName();
	auto team = param_1->GetTeam();

	if (StringEndsWith(name, "_projectile")) {
		if (!shouldGlowProjectile(name, team)) return;

		auto CGameParticleManager = g_Original_getParticleManager();
		bool useColor = false;
		ParticleData color;
		ParticleData data = { 
			4.0f, // seems to be lifetime, but there is weird issue when changing it
			g_MirvColors.trails.width,
			1.0f // alpha
		};

		if (team == 2 && g_MirvColors.trails.Tcolor.use) {
			useColor = true;
			color.a1 = (float)g_MirvColors.trails.Tcolor.value.r;
			color.a2 = (float)g_MirvColors.trails.Tcolor.value.g;
			color.a3 = (float)g_MirvColors.trails.Tcolor.value.b;
			data.a3 = g_MirvColors.trails.Tcolor.value.a / 255.0f;
		} else if (team == 3 && g_MirvColors.trails.CTcolor.use) {
			useColor = true;
			color.a1 = (float)g_MirvColors.trails.CTcolor.value.r;
			color.a2 = (float)g_MirvColors.trails.CTcolor.value.g;
			color.a3 = (float)g_MirvColors.trails.CTcolor.value.b;
			data.a3 = g_MirvColors.trails.CTcolor.value.a / 255.0f;
		}

		if (
			useColor &&
			*(int *)(param_1 + g_clientDllOffsets.C_BaseCSGrenadeProjectile.m_nSnapshotTrajectoryEffectIndex) == -1
		) {
			*(float*)(param_1 + g_clientDllOffsets.C_BaseCSGrenadeProjectile.m_flTrajectoryTrailEffectCreationTime) = g_MirvTime.curtime_get();

			int idx = 0;
			g_Original_createParticle(CGameParticleManager, &idx, "particles/entity/spectator_utility_trail.vpcf", 8, 0, 0, 0, 0);
			*(int *)(param_1 + g_clientDllOffsets.C_BaseCSGrenadeProjectile.m_nSnapshotTrajectoryEffectIndex) = idx;

			g_Original_updateParticle(CGameParticleManager, idx, 0x10, &color, 0);
			g_Original_drawStuff(param_1, param_2);
		} else {
			g_Original_drawStuff(param_1, param_2);
			g_Original_updateParticle(CGameParticleManager, *(int *)(param_1 + g_clientDllOffsets.C_BaseCSGrenadeProjectile.m_nSnapshotTrajectoryEffectIndex), 0x3, &data, 0);
		}

	} 
}

bool getAddresses() {
	if (0 == AFXADDR_GET(cs2_client_CGlowProperty_SetGlowColor)
		|| 0 == AFXADDR_GET(cs2_client_ApplySmokeProps)
		|| 0 == AFXADDR_GET(cs2_client_RenderSmokes)
		|| 0 == AFXADDR_GET(cs2_client_GetParticleManager)
		|| 0 == AFXADDR_GET(cs2_client_DrawStuff)
		|| 0 == AFXADDR_GET(cs2_client_CreateParticle)
		|| 0 == AFXADDR_GET(cs2_client_UpdateParticle))
		return false;

	g_Original_setGlowColor = (g_Original_setGlowColor_t)AFXADDR_GET(cs2_client_CGlowProperty_SetGlowColor);
	g_Original_setSmokeProps = (g_Original_setSmokeProps_t)AFXADDR_GET(cs2_client_ApplySmokeProps);
	g_Original_renderSmokes = (g_Original_renderSmokes_t)AFXADDR_GET(cs2_client_RenderSmokes);
	g_Original_getParticleManager = (g_Original_getParticleManager_t)AFXADDR_GET(cs2_client_GetParticleManager);
	g_Original_drawStuff = (g_Original_drawStuff_t)AFXADDR_GET(cs2_client_DrawStuff);
	g_Original_createParticle = (g_Original_createParticle_t)AFXADDR_GET(cs2_client_CreateParticle);
	g_Original_updateParticle = (g_Original_updateParticle_t)AFXADDR_GET(cs2_client_UpdateParticle);

	return true;
}

void HookMirvColors(HMODULE clientDll) {
	if (g_bHookedMirvColors) return;

	if (!getAddresses()) return;

	DetourTransactionBegin();
    DetourUpdateThread(GetCurrentThread());

	DetourAttach(&(PVOID&)g_Original_setGlowColor, new_setGlowColor);
	DetourAttach(&(PVOID&)g_Original_setSmokeProps, new_setSmokeProps);
	DetourAttach(&(PVOID&)g_Original_renderSmokes, new_renderSmokes);
	DetourAttach(&(PVOID&)g_Original_drawStuff, new_drawStuff);

	if(NO_ERROR != DetourTransactionCommit()) {
		ErrorBox("Failed to detour MirvColors functions.");
		return;
	}

	g_bHookedMirvColors  = true;
};

void mirvColors_Console(advancedfx::ICommandArgs* args) {
	const auto arg0 = args->ArgV(0);
	int argc = args->ArgC();

	if (2 <= argc)
	{
		const char * arg1 = args->ArgV(1);

		if (0 == _stricmp("glow", arg1) || 0 == _stricmp("trails", arg1) || 0 == _stricmp("smokes", arg1) || 0 == _stricmp("teamid", arg1))
		{
			if (3 <= argc)
			{
				const char * arg2 = args->ArgV(2);

				if (0 == _stricmp("t", arg2))
				{
					std::string value;

					if (0 == _stricmp("glow", arg1))
					{
						value = g_MirvColors.glow.Tcolor.use
							? g_MirvColors.glow.Tcolor.userValue
							: "default";

						if (4 == argc)
						{
							g_MirvColors.glow.Tcolor.setColor(args->ArgV(3));
							return;
						}

						if (7 == argc)
						{
							advancedfx::CSubCommandArgs subArgs(args, 3);
							g_MirvColors.glow.Tcolor.setColor(&subArgs);
							return;
						}
					} 
					else if (0 == _stricmp("trails", arg1))
					{
						value = g_MirvColors.trails.Tcolor.use
							? g_MirvColors.trails.Tcolor.userValue
							: "default";

						if (4 == argc)
						{
							g_MirvColors.trails.Tcolor.setColor(args->ArgV(3));
							return;
						}

						if (7 == argc)
						{
							advancedfx::CSubCommandArgs subArgs(args, 3);
							g_MirvColors.trails.Tcolor.setColor(&subArgs);
							return;
						}
					} 
					else if (0 == _stricmp("smokes", arg1))
					{
						value = g_MirvColors.smokes.Tcolor.use
							? g_MirvColors.smokes.Tcolor.userValue
							: "default";

						if (4 == argc)
						{
							g_MirvColors.smokes.Tcolor.setColor(args->ArgV(3));
							return;
						}

						if (6 == argc)
						{
							advancedfx::CSubCommandArgs subArgs(args, 3);
							g_MirvColors.smokes.Tcolor.setColor(&subArgs);
							return;
						}
					}
					else if (0 == _stricmp("teamid", arg1))
					{
						value = g_MirvColors.teamIdOverhead.Tcolor.use
							? g_MirvColors.teamIdOverhead.Tcolor.userValue
							: "default";

						if (4 == argc)
						{
							g_MirvColors.teamIdOverhead.Tcolor.setColor(args->ArgV(3));
							applyTeamIdOverheadColors();
							return;
						}

						if (7 == argc)
						{
							advancedfx::CSubCommandArgs subArgs(args, 3);
							g_MirvColors.teamIdOverhead.Tcolor.setColor(&subArgs);
							applyTeamIdOverheadColors();
							return;
						}
					}

					advancedfx::Message(
						"%s %s t <option> - Control T color.\n"
						"Current value: %s\n"
						, arg0, arg1
						, value.c_str()
					);

					return;
				}

				if (0 == _stricmp("ct", arg2))
				{
					std::string value;
					if (0 == _stricmp("glow", arg1))
					{
						value = g_MirvColors.glow.CTcolor.use
							? g_MirvColors.glow.CTcolor.userValue
							: "default";

						if (4 == argc)
						{
							g_MirvColors.glow.CTcolor.setColor(args->ArgV(3));
							return;
						}

						if (7 == argc)
						{
							advancedfx::CSubCommandArgs subArgs(args, 3);
							g_MirvColors.glow.CTcolor.setColor(&subArgs);
							return;
						}
					} 
					else if (0 == _stricmp("trails", arg1))
					{
						value = g_MirvColors.trails.CTcolor.use
							? g_MirvColors.trails.CTcolor.userValue
							: "default";

						if (4 == argc)
						{
							g_MirvColors.trails.CTcolor.setColor(args->ArgV(3));
							return;
						}

						if (7 == argc)
						{
							advancedfx::CSubCommandArgs subArgs(args, 3);
							g_MirvColors.trails.CTcolor.setColor(&subArgs);
							return;
						}
					} 
					else if (0 == _stricmp("smokes", arg1))
					{
						value = g_MirvColors.smokes.CTcolor.use
							? g_MirvColors.smokes.CTcolor.userValue
							: "default";

						if (4 == argc)
						{
							g_MirvColors.smokes.CTcolor.setColor(args->ArgV(3));
							return;
						}

						if (6 == argc)
						{
							advancedfx::CSubCommandArgs subArgs(args, 3);
							g_MirvColors.smokes.CTcolor.setColor(&subArgs);
							return;
						}
					}
					else if (0 == _stricmp("teamid", arg1))
					{
						value = g_MirvColors.teamIdOverhead.CTcolor.use
							? g_MirvColors.teamIdOverhead.CTcolor.userValue
							: "default";

						if (4 == argc)
						{
							g_MirvColors.teamIdOverhead.CTcolor.setColor(args->ArgV(3));
							applyTeamIdOverheadColors();
							return;
						}

						if (7 == argc)
						{
							advancedfx::CSubCommandArgs subArgs(args, 3);
							g_MirvColors.teamIdOverhead.CTcolor.setColor(&subArgs);
							applyTeamIdOverheadColors();
							return;
						}
					}

					advancedfx::Message(
						"%s %s ct <option> - Control CT color.\n"
						"Current value: %s\n"
						, arg0, arg1
						, value.c_str()
					);
					return;
				}

				if (0 == _stricmp("width", arg2) && 0 == _stricmp("trails", arg1))
				{
					
					if (4 == argc)
					{
						g_MirvColors.trails.width = atof(args->ArgV(3));
						return;
					}

					advancedfx::Message(
						"%s %s width <f> - Set width of trails (Default: 1.0).\n"
						"Current value: %.1f\n"
						, arg0, arg1
						, g_MirvColors.trails.width
					);
					return;
				}
			}

			std::string colors = "";

			for (int i = 0; i < 8; i++)
			{
				auto color = afxBasicColors[i];
				colors.append(color.name);
				if (i < 7) colors.append(", ");
			}

			std::string options = 
				"Where <option> is one of:\n"
				"default - use default game color\n"
				"<color> - one of the default colors e.g. red\n";

			0 == _stricmp("smokes", arg1)
				? options.append("<0-255> <0-255> <0-255> - color in RGB format e.g. 255 0 0 \n")
				: options.append("<0-255> <0-255> <0-255> <0-255> - color in RGBA format e.g. 255 0 0 255\n");

			advancedfx::Message(
				"%s %s t <option> - Control T color.\n"
				"%s %s ct <option> - Control CT color.\n"
				, arg0, arg1
				, arg0, arg1
			);
			if (0 == _stricmp("trails", arg1)) advancedfx::Message(
				"%s %s width <f> - Set width of trails (Default: 1.0).\n"
				, arg0, arg1
			);

			advancedfx::Message(
				"%s\n"
				"Available colors:\n"
				"%s\n"
				, options.c_str(), colors.c_str()
			);
			return;
		}

	}

	advancedfx::Message(
		"%s glow [...] - Control glow colors.\n"
		"%s trails [...] - Control trails colors.\n"
		"%s smokes [...] - Control smokes colors.\n"
		"%s teamid [...] - Control team id overhead colors.\n"
		, arg0
		, arg0
		, arg0
		, arg0
	);
};

CON_COMMAND(mirv_colors, "Control some ingame colors.")
{
	mirvColors_Console(args);
};

CON_COMMAND_COMPLETER(mirv_colors)
{
	using namespace advancedfx;
	CompletionContext ctx = ParseCompletionContext(args, rawLine);
	const int argc = args->ArgC();

	if (ctx.ActiveArg == 1) {
		SuggestCandidates(ctx, 1, { "glow", "trails", "smokes", "teamid" }, outSuggestions);
		return;
	}
	if (argc < 2) return;
	const char* arg1 = args->ArgV(1);

	if (0 == _stricmp(arg1, "glow") || 0 == _stricmp(arg1, "trails") || 0 == _stricmp(arg1, "smokes") || 0 == _stricmp(arg1, "teamid")) {
		if (ctx.ActiveArg == 2) {
			std::vector<std::string> opts = { "t", "ct" };
			if (0 == _stricmp(arg1, "trails")) opts.push_back("width");
			SuggestCandidates(ctx, 2, opts, outSuggestions);
		} else if (ctx.ActiveArg == 3 && argc >= 3) {
			const char* arg2 = args->ArgV(2);
			if (0 == _stricmp(arg2, "t") || 0 == _stricmp(arg2, "ct")) {
				std::vector<std::string> colors = { "default" };
				size_t count = afxBasicColors.size() < 8 ? afxBasicColors.size() : 8;
				for (size_t i = 0; i < count; ++i) colors.push_back(afxBasicColors[i].name);
				SuggestCandidates(ctx, 3, colors, outSuggestions);
			}
		}
	}
}
