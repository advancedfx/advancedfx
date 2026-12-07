#include "stdafx.h"

#include "addresses.h"
#include "Globals.h"

#include "../shared/binutils.h"

using namespace Afx::BinUtils;

AFXADDR_DEF(cs2_engine_HostStateRequest_Start)
AFXADDR_DEF(cs2_engine_CRenderService_OnClientOutput);

AFXADDR_DEF(cs2_SceneSystem_WaitForRenderingToComplete_vtable_idx);
AFXADDR_DEF(cs2_SceneSystem_FrameUpdate_vtable_idx);

AFXADDR_DEF(cs2_deathmsg_lifetime_offset)
AFXADDR_DEF(cs2_deathmsg_lifetimemod_offset)

AFXADDR_DEF(cs2_client_RenderInitScopeOverlay)

AFXADDR_DEF(cs2_engine_AdvanceTime);
AFXADDR_DEF(cs2_engine_AdvanceTime_remainder_offset)
AFXADDR_DEF(cs2_engine_AdvanceTime_tick_interval_offset)
AFXADDR_DEF(cs2_engine_AdvanceTime_host_framerate_offset_offset)
AFXADDR_DEF(cs2_engine_AdvanceTime_mode_offset)

void Addresses_InitEngine2Dll(AfxAddr engine2Dll)
{
	MemRange textRange = MemRange(0, 0);
	{
		ImageSectionsReader imageSectionsReader((HMODULE)engine2Dll);
		if (!imageSectionsReader.Eof())
		{
			textRange = imageSectionsReader.GetMemRange();
		}
		else ErrorBox(MkErrStr(__FILE__, __LINE__));
	}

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
			else ErrorBox(MkErrStr(__FILE__, __LINE__));

			MemRange match2 = FindPatternString(body, "8B 8F ?? ?? ?? ?? 85 C9 0F 84 ?? ?? ?? ?? 41 2B CD");
			if (!match2.IsEmpty()) {
				AFXADDR_SET(cs2_engine_AdvanceTime_mode_offset, *(int32_t*)(match2.Start + 2));
			}
			else ErrorBox(MkErrStr(__FILE__, __LINE__));
		}
		else ErrorBox(MkErrStr(__FILE__, __LINE__));

		// Inside first function call in function above
		MemRange result2 = FindPatternString(textRange, "F3 0F 10 8F ?? ?? ?? ?? 48 89 AC 24 ?? ?? ?? ?? 44 0F 4E F0 41 0F 2E C8");
		if (!result.IsEmpty() && !result2.IsEmpty() 
			&& AFXADDR_GET(cs2_engine_AdvanceTime_tick_interval_offset) && AFXADDR_GET(cs2_engine_AdvanceTime_remainder_offset)
			&& AFXADDR_GET(cs2_engine_AdvanceTime_mode_offset)) {
			AFXADDR_SET(cs2_engine_AdvanceTime_host_framerate_offset_offset, *(int32_t*)(result2.Start + 4));
			AFXADDR_SET(cs2_engine_AdvanceTime, result.Start);
		}
		else ErrorBox(MkErrStr(__FILE__, __LINE__));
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
																	  
		if (!result.IsEmpty()) {
            AFXADDR_SET(cs2_engine_HostStateRequest_Start, result.Start);
		}
		else
			ErrorBox(MkErrStr(__FILE__, __LINE__));
    }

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
																	  
		if (!result.IsEmpty()) {
            AFXADDR_SET(cs2_engine_CRenderService_OnClientOutput, result.Start);
		}
		else
			ErrorBox(MkErrStr(__FILE__, __LINE__));
	}
}

void Addresses_InitSceneSystemDll(AfxAddr sceneSystemDll) {

    /*cs2_SceneSystem_WaitForRenderingToComplete_vtable_idx 
    
       To find the right function search for references to strings:
       - "WaitForRenderingToComplete".
    */
    AFXADDR_SET(cs2_SceneSystem_WaitForRenderingToComplete_vtable_idx, 26);

    /*cs2_SceneSystem_WaitForRenderingToComplete_vtable_idx 
    
       To find the right function search for references to strings:
       - "FrameUpdate"
       - "CSceneSystem::FrameUpdate"
       - "Invalid width/height for ScratchTarget, Size=%i, Width=%i/Height=%i"
    */
    AFXADDR_SET(cs2_SceneSystem_FrameUpdate_vtable_idx, 74);
}

void Addresses_InitClientDll(AfxAddr clientDll) {
	MemRange textRange = MemRange(0, 0);
	{
		ImageSectionsReader imageSectionsReader((HMODULE)clientDll);
		if (!imageSectionsReader.Eof())
		{
			textRange = imageSectionsReader.GetMemRange();
		}
		else ErrorBox(MkErrStr(__FILE__, __LINE__));
	}

	// in the end of g_Original_handlePlayerDeath function (see DeatMsg.cpp)
      /*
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
                  AFXADDR_SET(cs2_deathmsg_lifetime_offset, *(uint8_t*)(result.Start + 4));
                  AFXADDR_SET(cs2_deathmsg_lifetimemod_offset, *(uint8_t*)(result.Start + 34));
		}
		else
			ErrorBox(MkErrStr(__FILE__, __LINE__));
	}

      /*    cs2_client_RenderScopeOverlay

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
		if (!result.IsEmpty()) {
                  AFXADDR_SET(cs2_client_RenderInitScopeOverlay, result.Start);
		}
		else
			ErrorBox(MkErrStr(__FILE__, __LINE__));
      }
}
