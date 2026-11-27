// Partial: declarations are added as decompiled units need them.
#pragma once

#include "../Core/dma.h"
#include "../Renderer/sprite2d.h"

// defined in streaming.cpp: Android's declaration (loadingscreen.h:8), without its extern "C" as PC's symbol is C++'s
// (?bLoadingScene@@3_NA); a count payment for the audio headers' move out of the precompiled header (#3751, aeh)
extern bool bLoadingScene;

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
    static int m_chunkBarAppeared;
    static float m_timeSinceLastScreen;
public:
    static bool IsActive() { return m_bActive; }
    static void LoadSplashes(bool8 use_splash_id, uint8 id);
    static void Init(bool bLegalScreen, bool dont_reload);
    static void Shutdown(bool bForce);
    static void Pause();
    static void Continue();
    static void SetLoadingBarMsg(const char *pMsg, const char *pMsg2);
    static void DisplayMessage(const char *pMsg);
    static void DisplayNextSplash();
    static void RenderSplash();
    static void NewChunkLoaded();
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
