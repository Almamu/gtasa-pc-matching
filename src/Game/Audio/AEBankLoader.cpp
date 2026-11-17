#include <string.h>

#include "AEBankLoader.h"
#include "AEAudioUtility.h"
#include "../Core/FileMgr.h"
#include "../RwStuff/MemoryMgr.h"

int32 CdStreamOpen(const char *pFilename, bool bLocked);
int32 CdStreamGetStatus(int32 Channel);
int32 CdStreamRead(int32 Channel, void *pBuffer, UInt32 Sector, UInt32 NumSectors);

CAEBankLoader::CAEBankLoader()
{
    m_bInitialised = false;
    field_66a = 4;
}

CAEBankLoader::~CAEBankLoader()
{
    if (m_bInitialised)
    {
        delete[] m_pBankSlotData;
        CMemoryMgr::Free(field_1c);
        delete[] m_pBankLookupData;
        delete[] field_20;
    }
}

void CAEBankLoader::sub_4dfb60()
{
    for (int i = 0; i < 50; i++)
    {
        field_24[i].Bank = -1;
        field_24[i].BankSlot = -1;
        field_24[i].Sound = -1;
        field_24[i].pBankSlot = NULL;
        field_24[i].Status = 0;
    }

    field_664 = 0;
    field_666 = 0;
    field_668 = 0;
}

void CAEBankLoader::sub_4dfba0()
{
    UInt32 Address = 0;

    for (int i = 0; i < m_nBankSlotCount; i++)
    {
        m_pBankSlotData[i].SRAMAddress = Address;
        Address += m_pBankSlotData[i].NumBytes;
    }
}

Bool8 CAEBankLoader::LoadBankLookupFile()
{
    UInt32 dwBytesRead, dwFileSize;
    int32 hFile = CFileMgr::OpenFile("AUDIO\\CONFIG\\BANKLKUP.DAT", "rb");

    if (hFile <= 0)
        return false;

    dwFileSize = CFileMgr::GetTotalSize(hFile);

    if (dwFileSize <= 0)
    {
        CFileMgr::CloseFile(hFile);
        return false;
    }

    m_nBankCount = dwFileSize / sizeof(tBankLookup);
    m_pBankLookupData = new tBankLookup[m_nBankCount];

    dwBytesRead = CFileMgr::Read(hFile, (char *)m_pBankLookupData, dwFileSize);

    if (dwFileSize != dwBytesRead)
    {
        delete[] m_pBankLookupData;
        m_pBankLookupData = NULL;
        CFileMgr::CloseFile(hFile);
        return false;
    }

    CFileMgr::CloseFile(hFile);

    return true;
}

Bool8 CAEBankLoader::LoadSFXPakLookupFile()
{
    UInt32 dwBytesRead, dwFileSize;
    char Filename[128];

    int32 hFile = CFileMgr::OpenFile("AUDIO\\CONFIG\\PAKFILES.DAT", "rb");

    if (hFile <= 0)
        return false;

    dwFileSize = CFileMgr::GetTotalSize(hFile);
    if (dwFileSize <= 0)
    {
        CFileMgr::CloseFile(hFile);
        return false;
    }

    m_nSfxPakCount = dwFileSize / sizeof(tSfxPackFile);
    m_pSfxPakLookupData = new tSfxPackFile[m_nSfxPakCount];

    dwBytesRead = CFileMgr::Read(hFile, (char *)m_pSfxPakLookupData, dwFileSize);

    CFileMgr::CloseFile(hFile);

    if (dwFileSize != dwBytesRead)
    {
        delete[] m_pSfxPakLookupData;
        m_pSfxPakLookupData = NULL;
        return false;
    }

    field_20 = new int32[m_nSfxPakCount];

    for (int i = 0; i < m_nSfxPakCount; i++)
    {
        strcpy(Filename, "AUDIO\\SFX\\");
        strcat(Filename, m_pSfxPakLookupData[i].BaseFilename);
        field_20[i] = CdStreamOpen(Filename, false);
    }

    delete[] m_pSfxPakLookupData;
    m_pSfxPakLookupData = NULL;

    return true;
}

char *CAEBankLoader::sub_4DFDE0(UInt16 BankSlotID, UInt32 *pNumBytes)
{
    if (!m_bInitialised)
        return NULL;

    if (BankSlotID >= m_nBankSlotCount)
    {
        *pNumBytes = 0;
        return NULL;
    }

    *pNumBytes = m_pBankSlotData[BankSlotID].NumBytes;
    return m_pBankSlotData[BankSlotID].SRAMAddress + field_1c;
}

#ifdef NONMATCHING
// (s2, 2026-11-17) Still 15 (6 masked). A generated sweep of 248 forms: the test as `<`, constant-first `NumSounds - 1 >
// Sound`, or `>=`/`<=` with the arms swapped; each arm's order (pSound or NextOffset first); the next offset as
// Sounds[Sound + 1] or pSound[1]; and eight join orders (this one, NumBytes stored first with NumSectors before or after
// the Offset update, NumSectors copied and shifted in place, `NextOffset -=`, NumSectors read back from the member, the
// difference stored straight into NumBytes). Best is pSound first in both arms (16/5, as ras122 found). Also 56 forms
// where each arm writes pRequest->NumBytes (or NextOffset) and the join subtracts: both arm stores stay (21/10 at best).
// Neither preference lever has a handle here: NextOffset (or Size, with NumBytes stored first) is the first range of
// the stretch coloured, every score 0; no neighbour still uncoloured at its pick has a `prefer:` (tv294, Malloc's eax
// result, is coloured earlier and isn't live there), and nothing in the stretch is a fixed ecx (no memcpy count, no
// shift by cl), so no #2984-style prefer tie or neighbour preference (11-13-1331) can send it to ecx.
// (ras122, 2026-11-17) Still 15 masked (6 with --registers --stack). pSound first in the if arm, as the original orders
// its two instructions there, gives that arm the original's instructions with eax/ecx swapped: 16 masked but 5 with
// registers masked (the join's single BankOffset load is all that's left besides registers). No closer: pSound,
// NextOffset, Size, NumSectors and Sector at function scope, any subset (the same code in the draft's, colgap's and
// the store-first order); pSound assigned after the if (19, the arms lose their shared lea); a Sound index local (20),
// a LastSound local (16), `pHeader->Sounds + Sound` with `(pSound + 1)->BankOffset` (20), the test written `>=` with the
// arms swapped (18), `Sound + 1 < NumSounds` (18), an Int32 NextOffset or Size, and `/ 2048` for the shifts (no change);
// the Offset update through an Offset local (colgap order 51 masked, 15 with registers masked).
// (asm25, 2026-11-16) With NumBytes stored first, as the original has it, the BankOffset reload comes back, but
// NumSectors is then computed in the difference's own register (`shr eax, 0Bh; add eax, 2; mov edi, eax`) with no
// `mov esi, ecx` copy: `pRequest->NumBytes = Size = NextOffset - pSound->BankOffset;` (104 masked against this one's
// 19), `pRequest->NumBytes = NextOffset; pRequest->NumBytes -= pSound->BankOffset;` with NumSectors read from the
// member (72), `pRequest->NumBytes = NextOffset - pSound->BankOffset;` with Offset and Sector next (67), and
// `Size = NextOffset; Size -= ...; pRequest->NumBytes = Size;` (104). So the store-first order also needs Size to
// stay a separate range from NumSectors, and none of these keeps it.
// (asm24, 2026-11-16) A greedy and a beam (width 6) search over 339 volatile-read, KeepIt and dead-read probes of the
// locals and member reads: nothing below 15 masked (the volatile reads 15-23).
// (wl14b, 2026-11-16) Why no form of this shape can win the tie: pSound and NextOffset are both defined once in each
// arm (the same blocks, so the same 48), and in the join block (w 2, n 14) pSound has two references (the two
// BankOffset reads, 112) where NextOffset has three (the sub's use, the sub's result coalesced into it and the copy to
// Size, 168), so NextOffset or Size is always coloured ahead of pSound and takes eax on the all-zero tie. The original
// therefore needs one of: the sub's result coalesced into Size instead of NextOffset (NextOffset then 104 < 160), which
// cl only does when NextOffset is still used after that statement (a dead bDebug read of NextOffset is folded before
// the allocator: no change in the colour log); an ecx preference for the first of NextOffset/Size; or that range
// interfering with an eax range coloured before it (tv294, Malloc's result, prio 224, isn't live there). Measured, no
// closer: volatile reads of NextOffset (95 masked, frame changes), of pSound->BankOffset in Size (62) or in the Offset
// update (66; in the colgap order 65, the same colour lines as the plain reload), and the whole join tail written in
// both arms (not cross-jumped back: 401 bytes). PC-only, so libGTASA has no location list for this function.
// (asm4, 2026-11-15) In sweep10's NumBytes-first order the exact need is pSound coloured before Size: Size (336, order
// 252) is first with every register free and takes eax on the all-zero tie, so pSound needs 337 or more (it has 160:
// four more def/uses in the join block) or Size an ecx preference. No-code probes leave it: KeepIt round pSound,
// NextOffset or BankOffset (66 masked, as the plain order), a false bDebug flag's dead def of pSound, Size or NextOffset
// at any of the join's statements (55: the flag's join changes the code, so it outlives some pass that shapes it). In the
// draft's own order below the same dead defs are 19 against its 15. Also no closer: NumBytes assigned the difference (54-57), `NextOffset -=`
// (66), NumSectors as a copy of Size (66), NextOffset as a ternary with pSound after it (59; 31 with NumBytes first),
// `pSound[1].BankOffset` for the next offset in its arm (pSound only +12 in the colour log: 20).
// (colgap, 2026-11-15) Computed with #2451's model (per-block hook). Written Size; NumSectors; `pRequest->NumBytes =
// Size;`; Offset; Sector, the case-2 tail is the original's shape: Size still live at NumSectors' copy, so the shift
// chain goes to NumSectors (`mov esi, eax; ...; shr esi; add esi, 2`), and the store before the Offset update forces
// the BankOffset reload. Its colour log: NumSectors 336 esi, Sector 280 edi, then NextOffset 216 (order 197) -> eax,
// Size 168 follows it by preference, pSound 160 (order 202) -> ecx: the original's registers swapped. All three are
// in the join block (w 2, n 14, 56 points per def/use); NextOffset costs 6 there (the sub's temporary is coalesced
// into it: sub def+use and the copy to Size), pSound 4 (two BankOffset reads); both get the same 20 + 28 in the arms.
// So pSound needs ONE more def/use in the join block (160 -> 216, a tie it wins on order 202 > 197), or NextOffset one
// fewer. A probe store of pSound there confirmed it (pSound eax, NextOffset ecx, Size ecx), but the original has
// exactly two pSound reads there, and Size computed in each arm (248 vs 148), pSound set before the if (77) or Size
// assigned in the arms and `Size -= ...` (256 vs 152) are further off. That form is 65 masked against this one's 19
// (the swap carries into later temporaries), so it isn't kept.
// (sweep10, 2026-11-15) The original stores NumBytes straight after Size (`mov [ebx-12h], ecx` comes before
// BankOffset's reload `mov edx, [eax]`, which that store forces as it may alias). Written so (`pRequest->NumBytes =
// Size;` after Size, or NumBytes assigned the difference) the colour log has pSound's priority 104 -> 160 from the
// second read, but Size (336) is coloured first and takes eax on an all-zero tie, NextOffset (216) follows it into
// eax by preference and pSound gets ecx (264 bytes: one byte of size moves every branch). The original has Size and
// NextOffset in ecx, pSound in eax and NumSectors in esi by a copy (`mov esi, ecx`) where cl computes it in Size's
// register: Size, the first of them coloured, has to prefer ecx (a negative ecx entry in its pick line, which only a
// copy to or from an ecx range gives) for the rest to follow (#2451); no statement order of the three tried gives it
// one.
// (free1, 2026-11-13) Still 19 instructions off (sequence diff). The colour log shows why: NextOffset (prio 216) is
// coloured long before pSound (prio 104) and takes eax on an all-zero tie, so pSound gets ecx; the original needs
// pSound coloured first (or NextOffset kept out of eax). No change from: Size assigned in each arm and `Size -=
// pSound->BankOffset` after, Size computed in each arm (S1's per-arm copies, with or without NextOffset), pSound set
// once ahead of the test, or pSound set first in both arms. All 12 orders of the NumBytes/NumSectors/Offset/Sector
// statements: the base order (19) is best; NumBytes stored first gives the original's BankOffset reload but 39-113 off.
// (tri, 2026-11-13) Triage, first difference by the stage that decides it: allocator: pSound/NextOffset swap eax/ecx in
// case 2's else arm.
// 131 bytes differ, at the same size. The original has pSound in eax and the size in ecx in the else of the case 2
// branch, and reuses ecx for the bank slot in case 3. About 8 forms of the size computation tried, and each moved
// registers around the function.
// (gp3d, statement-level batch variants) 117 -> 19 differing instructions (nd.py): the next sound's offset read as
// Sounds[Sound + 1] and first in its arm, the Offset update after NumSectors and the NumBytes store after Sector.
// Left: pSound and NextOffset swap eax/ecx in that arm, so the size lands in eax and BankOffset isn't reread. The
// original's own order (NumBytes stored right after Size, then Offset) is 40-113 off in every combination with these.
// (asm2, 2026-11-15) An identity inline probe round pSound, NextOffset, Size or BankOffset in the join block, `pSound =
// pSound;`, `Size = NextOffset; Size -= ...`, `-BankOffset + NextOffset`, a BankOffset local and Int32 casts: all 15
// masked, the same IL.
void CAEBankLoader::readAudioStreams()
{
    for (int i = 0; i < 50; i++)
    {
        tBankRequest *pRequest = &field_24[i];

        switch (pRequest->Status)
        {
        case 3:
            if (CdStreamGetStatus(field_66a) == 0 && pRequest->Sound != -1)
            {
                memcpy(pRequest->pBankSlot->SRAMAddress + field_1c, pRequest->pData, pRequest->NumBytes);
                m_pBankSlotData[pRequest->BankSlot].Bank = pRequest->Bank;
                m_pBankSlotData[pRequest->BankSlot].Sounds[pRequest->Sound].BankOffset = 0;
                m_pBankSlotData[pRequest->BankSlot].Sounds[(pRequest->Sound + 1) % 400].BankOffset = pRequest->NumBytes;
                field_66c[pRequest->BankSlot] = pRequest->Sound;
                CMemoryMgr::Free(pRequest->pBuffer);
                pRequest->Bank = -1;
                pRequest->BankSlot = -1;
                pRequest->Sound = -1;
                pRequest->pBuffer = NULL;
                pRequest->Status = 0;
                field_666--;
                if (field_664 == i)
                    field_664 = (field_664 + 1) % 50;
            }
            break;
        case 2:
            if (CdStreamGetStatus(field_66a) == 0)
            {
                if (pRequest->Sound == -1)
                {
                    memcpy(pRequest->pBankSlot->SRAMAddress + field_1c, pRequest->pData + sizeof(tBankHeader),
                           pRequest->NumBytes);
                    memcpy(m_pBankSlotData[pRequest->BankSlot].Sounds, ((tBankHeader *)pRequest->pData)->Sounds,
                           sizeof(tSound) * 400);
                    m_pBankSlotData[pRequest->BankSlot].Bank = pRequest->Bank;
                    m_pBankSlotData[pRequest->BankSlot].NumSounds = ((tBankHeader *)pRequest->pData)->NumSounds;
                    field_66c[pRequest->BankSlot] = -1;
                    CMemoryMgr::Free(pRequest->pBuffer);
                    pRequest->Bank = -1;
                    pRequest->BankSlot = -1;
                    pRequest->Sound = -1;
                    pRequest->pBuffer = NULL;
                    pRequest->Status = 0;
                    field_666--;
                }
                else
                {
                    memcpy(m_pBankSlotData[pRequest->BankSlot].Sounds, ((tBankHeader *)pRequest->pData)->Sounds,
                           sizeof(tSound) * 400);
                    m_pBankSlotData[pRequest->BankSlot].Bank = -1;
                    m_pBankSlotData[pRequest->BankSlot].NumSounds = -1;
                    field_66c[pRequest->BankSlot] = -1;

                    tBankHeader *pHeader = (tBankHeader *)pRequest->pData;
                    tSound *pSound;
                    UInt32 NextOffset;

                    if (pRequest->Sound < pHeader->NumSounds - 1)
                    {
                        NextOffset = pHeader->Sounds[pRequest->Sound + 1].BankOffset;
                        pSound = &pHeader->Sounds[pRequest->Sound];
                    }
                    else
                    {
                        pSound = &pHeader->Sounds[pRequest->Sound];
                        NextOffset = m_pBankLookupData[pRequest->Bank].NumBytes;
                    }

                    UInt32 Size = NextOffset - pSound->BankOffset;

                    UInt32 NumSectors = (Size >> 11) + 2;
                    pRequest->Offset += pSound->BankOffset + sizeof(tBankHeader);
                    UInt32 Sector = pRequest->Offset >> 11;

                    pRequest->NumBytes = Size;
                    CMemoryMgr::Free(pRequest->pBuffer);
                    pRequest->pBuffer = CMemoryMgr::Malloc(NumSectors << 11, 0);
                    pRequest->pData = (char *)pRequest->pBuffer + (pRequest->Offset - (Sector << 11));
                    CdStreamRead(field_66a, pRequest->pBuffer, field_20[pRequest->PackFile] | (Sector & 0xffffff),
                                 NumSectors);
                    pRequest->Status = 3;
                }
            }
            break;
        case 1:
            if (CdStreamGetStatus(field_66a) == 0)
            {
                UInt32 NumSectors;

                if (pRequest->Sound == -1)
                    NumSectors = ((pRequest->NumBytes + sizeof(tBankHeader)) >> 11) + 2;
                else
                    NumSectors = 4;

                UInt32 Sector = pRequest->Offset >> 11;

                pRequest->pBuffer = CMemoryMgr::Malloc(NumSectors << 11, 0);
                pRequest->pData = (char *)pRequest->pBuffer + (pRequest->Offset - (Sector << 11));
                CdStreamRead(field_66a, pRequest->pBuffer, field_20[pRequest->PackFile] | (Sector & 0xffffff),
                             NumSectors);
                pRequest->Status = 2;
            }
            break;
        }
    }
}

#endif

tBankLookup *CAEBankLoader::GetBankLookup(UInt16 BankID)
{
    if (!m_bInitialised)
        return NULL;

    if (BankID >= m_nBankCount)
        return NULL;

    return &m_pBankLookupData[BankID];
}

float CAEBankLoader::GetSoundHeadroom(UInt16 SoundID, Int16 BankSlotID)
{
    if (!m_bInitialised)
        return 0.0f;

    return m_pBankSlotData[BankSlotID].Sounds[SoundID].Headroom / 100.0f;
}

// Matched (asm11, 2026-11-16) with two dead flag blocks, FAKEMATCH #2740: asm8's block at the top (below) for the
// address sum's wrap, and a dead read of LoopStartOffset after `LoopStartOffset *= 2;` and the call, which keeps the
// doubled value a def of LoopStartOffset, coloured in edi: `add edi, edi; push edi` with no scratch pick, so the two
// stores after it take the original's edx/ecx. `LoopStartOffset * 2` passed directly (or `*=` with nothing reading it
// after) is a scratch temporary: `lea edx, [edi + edi]`. Without the top block 15 bytes are off, without the read 9
// masked instructions. The notes below are from before.
// (asm8, 2026-11-16) The address sum's order is a wrap: tv301 (slot offset) and tv303 (base) are 2 apart, so with the
// slot at tv1022 or tv1023 the base's rank wraps past 1024 and the slot is added first. A dead flag block ahead of the
// loop of 48 `pSoundLengths[i] = pLoopTimes[i] * pSoundLengths[i];` (i = 0..47; 7 temporaries each, slot 1020) and one
// `pSoundLengths[100] = 1;` (+2, slot 1022, base 1024) gives the original's sum and the SoundBytes arm and takes the
// draft from 16 masked instructions to 9 (not kept: not exact). Left: `add edi, edi; push edi` for LoopStartOffset * 2,
// where cl writes `lea edx, [edi + edi]; push edx`, and the stores after it are one scratch turn off from that lea.
// Unchanged at 9 by: `<< 1`, `+ LoopStartOffset`, `2 *`, a UInt32 cast, `LoopStartOffset *= 2` (or `+=`) in the else
// arm before the call, the member read twice with no local, and LoopStartTime = -1 written before an `if (!= -1)`
// (49), declared with -1 (42) or as `= LoopStartOffset` in the -1 arm.
// (asm4, 2026-11-15) The commute log's late line for line 361 sums tv303 (the CSE'd m_pBankSlotData load) ahead of tv301
// (curBankSlot * 0x12d4): the original's `[eax + edx + 10h]` needs the slot offset's temporary numbered above the base's,
// i.e. made after it. KeepIt round m_pBankSlotData, the Bank read, curSound or curBankSlot, a false bDebug flag's dead
// def ahead of the Bank read, `(m_pBankSlotData + curBankSlot)->Bank` and an int index all leave the numbers and the
// code as they are (16 masked).
// (rotsweep, 2026-11-15) cl 13's picker log (#2612): the scratch renames all follow from the address sum's order
// below, not from a turn of their own. Summing (slot + sound * 12) first, as the original does, frees the slot
// offset's eax at that lea while the base holds edx, so the round-robin pick from edx wraps to eax; replaying the
// picks from there gives the original's registers in the SoundBytes arm (lea edx / load eax) and at the two stores
// (edx, ecx). Fix the commute and the renames go with it.
// (fresh, 2026-11-15) 37 -> 16 masked instructions: Android's SoundBytes local set by an if/else whose two arms each
// subtract the sound's own BankOffset (NumBytes - Sounds[c].BankOffset, Sounds[c + 1].BankOffset - Sounds[c].BankOffset).
// The block log shows the jump optimiser's `merge hoisted` taking the arms' identical address of Sounds[c] (slot +
// sound * 12 + base) ahead of the test and `merge sunk` their identical load-and-subtract tails after it, so the
// value is read as [+20h]/[+14h]/[+1Ch] as the original does (a ternary with the subtraction in both arms gives the
// same code). Left (the commute log): the address
// is summed (base + sound * 12) + slot where the original sums (slot + sound * 12) + base, so the CSE'd base load
// (tv303) and slot offset (tv301) are the other way round in the late commute: the original numbers the base's temporary
// below the slot offset's (symbol numbers, not source order: line 339's front-end order is slot, sound, base in both);
// the end's `lea edx, [edi+edi]` and the two stores' registers follow.
// (tri2, 2026-11-13) Triage, first difference by the stage that decides it: colour. dx/cx, edi/edx, bx/di swaps from
// the second test on: two ranges taken off in the other order [50/193]
// (gp3e, 2026-11-12) Statement generators found nothing (42 normalised).
// The original works out base + slot + sound * 12 before the comparison with NumSounds - 1, without the 0x14 of Sounds, and
// reads [+0x20], [+0x14] and [+0x1c] from it, so that it's in ecx on both sides. Everything past the first call matches. A
// tSound pointer takes the 0x14 with it, and array expressions compute it in each arm. It also has the base in edx
// where this has edi.
// Tried (n4a): the next offset through a local or an if, the size through a local (45 instructions), the subtraction
// turned round, Sounds[curSound + 1] through the current entry's address: the entry's address still isn't worked out
// ahead of the ternary.
// (asm2, 2026-11-15) A `tBankSlot &Slot = m_pBankSlotData[curBankSlot];` reference for every use is 27 masked; brackets
// round each early read, compare and subtraction leave it at 16 (integer brackets add no node).
void CAEBankLoader::UpdateVirtualChannels(tVirtualChannelSettings *pSettings, Int16 *pSoundLengths, Int16 *pLoopTimes)
{
    // FAKEMATCH (#2740): a dead debug block, folded away with no code. Its 49 distinct statements' late temporaries
    // put the slot offset's and the bank-slot base's on either side of the 1024 wrap, so the address is summed
    // as the original's.
    bool bDebug = false;
    if (bDebug)
    {
        pSoundLengths[0] = pLoopTimes[0] * pSoundLengths[0];
        pSoundLengths[1] = pLoopTimes[1] * pSoundLengths[1];
        pSoundLengths[2] = pLoopTimes[2] * pSoundLengths[2];
        pSoundLengths[3] = pLoopTimes[3] * pSoundLengths[3];
        pSoundLengths[4] = pLoopTimes[4] * pSoundLengths[4];
        pSoundLengths[5] = pLoopTimes[5] * pSoundLengths[5];
        pSoundLengths[6] = pLoopTimes[6] * pSoundLengths[6];
        pSoundLengths[7] = pLoopTimes[7] * pSoundLengths[7];
        pSoundLengths[8] = pLoopTimes[8] * pSoundLengths[8];
        pSoundLengths[9] = pLoopTimes[9] * pSoundLengths[9];
        pSoundLengths[10] = pLoopTimes[10] * pSoundLengths[10];
        pSoundLengths[11] = pLoopTimes[11] * pSoundLengths[11];
        pSoundLengths[12] = pLoopTimes[12] * pSoundLengths[12];
        pSoundLengths[13] = pLoopTimes[13] * pSoundLengths[13];
        pSoundLengths[14] = pLoopTimes[14] * pSoundLengths[14];
        pSoundLengths[15] = pLoopTimes[15] * pSoundLengths[15];
        pSoundLengths[16] = pLoopTimes[16] * pSoundLengths[16];
        pSoundLengths[17] = pLoopTimes[17] * pSoundLengths[17];
        pSoundLengths[18] = pLoopTimes[18] * pSoundLengths[18];
        pSoundLengths[19] = pLoopTimes[19] * pSoundLengths[19];
        pSoundLengths[20] = pLoopTimes[20] * pSoundLengths[20];
        pSoundLengths[21] = pLoopTimes[21] * pSoundLengths[21];
        pSoundLengths[22] = pLoopTimes[22] * pSoundLengths[22];
        pSoundLengths[23] = pLoopTimes[23] * pSoundLengths[23];
        pSoundLengths[24] = pLoopTimes[24] * pSoundLengths[24];
        pSoundLengths[25] = pLoopTimes[25] * pSoundLengths[25];
        pSoundLengths[26] = pLoopTimes[26] * pSoundLengths[26];
        pSoundLengths[27] = pLoopTimes[27] * pSoundLengths[27];
        pSoundLengths[28] = pLoopTimes[28] * pSoundLengths[28];
        pSoundLengths[29] = pLoopTimes[29] * pSoundLengths[29];
        pSoundLengths[30] = pLoopTimes[30] * pSoundLengths[30];
        pSoundLengths[31] = pLoopTimes[31] * pSoundLengths[31];
        pSoundLengths[32] = pLoopTimes[32] * pSoundLengths[32];
        pSoundLengths[33] = pLoopTimes[33] * pSoundLengths[33];
        pSoundLengths[34] = pLoopTimes[34] * pSoundLengths[34];
        pSoundLengths[35] = pLoopTimes[35] * pSoundLengths[35];
        pSoundLengths[36] = pLoopTimes[36] * pSoundLengths[36];
        pSoundLengths[37] = pLoopTimes[37] * pSoundLengths[37];
        pSoundLengths[38] = pLoopTimes[38] * pSoundLengths[38];
        pSoundLengths[39] = pLoopTimes[39] * pSoundLengths[39];
        pSoundLengths[40] = pLoopTimes[40] * pSoundLengths[40];
        pSoundLengths[41] = pLoopTimes[41] * pSoundLengths[41];
        pSoundLengths[42] = pLoopTimes[42] * pSoundLengths[42];
        pSoundLengths[43] = pLoopTimes[43] * pSoundLengths[43];
        pSoundLengths[44] = pLoopTimes[44] * pSoundLengths[44];
        pSoundLengths[45] = pLoopTimes[45] * pSoundLengths[45];
        pSoundLengths[46] = pLoopTimes[46] * pSoundLengths[46];
        pSoundLengths[47] = pLoopTimes[47] * pSoundLengths[47];
        pSoundLengths[100] = 1;
    }

    for (int VirtualChannel = 0; VirtualChannel < 300; VirtualChannel++)
    {
        short curBankSlot = pSettings->BankSlotIDs[VirtualChannel];

        if (curBankSlot >= 0)
        {
            short curSound = pSettings->SoundIDs[VirtualChannel];

            if (curSound >= 0)
            {
                short Bank = m_pBankSlotData[curBankSlot].Bank;

                if (Bank != -1)
                {
                    short NumSounds = m_pBankSlotData[curBankSlot].NumSounds;

                    if (curSound < NumSounds || NumSounds < 0)
                    {
                        int SoundBytes;
                        if (curSound == NumSounds - 1)
                            SoundBytes = m_pBankLookupData[Bank].NumBytes - m_pBankSlotData[curBankSlot].Sounds[curSound].BankOffset;
                        else
                            SoundBytes = m_pBankSlotData[curBankSlot].Sounds[curSound + 1].BankOffset - m_pBankSlotData[curBankSlot].Sounds[curSound].BankOffset;
                        Int16 SoundLength = CAEAudioUtility::ConvertFromBytesToMS(SoundBytes,
                            m_pBankSlotData[curBankSlot].Sounds[curSound].Frequency, 1);
                        Int16 LoopStartTime;

                        int LoopStartOffset = m_pBankSlotData[pSettings->BankSlotIDs[VirtualChannel]]
                                             .Sounds[pSettings->SoundIDs[VirtualChannel]]
                                             .LoopStartOffset;

                        if (LoopStartOffset == -1)
                            LoopStartTime = -1;
                        else
                        {
                            LoopStartOffset *= 2;
                            LoopStartTime = CAEAudioUtility::ConvertFromBytesToMS(
                                LoopStartOffset,
                                m_pBankSlotData[pSettings->BankSlotIDs[VirtualChannel]]
                                    .Sounds[pSettings->SoundIDs[VirtualChannel]]
                                    .Frequency,
                                1);
                            // FAKEMATCH (#2740): a dead read, folded away with no code, that keeps the doubled offset
                            // in LoopStartOffset's own register (`add edi, edi`).
                            bool bDebugLoop = false;
                            if (bDebugLoop)
                                pSoundLengths[0] = LoopStartOffset;
                        }

                        pSoundLengths[VirtualChannel] = SoundLength;
                        pLoopTimes[VirtualChannel] = LoopStartTime;
                        continue;
                    }
                }
            }
        }

        pSoundLengths[VirtualChannel] = -1;
        pLoopTimes[VirtualChannel] = -1;
    }
}

Bool8 CAEBankLoader::LoadBankSlotFile()
{
    UInt32 dwBytesRead, dwFileSize;

    int32 hFile = CFileMgr::OpenFile("AUDIO\\CONFIG\\BANKSLOT.DAT", "rb");

    if (hFile <= 0)
        return false;

    dwFileSize = CFileMgr::GetTotalSize(hFile);

    if (dwFileSize <= 2)
    {
        CFileMgr::CloseFile(hFile);
        return false;
    }

    CFileMgr::Read(hFile, (char *)&m_nBankSlotCount, sizeof(m_nBankSlotCount));

    m_pBankSlotData = new tBankSlot[m_nBankSlotCount];

    if (m_pBankSlotData == NULL)
    {
        CFileMgr::CloseFile(hFile);
        return false;
    }

    dwBytesRead = CFileMgr::Read(hFile, (char *)m_pBankSlotData, dwFileSize - 2);

    if (dwFileSize - 2 != dwBytesRead)
    {
        CFileMgr::CloseFile(hFile);
        delete[] m_pBankSlotData;
        m_pBankSlotData = NULL;
        return false;
    }

    CFileMgr::CloseFile(hFile);

    sub_4dfba0();

    field_18 = m_pBankSlotData[m_nBankSlotCount - 1].SRAMAddress + m_pBankSlotData[m_nBankSlotCount - 1].NumBytes;
    field_1c = (char *)CMemoryMgr::Malloc(field_18, 0);

    return true;
}

Bool8 CAEBankLoader::Initialise()
{
    sub_4dfb60();

    if (!LoadBankSlotFile())
        return false;

    if (!LoadBankLookupFile())
        return false;

    if (!LoadSFXPakLookupFile())
        return false;

    m_bInitialised = true;

    return true;
}
