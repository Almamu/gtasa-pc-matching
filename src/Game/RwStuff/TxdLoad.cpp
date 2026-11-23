#include "../Core/dma.h"
#include "../Core/Directory.h"
#include "../Core/FileMgr.h"
#include "../Core/Pad.h"
#include "../Core/Timer.h"
#include "../Effects/fx.h"
#include "../FrontEnd/loadingscreen.h"
#include "../Maths/Rect.h"
#include "../Renderer/color.h"
#include "../Renderer/font.h"
#include "../Renderer/sprite2d.h"
#include "../Text/text.h"
#include "../skeleton/skeleton.h"
#include <rwcore.h>
#include <rpanisot.h>
// the original's file works out Camera.h's constants at startup (8556a0, #383)
#include "../Core/Camera.h"

// defined elsewhere in the game (no header of theirs is known)
extern uint32 gGameState;
bool DoRWStuffStartOfFrame(int16 TopRed, int16 TopGreen, int16 TopBlue, int16 BottomRed, int16 BottomGreen,
                           int16 BottomBlue, int16 alpha);
// PC's takes nothing (0x53d840 reads no argument, and ConvertingTexturesScreen pushes none), where Android's takes a bool
void DoRWStuffEndOfFrame();
void LoadingScreen(const char *pMsg, const char *pMsg2, const char *pSplashName);
void DefinedState2d();
// PC only (0x746870, the label's name): pumps the window's messages
void MessageLoop();

typedef struct _rwStreamTexDictionary rwStreamTexDictionary;

struct _rwStreamTexDictionary
{
    RwUInt16 numTextures;  // 0x0
    RwUInt16 deviceId;  // 0x2
};

// Android's, defined the other way round: the original's .bss (c87fe8-c88000) has them in Android's order, and the
// precompiled header lays out the last defined first
// labelled anisotropySupported: PC's counterpart of Android's CheckAniso (isAnisotropySupported, 0x746940) sets it from
// the D3D9 caps
bool AnisoAvailable;
int32 rasNumLoaded;
float rasLoadTime;
int32 texNumLoaded;
float texLoadTime;

static int32 numberTextures = -1;
static int32 streamPosition;

RwTexture *destroyTexture(RwTexture *pTexture, void *data)
{
    RwTextureDestroy(pTexture);

    return NULL;
}

RwTexture *RwTextureGtaStreamRead(RwStream *stream)
{
    RwUInt32 size, version;
    RwTexture *pTexture;

    if (!RwStreamFindChunk(stream, rwID_TEXTURENATIVE, &size, &version))
    {
        return NULL;
    }

    float t = CTimer::GetCurrentTimeInCycles() / (float)CTimer::GetCyclesPerMillisecond();

    if (!RWSRCGLOBAL(stdFunc[rwSTANDARDNATIVETEXTUREREAD])(stream, &pTexture, size))
    {
        return NULL;
    }

    if (gGameState == 8)
    {
        t = CTimer::GetCurrentTimeInCycles() / (float)CTimer::GetCyclesPerMillisecond() - t;
        texLoadTime = (texLoadTime * texNumLoaded + t) / (texNumLoaded + 1);
        texNumLoaded++;
    }

    // PC's returns early here, where Android's wraps the filter mode in if (pTexture), and sets the anisotropy too
    if (!pTexture)
    {
        return NULL;
    }

    uint32 texFilterMode = RwTextureGetFilterMode(pTexture);

    if (texFilterMode == rwFILTERNEAREST)
    {
        RwTextureSetFilterMode(pTexture, rwFILTERLINEAR);
    }
    else if (texFilterMode == rwFILTERMIPNEAREST)
    {
        RwTextureSetFilterMode(pTexture, rwFILTERMIPLINEAR);
    }

    if (AnisoAvailable)
    {
        if (RpAnisotTextureGetMaxAnisotropy(pTexture) >= 1 && g_fx.GetFxQuality() >= FX_QUALITY_HIGH)
        {
            RpAnisotTextureSetMaxAnisotropy(pTexture, RpAnisotGetMaxSupportedMaxAnisotropy());
        }
    }

    return pTexture;
}

RwTexDictionary *RwTexDictionaryGtaStreamRead(RwStream *pStream)
{
    RwUInt32 size, version;
    rwStreamTexDictionary binTexDict;
    RwTexDictionary *texDict;
    RwTexture *pTexture;

    if (!RwStreamFindChunk(pStream, rwID_STRUCT, &size, &version))
    {
        return NULL;
    }

    if (RwStreamRead(pStream, &binTexDict, size) != size)
    {
        return NULL;
    }

    texDict = RwTexDictionaryCreate();
    if (!texDict)
    {
        return NULL;
    }

    while (binTexDict.numTextures--)
    {
        pTexture = RwTextureGtaStreamRead(pStream);

        if (!pTexture)
        {
            RwTexDictionaryForAllTextures(texDict, destroyTexture, NULL);
            RwTexDictionaryDestroy(texDict);
            return NULL;
        }

        RwTexDictionaryAddTexture(texDict, pTexture);
    }

    return texDict;
}

RwTexDictionary *RwTexDictionaryGtaStreamRead1(RwStream *pStream)
{
    RwUInt32 size, version;
    rwStreamTexDictionary binTexDict;
    RwTexDictionary *texDict;
    RwTexture *pTexture;

    numberTextures = 0;

    if (!RwStreamFindChunk(pStream, rwID_STRUCT, &size, &version))
    {
        return NULL;
    }

    if (RwStreamRead(pStream, &binTexDict, size) != size)
    {
        return NULL;
    }

    texDict = RwTexDictionaryCreate();
    if (!texDict)
    {
        return NULL;
    }

    numberTextures = binTexDict.numTextures / 2;

    while (binTexDict.numTextures > numberTextures)
    {
        pTexture = RwTextureGtaStreamRead(pStream);

        if (!pTexture)
        {
            RwTexDictionaryForAllTextures(texDict, destroyTexture, NULL);
            RwTexDictionaryDestroy(texDict);
            return NULL;
        }

        RwTexDictionaryAddTexture(texDict, pTexture);
        binTexDict.numTextures--;
    }

    numberTextures = binTexDict.numTextures;
    streamPosition = pStream->Type.memory.position;

    return texDict;
}

RwTexDictionary *RwTexDictionaryGtaStreamRead2(RwStream *pStream, RwTexDictionary *texDict)
{
    RwStreamSkip(pStream, streamPosition - pStream->Type.memory.position);

    while (numberTextures--)
    {
        RwTexture *pTexture = RwTextureGtaStreamRead(pStream);

        if (!pTexture)
        {
            RwTexDictionaryForAllTextures(texDict, destroyTexture, NULL);
            RwTexDictionaryDestroy(texDict);
            return NULL;
        }

        RwTexDictionaryAddTexture(texDict, pTexture);
    }

    return texDict;
}

// PC's reads with CFileMgr::Read, where Android's uses ReadEndian
void ReadVideoCardCapsFile(uint32 &regRasterType32, uint32 &regRasterType24, uint32 &regRasterType16,
                           uint32 &regRasterType8)
{
    regRasterType32 = -1;
    regRasterType24 = -1;
    regRasterType16 = -1;
    regRasterType8 = -1;

    int32 fid = CFileMgr::OpenFile("DATA\\CAPS.DAT", "rb");
    if (fid)
    {
        CFileMgr::Read(fid, (char *)&regRasterType32, 4);
        CFileMgr::Read(fid, (char *)&regRasterType24, 4);
        CFileMgr::Read(fid, (char *)&regRasterType16, 4);
        CFileMgr::Read(fid, (char *)&regRasterType8, 4);
        CFileMgr::CloseFile(fid);
    }
}

bool CanVideoCardDoDXT()
{
    return true;
}

bool CheckVideoCardCaps()
{
    return true;
}

void WriteVideoCardCapsFile()
{
}

// PC's calls MessageLoop first, and its scales multiply by the screen size over 640 or 448 (Android's divide first and
// multiply after, which cl folds into one constant)
void ConvertingTexturesScreen(uint32 num, uint32 total, const char *pMsg)
{
    float y = 80.0f;  // unused: libGTASA's DWARF (439, its location list holds 80.0f)

    MessageLoop();

    if (DoRWStuffStartOfFrame(0, 0, 0, 0, 0, 0, 255))
    {
        CFont::InitPerFrame();
        DefinedState2d();

        CLoadingScreen::RenderSplash();

        CSprite2d::DrawRect(CRect(200.0f * (RsGlobal.screenWidth / 640.0f), 240.0f * (RsGlobal.screenHeight / 448.0f),
                                  440.0f * (RsGlobal.screenWidth / 640.0f), 248.0f * (RsGlobal.screenHeight / 448.0f)),
                            CRGBA(64, 64, 64, 255));

        float barSize = (float)num / (float)total;

        CSprite2d::DrawRect(CRect(200.0f * (RsGlobal.screenWidth / 640.0f), 240.0f * (RsGlobal.screenHeight / 448.0f),
                                  (200.0f + barSize * 240.0f) * (RsGlobal.screenWidth / 640.0f),
                                  248.0f * (RsGlobal.screenHeight / 448.0f)),
                            CRGBA(255, 217, 106, 255));
        CSprite2d::DrawRect(CRect(120.0f * (RsGlobal.screenWidth / 640.0f), 150.0f * (RsGlobal.screenHeight / 448.0f),
                                  RsGlobal.screenWidth - 120.0f * (RsGlobal.screenWidth / 640.0f),
                                  RsGlobal.screenHeight - 220.0f * (RsGlobal.screenHeight / 448.0f)),
                            CRGBA(50, 50, 50, 210));

        CFont::SetBackground(false, false);
        CFont::SetProportional(true);
        CFont::SetScale(0.45 * (RsGlobal.screenWidth / 640.0f), 0.7 * (RsGlobal.screenHeight / 448.0f));
        CFont::SetWrapx(RsGlobal.screenWidth - 170.0f * (RsGlobal.screenWidth / 640.0f));
        CFont::SetOrientation(FO_LEFT);
        CFont::SetColor(CRGBA(255, 217, 106, 255));
        CFont::SetFontStyle(FO_FONT_STYLE_STANDARD);

        CFont::PrintString(170.0f * (RsGlobal.screenWidth / 640.0f), 160.0f * (RsGlobal.screenHeight / 448.0f),
                           TheText.Get(pMsg));

        RenderFontBuffer();
        DoRWStuffEndOfFrame();
    }
}

void DealWithTxdWriteError(uint32 num, uint32 total, const char *pError)
{
    while (!RsGlobal.quit)
    {
        ConvertingTexturesScreen(num, total, pError);
        CPad::UpdatePads();

        if (CPad::GetPad(0)->GetEscapeJustDown())
            break;
    }

    RsGlobal.quit = FALSE;
    LoadingScreen(NULL, NULL, NULL);
    RsGlobal.quit = TRUE;
}

bool CreateTxdImageForVideoCard()
{
    char filename[64];
    int32 i;
    // PC's also allocates 0x800 bytes and drops them, as it drops the directory: keeping them in Android's unused pZero
    // is a guess
    char *pZero = new char[0x800];
    CDirectory *pDirectory = new CDirectory(5000);
    CDirectory::DirectoryInfo dirInfo;

    return true;
}
