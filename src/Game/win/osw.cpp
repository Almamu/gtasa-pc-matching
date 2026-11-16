#include <windows.h>
#include <prerelease/ddraw.h>
#include <prerelease/dsound.h>
#include <prerelease/control.h>
#include <prerelease/evcode.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <rwcore.h>
#include <rwplcore.h>
#include <stdio.h>

#include "osw.h"
#include "win.h"
#include "../skeleton/skeleton.h"
#include "../skeleton/platform.h"
#include "../Core/controllerconfig.h"
#include "../Core/Pad.h"
#include "../FrontEnd/Frontend.h"
#include "../FrontEnd/loadingscreen.h"
#include "../RwStuff/MemoryMgr.h"
#include "../RwStuff/setup.h"
#include "../SaveLoad/pcsave.h"
#include "../Text/text.h"
#include "../Core/FileMgr.h"
#include "../Core/Game.h"
#include "../Control/cheat.h"
#include "../Audio/AudioEngine.h"
#include "../Audio/AEAudioHardware.h"
#include "../Animation/CutsceneMgr.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (855f00-855fa0, #383)
#include "../Core/Camera.h"

extern "C" RwBool RwD3D9DeviceSupportsDXTTexture();
extern "C" void *RwD3D9GetCurrentD3DDevice();
extern "C" RwBool RwD3D9ChangeVideoMode(RwInt32 modeIndex);

class CPostEffects
{
public:
    static void SetupBackBufferVertex();
};

extern RwMemoryFunctions memFuncs;

void psWindowSetText(const RwChar *text)
{
    SetWindowTextA((HWND)PSGLOBAL(m_field0), text);
}

void psErrorMessage(const RwChar *message)
{
    MessageBoxA(NULL, message, RsGlobal.appName, MB_ICONERROR | MB_TASKMODAL | MB_TOPMOST);
}

void psWarningMessage(const RwChar *message)
{
    MessageBoxA(NULL, message, RsGlobal.appName, MB_ICONWARNING | MB_TASKMODAL | MB_TOPMOST);
}

RwBool psCameraBeginUpdate(RwCamera *pCamera)
{
    if (!RwCameraBeginUpdate(Scene.camera))
    {
        RsEventHandler(rsACTIVATE, (void *)FALSE);

        return FALSE;
    }

    return TRUE;
}

void psCameraShowRaster(RwCamera *camera)
{
    if (FrontEndMenuManager.m_PrefsFrameLimiter || CLoadingScreen::IsActive())
    {
        RwCameraShowRaster(camera, PSGLOBAL(m_field0), rwRASTERFLIPWAITVSYNC);
    }
    else
    {
        RwCameraShowRaster(camera, PSGLOBAL(m_field0), 0);
    }
}

RwUInt32 psTimer()
{
    TIMECAPS caps;
    RwUInt32 time;

    timeGetDevCaps(&caps, sizeof(caps));
    timeBeginPeriod(caps.wPeriodMin);
    time = timeGetTime();
    timeEndPeriod(caps.wPeriodMin);

    return time;
}

void psMouseSetVisibility(RwBool visible)
{
    ShowCursor(visible);
}

void psMouseSetPos(RwV2d *pos)
{
    POINT point;
    POINT lastPos;

    point.x = (LONG)pos->x;
    point.y = (LONG)pos->y;

    ClientToScreen((HWND)PSGLOBAL(m_field0), &point);
    SetCursorPos(point.x, point.y);

    lastPos.x = (LONG)pos->x;
    lastPos.y = (LONG)pos->y;

    PSGLOBAL(lastMousePos).x = (RwReal)lastPos.x;
    PSGLOBAL(lastMousePos).y = (RwReal)lastPos.y;
}

RwChar *psPathnameCreate(const RwChar *srcBuffer)
{
    RwChar *dstBuffer;
    RwChar *charToConvert;

    dstBuffer = (RwChar *)CMemoryMgr::Malloc(rwstrlen(srcBuffer) + 1, 0);

    if (dstBuffer)
    {
        rwstrcpy(dstBuffer, srcBuffer);

        while ((charToConvert = rwstrchr(dstBuffer, '/')))
        {
            *charToConvert = '\\';
        }
    }

    return dstBuffer;
}

void psPathnameDestroy(RwChar *buffer)
{
    if (buffer)
    {
        RwFree(buffer);
    }
}

RwChar psPathGetSeparator()
{
    return '\\';
}

RwMemoryFunctions *psGetMemoryFunctions()
{
    return &memFuncs;
}

RwBool psInstallFileSystem()
{
    return TRUE;
}

RwBool psNativeTextureSupport()
{
    return RwD3D9DeviceSupportsDXTTexture();
}

void psDebugMessageHandler(RwDebugType type, const RwChar *str)
{
    OutputDebugStringA(str);
    OutputDebugStringA("\n");
}

void psTerminate()
{
}

// Not on the include path: as much of the DirectX 9 SDK's d3d9.h as this file uses
struct D3DDISPLAYMODE
{
    UINT Width;
    UINT Height;
    UINT RefreshRate;
    UINT Format;
};

struct IDirect3D9
{
    virtual HRESULT __stdcall QueryInterface(REFIID riid, void **ppvObj) = 0;
    virtual ULONG __stdcall AddRef() = 0;
    virtual ULONG __stdcall Release() = 0;
    virtual HRESULT __stdcall RegisterSoftwareDevice(void *pInitializeFunction) = 0;
    virtual UINT __stdcall GetAdapterCount() = 0;
    virtual HRESULT __stdcall GetAdapterIdentifier(UINT Adapter, DWORD Flags, void *pIdentifier) = 0;
    virtual UINT __stdcall GetAdapterModeCount(UINT Adapter, UINT Format) = 0;
    virtual HRESULT __stdcall EnumAdapterModes(UINT Adapter, UINT Format, UINT Mode, D3DDISPLAYMODE *pMode) = 0;
};

extern "C" IDirect3D9 *__stdcall Direct3DCreate9(UINT SDKVersion);

// Android has these as GsubSysInfo, GnumSubSystems (not a monitor count, in spite of its label) and GcurSel
extern RwSubSystemInfo subsystemInfo[16];
extern RwInt32 monitorCount;
extern RwInt32 uiAdapter;
static RwInt32 GcurSelVM = -1;

extern RwBool ForegroundApp;
extern RwBool videoModeNotSelected;
extern RwBool unk_c92118;
extern RwBool unk_c920ec;
extern "C" char **arrayOfVideomode;
extern RwInt32 unk_8d6248;
extern RwUInt32 unk_c8cf80;

extern uint32 gGameState;

HRESULT ddrawGetAvailableVidMem(LPDWORD total, LPDWORD available)
{
    LPDIRECTDRAW7 ddraw;
    DDSCAPS2 caps;
    HRESULT hr;

    hr = DirectDrawCreateEx(NULL, (void **)&ddraw, IID_IDirectDraw7, NULL);

    if (FAILED(hr))
    {
        return hr;
    }

    ZeroMemory(&caps, sizeof(caps));
    caps.dwCaps = DDSCAPS_VIDEOMEMORY;
    hr = ddraw->GetAvailableVidMem(&caps, total, available);
    ddraw->Release();

    return hr;
}

DWORD GetDirectXVersion()
{
    HINSTANCE ddrawDll;
    HINSTANCE d3d8Dll;
    HINSTANCE dpnhpastDll;
    HINSTANCE d3d9Dll;
    typedef HRESULT(WINAPI * DirectDrawCreateExFunc)(GUID *, void **, REFIID, IUnknown *);
    DirectDrawCreateExFunc create;
    LPDIRECTDRAW7 ddraw;

    ddrawDll = LoadLibraryA("DDRAW.DLL");

    if (!ddrawDll)
    {
        OutputDebugStringA("Please check you have installed Direct X 9 correctly : Couldn't LoadLibrary DDraw\r\n");
        return 0;
    }

    create = (DirectDrawCreateExFunc)GetProcAddress(ddrawDll, "DirectDrawCreateEx");

    if (!create)
    {
        FreeLibrary(ddrawDll);
        OutputDebugStringA(
            "Please check you have installed Direct X 9 correctly : Couldn't GetProcAddress DirectDrawCreateEx\r\n");
        return 0;
    }

    if (FAILED(create(NULL, (void **)&ddraw, IID_IDirectDraw7, NULL)))
    {
        FreeLibrary(ddrawDll);
        OutputDebugStringA("Please check you have installed Direct X 9 correctly : Couldn't DirectDrawCreateEx\r\n");
        return 0;
    }

    ddraw->Release();

    d3d8Dll = LoadLibraryA("D3D8.DLL");

    if (!d3d8Dll)
    {
        FreeLibrary(ddrawDll);
        OutputDebugStringA("Please check you have installed Direct X 9 correctly : Couldn't LoadLibrary D3D8.DLL\r\n");
        return 0x700;
    }

    dpnhpastDll = LoadLibraryA("dpnhpast.dll");

    if (!dpnhpastDll)
    {
        FreeLibrary(dpnhpastDll);
        FreeLibrary(ddrawDll);
        FreeLibrary(d3d8Dll);
        OutputDebugStringA("Please check you have installed Direct X 9 correctly : Couldn't LoadLibrary dpnhpast.dll\r\n");
        return 0x800;
    }

    d3d9Dll = LoadLibraryA("D3D9.DLL");

    FreeLibrary(dpnhpastDll);
    FreeLibrary(ddrawDll);
    FreeLibrary(d3d8Dll);

    if (!d3d9Dll)
    {
        OutputDebugStringA("Please check you have installed Direct X 9 correctly : Couldn't LoadLibrary D3D9.DLL\r\n");
        return 0x801;
    }

    FreeLibrary(d3d9Dll);

    return 0x900;
}

RwBool checkDirectSound()
{
    LPDIRECTSOUND sound;
    DSCAPS caps;
    RwBool result = TRUE;

    CoInitialize(NULL);

    if (FAILED(DirectSoundCreate(NULL, &sound, NULL)))
    {
        return FALSE;
    }

    caps.dwSize = sizeof(caps);

    if (sound->GetCaps(&caps))
    {
        result = FALSE;
    }

    sound->Release();

    return result;
}

RwBool psAlwaysOnTop(RwBool alwaysOnTop)
{
    RECT winRect;
    HWND hwnd = (HWND)PSGLOBAL(m_field0);

    GetWindowRect(hwnd, &winRect);

    if (alwaysOnTop)
    {
        return (RwBool)SetWindowPos(hwnd, HWND_TOPMOST, winRect.left, winRect.top, winRect.right - winRect.left,
                                    winRect.bottom - winRect.top, 0);
    }

    return (RwBool)SetWindowPos(hwnd, HWND_NOTOPMOST, winRect.left, winRect.top, winRect.right - winRect.left,
                                winRect.bottom - winRect.top, 0);
}

// (steamdr, 2026-11-15) Steam's VC10 copy is 779990 (by hand: the only Steam function close to VC10's code for this
// source, same opening). It's a changed source, so it can't back a form here: Steam's aspect list is 0.75 for
// FULLSCREEN and 0.6, 0.625, 0.5625 for WIDESCREEN, and its format string has capital Xs (16 masked instructions, 190
// bytes off). One hint: Steam tests the flag dword-wide (`test dword ptr [vm.flags], 1`), where VC10 narrows this
// source and `!= 0`, `== rwVIDEOMODEEXCLUSIVE` and an RwBool local alike to `test byte ptr`.
// Not accepted, and not in NONMATCHING as sub_745cc0 and sub_745dc0 need its register argument: the original reads the
// flags with mov ecx / and ecx, 1 / test cl, cl, and its two rwsprintf calls load their arguments in other registers
// Also tried (n4b): the aspect tests as == chains in either order, (RwUInt8) or (RwBool) casts on the flag test: cl
// gives the same code for all of them
// (gp3d, 2026-11-12) Statement-level batch variants (helpers/gp3d: every sink/hoist into arms, break/return, tail-merge
// in/out, `T x; x = e;` splits and joins, case splits, if/else flips, adjacent swaps, statement moves, lone-call brackets,
// 1-8 valued-locals probes), greedy, scored by nd.py: no change in place (33).
// (solo77, 2026-11-14) No other game function in the binary has `and r32, 1` followed by `test r8, r8` on it (one
// in Ped.cpp is a bitfield store), so it's not a form the file's other code shares. In a scratch file, 50 more forms
// all give `test al, 1`: a mask in a local, a 1-bit signed or enum field, `!!`, `== true`, `(u8)x == 1`, a `volatile`
// read, a struct copy, an aggregate (struct or array) local for the flag, if/else assigning a flag, an inline with an
// if and two returns, `% 256`, `^ 0`, `| 0`. The dword load and `and` come only with a second use of the int (`u8 b =
// x; ... Out(x)`, `b && x == 1`, `b && ... && x`, `(u8)(x ? x : 0)`), and each leaves a test or store this function
// doesn't have.
// (solo19, 2026-11-14) In a scratch file cl 13 gives the original's dword load and `and` only when the masked value is
// also used as an int (`int f = vm.flags & 1; bool b = f; ... out(f);`), and narrows to `test al, 1` for every
// single-use form (bitfields, inlines taking int or bool, switches on it, `% 2` gives `and ecx, 80000001h`); in the
// function, an int or RwBool local with a bool or RwUInt8 conversion, and a flags local, give the same 222 bytes.
// (ch2, 2026-11-13) The flag test is all that's left (the rwsprintf registers follow from ecx being taken by it). cl
// folds every form of it to `test al, 1`: `== rwVIDEOMODEEXCLUSIVE`, `== TRUE`, a bool, RwUInt8 or RwBool local for it
// (cast or not), a union's byte, `? true : false`, an inline taking the flags or the mode and returning bool or RwUInt8,
// an inline taking a bool or RwUInt8, a one-bit `unsigned` field read through a cast (alone, into a bool, by value into
// an inline as 747130 takes its argument), the test last in the && chain, and a `continue` of its own.
// (turn, 2026-11-15) Scratch-register scan (#2578's lever): 22 of the 26 instructions that differ in a sequence diff are
// eax/ecx/edx renamed, one turn (the original's ecx, edx, eax where this has eax, ecx, edx) from the flag test to the
// end: the rwsprintf loads, RwEngineInstance, the text's lea and SendMessageA's. Everything from the loop's top to the
// flag test is the same, the last scratch register both take being the `lea eax, [esp+10h]` for
// RwEngineGetVideoModeInfo, so no integer move is missing ahead of the turn: it's the flag test itself, a dword in the
// next register (ecx) in the original and a byte in al here.
// LoadAnimFile (4d47f0) turns the same way: after the `lea eax` for iFlags' RwStreamRead, `iFlags & 1` is the same
// byte load and `and` in both, in cl in the original and al there, and its scratch registers are one turn off from there.
// (near2, 2026-11-16) What fuses the mask into `test al, 1` isn't C2's narrowing pass: with narrow_bits_pass patched
// out (107356db) `(RwUInt8)(vm.flags & 1)` and a one-use local are still `test al, 1`, on a dword load. The fusion
// happens once the masked value is forwarded into the test's own tree, so the original's `and` was a separate def
// when the test was built. Every separate def found is one of two things. A local read twice (or an inline's return
// with a dead early return, `if (bDebug) return 0; return vm.flags & 1;` tested as `(RwUInt8)`, or `n & mask` with
// a constant mask local) is a colour node: prio 64, coloured first with every score 0, so class order gives eax and
// its load is coalesced into it (no turn; 102). A local whose int read is forwarded late (asm14's in-place def, 2
// masked) is no node, so its `and` is the original's round-robin ecx, but its home store stays, as dead-store
// elimination ran before the forward, and the int test merges into the `and`'s flags. A byte read is never forwarded
// late. Exact requirement: the `and` must be a scratch temporary in ecx (the turn after the `lea eax`) that a byte
// test reads, forwarded into the test only after the fusion and with no home: no source form found gives that.
// (asm13, 2026-11-16) A select on the mask itself, folded late (`(RwUInt8)(vm.flags & (bDebug ? 0 : 1))`, `? vm.depth
// :`, `? i :`, as a bool or plain, or the select on flags), is 222 bytes: narrowed as before. With asm10's dead block,
// readers that keep a byte (`(RwUInt8)nExclusive != 0`, an inline returning RwUInt8, `& 0xff`, `(bool)(RwUInt8)`) are the
// coloured eax form (102), and `nExclusive == 1` or `== rwVIDEOMODEEXCLUSIVE` asm10's stored form (221).
// (asm14, 2026-11-16) #2742's in-place def (`nExclusive = vm.flags; nExclusive &= 1;`) with the dead reader after the
// test, in the arm: the same 2 masked (the home store); with no reader, 18. A second `vm.flags & 1` under the flag in
// the same && chain (`|| (bDebug && ...)`, `&& (!bDebug || ...)`, last in the chain) or in the arm narrows to `test al,
// 1` (18).
// (asm12, 2026-11-16) More readers for #2626's reading, none exact. The store isn't the dead block's read: a dead block
// between `RwInt32 nExclusive = vm.flags & rwVIDEOMODEEXCLUSIVE;` and the test that doesn't read it (`if (bDebug)
// numModes = 0;`), or a dead second def there (`if (bDebug) nExclusive = 0;`, 5d8980's lever), gives the same `mov
// [esp+8], ecx` with nExclusive tested as an int (221 bytes), and the same coloured eax with `(RwUInt8)nExclusive`,
// `(RwUInt8)(nExclusive & 0xff)`, `| 0` or `>> 0` (102). In the colour log the int-tested local is no node at all, only
// a frame var whose one ref is that store: after the fold its read is forwarded to the `and`, and the store stays as
// dead-store elimination ran first; a byte read isn't forwarded and keeps it a node (weight 16, eax). A ternary on a
// late-folded flag in the test (`(RwUInt8)(bDebug ? 0 : (vm.flags & 1))`, `(bool)(...)`, `bDebug ? vm.depth : ...`)
// is coloured into eax too (102). Folded before the narrowing, so `test al, 1` (222): a dead assignment inside the
// test (`(RwUInt8)(nExclusive = vm.flags & 1)`), `+ bDebug * (vm.flags & 1)`, `(f & 1) & (f & 1)` and `|`, unsigned
// `% 2`, and an if/else storing TRUE/FALSE (or true/false) into an RwBool, bool or RwUInt8 local, with or without a
// dead block before the test (threaded).
// (asm10, 2026-11-16) A dead flag block gives the dword load and `and`: `RwInt32 nExclusive = vm.flags &
// rwVIDEOMODEEXCLUSIVE;`, then `{ bool bDebug = false; if (bDebug) numModes = nExclusive; }` and `(bool)nExclusive` (or
// nExclusive) in the test loads it into ecx, and every scratch register after it is the original's (18 -> 2 masked, 4
// instructions). What's left: the dead block's memory home, `mov [esp+8], ecx` into aspect's slot, where the original
// has `test cl, cl`, and `add esp, 8` after the `and`. With `(RwUInt8)nExclusive` tested there's no store and it's
// `and eax, 1; test al, al`, but nExclusive is then coloured (eax, prio 64, every eax/ecx/edx free) and the rest is a
// turn off (18 masked); RwInt8, RwChar, RwBool and bool casts of it do the same. A second live test of nExclusive later
// in the && chain gives the same store with no dead block (nExclusive left in memory). A dead read of the expression
// itself, a dead `aspect = (float)nExclusive`, and unused live copies into aspect, text[0] or a local leave 18. So the
// original's mask is a temporary (a round-robin pick, ecx) whose second use outlives the narrowing pass but leaves no
// home: not found.
// (asm5, 2026-11-15) KeepIt (#2676) round the masked flag (as a byte, a bool, an RwBool or the int), round vm.flags or
// round &vm: the same code (18 masked).
// (r745, 2026-11-15) Exact requirement, from rothook's pick log and try-func on 26 forms: the original's ecx is a
// round-robin scratch pick (the next one after the `lea eax`), so the masked dword has to be a compiler temp local to the
// flag test's block whose narrowing to a byte (#2636's demanded-bits pass) was blocked, and nothing may be left of what
// blocked it. A local for it never gets there: an int local read through a (RwUInt8) cast and kept alive by anything cl
// folds late (a `bool bDebug = false;` reader before or after the test, `F && F`, `bDebug ? 0 : excl`, an empty `for`)
// gives the exact `mov / and / test al, al` but COLOURED in eax (no turn: everything after stays one off, 102 bytes);
// with a bool conversion (`bool b = excl;` or `(bool)excl`) the local gets a stack home instead, and then the `and` is
// picked in ecx and EVERY scratch register after it is the original's, at the price of a `mov [esp+8], ecx` store
// (and setne for `bool b`). A byte local gets a slot and a stored `and cl, 1`. The same expression in a reader and in
// the test isn't shared (no CSE across the blocks), so it narrows to `test al, 1` again. Nothing backs any of these
// (PC only, no libGTASA rows), and none matches.
// (mB, 2026-11-16) With registers and esp slots masked, the flag test is the ONLY hunk (no immediate or compare
// differs): `mov al, byte [esp+24h]; test al, 1` here, `mov ecx, dword [esp+24h]; and ecx, 1; test cl, cl` there.
// Still narrowed to `test al, 1` (222 bytes): a switch on `(RwUInt8)(vm.flags & 1)` (its temp is narrowed too), a
// VOLATILE dword read of vm.flags (cl 13 narrows even a volatile load), `> 0`, `!!`, `(RwUInt8)vm.flags & (RwUInt8)1`,
// a `RwUInt32 flags = vm.flags;` copy, a condition declaration, `* (RwUInt8)1`, `|` of the byte with itself and `>> 0`.
// `(RwUInt8)(nExcl = <volatile read> & 1)` is the coloured eax form (102). In the whole game's matched code, the only
// other `and r32, imm` read by `test r8, r8` of the same register is CAutomobile::VehicleDamage's `and eax, 3; test
// al, al` (#1689's nRand), where the operand is a CALL RESULT, so there was no load to narrow; here there is one.
static void Resolutions(HWND wnd)
{
    RwInt32 numModes = RwEngineGetNumVideoModes();

    for (RwInt32 i = 0; i < numModes; i++)
    {
        RwVideoMode vm;
        float aspect;
        RwChar text[100];

        RwEngineGetVideoModeInfo(&vm, i);

        if ((vm.flags & rwVIDEOMODEEXCLUSIVE) && vm.width >= 640 && vm.height >= 480)
        {
            aspect = (float)vm.height / vm.width;
            printf("%f\n", aspect);

            if (aspect != 0.75f && aspect != 0.8f)
            {
                if (aspect != 0.6f && aspect != 0.625f)
                {
                    continue;
                }

                rwsprintf(text, "%lu x %lu x %lu %s", vm.width, vm.height, vm.depth, "(WIDESCREEN)");
            }
            else
            {
                rwsprintf(text, "%lu x %lu x %lu %s", vm.width, vm.height, vm.depth, "(FULLSCREEN)");
            }

            RwInt32 index = SendMessageA(wnd, CB_ADDSTRING, 0, (LPARAM)text);

            SendMessageA(wnd, CB_SETITEMDATA, index, i);
        }
    }
}

RwInt32 j__RwEngineGetNumVideoModes()
{
    return RwEngineGetNumVideoModes();
}

RwBool FreeVideoModeList()
{
    RwInt32 numModes = RwEngineGetNumVideoModes();

    if (arrayOfVideomode)
    {
        for (RwInt32 i = 0; i < numModes; i++)
        {
            RwFree(arrayOfVideomode[i]);
        }

        RwFree(arrayOfVideomode);
        arrayOfVideomode = NULL;
    }

    return TRUE;
}

extern "C" char **GetVideoModeStringArray_()
{
    RwVideoMode vm;
    float aspect;

    if (arrayOfVideomode)
    {
        if (unk_8d6248 == RwEngineGetCurrentSubSystem())
        {
            return arrayOfVideomode;
        }

        FreeVideoModeList();
    }

    unk_8d6248 = RwEngineGetCurrentSubSystem();

    RwInt32 numModes = RwEngineGetNumVideoModes();

    arrayOfVideomode = (char **)CMemoryMgr::Calloc(numModes, sizeof(char *), 0);

    for (RwInt32 i = 0; i < numModes; i++)
    {
        RwEngineGetVideoModeInfo(&vm, i);

        if (vm.flags & rwVIDEOMODEEXCLUSIVE)
        {
            aspect = (float)vm.height / vm.width;

            if (vm.width >= 640 && vm.height >= 480 &&
                (aspect == 0.8f || aspect == 0.75f || aspect == 0.6f || aspect == 0.625f) &&
                ((vm.width == 640 && vm.height == 480) ||
                 unk_c8cf80 - vm.depth * vm.width * vm.height / 8 > 0x2d00000))
            {
                char *text = (char *)CMemoryMgr::Calloc(100, 1, 0);

                arrayOfVideomode[i] = text;
                rwsprintf(text, "%lu X %lu X %lu", vm.width, vm.height, vm.depth);
            }
            else
            {
                arrayOfVideomode[i] = NULL;
            }
        }
        else
        {
            arrayOfVideomode[i] = NULL;
        }
    }

    return arrayOfVideomode;
}

extern "C" void CSettings__SetCurrentVideoMode(RwInt32 Mode)
{
    RwD3D9ChangeVideoMode(Mode);
    CPostEffects::SetupBackBufferVertex();
    RsGlobal.screenWidth = RwRasterGetWidth(RwCameraGetRaster(Scene.camera));
    RsGlobal.screenHeight = RwRasterGetHeight(RwCameraGetRaster(Scene.camera));
}

RwUInt8 isCurrentModeFullscreen()
{
    RwVideoMode vm;

    RwEngineGetVideoModeInfo(&vm, GcurSelVM);

    return (vm.flags & rwVIDEOMODEEXCLUSIVE) != 0;
}

static void sub_745cc0(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    HWND hWndDevice = GetDlgItem(hDlg, 1000);
    HWND hWndVM = GetDlgItem(hDlg, 1001);

    for (RwInt32 i = 0; i < monitorCount; i++)
    {
        SendMessageA(hWndDevice, CB_ADDSTRING, 0, (LPARAM)subsystemInfo[i].name);
        SendMessageA(hWndDevice, CB_SETITEMDATA, i, i);
    }

    SendMessageA(hWndDevice, CB_SETCURSEL, uiAdapter, 0);

    Resolutions(hWndVM);

    char **modes = GetVideoModeStringArray_();

    if (GcurSelVM == -1 && FrontEndMenuManager.m_PrefsResolutionDisp < RwEngineGetNumVideoModes() &&
        modes[FrontEndMenuManager.m_PrefsResolutionDisp])
    {
        for (RwInt32 i = 0; i < RwEngineGetNumVideoModes(); i++)
        {
            if (SendMessageA(hWndVM, CB_GETITEMDATA, i, 0) == FrontEndMenuManager.m_PrefsResolutionDisp)
            {
                GcurSelVM = i;
                break;
            }
        }
    }
    else
    {
        GcurSelVM = RwEngineGetCurrentVideoMode();
    }

    SendMessageA(hWndVM, CB_SETCURSEL, GcurSelVM, 0);
    SetFocus(hWndDevice);
}

static void sub_745dc0(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    HWND hWndDevice = GetDlgItem(hDlg, 1000);
    HWND hWndVM = GetDlgItem(hDlg, 1001);
    RwInt32 selection = SendMessageA(hWndDevice, CB_GETCURSEL, 0, 0);

    if (selection != uiAdapter)
    {
        uiAdapter = SendMessageA(hWndDevice, CB_GETITEMDATA, selection, 0);
        RwEngineSetSubSystem(uiAdapter);

        hWndVM = GetDlgItem(hDlg, 1001);

        SendMessageA(hWndVM, CB_RESETCONTENT, 0, 0);

        Resolutions(hWndVM);

        GcurSelVM = RwEngineGetCurrentVideoMode();
        SendMessageA(hWndVM, CB_SETCURSEL, GcurSelVM, 0);
    }
}

BOOL CALLBACK DialogFunc(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_INITDIALOG:
        sub_745cc0(hDlg, message, wParam, lParam);
        return FALSE;

    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case 1000:
            sub_745dc0(hDlg, message, wParam, lParam);
            return TRUE;

        case 1001:
            if (HIWORD(wParam) == CBN_SELCHANGE)
            {
                HWND hWndVM = GetDlgItem(hDlg, 1001);
                RwInt32 selection = SendMessageA(hWndVM, CB_GETCURSEL, 0, 0);

                GcurSelVM = SendMessageA(hWndVM, CB_GETITEMDATA, selection, 0);
            }

            return TRUE;

        case IDOK:
            if (HIWORD(wParam) == BN_CLICKED)
            {
                HWND hWndVM = GetDlgItem(hDlg, 1001);
                RwInt32 selection = SendMessageA(hWndVM, CB_GETCURSEL, 0, 0);

                GcurSelVM = SendMessageA(hWndVM, CB_GETITEMDATA, selection, 0);
                EndDialog(hDlg, TRUE);
            }

            return TRUE;

        case 1002:
            if (HIWORD(wParam) == BN_CLICKED)
            {
                EndDialog(hDlg, FALSE);
            }

            return TRUE;
        }
    }

    return FALSE;
}

bool IsForeground()
{
    return ForegroundApp;
}

bool isForegroundWindow()
{
    return unk_c920ec;
}

RwBool sub_746080()
{
    return ForegroundApp && !unk_c920ec;
}

RwInt32 GetRefreshRate(RwUInt32 width, RwUInt32 height, RwUInt32 depth)
{
    IDirect3D9 *d3d = Direct3DCreate9(31);
    RwUInt32 refreshRate = 0x7fffffff;
    UINT format;
    D3DDISPLAYMODE mode;

    if (depth == 32)
    {
        format = 22;
    }
    else
    {
        format = depth == 24 ? 20 : 23;
    }

    int numModes = d3d->GetAdapterModeCount(uiAdapter, format);

    for (int i = 0; i < numModes; i++)
    {
        d3d->EnumAdapterModes(uiAdapter, format, i, &mode);

        if (mode.Width == width && mode.Height == height && mode.Format == format)
        {
            if (mode.RefreshRate == 0)
            {
                d3d->Release();
                return 0;
            }

            if (mode.RefreshRate < refreshRate && mode.RefreshRate >= 60)
            {
                refreshRate = mode.RefreshRate;
            }
        }
    }

    d3d->Release();

    if (refreshRate == 0x7fffffff)
    {
        return -1;
    }

    return refreshRate;
}

RwSubSystemInfo *sub_746170()
{
    return &subsystemInfo[uiAdapter];
}

extern "C" char aUnknownvendr_0[];

char *sub_745780()
{
    __asm
    {
        xor eax, eax
        cpuid
        mov dword ptr aUnknownvendr_0, ebx
        mov dword ptr aUnknownvendr_0 + 4, edx
        mov dword ptr aUnknownvendr_0 + 8, ecx
    }

    return aUnknownvendr_0;
}

// the CPU's feature flags
DWORD sub_7457A0()
{
    DWORD features;

    __asm
    {
        mov eax, 1
        cpuid
        mov features, edx
    }

    return features;
}

// the extended feature flags, 0 without them
DWORD sub_7457C0()
{
    DWORD features;

    __asm
    {
        mov eax, 0x80000000
        cpuid
        cmp eax, 0x80000000
        jbe noExtended
        mov eax, 0x80000001
        cpuid
        mov features, edx
        jmp done
    noExtended:
        xor eax, eax
        mov features, eax
    done:
    }

    return features;
}

void sub_7457F0()
{
    DWORD features;

    __asm
    {
        mov eax, 1
        cpuid
        mov features, edx
        mov eax, 0x80000000
        cpuid
        cmp eax, 0x80000000
        jbe noExtended
        mov eax, 0x80000001
        cpuid
        mov features, edx
        jmp done
    noExtended:
        xor eax, eax
        mov features, eax
    done:
        xor eax, eax
        cpuid
        mov dword ptr aUnknownvendr_0, ebx
        mov dword ptr aUnknownvendr_0 + 4, edx
        mov dword ptr aUnknownvendr_0 + 8, ecx
    }
}

extern char unk_c92168[256];
extern char unk_c92268[256];
extern char unk_c92368[256];

char *InitUserDirectories()
{
    HKEY key = NULL;
    DWORD size;
    DWORD type;

    if (RegOpenKeyExA(HKEY_CURRENT_USER, "Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Shell Folders", 0, KEY_READ,
                      &key) == ERROR_SUCCESS)
    {
        size = sizeof(unk_c92368);

        if (RegQueryValueExA(key, "Personal", NULL, &type, (LPBYTE)unk_c92368, &size) == ERROR_SUCCESS)
        {
            HANDLE file;

            RegCloseKey(key);

            strcat(unk_c92368, "\\GTA San Andreas User Files");

            file = CreateFileA(unk_c92368, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                               FILE_FLAG_BACKUP_SEMANTICS | FILE_ATTRIBUTE_NORMAL, NULL);

            if (file == INVALID_HANDLE_VALUE)
            {
                CreateDirectoryA(unk_c92368, NULL);
            }
            else
            {
                CloseHandle(file);
            }

            strcpy(unk_c92268, unk_c92368);
            strcat(unk_c92268, "\\Gallery");

            file = CreateFileA(unk_c92268, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                               FILE_FLAG_BACKUP_SEMANTICS | FILE_ATTRIBUTE_NORMAL, NULL);

            if (file == INVALID_HANDLE_VALUE)
            {
                CreateDirectoryA(unk_c92268, NULL);
            }
            else
            {
                CloseHandle(file);
            }

            strcpy(unk_c92168, unk_c92368);
            strcat(unk_c92168, "\\User Tracks");

            file = CreateFileA(unk_c92168, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                               FILE_FLAG_BACKUP_SEMANTICS | FILE_ATTRIBUTE_NORMAL, NULL);

            if (file == INVALID_HANDLE_VALUE)
            {
                CreateDirectoryA(unk_c92168, NULL);
            }
            else
            {
                CloseHandle(file);
            }

            return unk_c92368;
        }

        RegCloseKey(key);
    }

    strcpy(unk_c92368, "data");

    return unk_c92368;
}

extern "C" char *AppClassName;

HWND InitInstance(HANDLE instance)
{
    RECT rect;

    rect.top = 0;
    rect.left = 0;
    rect.right = RsGlobal.screenWidth;
    rect.bottom = RsGlobal.screenHeight;

    AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);

    return CreateWindowExA(0, AppClassName, RsGlobal.appName, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                           rect.right - rect.left, rect.bottom - rect.top, NULL, NULL, (HINSTANCE)instance, NULL);
}

// the graph's interfaces
extern IMediaControl *mediaControl;
extern IUnknown *unk_c920d4;
extern IMediaEventEx *unk_c920dc;
extern IVideoWindow *unk_c920e0;
extern IUnknown *unk_c920e4;

void videoPlayerWaitState(OAFilterState state)
{
    OAFilterState current;

    do
    {
        mediaControl->GetState(10, &current);
    } while (state != current);
}

HRESULT videoPlayerEvent()
{
    long code;
    LONG_PTR param1;
    LONG_PTR param2;
    HRESULT hr = S_OK;

    while (SUCCEEDED(unk_c920dc->GetEvent(&code, &param1, &param2, 0)))
    {
        hr = unk_c920dc->FreeEventParams(code, param1, param2);

        if (code == EC_COMPLETE)
        {
            switch (gGameState)
            {
            case 2:
                gGameState = 3;
                break;

            case 4:
                gGameState = 5;
                break;
            }

            unk_c920dc->SetNotifyWindow(NULL, 0, 0);
        }
    }

    return hr;
}

HRESULT videoPlayerShow()
{
    RECT rect;
    HRESULT hr;

    GetClientRect((HWND)PSGLOBAL(m_field0), &rect);

    hr = unk_c920e0->SetWindowPosition(rect.left, rect.top, rect.right, rect.bottom);

    if (SUCCEEDED(hr))
    {
        hr = unk_c920e0->put_MessageDrain((OAHWND)PSGLOBAL(m_field0));
        SetFocus((HWND)PSGLOBAL(m_field0));
    }

    return hr;
}

void ReleaseVideoPlayer()
{
    if (unk_c920dc)
    {
        unk_c920dc->Release();
    }

    unk_c920dc = NULL;

    if (unk_c920e4)
    {
        unk_c920e4->Release();
    }

    unk_c920e4 = NULL;

    if (mediaControl)
    {
        mediaControl->Release();
    }

    mediaControl = NULL;

    if (unk_c920e0)
    {
        unk_c920e0->Release();
    }

    unk_c920e0 = NULL;

    if (unk_c920d4)
    {
        unk_c920d4->Release();
    }

    unk_c920d4 = NULL;
}

void sub_7467B0()
{
    if (mediaControl)
    {
        mediaControl->Stop();
    }

    ReleaseVideoPlayer();
}

// PC-only, with no name anywhere: adds up the low 24 bits of each dword in [start, end), which sub_746800 points at its
// own code
UInt32 sub_7467D0(UInt32 *start, UInt32 *end)
{
    UInt32 sum = 0;

    for (; start < end; start++)
        sum += *start & 0xFFFFFF;

    return sum;
}

// osw.cpp's .data, 32 at start, read nowhere else
extern int unk_8d6214;

// PC-only, SecuROM's: takes the addresses of two points in its own code, calls SecuROM's API by way of GetCurrentThread
// (the magic numbers in eax and ecx) while unk_8d6214 is set, and sums the code between the two points; nothing uses
// the sum
void sub_746800()
{
    // FAKEMATCH (#2869): the frame says the two addresses are one 8-byte object below the sum; an array is a guess
    UInt32 *range[2];
    UInt32 sum;

    range[0] = NULL;
    range[1] = NULL;

    __asm
    {
    startLabel:
        push eax
        push ebx
        mov eax, offset startLabel
        lea ebx, range[0]
        mov dword ptr [ebx], eax
        pop ebx
        pop eax
    }

    if (unk_8d6214 != 0)
    {
        __asm
        {
            push eax
            push ebx
            push ecx
            lea ebx, unk_8d6214
            mov eax, 0x937502A4
            mov ecx, 0xCC2F0AB3
            call dword ptr [GetCurrentThread]
            pop ecx
            pop ebx
            pop eax
        }
    }

    __asm
    {
    endLabel:
        push eax
        push ebx
        mov eax, offset endLabel
        lea ebx, range[4]
        mov dword ptr [ebx], eax
        pop ebx
        pop eax
    }

    sum = sub_7467D0(range[0], range[1]);
}

extern RwBool unk_c920e8;
static RwBool multiMonitor;

// the time-stamp counter's two halves, high first: nothing else reads them, and nothing says what they were called
extern RwUInt32 unk_c92104;
extern RwUInt32 unk_c92108;

// PC's: Android's only returns TRUE. Picks the adapter (with the dialog when there's more than one) and the video
// mode, falling back to the first 800x600x32 exclusive mode when the saved one doesn't exist
RwBool psSelectDevice()
{
    RwVideoMode vm;
    RwInt32 subSysNum;
    HWND hWnd;
    HINSTANCE hInstance;

    if (!multiMonitor)
    {
        hWnd = (HWND)PSGLOBAL(m_field0);
        hInstance = (HINSTANCE)PSGLOBAL(m_field4);

        monitorCount = RwEngineGetNumSubSystems();
        if (!monitorCount)
            return FALSE;

        if (monitorCount > 16)
            monitorCount = 16;

        for (subSysNum = 0; subSysNum < monitorCount; subSysNum++)
            RwEngineGetSubSystemInfo(&subsystemInfo[subSysNum], subSysNum);

        uiAdapter = RwEngineGetCurrentSubSystem();

        __asm
        {
            mov edx, dword ptr unk_c92104
            mov eax, dword ptr unk_c92108
            rdtsc
            mov dword ptr unk_c92104, edx
            mov dword ptr unk_c92108, eax
        }
    }

    if (monitorCount > 1)
    {
        unk_c92118 = TRUE;

        if (!multiMonitor && !DialogBoxParamA(hInstance, MAKEINTRESOURCE(104), hWnd, DialogFunc, 0))
            return FALSE;

        if (!RwEngineSetSubSystem(uiAdapter))
            return FALSE;

        RwEngineGetVideoModeInfo(&vm, GcurSelVM);
    }
    else
    {
        unk_c92118 = FALSE;

        if (!RwEngineSetSubSystem(uiAdapter))
            return FALSE;

        if (!multiMonitor)
        {
            char **modes = GetVideoModeStringArray_();
            if (modes[FrontEndMenuManager.m_PrefsResolutionDisp] && FrontEndMenuManager.m_PrefsResolutionDisp)
            {
                FrontEndMenuManager.m_PrefsResolution = FrontEndMenuManager.m_PrefsResolutionDisp;
                GcurSelVM = FrontEndMenuManager.m_PrefsResolutionDisp;
            }
            else
            {
                RwBool bFound = FALSE;
                while (!bFound)
                {
                    if (GcurSelVM >= RwEngineGetNumVideoModes())
                    {
                        MessageBoxA(NULL, "Cannot find 800x600x32 video mode", "GTA: San Andreas", MB_OK);
                        return FALSE;
                    }

                    RwEngineGetVideoModeInfo(&vm, GcurSelVM);

                    if (!videoModeNotSelected)
                        bFound = TRUE;
                    else if (vm.width == 800 && vm.height == 600 && vm.depth == 32 && (vm.flags & rwVIDEOMODEEXCLUSIVE))
                        bFound = TRUE;
                    else
                        GcurSelVM++;
                }
            }
        }

        RwEngineGetVideoModeInfo(&vm, GcurSelVM);
    }

    FrontEndMenuManager.CurrentOption = 0;

    if (!RwEngineSetVideoMode(GcurSelVM))
        return FALSE;

    if (vm.flags & rwVIDEOMODEEXCLUSIVE)
    {
        RwInt32 refreshRate = GetRefreshRate(vm.width, vm.height, vm.depth);
        if (refreshRate != -1)
            RwD3D9EngineSetRefreshRate(refreshRate);
    }

    if (vm.flags & rwVIDEOMODEEXCLUSIVE)
    {
        RsGlobal.screenWidth = vm.width;
        RsGlobal.screenHeight = vm.height;
        PSGLOBAL(fullScreen) = TRUE;
    }

    RwD3D9EngineSetMultiSamplingLevels(FrontEndMenuManager.m_PrefsAntiAliasing);

    return TRUE;
}

RwBool noXRef_MultiMonitorRelated(RwInt32 subSystem, RwInt32 videoMode)
{
    RwRect rect;

    unk_c920e8 = FALSE;

    RsEventHandler(rsRWTERMINATE, NULL);

    uiAdapter = subSystem;
    GcurSelVM = videoMode;
    multiMonitor = TRUE;

    if (!RsEventHandler(rsRWINITIALIZE, PSGLOBAL(m_field0)))
    {
        return FALSE;
    }

    unk_c920e8 = TRUE;
    multiMonitor = FALSE;

    rect.x = 0;
    rect.y = 0;
    rect.w = RsGlobal.screenWidth;
    rect.h = RsGlobal.screenHeight;

    RsEventHandler(rsCAMERASIZE, &rect);

    return TRUE;
}

extern "C" const GUID IID_DirectInput8A;

HRESULT unused_DiCreate8()
{
    HRESULT hr;

    if (!PSGLOBAL(m_field18))
    {
        hr = DirectInput8Create(GetModuleHandleA(NULL), DIRECTINPUT_VERSION, IID_DirectInput8A, &PSGLOBAL(m_field18), NULL);

        if (FAILED(hr))
        {
            return hr;
        }
    }

    return S_OK;
}

extern "C" const DIDATAFORMAT DIMouseDataFormat;

#define PSDINPUT ((LPDIRECTINPUT8A)PSGLOBAL(m_field18))
#define PSMOUSE ((LPDIRECTINPUTDEVICE8A)PSGLOBAL(m_field1c))

HRESULT DInput_InitMouseDevice(bool exclusive)
{
    HRESULT hr;
    DWORD flags;

    if (exclusive)
    {
        flags = DISCL_FOREGROUND | DISCL_EXCLUSIVE;
    }
    else
    {
        flags = DISCL_FOREGROUND | DISCL_NONEXCLUSIVE;
    }

    hr = PSDINPUT->CreateDevice(GUID_SysMouse, (LPDIRECTINPUTDEVICE8A *)&PSGLOBAL(m_field1c), NULL);

    if (FAILED(hr))
    {
        return hr;
    }

    hr = PSMOUSE->SetDataFormat(&DIMouseDataFormat);

    if (FAILED(hr))
    {
        return hr;
    }

    hr = PSMOUSE->SetCooperativeLevel((HWND)PSGLOBAL(m_field0), flags);

    if (FAILED(hr))
    {
        return hr;
    }

    PSMOUSE->Acquire();

    return S_OK;
}

HRESULT DInput8_GetMouseState(DIMOUSESTATE2 *state)
{
    HRESULT hr;

    if (!PSMOUSE)
    {
        return 1;
    }

    ZeroMemory(state, 20);

    hr = PSMOUSE->GetDeviceState(20, state);

    if (FAILED(hr))
    {
        hr = PSMOUSE->Acquire();

        while (hr == DIERR_INPUTLOST)
        {
            hr = PSMOUSE->Acquire();
        }

        ZeroMemory(state, 20);

        return PSMOUSE->GetDeviceState(20, state);
    }

    return S_OK;
}

void DIReleaseMouse()
{
    if (PSMOUSE)
    {
        PSMOUSE->Unacquire();
        PSMOUSE->Release();
        PSGLOBAL(m_field1c) = NULL;
    }
}

void sub_746FA0()
{
    if (PSGLOBAL(m_field20))
    {
        ((LPDIRECTINPUTDEVICE8A)PSGLOBAL(m_field20))->Unacquire();
        ((LPDIRECTINPUTDEVICE8A)PSGLOBAL(m_field20))->Release();
        PSGLOBAL(m_field20) = NULL;
    }

    if (PSGLOBAL(m_field24))
    {
        ((LPDIRECTINPUTDEVICE8A)PSGLOBAL(m_field24))->Unacquire();
        ((LPDIRECTINPUTDEVICE8A)PSGLOBAL(m_field24))->Release();
        PSGLOBAL(m_field24) = NULL;
    }
}

void diRelease()
{
    if (PSDINPUT)
    {
        PSDINPUT->Release();
        PSGLOBAL(m_field18) = NULL;
    }
}

static RwInt32 unk_c92468;

BOOL CALLBACK diPadEnum(LPCDIDEVICEINSTANCEA instance, LPVOID context)
{
    LPDIRECTINPUTDEVICE8A *pad = NULL;

    if (unk_c92468 == 0)
    {
        pad = (LPDIRECTINPUTDEVICE8A *)&PSGLOBAL(m_field20);
    }
    else if (unk_c92468 == 1)
    {
        pad = (LPDIRECTINPUTDEVICE8A *)&PSGLOBAL(m_field24);
    }

    if (!PSDINPUT->CreateDevice(instance->guidInstance, pad, NULL))
    {
        if ((*pad)->SetDataFormat(&c_dfDIJoystick2))
        {
            (*pad)->Release();
            return DIENUM_CONTINUE;
        }

        unk_c92468++;

        if ((*pad)->SetCooperativeLevel((HWND)PSGLOBAL(m_field0), DISCL_FOREGROUND | DISCL_NONEXCLUSIVE))
        {
            (*pad)->Release();
            return DIENUM_CONTINUE;
        }

        return unk_c92468 != 2;
    }

    return DIENUM_CONTINUE;
}


struct D3DGAMMARAMP
{
    WORD red[256];
    WORD green[256];
    WORD blue[256];
};

struct D3DLOCKED_RECT
{
    INT Pitch;
    void *pBits;
};

struct IDirect3DSurface9
{
    virtual HRESULT __stdcall QueryInterface(REFIID riid, void **ppvObj) = 0;
    virtual ULONG __stdcall AddRef() = 0;
    virtual ULONG __stdcall Release() = 0;
    virtual HRESULT __stdcall GetDevice(void **ppDevice) = 0;
    virtual HRESULT __stdcall SetPrivateData(REFGUID refguid, const void *pData, DWORD SizeOfData, DWORD Flags) = 0;
    virtual HRESULT __stdcall GetPrivateData(REFGUID refguid, void *pData, DWORD *pSizeOfData) = 0;
    virtual HRESULT __stdcall FreePrivateData(REFGUID refguid) = 0;
    virtual DWORD __stdcall SetPriority(DWORD PriorityNew) = 0;
    virtual DWORD __stdcall GetPriority() = 0;
    virtual void __stdcall PreLoad() = 0;
    virtual UINT __stdcall GetType() = 0;
    virtual HRESULT __stdcall GetContainer(REFIID riid, void **ppContainer) = 0;
    virtual HRESULT __stdcall GetDesc(void *pDesc) = 0;
    virtual HRESULT __stdcall LockRect(D3DLOCKED_RECT *pLockedRect, const RECT *pRect, DWORD Flags) = 0;
};

struct IDirect3DDevice9
{
    virtual HRESULT __stdcall QueryInterface(REFIID riid, void **ppvObj) = 0;
    virtual ULONG __stdcall AddRef() = 0;
    virtual ULONG __stdcall Release() = 0;
    virtual HRESULT __stdcall TestCooperativeLevel() = 0;
    virtual UINT __stdcall GetAvailableTextureMem() = 0;
    virtual HRESULT __stdcall EvictManagedResources() = 0;
    virtual HRESULT __stdcall GetDirect3D(void **ppD3D9) = 0;
    virtual HRESULT __stdcall GetDeviceCaps(void *pCaps) = 0;
    virtual HRESULT __stdcall GetDisplayMode(UINT iSwapChain, D3DDISPLAYMODE *pMode) = 0;
    virtual void __stdcall slot9() = 0;
    virtual void __stdcall slot10() = 0;
    virtual void __stdcall slot11() = 0;
    virtual void __stdcall slot12() = 0;
    virtual void __stdcall slot13() = 0;
    virtual void __stdcall slot14() = 0;
    virtual void __stdcall slot15() = 0;
    virtual void __stdcall slot16() = 0;
    virtual void __stdcall slot17() = 0;
    virtual void __stdcall slot18() = 0;
    virtual void __stdcall slot19() = 0;
    virtual void __stdcall slot20() = 0;
    virtual void __stdcall SetGammaRamp(UINT iSwapChain, DWORD Flags, const D3DGAMMARAMP *pRamp) = 0;
    virtual void __stdcall GetGammaRamp(UINT iSwapChain, D3DGAMMARAMP *pRamp) = 0;
    virtual void __stdcall slot23() = 0;
    virtual void __stdcall slot24() = 0;
    virtual void __stdcall slot25() = 0;
    virtual void __stdcall slot26() = 0;
    virtual void __stdcall slot27() = 0;
    virtual void __stdcall slot28() = 0;
    virtual void __stdcall slot29() = 0;
    virtual void __stdcall slot30() = 0;
    virtual void __stdcall slot31() = 0;
    virtual void __stdcall slot32() = 0;
    virtual HRESULT __stdcall GetFrontBufferData(UINT iSwapChain, IDirect3DSurface9 *pDestSurface) = 0;
    virtual void __stdcall slot34() = 0;
    virtual void __stdcall slot35() = 0;
    virtual HRESULT __stdcall CreateOffscreenPlainSurface(UINT Width, UINT Height, UINT Format, UINT Pool,
                                                          IDirect3DSurface9 **ppSurface, HANDLE *pSharedHandle) = 0;
};

struct D3DCAPS9
{
    UINT DeviceType;  // 0x0
    UINT AdapterOrdinal;  // 0x4
    DWORD Caps;  // 0x8
    DWORD Caps2;  // 0xc
    BYTE _pad10[0x24 - 0x10];
    DWORD RasterCaps;  // 0x24
    BYTE _pad28[0xec - 0x28];
    DWORD m_fieldec;  // 0xec
    BYTE _padf0[0x130 - 0xf0];
};

extern CJoySticks AllValidWinJoys;

RwImage *psGrabScreen(RwCamera *camera)
{
    IDirect3DDevice9 *device = (IDirect3DDevice9 *)RwD3D9GetCurrentD3DDevice();
    D3DDISPLAYMODE mode;
    IDirect3DSurface9 *surface;
    D3DLOCKED_RECT locked;
    RECT rect;
    RwImage *image;

    device->GetDisplayMode(0, &mode);
    device->CreateOffscreenPlainSurface(mode.Width, mode.Height, 21, 2, &surface, NULL);
    device->GetFrontBufferData(0, surface);

    if (!PSGLOBAL(fullScreen))
    {
        GetWindowRect((HWND)PSGLOBAL(m_field0), &rect);
        mode.Width = rect.right - rect.left;
        mode.Height = rect.bottom - rect.top;
        surface->LockRect(&locked, &rect, 0x10);
    }
    else
    {
        surface->LockRect(&locked, NULL, 0x10);
    }

    image = RwImageCreate(mode.Width, mode.Height, 32);

    if (image)
    {
        RwImageAllocatePixels(image);

        RwUInt8 *dst = image->cpPixels;

        for (UINT y = 0; y < mode.Height; y++)
        {
            RwUInt8 *src = (RwUInt8 *)locked.pBits;

            for (UINT x = 0; x < mode.Width; x++)
            {
                dst[0] = src[2];
                dst[1] = src[1];
                dst[2] = src[0];
                dst[3] = 255;
                dst += 4;
                src += 4;
            }

            locked.pBits = (RwUInt8 *)locked.pBits + locked.Pitch;
        }
        return image;
    }

    return NULL;
}

static char **CommandLineToArgv(char *cmdLine, int *argCount)
{
    int numArgs = 0;
    int len = strlen(cmdLine);
    int inString = FALSE;
    int inArg = FALSE;
    int i;
    char *res;
    char *str;
    char **aptr;

    for (i = 0; i <= len; i++)
    {
        if (cmdLine[i] == '"')
        {
            inString = !inString;
        }

        if ((cmdLine[i] <= ' ' && !inString) || i == len)
        {
            if (inArg)
            {
                inArg = FALSE;
                numArgs++;
            }
        }
        else if (!inArg)
        {
            inArg = TRUE;
        }
    }

    res = (char *)malloc(sizeof(char *) * numArgs + len + 1);
    str = res + sizeof(char *) * numArgs;
    aptr = (char **)res;

    strcpy(str, cmdLine);

    inArg = FALSE;
    inString = FALSE;

    for (i = 0; i <= len; i++)
    {
        if (cmdLine[i] == '"')
        {
            inString = !inString;
        }

        if ((cmdLine[i] <= ' ' && !inString) || i == len)
        {
            if (inArg)
            {
                if (str[i - 1] == '"')
                {
                    str[i - 1] = '\0';
                }
                else
                {
                    str[i] = '\0';
                }

                inArg = FALSE;
            }
        }
        else if (!inArg && cmdLine[i] != '"')
        {
            inArg = TRUE;
            *aptr++ = &str[i];
        }
    }

    *argCount = numArgs;

    return (char **)res;
}

void InitialiseLanguage()
{
    int systemLanguage = PRIMARYLANGID(GetSystemDefaultLCID());
    int userLanguage = PRIMARYLANGID(GetUserDefaultLCID());
    int layoutLanguage = PRIMARYLANGID(GetKeyboardLayout(0));
    int systemSubLanguage = SUBLANGID(GetSystemDefaultLCID());
    int userSubLanguage = SUBLANGID(GetUserDefaultLCID());
    int layoutSubLanguage = SUBLANGID(GetKeyboardLayout(0));
    int language;

    if (userLanguage == LANG_GERMAN)
    {
        language = userLanguage;
    }
    else if (userLanguage == LANG_FRENCH)
    {
        language = userLanguage;
    }
    else if (userLanguage == LANG_SPANISH)
    {
        language = userLanguage;
    }
    else if (userLanguage == LANG_ITALIAN)
    {
        language = userLanguage;
    }
    else
    {
        language = userSubLanguage == SUBLANG_ENGLISH_AUS ? -99 : LANG_ENGLISH;
    }

    FrontEndMenuManager.m_field7c = systemLanguage;

    switch (layoutLanguage)
    {
    case LANG_FRENCH:
        FrontEndMenuManager.m_PrefsKeyboardLanguage = LANGUAGE_FRENCH;
        break;

    case LANG_GERMAN:
        FrontEndMenuManager.m_PrefsKeyboardLanguage = LANGUAGE_GERMAN;
        break;

    case LANG_ITALIAN:
        FrontEndMenuManager.m_PrefsKeyboardLanguage = LANGUAGE_ITALIAN;
        break;

    case LANG_SPANISH:
        FrontEndMenuManager.m_PrefsKeyboardLanguage = LANGUAGE_SPANISH;
        break;

    default:
        FrontEndMenuManager.m_PrefsKeyboardLanguage = LANGUAGE_ENGLISH;
        break;
    }

    FrontEndMenuManager.m_PrefsLanguage = language == LANG_SPANISH ? LANGUAGE_SPANISH : LANGUAGE_ENGLISH;

    TheText.Unload(false);
    TheText.Load(false);
}

void MessageLoop()
{
    MSG message;

    while (PeekMessageA(&message, NULL, 0, 0, PM_REMOVE | PM_NOYIELD))
    {
        if (message.message == WM_QUIT)
        {
            RsGlobal.quit = TRUE;
        }
        else
        {
            TranslateMessage(&message);
            DispatchMessageA(&message);
        }
    }
}

RwBool isAlreadyRunning()
{
    CreateEventA(NULL, FALSE, TRUE, AppClassName);

    if (GetLastError() == ERROR_ALREADY_EXISTS)
    {
        HWND window = FindWindowA(AppClassName, RsGlobal.appName);

        if (window)
        {
            SetForegroundWindow(window);
        }
        else
        {
            SetForegroundWindow((HWND)PSGLOBAL(m_field0));
        }

        return TRUE;
    }

    return FALSE;
}

extern "C" bool8 anisotropySupported;

void isAnisotropySupported()
{
    anisotropySupported = (((D3DCAPS9 *)RwD3D9GetCaps())->RasterCaps >> 17) & 1;
}

extern float fMinusOne;
extern float padX1;
extern float padY1;
extern float padX2;
extern float padY2;

int CapturePad(unsigned int padID)
{
    DIJOYSTATE2 state;
    LPDIRECTINPUTDEVICE8A *pad = NULL;
    HRESULT hr;

    if (padID == 0)
    {
        pad = (LPDIRECTINPUTDEVICE8A *)&PSGLOBAL(m_field20);
    }
    else if (padID == 1)
    {
        pad = (LPDIRECTINPUTDEVICE8A *)&PSGLOBAL(m_field24);
    }

    if (!*pad)
    {
        return 0;
    }

    hr = (*pad)->Poll();

    if (FAILED(hr))
    {
        hr = (*pad)->Acquire();

        while (hr == DIERR_INPUTLOST)
        {
            hr = (*pad)->Acquire();
        }

        if (FAILED(hr))
        {
            return hr;
        }

        hr = (*pad)->Poll();

        if (FAILED(hr))
        {
            return hr;
        }
    }

    hr = (*pad)->GetDeviceState(sizeof(DIJOYSTATE2), &state);

    if (FAILED(hr))
    {
        return hr;
    }

    if (ControlsManager.m_bJoyJustInitialised == true)
    {
        ControlsManager.m_OldJoyState = state;
        ControlsManager.m_NewJoyState = state;
        ControlsManager.m_bJoyJustInitialised = false;
    }
    else
    {
        ControlsManager.m_OldJoyState = ControlsManager.m_NewJoyState;
        ControlsManager.m_NewJoyState = state;
    }

    RsPadEventHandler(rsPADBUTTONUP, &padID);

    if (*pad)
    {
        padX1 = state.lX * 0.0005f;
        padY1 = state.lY * 0.0005f;

        DWORD pov = state.rgdwPOV[0];

        if (LOWORD(pov) != 0xffff)
        {
            float degrees = pov * 0.01f;
            float angle = degrees * 0.017453292f;

            padX1 = sinf(angle);
            padY1 = cosf(angle) * fMinusOne;
        }

        if (AllValidWinJoys.JoyStickNum[padID].bZRotPresent && AllValidWinJoys.JoyStickNum[padID].bZAxisPresent)
        {
            padX2 = state.lZ * 0.0005f;
            padY2 = state.lRz * 0.0005f;
        }
    }

    padID = CPad::GetMapPadOneToPadTwo() != 0;

    RsPadEventHandler(rsPADBUTTONUP, &padID);
    RsPadEventHandler(rsPADBUTTONDOWN, &padID);

    padID = CPad::GetMapPadOneToPadTwo() != 0;

    CPad *pPad = CPad::GetPad(padID);

    if (fabs(padX1) > 0.3f)
    {
        if (FrontEndMenuManager.m_PrefsJoyLeftXInvert)
        {
            padX1 = -padX1;
        }

        if (!FrontEndMenuManager.m_PrefsJoyLeftAxisInvert)
        {
            pPad->PCTempJoyState.LeftStickX = padX1 * 128.0f;
        }
        else
        {
            pPad->PCTempJoyState.LeftStickY = padX1 * 128.0f;
        }
    }

    if (fabs(padY1) > 0.3f)
    {
        if (FrontEndMenuManager.m_PrefsJoyLeftYInvert)
        {
            padY1 = -padY1;
        }

        if (!FrontEndMenuManager.m_PrefsJoyLeftAxisInvert)
        {
            pPad->PCTempJoyState.LeftStickY = padY1 * 128.0f;
        }
        else
        {
            pPad->PCTempJoyState.LeftStickX = padY1 * 128.0f;
        }
    }

    if (fabs(padX2) > 0.3f)
    {
        if (FrontEndMenuManager.m_PrefsJoyRightXInvert)
        {
            padX2 = -padX2;
        }

        if (!FrontEndMenuManager.m_PrefsJoyRightAxisInvert)
        {
            pPad->PCTempJoyState.RightStickX = padX2 * 128.0f;
        }
        else
        {
            pPad->PCTempJoyState.RightStickY = padX2 * 128.0f;
        }
    }

    if (fabs(padY2) > 0.3f)
    {
        if (FrontEndMenuManager.m_PrefsJoyRightYInvert)
        {
            padY2 = -padY2;
        }

        if (!FrontEndMenuManager.m_PrefsJoyRightAxisInvert)
        {
            pPad->PCTempJoyState.RightStickY = padY2 * 128.0f;
        }
        else
        {
            pPad->PCTempJoyState.RightStickX = padY2 * 128.0f;
        }
    }

    return 0;
}

HRESULT diPadSetRanges(LPDIRECTINPUTDEVICE8A pad, DWORD padNum)
{
    DIPROPRANGE range;
    DIDEVICEOBJECTINSTANCEA instance;

    instance.dwSize = sizeof(instance);
    range.diph.dwSize = sizeof(DIPROPRANGE);
    range.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    range.diph.dwHow = DIPH_BYOFFSET;
    range.diph.dwObj = DIJOFS_X;
    range.lMin = -2000;
    range.lMax = 2000;

    if (pad && SUCCEEDED(pad->GetObjectInfo(&instance, DIJOFS_X, DIPH_BYOFFSET)))
    {
        if (FAILED(pad->SetProperty(DIPROP_RANGE, &range.diph)))
        {
            return 1;
        }
    }

    range.diph.dwObj = DIJOFS_Y;

    if (pad && SUCCEEDED(pad->GetObjectInfo(&instance, DIJOFS_Y, DIPH_BYOFFSET)))
    {
        if (FAILED(pad->SetProperty(DIPROP_RANGE, &range.diph)))
        {
            return 1;
        }
    }

    range.diph.dwObj = DIJOFS_Z;

    if (pad && SUCCEEDED(pad->GetObjectInfo(&instance, DIJOFS_Z, DIPH_BYOFFSET)))
    {
        if (FAILED(pad->SetProperty(DIPROP_RANGE, &range.diph)))
        {
            return 1;
        }

        AllValidWinJoys.JoyStickNum[padNum].bZAxisPresent = true;
    }

    range.diph.dwObj = DIJOFS_RZ;

    if (pad && SUCCEEDED(pad->GetObjectInfo(&instance, DIJOFS_RZ, DIPH_BYOFFSET)))
    {
        if (FAILED(pad->SetProperty(DIPROP_RANGE, &range.diph)))
        {
            return 1;
        }

        AllValidWinJoys.JoyStickNum[padNum].bZRotPresent = true;
    }

    return 0;
}

extern int windowsVersion;

bool sub_7470C0(RsKeyCodes *ck, WPARAM vk, bool down)
{
    *ck = rsNULL;

    switch (vk)
    {
    case VK_LSHIFT:
        if ((((RwUInt32)GetKeyState(VK_LSHIFT) >> 15) & 1) == down)
        {
            *ck = rsLSHIFT;
            return true;
        }

        break;

    case VK_RSHIFT:
        if ((((RwUInt32)GetKeyState(VK_RSHIFT) >> 15) & 1) == down)
        {
            *ck = rsRSHIFT;
            return true;
        }

        break;
    }

    if (*ck != rsNULL)
    {
        return true;
    }

    return false;
}

class CGamma
{
public:
    int32 m_field0;  // 0x0: whether the device can do it
    float m_field4;  // 0x4
    float m_field8;  // 0x8: the last gamma set
    float m_fieldc;  // 0xc: the last gamma asked for
    // nothing in it, but gamma's initialiser (855fc0) hands atexit a bare ret (856c80), which only a destructor gives.
    // cl emits a copy of each, as of every inline the file uses: 747160 and 747170, just ahead of init
    CGamma() {}
    ~CGamma() {}
    void init();
    void setGamma(float fGamma, bool bApply);
};

CGamma gamma;
extern "C" D3DGAMMARAMP savedGamma;
extern "C" D3DGAMMARAMP gammaTable;
extern bool8 unk_c920c8;

void CGamma::init()
{
    D3DCAPS9 caps;

    m_field0 = 1;
    m_field4 = 0.5f;
    m_field8 = -1000.0f;
    m_fieldc = 1000.0f;

    IDirect3DDevice9 *device = (IDirect3DDevice9 *)RwD3D9GetCurrentD3DDevice();
    int count = 0;

    device->GetDeviceCaps(&caps);

    D3DCAPS9 *deviceCaps = (D3DCAPS9 *)RwD3D9GetCaps();

    if (deviceCaps->m_fieldec & 0x80)
    {
        deviceCaps->m_fieldec &= ~0x80;
    }

    if (caps.Caps2 & 0x20000)
    {
        count = 1;
    }

    if (caps.Caps2 & 0x100000)
    {
        count++;
    }

    if (!count)
    {
        m_field0 = count;
    }
}

void CGamma::setGamma(float fGamma, bool bApply)
{
    fGamma *= 0.7f;

    if (m_field0)
    {
        m_fieldc = fGamma;

        if (fGamma != m_field8)
        {
            m_field8 = fGamma;
        }
        else if (!bApply)
        {
            return;
        }

        IDirect3DDevice9 *device = (IDirect3DDevice9 *)RwD3D9GetCurrentD3DDevice();

        if (device)
        {
            float exponent = 1.0f - fGamma + 0.2f;

            if (!unk_c920c8)
            {
                unk_c920c8 = true;
                ((IDirect3DDevice9 *)RwD3D9GetCurrentD3DDevice())->GetGammaRamp(0, &savedGamma);
            }

            for (int i = 0; i < 256; i++)
            {
                WORD value = (WORD)(pow((i + 1) * (1.0f / 256.0f), exponent) * 65535.0);

                gammaTable.blue[i] = value;
                gammaTable.green[i] = value;
                gammaTable.red[i] = value;
            }

            device->SetGammaRamp(0, 1, &gammaTable);
        }
    }
}

void *operator new[](size_t size);
void operator delete[](void *memory);

char *getDvdGamePath()
{
    char root[5];
    char *result = NULL;
    DWORD size;
    char volume[256];
    int length = 0;

    SetErrorMode(SEM_FAILCRITICALERRORS);

    DWORD needed = GetLogicalDriveStringsA(0, NULL);
    char *drives = new char[needed];

    size = GetLogicalDriveStringsA(needed, drives);

    for (DWORD i = 0; i < size; i++)
    {
        root[length] = drives[i];
        length++;

        if (drives[i] == '\0')
        {
            if (GetDriveTypeA(root) == DRIVE_CDROM &&
                GetVolumeInformationA(root, volume, 255, NULL, NULL, NULL, NULL, 0) &&
                strcmp(volume, "GTA_SAN_ANDREAS") == 0)
            {
                result = new char[lstrlenA(root) + 33];
                lstrcpyA(result, root);
                break;
            }

            length = 0;
        }
    }

    delete[] drives;

    return result;
}

CJoySticks::CJoySticks()
{
    for (int i = 0; i < 2; i++)
    {
        ClearJoyInfo(i);
    }
}

// after the constructor, which its static initialiser (855fd0) inlines
CJoySticks AllValidWinJoys;

extern psGlobalType PsGlobal;
extern "C" DWORD DXVersion;
extern DWORD dwTotalPhysMemory;
extern DWORD dwAvailPhysMemory;
extern DWORD dwTotalVirtualMemory;
extern DWORD dwAvailVirtualMemory;
extern DWORD unk_c8cf84;

RwBool psInitialize()
{
    DWORD features;
    OSVERSIONINFOA version;
    MEMORYSTATUS memory;

    PsGlobal.lastMousePos.y = 0.0f;
    PsGlobal.lastMousePos.x = 0.0f;
    PsGlobal.fullScreen = FALSE;
    PsGlobal.m_field18 = NULL;
    PsGlobal.m_field1c = NULL;
    PsGlobal.m_field20 = NULL;
    PsGlobal.m_field24 = NULL;
    RsGlobal.ps = &PsGlobal;

    CFileMgr::Initialise();
    C_PcSave::SetSaveDirectory(InitUserDirectories());
    InitialiseLanguage();

    gGameState = 0;

    __asm
    {
        mov eax, 1
        cpuid
        mov features, edx
        mov eax, 0x80000000
        cpuid
        cmp eax, 0x80000000
        jbe noExtended
        mov eax, 0x80000001
        cpuid
        mov features, edx
        jmp done
    noExtended:
        xor eax, eax
        mov features, eax
    done:
        xor eax, eax
        cpuid
        mov dword ptr aUnknownvendr_0, ebx
        mov dword ptr aUnknownvendr_0 + 4, edx
        mov dword ptr aUnknownvendr_0 + 8, ecx
    }

    version.dwOSVersionInfoSize = sizeof(version);
    GetVersionExA(&version);

    windowsVersion = 0;

    if (version.dwPlatformId == VER_PLATFORM_WIN32_NT)
    {
        if (version.dwMajorVersion == 4)
        {
            windowsVersion = 2;
        }
        else if (version.dwMajorVersion == 5)
        {
            windowsVersion = 3;
        }
        else if (version.dwMajorVersion > 5)
        {
            windowsVersion = 4;
        }
    }
    else if (version.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS)
    {
        if (version.dwMajorVersion > 4 || (version.dwMajorVersion == 4 && version.dwMinorVersion > 0))
        {
            windowsVersion = 1;
        }
        else
        {
            windowsVersion = 0;
        }
    }

    FrontEndMenuManager.LoadSettings();

    DXVersion = GetDirectXVersion();

    if (windowsVersion == 0)
    {
        MessageBoxA(NULL, TheText.Get("WIN_95"), TheText.Get("WIN_TTL"), MB_OK);
        return FALSE;
    }

    if (DXVersion < 0x900)
    {
        MessageBoxA(NULL, TheText.Get("WIN_DX"), TheText.Get("WIN_TTL"), MB_OK);
        return FALSE;
    }

    GlobalMemoryStatus(&memory);

    dwTotalPhysMemory = memory.dwTotalPhys;
    dwAvailPhysMemory = memory.dwAvailPhys;
    dwTotalVirtualMemory = memory.dwTotalVirtual;
    dwAvailVirtualMemory = memory.dwAvailVirtual;

    ddrawGetAvailableVidMem((LPDWORD)&unk_c8cf80, &unk_c8cf84);

    if (!checkDirectSound())
    {
        MessageBoxA(NULL, TheText.Get("WIN_NSC"), TheText.Get("WIN_TTL"), MB_ICONWARNING);
        return FALSE;
    }

    TheText.Unload(false);

    return TRUE;
}

extern "C" const CLSID CLSID_FilgraphManager;
extern "C" const GUID IID_IGraphBuilder;
extern "C" const GUID IID_IMediaSeeking;
extern "C" const GUID IID_IMediaControl;
extern "C" const GUID IID_IMediaEventEx;
extern "C" const GUID IID_IVideoWindow;

struct IGraphBuilderSlots : public IUnknown
{
    virtual void __stdcall slot3() = 0;
    virtual void __stdcall slot4() = 0;
    virtual void __stdcall slot5() = 0;
    virtual void __stdcall slot6() = 0;
    virtual void __stdcall slot7() = 0;
    virtual void __stdcall slot8() = 0;
    virtual void __stdcall slot9() = 0;
    virtual void __stdcall slot10() = 0;
    virtual void __stdcall slot11() = 0;
    virtual void __stdcall slot12() = 0;
    virtual HRESULT __stdcall RenderFile(LPCWSTR lpcwstrFile, LPCWSTR lpcwstrPlayList) = 0;
};

void CreateVideoPlayer(int cmdShow, const char *file)
{
    WCHAR wideFile[256];
    HRESULT hr;

    UpdateWindow((HWND)PSGLOBAL(m_field0));

    MultiByteToWideChar(CP_ACP, 0, file, -1, wideFile, 255);

    hr = CoInitialize(NULL);

    if (FAILED(hr))
    {
        return;
    }

    hr = CoCreateInstance(CLSID_FilgraphManager, NULL, CLSCTX_INPROC, IID_IGraphBuilder, (void **)&unk_c920d4);

    if (FAILED(hr))
    {
        return;
    }

    hr = ((IGraphBuilderSlots *)unk_c920d4)->RenderFile(wideFile, NULL);

    if (FAILED(hr))
    {
        return;
    }

    hr = unk_c920d4->QueryInterface(IID_IMediaControl, (void **)&mediaControl);

    if (FAILED(hr))
    {
        return;
    }

    hr = unk_c920d4->QueryInterface(IID_IMediaEventEx, (void **)&unk_c920dc);

    if (FAILED(hr))
    {
        return;
    }

    hr = unk_c920d4->QueryInterface(IID_IMediaSeeking, (void **)&unk_c920e4);

    if (FAILED(hr))
    {
        return;
    }

    hr = unk_c920d4->QueryInterface(IID_IVideoWindow, (void **)&unk_c920e0);

    if (FAILED(hr))
    {
        return;
    }

    hr = unk_c920e0->put_Owner((OAHWND)PSGLOBAL(m_field0));

    if (FAILED(hr))
    {
        return;
    }

    hr = unk_c920e0->put_WindowStyle(WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN);

    if (FAILED(hr))
    {
        return;
    }

    hr = unk_c920dc->SetNotifyWindow((OAHWND)PSGLOBAL(m_field0), WM_USER + 13, 0);

    if (FAILED(hr))
    {
        return;
    }

    videoPlayerShow();

    hr = mediaControl->Run();

    if (FAILED(hr))
    {
        return;
    }

    SetFocus((HWND)PSGLOBAL(m_field0));
}

HRESULT initPads();

// The loop is a while: as a for, initPads inlines (weighted=61 against inlT=74, and 84 after a while), where the
// original calls it
void diPadInit()
{
    DIPROPDWORD property;
    DIDEVCAPS caps;

    // FAKEMATCH (#1803): a for is the natural form; only the while keeps initPads out of line, as the original has it
    int i = 0;
    while (i < 2)
    {
        AllValidWinJoys.ClearJoyInfo(i);
        i++;
    }

    initPads();

    if (PSGLOBAL(m_field20))
    {
        AllValidWinJoys.JoyStickNum[0].bJoyAttachedToPort = true;

        caps.dwSize = sizeof(caps);
        ((LPDIRECTINPUTDEVICE8A)PSGLOBAL(m_field20))->GetCapabilities(&caps);

        property.diph.dwSize = sizeof(DIPROPDWORD);
        property.diph.dwHeaderSize = sizeof(DIPROPHEADER);
        property.diph.dwObj = 0;
        property.diph.dwHow = 0;

        ((LPDIRECTINPUTDEVICE8A)PSGLOBAL(m_field20))->GetProperty(DIPROP_VIDPID, &property.diph);

        AllValidWinJoys.JoyStickNum[0].wVendorID = LOWORD(property.dwData);
        AllValidWinJoys.JoyStickNum[0].wProductID = HIWORD(property.dwData);

        ControlsManager.InitDefaultControlConfigJoyPad(32);
    }

    if (PSGLOBAL(m_field24))
    {
        ((LPDIRECTINPUTDEVICE8A)PSGLOBAL(m_field24))->GetProperty(DIPROP_VIDPID, &property.diph);

        AllValidWinJoys.JoyStickNum[1].wVendorID = LOWORD(property.dwData);
        AllValidWinJoys.JoyStickNum[1].wProductID = HIWORD(property.dwData);
        AllValidWinJoys.JoyStickNum[1].bJoyAttachedToPort = true;
    }
}

HRESULT initPads()
{
    HRESULT hr;

    hr = PSDINPUT->EnumDevices(DI8DEVCLASS_GAMECTRL, diPadEnum, NULL, DIEDFL_ATTACHEDONLY);

    if (hr)
    {
        return hr;
    }

    if (PSGLOBAL(m_field20))
    {
        hr = diPadSetRanges((LPDIRECTINPUTDEVICE8A)PSGLOBAL(m_field20), 0);

        if (PSGLOBAL(m_field24))
        {
            hr = diPadSetRanges((LPDIRECTINPUTDEVICE8A)PSGLOBAL(m_field24), 1);
        }

        return 0;
    }

    return 1;
}

HKEY sub_744DF0()
{
    HKEY game = NULL;
    HKEY software = NULL;
    HKEY company = NULL;
    DWORD disposition;

    if (RegOpenKeyExA(HKEY_CURRENT_USER, "SOFTWARE", 0, KEY_READ | KEY_WRITE, &software) == ERROR_SUCCESS &&
        RegCreateKeyExA(software, "Rockstar North Ltd", 0, NULL, 0, KEY_READ | KEY_WRITE, NULL, &company, &disposition) ==
            ERROR_SUCCESS)
    {
        RegCreateKeyExA(company, "GTA:San Andreas", 0, NULL, 0, KEY_READ | KEY_WRITE, NULL, &game, &disposition);
    }

    if (software)
    {
        RegCloseKey(software);
    }

    if (company)
    {
        RegCloseKey(company);
    }

    return game;
}

LONG sub_744EA0(const char *name, void *data, DWORD *type, DWORD size)
{
    HKEY key = sub_744DF0();

    if (key)
    {
        LONG result = RegQueryValueExA(key, name, NULL, type, (LPBYTE)data, &size);

        RegCloseKey(key);

        return result;
    }

    return -1;
}

LONG sub_744EE0(const char *name, const char *value)
{
    HKEY key = sub_744DF0();

    if (key)
    {
        LONG result = RegSetValueExA(key, name, 0, REG_SZ, (const BYTE *)value, strlen(value) + 1);

        RegCloseKey(key);

        return result;
    }

    return -1;
}

LONG sub_744F30(const char *name, DWORD value)
{
    HKEY key = sub_744DF0();

    if (key)
    {
        LONG result = RegSetValueExA(key, name, 0, REG_DWORD, (const BYTE *)&value, sizeof(value));

        RegCloseKey(key);

        return result;
    }

    return -1;
}

void sub_744F70(const char *path)
{
    HANDLE file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                              FILE_FLAG_BACKUP_SEMANTICS | FILE_ATTRIBUTE_NORMAL, NULL);

    if (file == INVALID_HANDLE_VALUE)
    {
        CreateDirectoryA(path, NULL);
    }
    else
    {
        CloseHandle(file);
    }
}

// The last test is for rsNULL, returning false: as `if (*ck != rsNULL) return true;` its return merges with VK_TAB's
// where the original's merges with VK_RETURN's
bool gtaTranslateKey(RsKeyCodes *ck, LPARAM lParam, UINT vk)
{
    *ck = rsNULL;

    switch (vk)
    {
    case VK_SHIFT:
        if (windowsVersion == 1)
        {
            *ck = rsSHIFT;
        }

        break;

    case VK_RETURN:
        *ck = lParam & 0x1000000 ? rsNUMPAD_ENTER : rsENTER;
        return true;

    case VK_CONTROL:
        *ck = lParam & 0x1000000 ? rsRCTRL : rsLCTRL;
        return true;

    case VK_MENU:
        *ck = lParam & 0x1000000 ? rsRALT : rsLALT;
        return true;

    case VK_APPS:
        *ck = rsRIGHT_CLICK_MENU;
        return true;

    case VK_PAUSE:
        *ck = rsPAUSE_BREAK;
        return true;

    case VK_CAPITAL:
        *ck = rsCAPSLK;
        return true;

    case VK_ESCAPE:
        *ck = rsESC;
        return true;

    case VK_PRIOR:
        *ck = lParam & 0x1000000 ? rsPGUP : rsNUMPAD_NINE;
        return true;

    case VK_NEXT:
        *ck = lParam & 0x1000000 ? rsPGDN : rsNUMPAD_THREE;
        return true;

    case VK_END:
        *ck = lParam & 0x1000000 ? rsEND : rsNUMPAD_ONE;
        return true;

    case VK_HOME:
        *ck = lParam & 0x1000000 ? rsHOME : rsNUMPAD_SEVEN;
        return true;

    case VK_LEFT:
        *ck = lParam & 0x1000000 ? rsLEFT : rsNUMPAD_FOUR;
        return true;

    case VK_UP:
        *ck = lParam & 0x1000000 ? rsUP : rsNUMPAD_EIGHT;
        return true;

    case VK_RIGHT:
        *ck = lParam & 0x1000000 ? rsRIGHT : rsNUMPAD_SIX;
        return true;

    case VK_DOWN:
        *ck = lParam & 0x1000000 ? rsDOWN : rsNUMPAD_TWO;
        return true;

    case VK_INSERT:
        *ck = lParam & 0x1000000 ? rsINS : rsNUMPAD_ZERO;
        return true;

    case VK_DELETE:
        *ck = lParam & 0x1000000 ? rsDEL : rsNUMPAD_DOT;
        return true;

    case VK_LWIN:
        *ck = rsLEFT_WINDOW_KEY;
        return true;

    case VK_RWIN:
        *ck = rsRIGHT_WINDOW_KEY;
        return true;

    case VK_NUMPAD0:
        *ck = rsNUMPAD_ZERO;
        return true;

    case VK_NUMPAD1:
        *ck = rsNUMPAD_ONE;
        return true;

    case VK_NUMPAD2:
        *ck = rsNUMPAD_TWO;
        return true;

    case VK_NUMPAD3:
        *ck = rsNUMPAD_THREE;
        return true;

    case VK_NUMPAD4:
        *ck = rsNUMPAD_FOUR;
        return true;

    case VK_NUMPAD5:
        *ck = rsNUMPAD_FIVE;
        return true;

    case VK_NUMPAD6:
        *ck = rsNUMPAD_SIX;
        return true;

    case VK_NUMPAD7:
        *ck = rsNUMPAD_SEVEN;
        return true;

    case VK_NUMPAD8:
        *ck = rsNUMPAD_EIGHT;
        return true;

    case VK_NUMPAD9:
        *ck = rsNUMPAD_NINE;
        return true;

    case VK_MULTIPLY:
        *ck = rsNUMPAD_STAR;
        return true;

    case VK_DIVIDE:
        *ck = rsNUMPAD_FRW_SLASH;
        return true;

    case VK_ADD:
        *ck = rsNUMPAD_PLUS_SIGN;
        return true;

    case VK_SUBTRACT:
        *ck = rsNUMPAD_MINUS;
        return true;

    case VK_DECIMAL:
        *ck = rsNUMPAD_DOT;
        return true;

    case VK_F1:
        *ck = rsF1;
        return true;

    case VK_F2:
        *ck = rsF2;
        return true;

    case VK_F3:
        *ck = rsF3;
        return true;

    case VK_F4:
        *ck = rsF4;
        return true;

    case VK_F5:
        *ck = rsF5;
        return true;

    case VK_F6:
        *ck = rsF6;
        return true;

    case VK_F7:
        *ck = rsF7;
        return true;

    case VK_F8:
        *ck = rsF8;
        return true;

    case VK_F9:
        *ck = rsF9;
        return true;

    case VK_F10:
        *ck = rsF10;
        return true;

    case VK_F11:
        *ck = rsF11;
        return true;

    case VK_F12:
        *ck = rsF12;
        return true;

    case VK_NUMLOCK:
        *ck = rsNUMLOCK;
        return true;

    case VK_SCROLL:
        *ck = rsSCROLL_LOCK;
        return true;

    case VK_BACK:
        *ck = rsBACKSP;
        return true;

    case VK_TAB:
        *ck = rsTAB;
        return true;

    default:
    {
        int character = (WORD)MapVirtualKeyA(vk, 2);

        if (character < 255)
        {
            *ck = (RsKeyCodes)character;
        }
    }
    }

    if (*ck == rsNULL)
    {
        return false;
    }

    return true;
}

extern "C" void gtaTranslateShiftKey(RsKeyCodes *ck, int down)
{
    if (windowsVersion == 1)
    {
        return;
    }

    *ck = rsNULL;

    if (GetKeyState(VK_LSHIFT) & 0x8000)
    {
        *ck = rsLSHIFT;
    }

    if (*ck != rsNULL)
    {
        RsKeyboardEventHandler(rsKEYDOWN, ck);
    }

    *ck = rsNULL;

    if (GetKeyState(VK_RSHIFT) & 0x8000)
    {
        *ck = rsRSHIFT;
    }

    if (*ck != rsNULL)
    {
        RsKeyboardEventHandler(rsKEYDOWN, ck);
    }

    *ck = rsNULL;

    if (!(GetKeyState(VK_LSHIFT) & 0x8000))
    {
        *ck = rsLSHIFT;
    }

    if (*ck != rsNULL)
    {
        RsKeyboardEventHandler(rsKEYUP, ck);
    }

    *ck = rsNULL;

    if (!(GetKeyState(VK_RSHIFT) & 0x8000))
    {
        *ck = rsRSHIFT;
    }

    if (*ck != rsNULL)
    {
        RsKeyboardEventHandler(rsKEYUP, ck);
    }
}

void sub_747DB0(float fGamma)
{
    gamma.setGamma(fGamma, false);
}

extern RwBool dontCreateVideoPlayer;
extern RwBool unk_c9246c;

// (tagacc, 2026-11-15) MATCHES with WM_CLOSE's `return 0` as a goto to a `return 0;` after the last DefWindowProcA:
// the empty case merges into the latest `return 0` before it in the epilogue's jump list (reverse source order), so
// WM_CLOSE's has to be written after every other one. PC only, no Steam copy found: FAKEMATCH (#2660).
// (small, 2026-11-15) Cases leaving by `break` to one shared `return 0;` at the end, with `default:` and the old
// `break` cases each returning DefWindowProcA: 1212-1258 bytes off from +5 (all ten `return 0`s, all but WM_CLOSE's,
// only those after WM_CLOSE with or without WM_TIMER's), as the DefWindowProcA cases then get calls of their own.
// (idajmp, 2026-11-14) The empty case's copy follows a jmp, so it merges into the first identical `xor eax, eax; jmp`
// in the epilogue's jump list (docs/symptoms/2026-11-14-2316-*), and that list holds the returns in reverse source
// order: WM_CLOSE's would have to be written after every other `return 0`, or be threaded there late. WM_CLOSE falling
// into the empty case keeps one shared copy only while it stays after WM_CLOSE's body, but cl lays the 0x200 table's
// dispatch right in front of it (0x20a's target), so it starts after a table jump and merges anyway (2 bytes, as do
// both label orders and the case placed before WM_CLOSE; WM_CLOSE last is 43).
// (solo77, 2026-11-14) 150 -> 2 bytes. Every register difference was one step of the eax/ecx/edx rotation, starting
// in WM_SIZING: with plain int width and height locals (either order, or the call written inline) `window` is loaded
// into eax, one pick behind the original, and every later case follows (LBUTTONDOWN, MOUSEMOVE, the unit mask's
// shl/test, the last DefWindowProcA). Any aggregate local for the size, assigned height first, gives the original's
// registers in WM_SIZING and so in the rest of the function: RwRect, RECT, SIZE and int[2] all do, width first is 15
// bytes off, so which type it was isn't decided (RwRect, as WM_SIZE has one). A scratch switch shows the rotation: a
// case moved ahead shifts the next case's `movsx ecx/edx` to `movsx edx/eax`, the pattern this draft had.
// What's left is one jump table entry: 0x20a goes to LBUTTONUP's epilogue copy (74833e) where the original's goes to
// WM_CLOSE's (748048), as WM_TIMER's `je` does here too. The log has `merge tail n=1` of the empty `return 0` into the
// latest `return 0` before it in the epilogue's jump list, LBUTTONUP's, wherever the case is (first, last, before or
// after WM_CLOSE, before LBUTTONUP), split or swapped, as a fallthrough from WM_CLOSE, with LBUTTONUP split into its
// three cases in four orders, with `default: break;` or a result local for the last call.
// (solo19, 2026-11-14) WM_MOUSEMOVE through 16-bit locals (`short x = LOWORD(lParam); short y = HIWORD(lParam);` in
// either order, the shifts written out, y alone): the same 150 bytes, so the x and y registers follow the function's
// eax pattern, not a 16-bit variable.
// (lines, 2026-11-14) No line table to read: MainWndProc is PC-only, with no function in libGTASA.so.
// Not in NONMATCHING as InitApplication and WinMain, and through them the register arguments of the static functions,
// need it. Registers differ in WM_SIZING and WM_MOUSEMOVE, and WM_DEVICECHANGE's returns are laid out differently.
// The drive letter is unsigned (the original's `jb`). The DVD-inserted path's DefWindowProcA is the function's last one
// in the original: here cl passes the known message and wParam as constants, so the two calls don't merge; a goto to
// the last return makes them share it (300 -> 150 bytes) but isn't kept. WM_TIMER's `return 0` is the WM_CLOSE one in
// the original, whatever case order or fallthrough is written here. The width/height locals, the call written inline,
// and the unit mask test either way round don't change WM_SIZING or the shl/test order.
// (ch2, 2026-11-13) The DVD loop is a `while (true)` that both outcomes break out of, as the original's two blocks after
// it each jump to the last DefWindowProcA (300 -> 150 bytes, the same size as the original now). What's left is one
// pattern: where the original loads `window` or `wParam` it skips eax (WM_SIZING's window in ecx after the height is
// pushed, SetCapture's in edx, the last DefWindowProcA's wParam and window in ecx and edx, WM_MOUSEMOVE's x and y in ecx
// and edx with lParam left in eax, `mov eax, ebx / shl eax, cl / test [ebp + 0Ch], eax` for the unit mask), and
// WM_SIZING keeps top and left in edi and esi where ours has esi and ebp. Not moved by: x and y as int locals or a POINTS,
// `(short)lParam` and `(short)(lParam >> 16)`, the mask as a local or second operand, top and left as locals. Y stored
// ahead of X changes the instructions (79 to 69 differing) but not the registers.
// (ch20, 2026-11-13) Not a merged copy, as far as case bodies go: a SetCapture for each of the three button-down
// cases makes `window` a register (379 bytes), and the button-up, destroy/close and timer cases split change nothing.
// The first difference in address order is WM_SIZING (7482ca: top and left in edi and esi, here esi and ebp, and
// `window` loaded into ecx after the height's push, here into eax ahead of `push 2`); none of those loads is a node
// of the allocator's log, so there's no priority to compare. One of SetWindowPos's three zeros made a variable (a
// probe) moves top to edx and puts the load of `window` after the push, in ecx, as the original has it, so the
// constants counted in that block do reach these registers; two or three made variables don't. Not followed further.
LRESULT CALLBACK MainWndProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_SIZE:
    {
        RwRect rect;

        rect.x = 0;
        rect.y = 0;
        rect.w = LOWORD(lParam);
        rect.h = HIWORD(lParam);

        if (unk_c920e8 && rect.h > 0 && rect.w > 0)
        {
            RsEventHandler(rsCAMERASIZE, &rect);

            if (rect.w == LOWORD(lParam) || rect.h == HIWORD(lParam))
            {
                unk_c9246c = FALSE;
            }
            else
            {
                WINDOWPLACEMENT placement;

                unk_c9246c = TRUE;

                ReleaseCapture();
                GetWindowPlacement(window, &placement);

                if (placement.showCmd == SW_SHOWMAXIMIZED)
                {
                    SendMessageA(window, WM_WINDOWPOSCHANGED, 0, 0);
                }
            }
        }

        return 0;
    }

    case WM_ACTIVATE:
        if (LOWORD(wParam) == WA_INACTIVE)
        {
            AudioEngine.PauseAllSounds();
            ForegroundApp = FALSE;
            SetTimer(window, 1, (UINT)(1000.0f / RsGlobal.maxFPS), NULL);
            RsEventHandler(rsACTIVATE, (void *)FALSE);
        }
        else
        {
            AudioEngine.ResumeAllSounds();
            ShowCursor(FALSE);
            RsEventHandler(rsACTIVATE, (void *)TRUE);
            ForegroundApp = TRUE;
        }

        CPad::GetPad(0)->Clear(false, true);
        CPad::GetPad(1)->Clear(false, true);
        break;

    case WM_DESTROY:
    case WM_CLOSE:
        ClipCursor(NULL);
        diRelease();
        PostQuitMessage(0);
        goto Return0; // FAKEMATCH (#2660): puts this return after every other `return 0`

    case WM_KILLFOCUS:
        ForegroundApp = FALSE;
        break;

    case WM_SETFOCUS:
        CGame::InitAfterLostFocus();
        ForegroundApp = TRUE;
        break;

    case WM_ACTIVATEAPP:
        if (unk_c920c8)
        {
            IDirect3DDevice9 *device = (IDirect3DDevice9 *)RwD3D9GetCurrentD3DDevice();

            if (!wParam)
            {
                if (device)
                {
                    device->SetGammaRamp(0, 1, &savedGamma);
                }
            }
            else
            {
                if (device)
                {
                    device->SetGammaRamp(0, 1, &gammaTable);
                }
            }
        }

        switch (gGameState)
        {
        case 0:
            if (!LOWORD(wParam) && PSGLOBAL(fullScreen))
            {
                dontCreateVideoPlayer = TRUE;
            }

            break;

        case 2:
        case 4:
        {
            OAFilterState state;

            mediaControl->GetState(10, &state);

            if (!LOWORD(wParam))
            {
                if (state == 2 && mediaControl)
                {
                    if (mediaControl->Pause())
                    {
                        OutputDebugStringA("Failed to pause the MPEG");
                    }
                    else
                    {
                        videoPlayerWaitState(1);
                    }
                }
            }
            else
            {
                videoPlayerShow();

                if (state != 2 && mediaControl)
                {
                    if (mediaControl->Run())
                    {
                        OutputDebugStringA("Failed to run the MPEG");
                    }
                    else
                    {
                        videoPlayerWaitState(2);
                        SetFocus((HWND)PSGLOBAL(m_field0));
                    }
                }
            }

            break;
        }
        }

        CPad::GetPad(0)->Clear(false, true);
        CPad::GetPad(1)->Clear(false, true);
        return 0;

    case WM_SETCURSOR:
        ShowCursor(FALSE);
        SetCursor(NULL);
        break;

    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
    {
        RsKeyCodes ck;

        if (gtaTranslateKey(&ck, lParam, wParam))
        {
            RsKeyboardEventHandler(rsKEYDOWN, &ck);
        }

        if (wParam == VK_SHIFT)
        {
            gtaTranslateShiftKey(&ck, TRUE);
        }

        return 0;
    }

    case WM_KEYUP:
    case WM_SYSKEYUP:
    {
        RsKeyCodes ck;

        if (gtaTranslateKey(&ck, lParam, wParam))
        {
            RsKeyboardEventHandler(rsKEYUP, &ck);
        }

        if (wParam == VK_SHIFT)
        {
            gtaTranslateShiftKey(&ck, FALSE);
        }

        return 0;
    }

    case WM_SIZING:
    {
        if (unk_c920e8 && gGameState == 9)
        {
            RsEventHandler(rsIDLE, (void *)TRUE);
        }

        RECT *rect = (RECT *)lParam;
        RwRect r;
        r.h = rect->bottom - rect->top;
        r.w = rect->right - rect->left;

        SetWindowPos(window, HWND_TOP, 0, 0, r.w, r.h, SWP_NOMOVE);
        CPostEffects::SetupBackBufferVertex();
        return 0;
    }

    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
    case WM_MBUTTONDOWN:
        SetCapture(window);
        return 0;

    case WM_MOUSEMOVE:
        FrontEndMenuManager.WinMousePosX = (short)LOWORD(lParam);
        FrontEndMenuManager.WinMousePosY = (short)HIWORD(lParam);
        return 0;

    case WM_LBUTTONUP:
    case WM_RBUTTONUP:
    case WM_MBUTTONUP:
        ReleaseCapture();
        return 0;

    case WM_TIMER:
    case 0x20a:
        return 0;

    case WM_DEVICECHANGE:
        if (wParam == 0x8004 && ((DWORD *)lParam)[1] == 2 && AEAudioHardware.m_bInitialised &&
            AEAudioHardware.IsStreamingFromDVD() && (*(BYTE *)((char *)lParam + 0x10) & 1))
        {
            uint8 letter = AEAudioHardware.GetDVDDriveLetter();

            if (letter >= 'A' && ((1 << (letter - 'A')) & ((DWORD *)lParam)[3]))
            {
                OutputDebugStringA("About to check CD drive...");

                CTimer::m_CodePause = true;

                if (CCutsceneMgr::IsCutsceneRunning() == true)
                {
                    CCutsceneMgr::SkipCutscene();
                }

                FrontEndMenuManager.sub_57C5E0();

                while (true)
                {
                    if (FrontEndMenuManager.ExitToOS)
                    {
                        OutputDebugStringA("Exiting game as Audio CD was not inserted");
                        break;
                    }

                    if (AEAudioHardware.CheckDVD())
                    {
                        OutputDebugStringA("GTA Audio DVD has been inserted");
                        CTimer::m_CodePause = false;
                        break;
                    }

                    FrontEndMenuManager.sub_57C5E0();
                }
            }
        }

        break;

    case WM_USER + 13:
        if (gGameState == 4 || gGameState == 2)
        {
            videoPlayerEvent();
        }

        break;
    }

    return DefWindowProcA(window, message, wParam, lParam);

Return0: // FAKEMATCH (#2660)
    return 0;
}

// The original calls LoadIconA before it stores any member, and stores hIcon in its place after hInstance: the icon is
// worked out ahead of the structure. That keeps the instance live across the call, so cl takes the argument in esi
// (callee-saved), and WinMain's registers follow from that (docs/symptoms/2026-11-13-*-a-static-functions-register-*).
// `windowClass.hIcon = LoadIconA(...)` written first stores hIcon first (2 instructions off)
static BOOL InitApplication(HANDLE instance)
{
    WNDCLASSA windowClass;
    HICON icon = LoadIconA((HINSTANCE)instance, MAKEINTRESOURCEA(100));

    windowClass.style = CS_BYTEALIGNWINDOW;
    windowClass.lpfnWndProc = MainWndProc;
    windowClass.cbClsExtra = 0;
    windowClass.cbWndExtra = 0;
    windowClass.hInstance = (HINSTANCE)instance;
    windowClass.hIcon = icon;
    windowClass.hCursor = LoadCursorA(NULL, IDC_ARROW);
    windowClass.hbrBackground = NULL;
    windowClass.lpszMenuName = NULL;
    windowClass.lpszClassName = AppClassName;

    return RegisterClassA(&windowClass);
}

class CReplay
{
public:
    static bool8 Mode;
};

void InitialiseGame();

// What isn't the obvious text here (ch2, 2026-11-13): InitApplication takes the instance in esi (see there), which put
// instance, argc, the loop counters, the constant 1 and SystemParametersInfoA in the original's registers; `rect` is
// scoped to its block (it shares its slot with GetMouseSetUp's result: the frame was 0x10 bigger); the two early tests
// are two ifs (the first return then pops ebx alone, ahead of the other pushes); the command line is in a local
// (GetCommandLineA is called before &argc is pushed); and GetAltJustDown/GetTabJustDown return bool (`test al, al`).
// The original calls SetWindowLongA in two places sharing one SetWindowPos call, as the if/else below gives, and shares
// the title movie's CreateVideoPlayer call between the two languages' arms, which the if/else gives once cmdShow is in
// esi (a ?: for the name is worse).
// The title movies' skip test is written once per state (ch22): in it the original has `mov ecx, eax` ahead of `add
// esp, 4` after the first GetPad(0), for NewState.CheckForInput(). The scheduler ties the two (priority 7168), so the
// block's own order decides, and it has the copy first where two copies of a call were merged
// (docs/symptoms/2026-11-13-1344-a-this-copy-*). Not moving it with one body: brackets round the call, the member or the
// whole operand, `(&...)->`, a cast to CControllerState *, an inline taking the pad, the pad or the state assigned to
// a local inside the test, `== true`, `!= false`, GetJoyButtonJustDown() in brackets or `!= 0`, the `||` chain split
// into an if/else if after its second or third test
int WINAPI WinMain(HINSTANCE instance, HINSTANCE prevInstance, LPSTR cmdLine, int cmdShow)
{
    int argc;
    char **argv;
    RwV2d pos;
    MSG message;
    WINDOWPLACEMENT placement;
    STICKYKEYS savedStickyKeys;
    STICKYKEYS stickyKeys;
    bool8 firstRun = true;
    int i;

    SystemParametersInfoA(0x2001, 0, 0, SPIF_SENDCHANGE);

    if (isAlreadyRunning())
    {
        return FALSE;
    }

    if (RsEventHandler(rsINITIALIZE, NULL) == rsEVENTERROR)
    {
        return FALSE;
    }

    if (!InitApplication(instance))
    {
        return FALSE;
    }

    char *commandLine = GetCommandLineA();

    argv = CommandLineToArgv(commandLine, &argc);

    for (i = 1; i < argc; i++)
    {
        RsEventHandler(rsPREINITCOMMANDLINE, argv[i]);
    }

    PSGLOBAL(m_field0) = InitInstance(instance);

    if (!PSGLOBAL(m_field0))
    {
        return FALSE;
    }

    PSGLOBAL(m_field4) = instance;

    ControlsManager.MakeControllerActionsBlank();
    ControlsManager.InitDefaultControlConfiguration();

    if (SUCCEEDED(unused_DiCreate8()))
    {
        DInput_InitMouseDevice(false);
        diPadInit();
    }

    ControlsManager.InitDefaultControlConfigMouse(MousePointerStateHelper.GetMouseSetUp(),
                                                  FrontEndMenuManager.m_ControlMethod == 0);

    if (!RsEventHandler(rsRWINITIALIZE, PSGLOBAL(m_field0)))
    {
        DestroyWindow((HWND)PSGLOBAL(m_field0));
        RsEventHandler(rsTERMINATE, NULL);
        return FALSE;
    }

    if (unk_c92118)
    {
        if (PSGLOBAL(fullScreen))
        {
            SetWindowLongA((HWND)PSGLOBAL(m_field0), GWL_STYLE, WS_POPUP);
            SetWindowPos((HWND)PSGLOBAL(m_field0), NULL, 0, 0, 0, 0,
                         SWP_FRAMECHANGED | SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER);
        }
    }
    else
    {
        SetWindowLongA((HWND)PSGLOBAL(m_field0), GWL_STYLE, WS_POPUP);
        SetWindowPos((HWND)PSGLOBAL(m_field0), NULL, 0, 0, 0, 0,
                     SWP_FRAMECHANGED | SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER);
    }

    for (i = 1; i < argc; i++)
    {
        RsEventHandler(rsCOMMANDLINE, argv[i]);
    }

    {
        RwRect rect;

        rect.x = 0;
        rect.y = 0;
        rect.w = RsGlobal.screenWidth;
        rect.h = RsGlobal.screenHeight;

        RsEventHandler(rsCAMERASIZE, &rect);
    }

    SystemParametersInfoA(0x11, 0, 0, SPIF_SENDCHANGE);
    SystemParametersInfoA(0x56, 0, 0, SPIF_SENDCHANGE);
    SystemParametersInfoA(0x55, 0, 0, SPIF_SENDCHANGE);

    savedStickyKeys.cbSize = sizeof(STICKYKEYS);
    stickyKeys.cbSize = sizeof(STICKYKEYS);

    SystemParametersInfoA(SPI_GETSTICKYKEYS, sizeof(STICKYKEYS), &savedStickyKeys, SPIF_SENDCHANGE);

    stickyKeys.dwFlags = 0x100;

    SystemParametersInfoA(SPI_SETSTICKYKEYS, sizeof(STICKYKEYS), &stickyKeys, SPIF_SENDCHANGE);

    ShowWindow((HWND)PSGLOBAL(m_field0), cmdShow);
    UpdateWindow((HWND)PSGLOBAL(m_field0));

    CFileMgr::SetDirMyDocuments();

    int file = CFileMgr::OpenFile("gta_sa.set", "rb");

    if (file)
    {
        if (!ControlsManager.LoadSettings(file))
        {
            ControlsManager.ReinitControls();
        }

        CFileMgr::CloseFile(file);
    }

    CFileMgr::SetDir("");

    SetErrorMode(SEM_FAILCRITICALERRORS);

    while (true)
    {
        pos.x = RsGlobal.screenWidth * 0.5f;
        pos.y = RsGlobal.screenHeight * 0.5f;

        unk_c920e8 = TRUE;

        RsMouseSetPos(&pos);

        placement.length = sizeof(WINDOWPLACEMENT);

        gamma.init();

        while (!RsGlobal.quit && !FrontEndMenuManager.m_WantsToRestartGame)
        {
            if (PeekMessageA(&message, NULL, 0, 0, PM_REMOVE | PM_NOYIELD))
            {
                if (message.message == WM_QUIT)
                {
                    break;
                }

                TranslateMessage(&message);
                DispatchMessageA(&message);
            }
            else if (ForegroundApp)
            {
                switch (gGameState)
                {
                case 0:
                    CLoadingScreen::LoadSplashes(true, false);
                    CLoadingScreen::Init(true, true);
                    CLoadingScreen::DoPCTitleFadeIn();
                    CLoadingScreen::DoPCTitleFadeOut();
                    CLoadingScreen::Shutdown(false);
                    CLoadingScreen::LoadSplashes(true, true);
                    CLoadingScreen::Init(true, true);
                    CLoadingScreen::DoPCTitleFadeIn();
                    CLoadingScreen::DoPCTitleFadeOut();
                    CLoadingScreen::Shutdown(false);
                    gGameState = 1;
                    break;

                case 1:
                    if (!dontCreateVideoPlayer)
                    {
                        CreateVideoPlayer(cmdShow, "movies\\Logo.mpg");
                    }

                    gGameState = 2;
                    break;

                // FAKEMATCH (#2252): one copy of the skip test per state, which cross-jumping merges into the one block
                // both table entries point at. With one body under both labels cl puts `add esp, 4` ahead of `mov ecx,
                // eax` after the first GetPad(0) (5 bytes)
                case 2:
                    CPad::UpdatePads();

                    if (dontCreateVideoPlayer || ControlsManager.GetJoyButtonJustDown() ||
                        CPad::GetPad(0)->NewState.CheckForInput() || CPad::GetPad(0)->GetLeftMouseButtonJustDown() ||
                        CPad::GetPad(0)->GetReturnJustDown() || CPad::GetPad(0)->GetKeyJustDown(' ') ||
                        CPad::GetPad(0)->GetAltJustDown() || CPad::GetPad(0)->GetTabJustDown())
                    {
                        gGameState++;
                    }

                    break;

                case 4:
                    CPad::UpdatePads();

                    if (dontCreateVideoPlayer || ControlsManager.GetJoyButtonJustDown() ||
                        CPad::GetPad(0)->NewState.CheckForInput() || CPad::GetPad(0)->GetLeftMouseButtonJustDown() ||
                        CPad::GetPad(0)->GetReturnJustDown() || CPad::GetPad(0)->GetKeyJustDown(' ') ||
                        CPad::GetPad(0)->GetAltJustDown() || CPad::GetPad(0)->GetTabJustDown())
                    {
                        gGameState++;
                    }

                    break;

                case 3:
                    if (mediaControl)
                    {
                        mediaControl->Stop();
                    }

                    ReleaseVideoPlayer();

                    if (FrontEndMenuManager.m_field7c == LANG_FRENCH || FrontEndMenuManager.m_field7c == LANG_GERMAN)
                    {
                        CreateVideoPlayer(cmdShow, "movies\\GTAtitlesGER.mpg");
                    }
                    else
                    {
                        CreateVideoPlayer(cmdShow, "movies\\GTAtitles.mpg");
                    }

                    gGameState = 4;
                    break;

                case 5:
                    if (mediaControl)
                    {
                        mediaControl->Stop();
                    }

                    ReleaseVideoPlayer();

                    CLoadingScreen::Init(true, false);
                    CLoadingScreen::DoPCTitleFadeIn();

                    if (!CGame::InitialiseEssentialsAfterRW())
                    {
                        RsGlobal.quit = TRUE;
                    }

                    CGame::InitialiseCoreDataAfterRW();

                    gGameState = 6;

                    isAnisotropySupported();
                    break;

                case 6:
                    FrontEndMenuManager.m_field33 = true;
                    FrontEndMenuManager.m_MainMenu = true;

                    if (videoModeNotSelected)
                    {
                        FrontEndMenuManager.m_PrefsResolution = GcurSelVM;
                        FrontEndMenuManager.m_PrefsResolutionDisp = GcurSelVM;
                        videoModeNotSelected = FALSE;
                    }

                    gGameState = 7;

                    CLoadingScreen::DoPCTitleFadeOut();
                    break;

                case 7:
                    GetWindowPlacement((HWND)PSGLOBAL(m_field0), &placement);

                    if (placement.showCmd != SW_SHOWMINIMIZED)
                    {
                        RsEventHandler(rsFRONTENDIDLE, NULL);
                    }

                    if (FrontEndMenuManager.m_field5c && !FrontEndMenuManager.WantsToLoad)
                    {
                        break;
                    }

                    gGameState = 8;

                    if (!FrontEndMenuManager.WantsToLoad)
                    {
                        break;
                    }

                case 8:
                    AudioEngine.StartLoadingTune();
                    InitialiseGame();
                    gGameState = 9;
                    FrontEndMenuManager.m_MainMenu = false;
                    AudioEngine.InitialisePostLoading();
                    break;

                case 9:
                {
                    float cycles = (float)CTimer::GetCurrentTimeInCycles();
                    float ms = cycles / (float)CTimer::GetCyclesPerMillisecond();

                    if (unk_c920e8)
                    {
                        if ((!FrontEndMenuManager.m_PrefsFrameLimiter && CReplay::Mode != 1 &&
                             !AudioEngine.IsBeatInfoPresent()) ||
                            1000.0f / RsGlobal.maxFPS < ms)
                        {
                            RsEventHandler(rsIDLE, (void *)TRUE);
                        }
                    }

                    break;
                }
                }

                if (!unk_c920ec)
                {
                    unk_c920ec = TRUE;
                }
            }
            else
            {
                if (unk_c920ec == TRUE)
                {
                    unk_c920ec = FALSE;
                }

                Sleep(100);
            }
        }

        unk_c920e8 = FALSE;

        FrontEndMenuManager.UnloadTextures();

        if (!FrontEndMenuManager.m_WantsToRestartGame)
        {
            break;
        }

        CCheat::ResetCheats();
        CPad::StopPadsShaking();
        CTimer::Stop();

        if (FrontEndMenuManager.WantsToLoad)
        {
            CGame::ShutDownForRestart();
            CGame::InitialiseWhenRestarting();
            FrontEndMenuManager.WantsToLoad = false;
        }
        else if (firstRun)
        {
            CTimer::Stop();
            gGameState = FrontEndMenuManager.m_field5e == 1 ? 6 : 8;
        }
        else
        {
            CCheat::ResetCheats();
            CGame::ShutDownForRestart();
            CTimer::Stop();
            CGame::InitialiseWhenRestarting();
        }

        firstRun = false;
        FrontEndMenuManager.m_field5e = false;
        FrontEndMenuManager.m_WantsToRestartGame = false;
    }

    if (gGameState == 9)
    {
        CGame::Shutdown();
    }

    AudioEngine.Shutdown();
    FreeVideoModeList();
    RsEventHandler(rsRWTERMINATE, NULL);
    DestroyWindow((HWND)PSGLOBAL(m_field0));
    RsEventHandler(rsTERMINATE, NULL);
    free(argv);
    ShowCursor(TRUE);
    SystemParametersInfoA(SPI_SETSTICKYKEYS, sizeof(STICKYKEYS), &savedStickyKeys, SPIF_SENDCHANGE);
    SystemParametersInfoA(0x56, 1, 0, SPIF_SENDCHANGE);
    SystemParametersInfoA(0x55, 1, 0, SPIF_SENDCHANGE);
    SystemParametersInfoA(0x11, 1, 0, SPIF_SENDCHANGE);
    CMemoryMgr::Shutdown();
    SetErrorMode(0);

    return message.wParam;
}

// FAKEMATCH (#2929): sub_747150 is written as a free function with its placeholder name: nothing in the exe
// refers to it, so its class, name and parameter are unknown, and only its address puts it here. It clears bit 29 of a
// dword, a WM_KEY lParam's context code, read through a pointer whose type nobody names.
UInt32 sub_747150(const UInt32 *p)
{
    return *p & ~0x20000000;
}

// FAKEMATCH (#2929): sub_747130 is written as a free function with its placeholder name, as sub_747150 is: nothing in
// the exe refers to it. It tests bit 24 of a dword, a WM_KEY lParam's extended-key flag. Only the ternary gives the
// original's `and al, 1`: `(n >> 24) & 1` and `(n & 0x1000000) != 0` give `and eax, 1`.
bool sub_747130(UInt32 n)
{
    return n & 0x1000000 ? true : false;
}

// FAKEMATCH (#2929): sub_747140 is written as a free function with its placeholder name, as sub_747150 is: nothing in
// the exe refers to it. It reads byte 2 of what its argument points to, a WM_KEY lParam's scan code, as
// a signed char (char is unsigned here, /J), and the AND unsigned, as only that keeps the original's `movsx` before
// `and eax, 0FFh`: an `int` AND, `p[2] & 0xFF`, folds both into a `movzx`.
UInt32 sub_747140(const Int8 *p)
{
    return (UInt32)p[2] & 0xFF;
}

// FAKEMATCH (#2950): sub_744DC0 is the copy of a thiscall getter of an unknown class's first byte (`mov al, [ecx]`),
// among osw.cpp's header inline copies, which nothing in the exe calls. Without the class it's a free function with its
// placeholder name, and `__fastcall` passes its object in ecx as `this` would be.
char __fastcall sub_744DC0(const char *p)
{
    return *p;
}
