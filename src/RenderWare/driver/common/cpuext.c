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
