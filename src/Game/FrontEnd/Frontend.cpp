#include "Frontend.h"
#include "Menus.h"
#include "../Audio/AEAudioUtility.h"
#include "../Audio/AudioEngine.h"
#include "../Core/Camera.h"
#include "../Core/FileMgr.h"
#include "../Core/Game.h"
#include "../Core/Pad.h"
#include "../Core/Timer.h"
#include "../Renderer/Streaming.h"
#include "../Renderer/font.h"
#include "../Renderer/sprite2d.h"
#include "../RwStuff/TxdStore.h"
#include "../RwStuff/handy.h"
#include "../SaveLoad/pcsave.h"
#include "../skeleton/skeleton.h"
#include <string.h>

// defined in Game.cpp (PC only: no names)
void sub_7305e0(int32);
void sub_730740(int32);

// the sprites' texture and mask names (0x8cdf28)
extern char *FrontEndFilenames[SPRITEI_MAX_NUM][2];

void CMenuManager::LoadAllTextures()
{
    int32 FrontEndTxdId;

    if (TexturesLoaded)
        return;

    CTimer::Stop();
    CStreaming::MakeSpaceFor(0x21000);
    CStreaming::ImGonnaUseStreamingMemory();
    CGame::TidyUpMemory(false, true);
    CTxdStore::PushCurrentTxd();
    FrontEndTxdId = CTxdStore::FindTxdSlot("frontend1");
    if (FrontEndTxdId == -1)
        FrontEndTxdId = CTxdStore::AddTxdSlot("frontend1");
    CTxdStore::LoadTxd(FrontEndTxdId, "MODELS\\FRONTEN1.TXD");
    CTxdStore::AddRef(FrontEndTxdId);
    CTxdStore::SetCurrentTxd(FrontEndTxdId);
    for (int32 Counter = SPRITEI_MENU_ARROW; Counter < SPRITEI_MENU_BACKGROUND2; Counter++)
    {
        FrontEndSprites[Counter].SetTexture(FrontEndFilenames[Counter][0], FrontEndFilenames[Counter][1]);
        FrontEndSprites[Counter].SetAddressing(rwTEXTUREADDRESSCLAMP);
    }
    CTxdStore::PopCurrentTxd();
    CStreaming::IHaveUsedStreamingMemory();

    CStreaming::MakeSpaceFor(0x3000);
    CStreaming::ImGonnaUseStreamingMemory();
    CGame::TidyUpMemory(false, true);
    CTxdStore::PushCurrentTxd();
    FrontEndTxdId = CTxdStore::FindTxdSlot("frontend_pc");
    if (FrontEndTxdId == -1)
        FrontEndTxdId = CTxdStore::AddTxdSlot("frontend_pc");
    CTxdStore::LoadTxd(FrontEndTxdId, "MODELS/FRONTEN_pc.TXD");
    CTxdStore::AddRef(FrontEndTxdId);
    CTxdStore::SetCurrentTxd(FrontEndTxdId);
    for (int32 Counter = SPRITEI_MOUSE_POINTER; Counter < SPRITEI_MAX_NUM; Counter++)
    {
        FrontEndSprites[Counter].SetTexture(FrontEndFilenames[Counter][0], FrontEndFilenames[Counter][1]);
        FrontEndSprites[Counter].SetAddressing(rwTEXTUREADDRESSCLAMP);
    }
    CTxdStore::PopCurrentTxd();
    CStreaming::IHaveUsedStreamingMemory();

    CStreaming::MakeSpaceFor(0x4c000);
    CStreaming::ImGonnaUseStreamingMemory();
    CTxdStore::PushCurrentTxd();
    FrontEndTxdId = CTxdStore::FindTxdSlot("frontend2");
    if (FrontEndTxdId == -1)
        FrontEndTxdId = CTxdStore::AddTxdSlot("frontend2");
    CTxdStore::LoadTxd(FrontEndTxdId, "MODELS\\FRONTEN2.TXD");
    CTxdStore::AddRef(FrontEndTxdId);
    CTxdStore::SetCurrentTxd(FrontEndTxdId);
    for (int32 Counter = SPRITEI_MENU_BACKGROUND2; Counter < SPRITEI_MENU_BACKGROUND8_A; Counter++)
    {
        FrontEndSprites[Counter].SetTexture(FrontEndFilenames[Counter][0], FrontEndFilenames[Counter][1]);
        FrontEndSprites[Counter].SetAddressing(rwTEXTUREADDRESSCLAMP);
    }
    CTxdStore::PopCurrentTxd();
    CStreaming::IHaveUsedStreamingMemory();

    TexturesLoaded = true;
    CTimer::Update();
}

void CMenuManager::SwapTexturesRound(bool8 loadMap)
{
    static bool8 TexturesSwapped;
    if (TexturesSwapped == loadMap)
        return;
    TexturesSwapped = loadMap;

    int32 FrontEndTxdId;

    if (!loadMap && CTxdStore::FindTxdSlot("frontend3"))
    {
        FrontEndTxdId = CTxdStore::FindTxdSlot("frontend3");
        for (int32 Counter = SPRITEI_MENU_BACKGROUND8_A; Counter < SPRITEI_MOUSE_POINTER; Counter++)
            FrontEndSprites[Counter].Delete();
        CTxdStore::RemoveTxd(FrontEndTxdId);

        CStreaming::MakeSpaceFor(0x4c000);
        CStreaming::ImGonnaUseStreamingMemory();
        CTxdStore::PushCurrentTxd();
        FrontEndTxdId = CTxdStore::FindTxdSlot("frontend2");
        if (FrontEndTxdId == -1)
            FrontEndTxdId = CTxdStore::AddTxdSlot("frontend2");
        CTxdStore::LoadTxd(FrontEndTxdId, "MODELS/FRONTEN2.TXD");
        CTxdStore::AddRef(FrontEndTxdId);
        CTxdStore::SetCurrentTxd(FrontEndTxdId);
        for (int32 Counter = SPRITEI_MENU_BACKGROUND2; Counter < SPRITEI_MENU_BACKGROUND8_A; Counter++)
        {
            FrontEndSprites[Counter].SetTexture(FrontEndFilenames[Counter][0], FrontEndFilenames[Counter][1]);
            FrontEndSprites[Counter].SetAddressing(rwTEXTUREADDRESSCLAMP);
        }
    }
    else
    {
        FrontEndTxdId = CTxdStore::FindTxdSlot("frontend2");
        for (int32 Counter = SPRITEI_MENU_BACKGROUND2; Counter < SPRITEI_MENU_BACKGROUND8_A; Counter++)
            FrontEndSprites[Counter].Delete();
        CTxdStore::RemoveTxd(FrontEndTxdId);

        CStreaming::MakeSpaceFor(0x6800);
        CStreaming::ImGonnaUseStreamingMemory();
        CTxdStore::PushCurrentTxd();
        FrontEndTxdId = CTxdStore::FindTxdSlot("frontend3");
        if (FrontEndTxdId == -1)
            FrontEndTxdId = CTxdStore::AddTxdSlot("frontend3");
        CTxdStore::LoadTxd(FrontEndTxdId, "MODELS/FRONTEN3.TXD");
        CTxdStore::AddRef(FrontEndTxdId);
        CTxdStore::SetCurrentTxd(FrontEndTxdId);
        for (int32 Counter = SPRITEI_MENU_BACKGROUND8_A; Counter < SPRITEI_MOUSE_POINTER; Counter++)
        {
            FrontEndSprites[Counter].SetTexture(FrontEndFilenames[Counter][0], FrontEndFilenames[Counter][1]);
            FrontEndSprites[Counter].SetAddressing(rwTEXTUREADDRESSCLAMP);
        }
    }
    CTxdStore::PopCurrentTxd();
    CStreaming::IHaveUsedStreamingMemory();
}

float CMenuManager::StretchX(float x)
{
    if (RsGlobal.screenWidth == 640)
        return x;
    else
        return RsGlobal.screenWidth * x / 640.0f;
}

float CMenuManager::StretchY(float y)
{
    if (RsGlobal.screenHeight == 448)
        return y;
    else
        return RsGlobal.screenHeight * y / 448.0f;
}

bool8 CMenuManager::CheckFrontEndUpInput()
{
    return CPad::GetPad(CurrentPadInUse)->GetUpArrowJustDown() || CPad::GetPad(CurrentPadInUse)->GetAnaloguePadUp() ||
           CPad::GetPad(CurrentPadInUse)->DPadUpJustDown();
}

bool8 CMenuManager::CheckFrontEndDownInput()
{
    return CPad::GetPad(CurrentPadInUse)->GetDownArrowJustDown() ||
           CPad::GetPad(CurrentPadInUse)->GetAnaloguePadDown() || CPad::GetPad(CurrentPadInUse)->DPadDownJustDown();
}

bool8 CMenuManager::CheckFrontEndLeftInput()
{
    return CPad::GetPad(CurrentPadInUse)->GetLeftArrowJustDown() ||
           CPad::GetPad(CurrentPadInUse)->GetAnaloguePadLeft() || CPad::GetPad(CurrentPadInUse)->DPadLeftJustDown();
}

bool8 CMenuManager::CheckFrontEndRightInput()
{
    return CPad::GetPad(CurrentPadInUse)->GetRightArrowJustDown() ||
           CPad::GetPad(CurrentPadInUse)->GetAnaloguePadRight() || CPad::GetPad(CurrentPadInUse)->DPadRightJustDown();
}

void CMenuManager::ScrollRadioStations(Int8 direction)
{
    if (m_PrefsRadioStation && !AudioEngine.IsCutsceneTrackActive())
    {
        m_PrefsRadioStation += direction;
        if (m_PrefsRadioStation <= 0)
            m_PrefsRadioStation = 13;
        if (m_PrefsRadioStation >= 14)
            m_PrefsRadioStation = 1;
        AudioEngine.RetuneRadio(m_PrefsRadioStation);
        SaveSettings();
    }
}

void CMenuManager::SetFrontEndRenderStates()
{
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, (void *)FALSE);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, (void *)rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, (void *)rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, (void *)TRUE);
    RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, (void *)rwFILTERLINEAR);
    RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, (void *)rwTEXTUREADDRESSCLAMP);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, NULL);
}

bool8 CMenuManager::HasLanguageChanged()
{
    if (m_previousLanguage != m_PrefsLanguage)
    {
        m_previousLanguage = m_PrefsLanguage;
        return true;
    }
    return false;
}

uint8 CMenuManager::GetNumberOfMenuOptions()
{
    static int32 oldCurrentScreen = -99;
    static uint8 num_options = 0;

    if (CurrentScreen != SCR_MAP && CurrentScreen != SCR_BRIEF)
    {
        if (oldCurrentScreen != CurrentScreen)
        {
            num_options = 0;
            for (uint8 c = 0; c < 12; c++)
            {
                if (aScreens[CurrentScreen].m_aEntries[c].m_nAction == MENUOPT_NONE)
                    break;
                if (aScreens[CurrentScreen].m_aEntries[c].m_nAction != MENU_SUBTITLE &&
                    aScreens[CurrentScreen].m_aEntries[c].m_nAction != MENUOPT_SKIP)
                    num_options++;
            }
            oldCurrentScreen = CurrentScreen;
        }
        return num_options;
    }
    return 2;
}

void CMenuManager::JumpToGenericMessageScreen(int8 NewScreen, const char *HeadingText, const char *ErrorText)
{
    SwitchToNewScreen(NewScreen);
    // the message's OK entry goes back to where the load or save started
    switch (NewScreen)
    {
    case SCR_LOAD_INFO:
        aScreens[CurrentScreen].m_aEntries[1].m_nTargetMenu = SCR_GAME;
        break;
    case SCR_SAVE_INFO:
        aScreens[CurrentScreen].m_aEntries[1].m_nTargetMenu = SCR_SAVEGAMELIST;
        break;
    }
    strncpy(aScreens[CurrentScreen].m_szTitle, HeadingText, 8);
    strncpy(aScreens[CurrentScreen].m_aEntries[0].m_szName, ErrorText, 8);
}

CMenuManager::~CMenuManager()
{
    UnloadTextures();
}

void CMenuManager::Process()
{
    if (m_field5c)
    {
        ProcessStreaming(m_field5b);
        UserInput();
        ProcessFileActions();
        sub_730740(1);
        sub_7305e0(1);
    }
    SwitchMenuOnAndOff();
}

void CMenuManager::DrawFrontEnd()
{
    if (m_field32)
        return;

    CFont::SetAlphaFade(255.0f);
    CSprite2d::InitPerFrame();
    CFont::InitPerFrame();
    DefinedState2d();
    SetFrontEndRenderStates();
    MenuIsAbleToQuit = true;
    if (AudioEngine.IsRadioRetuneInProgress())
        MenuIsAbleToQuit = false;
    if (CurrentScreen == SCR_MAIN)
        CurrentScreen = m_MainMenu ? SCR_MAINMENU : SCR_PAUSEMENU;
    if (CurrentOption == 0 && aScreens[CurrentScreen].m_aEntries[0].m_nAction == MENU_SUBTITLE)
        CurrentOption = 1;
    DrawBackground();
}
