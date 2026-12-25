#include "ViewModel.h"
#include "Globals.h"
#include "addresses.h"

#include <cstddef>
#include "../deps/release/Detours/src/detours.h"

struct MirvViewmodel 
{
	bool enabled = false;
	bool hooked = false;
	bool leftHandedValue = false;
	float offsetX = 0.0f, offsetY = 0.0f, offsetZ = 0.0f;
	float fovValue = 68.0f;
	bool enabledX = false, enabledY = false, enabledZ = false, enabledFOV = false, enabledLeftHanded = false;

	void setViewmodel
	(
		float x, float y, float z, float pFov, bool leftHanded, 
		bool setX = false, bool setY = false, bool setZ = false, bool setFOV = false, bool setLeftHanded = false
	)
	{
		if(setX) offsetX = x;
		if(setY) offsetY = y;
		if(setZ) offsetZ = z;
		if(setFOV) fovValue = pFov;
		if(setLeftHanded) leftHandedValue = leftHanded;

		enabledX = setX;
		enabledY = setY;
		enabledZ = setZ;
		enabledFOV = setFOV;
		enabledLeftHanded = setLeftHanded;
	
	};
} g_MirvViewmodel;

typedef void(__fastcall *g_OriginalViewmodelFunc_t)(void* param_1, float* pViewmodelOffsets, float* pFov);
g_OriginalViewmodelFunc_t g_OriginalViewmodelFunc = nullptr;

void __fastcall setViewmodel(void* param_1, float* pViewmodelOffsets, float* pFov)
{
    g_OriginalViewmodelFunc(param_1, pViewmodelOffsets, pFov);

    if (pViewmodelOffsets != nullptr && g_MirvViewmodel.enabled) {
        if (g_MirvViewmodel.enabledX) pViewmodelOffsets[0] = g_MirvViewmodel.offsetX; // x 
        if (g_MirvViewmodel.enabledY) pViewmodelOffsets[1] = g_MirvViewmodel.offsetY; // y
        if (g_MirvViewmodel.enabledZ) pViewmodelOffsets[2] = g_MirvViewmodel.offsetZ; // z
		if (g_MirvViewmodel.enabledFOV) pFov[0] = g_MirvViewmodel.fovValue;
    }
};

typedef bool(__fastcall *g_OriginalHandFunc_t)(int64_t param_1);
g_OriginalHandFunc_t g_OriginalHandFunc = nullptr;

bool __fastcall setHand(int64_t param_1)
{
	bool res = g_OriginalHandFunc(param_1);

	if (g_MirvViewmodel.enabled && g_MirvViewmodel.enabledLeftHanded) {
		return g_MirvViewmodel.leftHandedValue;
	}

	return res;
};

void HookViewmodel(HMODULE clientDll)
{
	if (g_MirvViewmodel.hooked) return;

	if (0 == AFXADDR_GET(cs2_client_ViewmodelFunc) || 0 == AFXADDR_GET(cs2_client_ViewmodelHandFunc)) return;

    g_OriginalViewmodelFunc = (g_OriginalViewmodelFunc_t)AFXADDR_GET(cs2_client_ViewmodelFunc);
	g_OriginalHandFunc = (g_OriginalHandFunc_t)AFXADDR_GET(cs2_client_ViewmodelHandFunc);

    DetourTransactionBegin();
    DetourUpdateThread(GetCurrentThread());

    DetourAttach(&(PVOID&)g_OriginalViewmodelFunc, setViewmodel);
	DetourAttach(&(PVOID&)g_OriginalHandFunc, setHand);

	if(NO_ERROR != DetourTransactionCommit()) {
		ErrorBox("Failed to detour Viewmodel functions.");
		return;
	};

	g_MirvViewmodel.hooked = true;
};

void ViewModel_Console(advancedfx::ICommandArgs* args)
{
	int argc = args->ArgC();
	const auto cmd = args->ArgV(0);

	if (argc > 1) {
		char const* subcmd = args->ArgV(1);
		if (0 == _stricmp("enabled", subcmd) ) {
			if (3 == argc) {
				g_MirvViewmodel.enabled = 0 != atoi(args->ArgV(2));
				return;
			};
			advancedfx::Message(
				"%s enabled 0|1 - enable (1) / disable (0) custom viewmodel.\n"
				"Current value: %s\n"
				, cmd
				, g_MirvViewmodel.enabled ? "1 (enabled)" : "0 (disabled)"
			);
		} else
		if (0 == _stricmp("set", subcmd)) {
			if (argc == 7) {
				bool setX = 0 != strcmp("*", args->ArgV(2));
				bool setY = 0 != strcmp("*", args->ArgV(3));
				bool setZ = 0 != strcmp("*", args->ArgV(4));
				bool setFOV = 0 != strcmp("*", args->ArgV(5));
				bool setLeftHanded = 0 != strcmp("*", args->ArgV(6));
				g_MirvViewmodel.setViewmodel(
					atof(args->ArgV(2)),
					atof(args->ArgV(3)),
					atof(args->ArgV(4)),
					atof(args->ArgV(5)),
					atoi(args->ArgV(6)) == 0 ? false : true,
					setX,
					setY,
					setZ,
					setFOV,
					setLeftHanded
				);
				return;
			};
			advancedfx::Message(
				"%s set <OffsetX|*> <OffsetY|*> <OffsetZ|*> <FOV|*> <Hand|*>\n"
				"Set viewmodel. Use * to indicate to not change (passthrough).\n"
				"Hand: 0 = Right Handed, 1 = Left Handed\n"
				"Current value: OffsetX: %.1f, OffsetY: %.1f, OffsetZ: %.1f, FOV: %.1f, Hand: %i\n"
				"Example:\n"
				"%s set 2 2.5 -2 68 0\n"
				, cmd
				, g_MirvViewmodel.offsetX
				, g_MirvViewmodel.offsetY
				, g_MirvViewmodel.offsetZ
				, g_MirvViewmodel.fovValue
				, g_MirvViewmodel.leftHandedValue
				, cmd
			);
		};
	} else {
		advancedfx::Message(
			"%s enabled <0|1> - enable (1) / disable (0) custom viewmodel\n"
			"%s set <OffsetX|*> <OffsetY|*> <OffsetZ|*> <FOV|*> <Hand|*>\n"
			"Set viewmodel. Use * to indicate passthrough, which means value will depend on engine.\n"
			"Hand: 0 = Right Handed, 1 = Left Handed\n"
			"\n"
			"Example 1 - set custom viewmodel\n"
			"%s set 2 2.5 -2 68 0\n"
			"%s enabled 1\n"
			"\n"
			"Example 2 - set custom viewmodel partially\n"
			"%s set 2 2.5 -2 68 *\n"
			"%s enabled 1\n"
			"Note the * in the end, it means in this case right/left hand state will depend on engine.\n"
			, cmd, cmd, cmd, cmd, cmd, cmd	
		);
	};
};

CON_COMMAND(mirv_viewmodel, "Set custom viewmodel")
{
	ViewModel_Console(args);
};

CON_COMMAND_COMPLETER(mirv_viewmodel)
{
	using namespace advancedfx;
	CompletionContext ctx = ParseCompletionContext(args, rawLine);
	const int argc = args->ArgC();

	if (ctx.ActiveArg == 1) {
		SuggestCandidates(ctx, 1, { "enabled", "set" }, outSuggestions);
	} else if (argc >= 2) {
		const char* arg1 = args->ArgV(1);
		if (0 == _stricmp(arg1, "enabled")) {
			SuggestCandidates(ctx, 2, { "0", "1" }, outSuggestions);
		} else if (0 == _stricmp(arg1, "set")) {
			if (ctx.ActiveArg >= 2 && ctx.ActiveArg <= 5) {
				SuggestCandidates(ctx, ctx.ActiveArg, { "*" }, outSuggestions);
			} else if (ctx.ActiveArg == 6) {
				SuggestCandidates(ctx, 6, { "0", "1", "*" }, outSuggestions);
			}
		}
	}
}
