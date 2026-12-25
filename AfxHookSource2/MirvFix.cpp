#include "MirvFix.h"
#include "MirvTime.h"
#include "RenderSystemDX11Hooks.h"
#include "addresses.h"
#include "../deps/release/prop/cs2/sdk_src/public/cdll_int.h"

#undef min
#undef max

#include <mutex>
#include <algorithm>
#include <cmath>

extern SOURCESDK::CS2::ISource2EngineToClient * g_pEngineToClient;

namespace {
	using AdvanceTime_t = void (__fastcall *)(void *, double, double, double, void *);
	AdvanceTime_t g_OriginalAdvanceTime = nullptr;
	bool g_DemoClockEnabled = false;
	float g_DemoClockRecordStart = 0.0f;
	std::function<void()> g_DemoClockPendingStart;
	bool g_DemoClockStarting = false;

	void cleanUpVoiceUi();

	void __fastcall New_AdvanceTime(void * self, double now, double elapsed, double delta, void * output) {
		if (g_DemoClockPendingStart) {
			// Open all recording outputs before advancing the first capture frame.
			auto start = std::move(g_DemoClockPendingStart);
			g_DemoClockPendingStart = nullptr;
			g_DemoClockStarting = true;
			start();
			g_DemoClockStarting = false;
		}
		const bool recording = AfxStreams_IsRcording();
		const float recordStart = g_DemoClockRecordStart;
		g_DemoClockRecordStart = 0.0f;
		if (g_DemoClockEnabled) {
			auto demo = g_pEngineToClient ? g_pEngineToClient->GetDemoFile() : nullptr;
			if (demo && demo->IsPlayingDemo() && ((!recording && demo->IsDemoPaused()) || (recording && recordStart > 0.0f))) {
				// Normalize paused seeks and the first recording frame, not subsequent playback or recording frames.
				auto data = (u_char*)(self);
				auto & remainder = *(double*)(data + AFXADDR_GET(cs2_engine_AdvanceTime_remainder_offset));
				const auto interval = *(float*)(data + AFXADDR_GET(cs2_engine_AdvanceTime_tick_interval_offset));
				const auto mode = *(int*)(data + AFXADDR_GET(cs2_engine_AdvanceTime_mode_offset));
				if (interval == g_MirvTime.interval_per_tick_get() && (mode == 0 || mode == 3)
					&& std::isfinite(remainder) && 0.0 <= remainder && remainder < interval) {
					if (recording) {
						*(float*)(data + AFXADDR_GET(cs2_engine_AdvanceTime_host_framerate_offset_offset)) = recordStart;
					}
					remainder = 0.0;
				}
			}
		}
		cleanUpVoiceUi();
		g_OriginalAdvanceTime(self, now, elapsed, delta, output);
	}

	typedef void (__fastcall * OnVoiceData_t)(void * This, void * pMsg);
	OnVoiceData_t g_Orig_OnVoiceData = nullptr;

	typedef void (__fastcall * ClearVoiceVolumeMap_t)(void);
	ClearVoiceVolumeMap_t g_ClearVoiceVolumeMap = nullptr;

	typedef bool (__fastcall * Engine_IsPlayingDemo_t)(void * This);
	Engine_IsPlayingDemo_t g_Orig_Engine_IsPlayingDemo = nullptr;

	bool g_VoiceUiEnabled = false;
	int g_LastVoiceUiDemoTick = -1;
	thread_local bool g_bInOnVoiceData = false;
	thread_local int g_iOnVoiceDataIsPlayingDemoCalls = 0;

	void cleanUpVoiceUi() {
		if (!g_VoiceUiEnabled || !g_ClearVoiceVolumeMap) return;

		auto demo = g_pEngineToClient ? g_pEngineToClient->GetDemoFile() : nullptr;
		if (demo && demo->IsPlayingDemo()) {
			int tick = demo->GetDemoTick();
			if (tick < g_LastVoiceUiDemoTick) g_ClearVoiceVolumeMap();
			g_LastVoiceUiDemoTick = tick;
		} else if (g_LastVoiceUiDemoTick >= 0) {
			g_ClearVoiceVolumeMap();
			g_LastVoiceUiDemoTick = -1;
		}
	}

	bool __fastcall New_Engine_IsPlayingDemo(void * pThis) {
		if (g_bInOnVoiceData && ++g_iOnVoiceDataIsPlayingDemoCalls >= 2) {
			// Call #1 is the tv_listen_voice_indices filter, keep result.
			return false;
		}
		return g_Orig_Engine_IsPlayingDemo(pThis);
	}

	void __fastcall New_OnVoiceData(void * pThis, void * pMsg) {
		if (!g_VoiceUiEnabled) {
			g_Orig_OnVoiceData(pThis, pMsg);
			return;
		}

		cleanUpVoiceUi();

		g_iOnVoiceDataIsPlayingDemoCalls = 0;
		g_bInOnVoiceData = true;
		g_Orig_OnVoiceData(pThis, pMsg);
		g_bInOnVoiceData = false;
	}
}

void MirvFix_InitVoiceUi() {
	static bool s_bInitialized = false;
	if (s_bInitialized) return;
	s_bInitialized = true;

	AfxAddr onVoiceDataAddr = AFXADDR_GET(cs2_client_CServerVoice_OnVoiceData);
	AfxAddr clearAddr = AFXADDR_GET(cs2_client_CServerVoice_Clear);
	if (0 == onVoiceDataAddr || 0 == clearAddr) return;

	void ** vtable = *(void ***)g_pEngineToClient;
	g_Orig_OnVoiceData = (OnVoiceData_t)onVoiceDataAddr;
	g_Orig_Engine_IsPlayingDemo = (Engine_IsPlayingDemo_t)vtable[42]; // ISource2EngineToClient::IsPlayingDemo

	DetourTransactionBegin();
	DetourUpdateThread(GetCurrentThread());
	DetourAttach(&(PVOID&)g_Orig_OnVoiceData, New_OnVoiceData);
	DetourAttach(&(PVOID&)g_Orig_Engine_IsPlayingDemo, New_Engine_IsPlayingDemo);

	if (NO_ERROR != DetourTransactionCommit()) {
		g_Orig_OnVoiceData = nullptr;
		g_Orig_Engine_IsPlayingDemo = nullptr;
		ErrorBox("Failed to detour voice UI functions.");
		return;
	}

	g_ClearVoiceVolumeMap = (ClearVoiceVolumeMap_t)clearAddr;
}

void MirvFix_InitEngine2() {
	if (!AFXADDR_GET(cs2_engine_AdvanceTime)) return;
	g_OriginalAdvanceTime = (AdvanceTime_t)(AFXADDR_GET(cs2_engine_AdvanceTime));

	DetourTransactionBegin();
	DetourUpdateThread(GetCurrentThread());
	DetourAttach(&(PVOID&)g_OriginalAdvanceTime, New_AdvanceTime);

	if(NO_ERROR != DetourTransactionCommit()) {
		g_OriginalAdvanceTime = nullptr;
		ErrorBox("Failed to detour g_OriginalAdvanceTime function.");
		return;
	}

	g_DemoClockEnabled = true;
}

bool MirvFix_QueueRecordStart(float hostFramerate, std::function<void()> start) {
	if (!g_DemoClockEnabled || !g_OriginalAdvanceTime || hostFramerate <= 0.0f) return false;

	if (g_DemoClockStarting) {
		// The queued callback re-enters RecordStart with its current settings.
		g_DemoClockRecordStart = hostFramerate;
		return false;
	}

	auto demo = g_pEngineToClient ? g_pEngineToClient->GetDemoFile() : nullptr;
	if (!demo || !demo->IsPlayingDemo() || demo->IsDemoPaused()) return false;
	g_DemoClockPendingStart = std::move(start);

	return true;
}

void MirvFix_OnRecordEnd() {
	g_DemoClockPendingStart = nullptr;
	g_DemoClockRecordStart = 0.0f;
}

MirvFix g_MirvFix;

typedef double (* Plat_FloatTime_t)(void);
double new_cs2_tier0_Plat_FloatTime(void);

CAfxImportFuncHook<Plat_FloatTime_t> g_Import_SceneSystem_tier0_Plat_FloatTime("Plat_FloatTime", &new_cs2_tier0_Plat_FloatTime);
CAfxImportDllHook g_Import_SceneSystem_tier0("tier0.dll", CAfxImportDllHooks({ &g_Import_SceneSystem_tier0_Plat_FloatTime }));
CAfxImportsHook g_Import_SceneSystem(CAfxImportsHooks({ &g_Import_SceneSystem_tier0 }));

CAfxImportFuncHook<Plat_FloatTime_t> g_Import_panorama_tier0_Plat_FloatTime("Plat_FloatTime", &new_cs2_tier0_Plat_FloatTime);
CAfxImportDllHook g_Import_panorama_tier0("tier0.dll", CAfxImportDllHooks({ &g_Import_panorama_tier0_Plat_FloatTime }));
CAfxImportsHook g_Import_panorama(CAfxImportsHooks({ &g_Import_panorama_tier0 }));

std::mutex g_Plat_FloatTime_mutex;

double new_cs2_tier0_Plat_FloatTime(void) {
    std::unique_lock<std::mutex> lock(g_Plat_FloatTime_mutex);

    static bool firstCall = true;
    static double lastTime = 0.0;
	static double lastTimeResult = 0.0;
    static int lastFrameCount = 0;
	static double frameTime = 0.0;

    double new_time = ((Plat_FloatTime_t)g_Import_SceneSystem_tier0_Plat_FloatTime.TrueFunc)(); 
    double delta = new_time - lastTime;

	bool auto_fps = MirvFix::Time::Mode::AUTO == g_MirvFix.time.mode && AfxStreams_IsRcording();

	if (
		g_MirvFix.time.enabled
		&& ( auto_fps || MirvFix::Time::Mode::USER == g_MirvFix.time.mode ) 
	) 
	{
		auto frame_count = g_MirvTime.framecount_get();
		if (
			(auto_fps || 0 < g_MirvFix.time.value) // drive by FPS
			&& 0 != frame_count // we are actually counting FPS and not in other awkward loading state
		) {
			// The code is a bit tricky, since we must not return a 0 delta time or panorama will go apeshit,
			/// but also not progress too much or too few time.
			if(frame_count != lastFrameCount) {
				lastTimeResult += frameTime; // catch up
				frameTime = auto_fps ? g_MirvTime.frametime_get() : 1.0f / g_MirvFix.time.value;
				lastTime = new_time;
				lastFrameCount = frame_count;
			}
			double ratio = std::min(std::max(0.0,frameTime ? delta / frameTime : 0.0), 1.0);
			double useTime = ratio * frameTime * 0.6180340;
			frameTime -= useTime;
			lastTimeResult += useTime;
		}
		else if (0 > g_MirvFix.time.value) {
			lastTimeResult += frameTime + delta * -g_MirvFix.time.value;
			frameTime = 0;
			lastTime = new_time;
			lastFrameCount = 0;
		}
		else {
			lastTimeResult += frameTime +delta;
			frameTime = 0;
			lastTime = new_time;
			lastFrameCount = 0;
		}
	}
	else {
		lastTimeResult += delta;
		lastTime = new_time;
		lastFrameCount = 0;
	}

    return lastTimeResult;
}

extern bool g_bForceClInterpRatio;

CON_COMMAND(mirv_fix, "Various fixes")
{
	int argc = args->ArgC();
	auto arg0 = args->ArgV(0);
	if (2 <= argc)
	{
		auto arg1 = args->ArgV(1);
		if (0 == _stricmp("demoClock", arg1)) {
			if (3 <= argc) {
				g_DemoClockEnabled = 0 != atoi(args->ArgV(2));
				return;
			}
			advancedfx::Message(
				"%s demoClock 0|1 - Normalize the demo clock on pause and recording start (default: 1).\n"
				"Current value: %d\n"
				, arg0, g_DemoClockEnabled ? 1 : 0);
			return;
		}
		if (0 == _stricmp("time", arg1))
		{
			auto arg2 = args->ArgV(2);
			if (3 <= argc)
			{
				if (0 == _stricmp("enabled", arg2)) {
					if (4 <= argc) {
						g_MirvFix.time.enabled = 0 != atoi(args->ArgV(3));
						return;
					}
					advancedfx::Message(
						"%s time enabled <0|1> - Enable (1) or disable (0) fix (default: 1).\n"
						"Current value: %d\n"
						, arg0, g_MirvFix.time.enabled 
					);
					return;
				} else if (0 == _stricmp("factor", arg2) && 4 <= argc) {
					float value = (float)atof(args->ArgV(3));
					if(0 < value)
						g_MirvFix.time.value = -value;
					else
						advancedfx::Warning("Error: <fFactor> must be greater than 0.\n");
					return;
				} else if (0 == _stricmp("framerate", arg2) && 4 <= argc) {
					float value = (float)atof(args->ArgV(3));
					if(0 < value)
						g_MirvFix.time.value = value;
					else
						advancedfx::Warning("Error: <fFps> must be greater than 0.\n");
					return;
				} else if (0 == _stricmp("mode", arg2)) {
					if (4 <= argc) {
						auto arg3 = args->ArgV(3);
						if (0 == _stricmp("auto", arg3)) {
							g_MirvFix.time.mode = MirvFix::Time::Mode::AUTO;
						} else if (0 == _stricmp("user", arg3)) {
							g_MirvFix.time.mode = MirvFix::Time::Mode::USER;
						}
						return;
					}
					advancedfx::Message(
						"%s time mode auto|user - Set mode (default: auto).\n"
						"Current value: %s\n"
						, arg0, g_MirvFix.time.mode == MirvFix::Time::Mode::AUTO ? "auto" : "user"
					);
					return;
				}
			}

			advancedfx::Message(
				"%s time enabled <0|1> - Enable (1) or disable (0) fix (default: 1).\n"
				"%s time factor <fFactor> - Use realtime multiplied with <fFactor>.\n"
				"%s time framerate <fFps> - Use time based on fps.\n"
				"%s time mode <auto|user> - Set mode (default: auto).\n"
				"\"auto\" means it will calculate time from recording settings and will apply only on recording.\n"
				, arg0, arg0, arg0, arg0
			);
			if (MirvFix::Time::Mode::AUTO == g_MirvFix.time.mode) {
				advancedfx::Message("Current value: auto\n");
			} else if (0 > g_MirvFix.time.value) {
				advancedfx::Message("Current value: factor %f\n", -g_MirvFix.time.value);
			} else {
				advancedfx::Message("Current value: framerate %f\n", g_MirvFix.time.value);
			}

			return;
		}
		else if (0 == _stricmp("forceClInterpRatio", arg1)) {
			if (3 <= argc) {
				g_bForceClInterpRatio = 0 != atoi(args->ArgV(2));
				return;
			}
			advancedfx::Message(
				"%s forceClInterpRatio 0|1 - Enable (1) or disable (0) fix (default: 1).\n"
				"Current value: %d\n"
				, arg0, (g_bForceClInterpRatio?1:0)
			);
			return;
		}
		else if (0 == _stricmp("voiceUi", arg1)) {
			if (3 <= argc) {
				g_VoiceUiEnabled = 0 != atoi(args->ArgV(2));
				if (!g_VoiceUiEnabled && g_ClearVoiceVolumeMap) {
					g_ClearVoiceVolumeMap();
					g_LastVoiceUiDemoTick = -1;
				}
				return;
			}
			advancedfx::Message(
				"%s voiceUi 0|1 - Enable (1) / disable (0) fix to show talking players in HUD during demo playback (default: 0).\n"
				"Current value: %d\n"
				, arg0, g_VoiceUiEnabled ? 1 : 0
			);
			return;
		}
	}
	advancedfx::Message(
		"%s time [...] - Apply various time fixes (panorama and scene system).\n"
		, arg0
	);
	advancedfx::Message("%s demoClock [...] - Enable or disable automatic demo clock normalization.\n", arg0);
	advancedfx::Message(
		"%s forceClInterpRatio [...] - Whether to force cl_interp_ratio to 1 if it is 0 during demo playback for smooth animations during recording.\n"
		, arg0
	);
	advancedfx::Message(
		"%s voiceUi [...] - Show talking players in HUD during demo playback.\n"
		, arg0
	);
}

CON_COMMAND_COMPLETER(mirv_fix)
{
	using namespace advancedfx;
	CompletionContext ctx = ParseCompletionContext(args, rawLine);
	const int argc = args->ArgC();

	if (ctx.ActiveArg == 1) {
		SuggestCandidates(ctx, 1, { "time", "demoClock", "forceClInterpRatio", "voiceUi" }, outSuggestions);
		return;
	}
	if (argc < 2) return;
	const char* arg1 = args->ArgV(1);

	if (0 == _stricmp(arg1, "demoClock") || 0 == _stricmp(arg1, "forceClInterpRatio") || 0 == _stricmp(arg1, "voiceUi")) {
		SuggestCandidates(ctx, 2, { "0", "1" }, outSuggestions);
	} else if (0 == _stricmp(arg1, "time")) {
		if (ctx.ActiveArg == 2) {
			SuggestCandidates(ctx, 2, { "enabled", "factor", "framerate", "mode" }, outSuggestions);
		} else if (ctx.ActiveArg == 3 && argc >= 3) {
			const char* arg2 = args->ArgV(2);
			if (0 == _stricmp(arg2, "enabled")) {
				SuggestCandidates(ctx, 3, { "0", "1" }, outSuggestions);
			} else if (0 == _stricmp(arg2, "mode")) {
				SuggestCandidates(ctx, 3, { "auto", "user" }, outSuggestions);
			}
		}
	}
}
