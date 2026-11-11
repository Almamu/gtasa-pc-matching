/* only _rwCPUGetOSName's draft uses these */
#ifdef NONMATCHING
#include <string.h>

#include <windows.h>
#endif

#include <rwcore.h>

/* CPU feature queries (the SDK's driver/common/cpuext.obj in rwcore.lib, stamped 48 build 9044, which has the same bytes
   as the game). Android's cpuext.cpp has the names and signatures, with no x86 to ask; the bodies are inline cpuid from
   the asm */

RwBool _rwCPUHaveMMX(void)
{
    RwUInt32 features = 0;
    RwBool result = FALSE;

    /* whether EFLAGS' ID bit can be toggled, which is whether there's cpuid. pushf and popf are the 16-bit forms, as in
       the original, so this only ever sees the low word of EFLAGS */
    __asm
    {
        push ebx
        pushf
        pop eax
        mov ebx, eax
        xor eax, 0x00200000
        push eax
        popf
        pushf
        pop eax
        xor eax, ebx
        je noCPUID
        mov features, 1
    noCPUID:
        push ebx
        popf
        pop ebx
    }

    if (features)
    {
        features = 0;

        __asm
        {
            mov eax, 1
            xor ebx, ebx
            xor ecx, ecx
            xor edx, edx
            cpuid
            mov features, edx
        }

        result = (features & 0x00800000) != 0;
    }

    return result;
}

RwBool _rwCPUHaveSSE(void)
{
    RwUInt32 features = 0;
    RwBool result = FALSE;

    __asm
    {
        push ebx
        pushf
        pop eax
        mov ebx, eax
        xor eax, 0x00200000
        push eax
        popf
        pushf
        pop eax
        xor eax, ebx
        je noCPUID
        mov features, 1
    noCPUID:
        push ebx
        popf
        pop ebx
    }

    if (features)
    {
        features = 0;

        __asm
        {
            mov eax, 1
            xor ebx, ebx
            xor ecx, ecx
            xor edx, edx
            cpuid
            mov features, edx
        }

        result = (features & 0x06000000) != 0;
    }

    return result;
}

RwBool _rwCPUHaveSSE2(void)
{
    RwUInt32 features = 0;
    RwBool result = FALSE;

    __asm
    {
        push ebx
        pushf
        pop eax
        mov ebx, eax
        xor eax, 0x00200000
        push eax
        popf
        pushf
        pop eax
        xor eax, ebx
        je noCPUID
        mov features, 1
    noCPUID:
        push ebx
        popf
        pop ebx
    }

    if (features)
    {
        features = 0;

        __asm
        {
            mov eax, 1
            xor ebx, ebx
            xor ecx, ecx
            xor edx, edx
            cpuid
            mov features, edx
        }

        result = (features & 0x04000000) != 0;
    }

    return result;
}

#ifdef NONMATCHING
/* Draft: the SDK's cpuext.obj has the game's bytes. The only difference is the last test, of bit 31, which its compiler
   makes and/neg/sbb/neg (as for SSE's two bits) where cl 13 makes it a shr by 31 */
RwBool _rwCPUHave3DNow(void)
{
    RwUInt32 features = 0;
    RwBool result = FALSE;

    __asm
    {
        push ebx
        pushf
        pop eax
        mov ebx, eax
        xor eax, 0x00200000
        push eax
        popf
        pushf
        pop eax
        xor eax, ebx
        je noCPUID
        mov features, 1
    noCPUID:
        push ebx
        popf
        pop ebx
    }

    if (features)
    {
        features = 0;

        /* whether there are extended functions */
        __asm
        {
            mov eax, 0x80000000
            xor ebx, ebx
            xor ecx, ecx
            xor edx, edx
            cpuid
            cmp eax, 0x80000000
            jbe noExtended
            mov features, 1
        noExtended:
        }

        if (features)
        {
            features = 0;

            __asm
            {
                mov eax, 0x80000001
                xor ebx, ebx
                xor ecx, ecx
                xor edx, edx
                cpuid
                mov features, edx
            }

            result = (features & 0x80000000) != 0;
        }
    }

    return result;
}
#endif

#ifdef NONMATCHING
/* The operating system's name and version, as text: in the SDK's object, not in Android's.
   Draft: the code is the original's, but cl aligns the frame (push ebp / mov ebp, esp / and esp, -8, 0xa4 bytes of
   locals) where the original has a plain sub esp, 9Ch, so every stack offset is 4 off. It's the memset of osvi:
   without it the frame isn't aligned (docs/symptoms/2026-11-11-1137-a-memset-local-can-align-the-frame.md) */
RwBool _rwCPUGetOSName(RwChar *osName)
{
    OSVERSIONINFOEX osvi;
    BOOL bOsVersionInfoEx;

    osName[0] = '\0';

    memset(&osvi, 0, sizeof(OSVERSIONINFOEX));
    osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEX);

    if (!(bOsVersionInfoEx = GetVersionEx((OSVERSIONINFO *)&osvi)))
    {
        osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
        if (!GetVersionEx((OSVERSIONINFO *)&osvi))
        {
            return FALSE;
        }
    }

    switch (osvi.dwPlatformId)
    {
        case VER_PLATFORM_WIN32_NT:
        {
            if (osvi.dwMajorVersion == 5 && osvi.dwMinorVersion == 2)
            {
                osName += rwsprintf(osName, "Microsoft Windows .NET Server 2003 family, ");
            }
            else if (osvi.dwMajorVersion == 5 && osvi.dwMinorVersion == 1)
            {
                osName += rwsprintf(osName, "Microsoft Windows XP ");
            }
            else if (osvi.dwMajorVersion == 5 && osvi.dwMinorVersion == 0)
            {
                osName += rwsprintf(osName, "Microsoft Windows 2000 ");
            }
            else if (osvi.dwMajorVersion <= 4)
            {
                osName += rwsprintf(osName, "Microsoft Windows NT ");
            }

            if (osvi.dwMajorVersion <= 4)
            {
                osName += rwsprintf(osName, "%d.%d ", osvi.dwMajorVersion, osvi.dwMinorVersion);
            }

            if (bOsVersionInfoEx && osvi.wServicePackMajor)
            {
                if (osvi.wServicePackMinor)
                {
                    rwsprintf(osName, "Service Pack %d.%d", osvi.wServicePackMajor, osvi.wServicePackMinor);
                }
                else
                {
                    rwsprintf(osName, "Service Pack %d", osvi.wServicePackMajor);
                }
            }
            break;
        }

        case VER_PLATFORM_WIN32_WINDOWS:
        {
            if (osvi.dwMajorVersion == 4 && osvi.dwMinorVersion == 0)
            {
                osName += rwsprintf(osName, "Microsoft Windows 95 ");
                if (osvi.szCSDVersion[1] == 'C' || osvi.szCSDVersion[1] == 'B')
                {
                    rwsprintf(osName, "OSR2 ");
                }
            }
            else if (osvi.dwMajorVersion == 4 && osvi.dwMinorVersion == 10)
            {
                osName += rwsprintf(osName, "Microsoft Windows 98 ");
                if (osvi.szCSDVersion[1] == 'A')
                {
                    rwsprintf(osName, "SE ");
                }
            }
            else if (osvi.dwMajorVersion == 4 && osvi.dwMinorVersion == 90)
            {
                rwsprintf(osName, "Microsoft Windows Millennium Edition");
            }
            break;
        }
    }

    return TRUE;
}
#endif
