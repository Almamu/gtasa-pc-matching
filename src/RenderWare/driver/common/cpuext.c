/* only the _rwCPUGetCPUName and _rwCPUGetOSName drafts use these */
#ifdef NONMATCHING
#include <string.h>

#include <windows.h>
#endif

#include <rwcore.h>

/* CPU feature queries (the SDK's driver/common/cpuext.obj in rwcore.lib, stamped 48 build 9044, which has the same bytes
   as the game). Android's cpuext.cpp has the names and signatures, with no x86 to ask; the bodies are inline cpuid from
   the asm */

#ifdef NONMATCHING
/* The processor's name, as text: the brand string where cpuid has one, or else a name from the vendor, family and
   model. Android's cpuext.cpp has the signature, with no x86 to ask; the body is from the asm, and the SDK's
   cpuext.obj (48 build 9044) has the game's bytes.
   Draft: everything but AMD's family 6 is the original's. The SDK object's labels show `case 4:` and `default:` share
   one block ($L20467), but its compiler still gives case 4 a jump table entry (cases 1 to 4), where cl drops it and
   makes a dec/je chain of cases 1 to 3. Giving case 4 a body of its own (the same strcpy) brings back the table and the
   function's size, but the three blocks there then load the string with ecx and edx swapped */
void _rwCPUGetCPUName(RwChar *cpuName)
{
    RwInt32 result;

    cpuName[0] = '\0';
    result = 0;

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
        mov result, 1
    noCPUID:
        push ebx
        popf
        pop ebx
    }

    if (result)
    {

        result = 0;

        /* the brand string, with its leading spaces taken off, or else the vendor's name, which only that sets result for */
        __asm
        {
            mov eax, 0x80000000
            xor ebx, ebx
            xor ecx, ecx
            xor edx, edx
            cpuid
            cmp eax, 0x80000004
            jb noBrand
            mov edi, cpuName
            mov eax, 0x80000002
            cpuid
            mov [edi], eax
            mov [edi + 4], ebx
            mov [edi + 8], ecx
            mov [edi + 12], edx
            mov eax, 0x80000003
            cpuid
            mov [edi + 16], eax
            mov [edi + 20], ebx
            mov [edi + 24], ecx
            mov [edi + 28], edx
            mov eax, 0x80000004
            cpuid
            mov [edi + 32], eax
            mov [edi + 36], ebx
            mov [edi + 40], ecx
            mov [edi + 44], edx
            mov byte ptr [edi + 48], 0
            xor edx, edx
        skipSpaces:
            mov al, [edi + edx]
            cmp al, ' '
            jne spacesSkipped
            inc edx
            jmp skipSpaces
        spacesSkipped:
            test edx, edx
            je done
            lea esi, [edi + edx]
            mov ecx, 49
            sub ecx, edx
            rep movsb
            jmp done
        noBrand:
            mov eax, 0
            xor ebx, ebx
            xor ecx, ecx
            xor edx, edx
            cpuid
            mov eax, cpuName
            mov [eax], ebx
            mov [eax + 4], edx
            mov [eax + 8], ecx
            mov byte ptr [eax + 12], 0
            mov result, 1
        done:
        }


        if (result)
        {
            RwInt32 family;
            RwInt32 model;
            RwInt32 haveCPUID;
            RwInt32 *pFamily;
            RwInt32 *pModel;

            pModel = &model;
            pFamily = &family;
            family = 0;
            model = 0;
            haveCPUID = 0;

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
                je noCPUID2
                mov haveCPUID, 1
            noCPUID2:
                push ebx
                popf
                pop ebx
            }

            if (haveCPUID)
            {
                /* the extended signature if there is one, or else the standard one */
                __asm
                {
                    mov eax, 0x80000000
                    xor ebx, ebx
                    xor ecx, ecx
                    xor edx, edx
                    cpuid
                    cmp eax, 0x80000001
                    jb standard
                    mov eax, 0x80000001
                    xor ebx, ebx
                    xor ecx, ecx
                    xor edx, edx
                    cpuid
                    test eax, eax
                    jne haveSignature
                standard:
                    mov eax, 1
                    xor ebx, ebx
                    xor ecx, ecx
                    xor edx, edx
                    cpuid
                haveSignature:
                    mov ebx, eax
                    mov esi, pFamily
                    mov edi, pModel
                    shr eax, 8
                    shr ebx, 4
                    and eax, 0x0f
                    and ebx, 0x0f
                    mov [esi], eax
                    mov [edi], ebx
                }
            }

            if (!memcmp(cpuName, "GenuineIntel", 12))
            {
                switch (family)
                {
                    case 4:
                        strcpy(cpuName, "Intel 486");
                        break;
                    case 5:
                        if (model == 4 || model == 8)
                        {
                            strcpy(cpuName, "Intel Pentium MMX");
                        }
                        else
                        {
                            strcpy(cpuName, "Intel Pentium");
                        }
                        break;
                    case 6:
                        switch (model)
                        {
                            case 0:
                            case 1:
                                strcpy(cpuName, "Intel Pentium Pro");
                                break;
                            case 3:
                            case 5:
                                strcpy(cpuName, "Intel Pentium II");
                                break;
                            case 6:
                                strcpy(cpuName, "Intel Celeron");
                                break;
                            case 7:
                            case 8:
                                strcpy(cpuName, "Intel Pentium III");
                                break;
                            case 10:
                                strcpy(cpuName, "Intel Pentium III Xeon");
                                break;
                        }
                        break;
                    case 15:
                        strcpy(cpuName, "Intel Pentium 4");
                        break;
                }
            }
            else if (!memcmp(cpuName, "AuthenticAMD", 12) || !memcmp(cpuName, "AMD ISBETTER", 12))
            {
                switch (family)
                {
                    case 4:
                        strcpy(cpuName, "AMD 486");
                        break;
                    case 5:
                        switch (model)
                        {
                            case 0:
                            case 1:
                            case 2:
                            case 3:
                                strcpy(cpuName, "AMD K5");
                                break;
                            case 4:
                            case 5:
                            case 6:
                            case 7:
                                strcpy(cpuName, "AMD K6");
                                break;
                            case 8:
                                strcpy(cpuName, "AMD K6 2");
                                break;
                            case 9:
                            case 13:
                                strcpy(cpuName, "AMD K6 III");
                                break;
                        }
                        break;
                    case 6:
                        switch (model)
                        {
                            case 1:
                            case 2:
                                strcpy(cpuName, "AMD Athlon");
                                break;
                            case 3:
                                strcpy(cpuName, "AMD Duron");
                                break;
                            case 4:
                            default:
                                strcpy(cpuName, "AMD Athlon");
                                break;
                        }
                        break;
                }
            }
        }
    }
}
#endif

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

/* FAKEMATCH (#1772): features signed and bit 31 as (1 << 31), where the other three tests have an RwUInt32 and a hex
   mask. With those, cl 13 makes the test of bit 31 a shr by 31, where the original (and the SDK's cpuext.obj) makes it
   and/neg/sbb/neg as for the other bits; a signed and keeps that */
RwBool _rwCPUHave3DNow(void)
{
    RwInt32 features = 0;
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

            result = (features & (1 << 31)) != 0;
        }
    }

    return result;
}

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
