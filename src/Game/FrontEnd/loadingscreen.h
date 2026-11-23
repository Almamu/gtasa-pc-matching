// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Renderer/sprite2d.h"

// defined in streaming.cpp (Android's is extern "C"; PC's is ?bLoadingScene@@3_NA)
extern bool bLoadingScene;
// defined in Main.cpp
void Pump_SwapBuffers();

class CLoadingScreen
{
    static volatile bool m_bActive;
    static volatile bool m_bWantToPause;
    static volatile bool m_bPaused;
    static volatile bool m_bForceShutdown;
    static CSprite2d m_aSplashes[7];
    static int32 m_currDisplayedSplash;
    static bool m_bFading;
    static bool m_bLegalScreen;
    static bool m_bFadeInNextSplashFromBlack;
    static bool m_bFadeOutCurrSplashToBlack;
    static uint8 m_FadeAlpha;
    static float m_StartFadeTime;
    static float m_ClockTimeOnPause;
    static float m_PauseTime;
    static float m_PercentLoaded;
    static float m_TimeStartedLoading;
    static float m_TimeBarAppeared;
    static char m_LoadingGxtMsg1[80];
    static char m_LoadingGxtMsg2[80];
    static char m_PopUpMessage[16];
    static volatile bool m_bSignalDelete;
    static bool m_bReadyToDelete;
    static int m_numChunksLoaded;
    // Android's header has m_nChunksToLoad, IsPaused, Paused, Pump and SetChunksToLoad (and bLoadingScene and
    // Pump_SwapBuffers ahead of the class), here as part of the count paid when the precompiled header came to be made
    // through #pragma hdrstop (tpl and hdr, #3750): its CPool instances' 18 symbols left the end of the .pch, and
    // these 14 and weather.h's 4 give them back to every unit. They come after sprite2d.h, whose
    // TempBufferRenderIndexList is StencilShadows.cpp's 710d50's key and may move by 7 at most
    static int m_nChunksToLoad;
    static int m_chunkBarAppeared;
    static float m_timeSinceLastScreen;
public:
    static bool IsActive() { return m_bActive; }
    static bool IsPaused();
    static void LoadSplashes(bool8 use_splash_id, uint8 id);
    static void Init(bool bLegalScreen, bool dont_reload);
    static void Shutdown(bool bForce);
    static bool Paused();
    static void Pause();
    static void Continue();
    static void SetLoadingBarMsg(const char *pMsg, const char *pMsg2);
    static void DisplayMessage(const char *pMsg);
    static void DisplayNextSplash();
    static void RenderSplash();
    static void NewChunkLoaded();
    // the DWARF's loadingscreen.h has it here, Android's header has the body
    static void Pump()
    {
        if (m_bActive)
            DisplayPCScreen();
        else if (bLoadingScene)
            Pump_SwapBuffers();
    }
    static void SetChunksToLoad(int num, bool AddTo);
    static void DoPCTitleFadeIn();
    static void DoPCTitleFadeOut();
    // PC's takes one argument: every caller pushes one, and the body has no other
    static void DoPCScreenChange(Bool bLastOne);
    static void Update();
private:
    static void DisplayPCScreen();
    static void RenderLoadingBar();
    static void StartFading();
    static float GetClockTime(bool bRealTime);
};
