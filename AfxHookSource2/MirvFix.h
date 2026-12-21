#pragma once

#include "Globals.h"
#include "../shared/AfxDetours.h"
#include <functional>

extern CAfxImportsHook g_Import_SceneSystem;
extern CAfxImportsHook g_Import_panorama;

void MirvFix_InitEngine2();
void MirvFix_InitVoiceUi();
bool MirvFix_QueueRecordStart(float hostFramerate, std::function<void()> start);
void MirvFix_OnRecordEnd();

struct MirvFix {
    struct Time {
        bool enabled = true;
        float value = -1;
        float oldValue = -1;

        enum Mode {
            AUTO = 0,
            USER
        }; 

        Mode mode = AUTO;

    } time;
};

extern MirvFix g_MirvFix;

