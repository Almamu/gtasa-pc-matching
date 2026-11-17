#include "PC_GrassRenderer.h"

#include "../Core/General.h"
#include "../Effects/fx.h"
#include "../Maths/Maths.h"
// the original's file works out Camera.h and handlingMgr.h's constants at startup (850800-8508a0, #383)
#include "../Core/Camera.h"
#include "../Vehicles/handlingMgr.h"

// its name is unknown
extern uint16 unk_8d1330;

float CGrassRenderer::m_windBending;
float CGrassRenderer::m_closeDist;
float CGrassRenderer::m_farDist = 10.0f;

static CPPTriPlantBuffer PPTriPlantBuffer;

static RwTexture *_pPlantTexture;

CGrassRenderer::CGrassRenderer()
{
}

CGrassRenderer::~CGrassRenderer()
{
}

void CGrassRenderer::Shutdown()
{
}

void CGrassRenderer::SetCurrentScanCode(uint16 currScanCode)
{
    unk_8d1330 = currScanCode;
}

void CGrassRenderer::AddTriPlant(PPTriPlant *pSrcPlant, uint32 ePlantModelSet)
{
    PPTriPlantBuffer.ChangeCurrentPlantModelsSet(ePlantModelSet);

    PPTriPlant *pDstPlant = PPTriPlantBuffer.GetPPTriPlantPtr(1);

    *pDstPlant = *pSrcPlant;

    PPTriPlantBuffer.IncreaseBufferIndex(ePlantModelSet, 1);
}

void CGrassRenderer::FlushTriPlantBuffer()
{
    PPTriPlantBuffer.Flush();
}

bool8 CGrassRenderer::SetPlantModelsTab(uint32 index, RpAtomic **plantModels)
{
    return PPTriPlantBuffer.SetPlantModelsTab(index, plantModels);
}

RpAtomic **CGrassRenderer::GetPlantModelsTab(uint32 index)
{
    return PPTriPlantBuffer.GetPlantModelsTab(index);
}

void CGrassRenderer::SetGlobalCameraPos(const CVector &camPos)
{
    m_vecCameraPos = camPos;
}

void CGrassRenderer::SetCloseFarAlphaDist(float closeDist, float farDist)
{
    m_closeDist = closeDist;
    m_farDist = farDist;
}

void CGrassRenderer::SetGlobalWindBending(float bending)
{
    m_windBending = bending;
}

// 0x5DAB00, labelled calculatePlanLocation in the asm: Android's body, which its header has inline, out of line here as
// DrawTriPlants calls it
void CGrassRenderer::GenPointInTriangle(CVector *pRes, const CVector *V1, const CVector *V2, const CVector *V3, float s,
                                        float t)
{
    if (s + t > 1.0f)
    {
        s = 1.0f - s;
        t = 1.0f - t;
    }

    const float a = 1.0f - s - t;
    const float b = s;
    const float c = t;

    pRes->x = a * V1->x + b * V2->x + c * V3->x;
    pRes->y = a * V1->y + b * V2->y + c * V3->y;
    pRes->z = a * V1->z + b * V2->z + c * V3->z;
}

static RpMaterial *setMatColourAndTextureCB(RpMaterial *pMat, void *pData)
{
    RwRGBA *pCol = (RwRGBA *)pData;

    pMat->color = *pCol;

    RwTexture *pOldTexture = pMat->texture;
    if (pOldTexture != _pPlantTexture)
    {
        RpMaterialSetTexture(pMat, _pPlantTexture);
    }

    return pMat;
}

static void SetMaterialColourAndTexture(RpAtomic *pAtomic, RwRGBA color, RwTexture *pTexture)
{
    RpGeometry *pGeom = RpAtomicGetGeometry(pAtomic);

    _pPlantTexture = pTexture;

    RpGeometryForAllMaterials(pGeom, setMatColourAndTextureCB, &color);
}

// (sp3, 2026-11-17) 79 -> 3 masked: TriIdx stepped twice, in the far test's `continue` arm and at the end of the
// body, instead of once at the top. With the counter's step in two blocks, cl keeps all three pointers (esi and the
// two slots, set up with `lea`s ahead of the loop and stepped by one `mov eax, 5Ch` at the latch) and keeps TriIdx
// counting up against numTriPlants re-read from its slot, so the prologue and the whole loop end are now the
// original's, with no escape. Only the bending's x87 order differs: ours loads `m_windBending * wind_bend_scale`
// before `fmul [variationBend]; fadd 1.0` and swaps it in with an fxch, where the original computes the left factor
// first. No change from: the factors swapped, the left factor or the random number in a local, `+ 1.0f` last, the
// random number first in the product, `at.y = at.x = bending`, the far test as an if/else with a step in each arm, a
// `for (TriIdx = 0; ...;)`, `++TriIdx` (all 3); `bending *= ...` or `* m_windBending * wind_bend_scale` reassociate to
// `fmul [scale]; fmul [m_windBending]` (2, but further from Android's text); the end step before the inner loop (75) or
// right after the far test (104); a do-while with `++TriIdx < numTriPlants` (126).
// (sp2, 2026-11-17) The shared-index path of symptom 2026-11-17-1500, tried: v2 and v3 off bases of their own set
// ahead of the loop (`pB2 = (const char *)&triPlants->V2`, `v2 = (const CVector *)(pB2 + TriIdx * sizeof(PPTriPlant))`,
// the same for v3) do reach the pairing as different bases, but the new shared index takes in the rest: one pointer
// (`add ebp, 5Ch`) with the two others as loop-invariant differences (`sub eax, ebp`, `[eax + ebp]`), 114 masked.
// (dad, 2026-11-17) Still 79 (25 masked). The pair hook (ivhook) on ~40 forms: the three candidates always share the
// stride temporary, def op and block marker, with C824 empty (nothing in this file is ever added to it) and the
// +21h&10h flag set, so they merge. What does keep pointers apart: steps in different blocks (the marker is the
// step's block) and, in one block, steps that aren't adjacent with the earlier pointer read between them (10794ebc);
// both need pointers stepped by hand, which step with immediates (`add r, 5Ch`), where the original's `mov eax, 5Ch`
// shared by three adds is one stride temporary with three users, i.e. counter-derived pointers refused some other
// way. A second exit (`break`/`return` probe) keeps TriIdx counting up against numTriPlants re-read, but still one
// pointer. Defining v2/v3 later, around the distance code or after the far test, folds them into the call (82-106).
// (s2, 2026-11-17) Still 79 (25 masked). C2's pairing refusal by type can't be reached from the source: v2 and v3 (or all
// three) as `(const CVector *)((const char *)pCurrTriPlant + 12)`, through uintptr_t, or cast from `&triPlants[TriIdx]`
// give the same code as this. The block-frequency pass has the outer loop at blocks 2..19 and the inner at 13..18
// (before inlining), far from #2682's 100-block limit.
// (tri227, 2026-11-17) No better than 79 masked: v1-v3 as references (79), `v1 + 1`/`v1 + 2` or casts from
// pCurrTriPlant and `&Vn.x` (79, 81 with numTriPlants escaped), the far test as an if around the rest instead of the
// `continue` (80; with Android's `for`, 128, escaped 127), a pointer stepped by hand as `pNextTriPlant++` (104) or in
// the `for`'s step (110). The last, with numTriPlants escaped (109), is the only form that gives the original's prologue
// (TriIdx's 0 stored in its slot ahead of the `jle`) and its loop end (`inc`, the limit re-read, `jl`), but with one
// pointer biased to +2Ch where the original has three unbiased.
// (b4c, 2026-11-16) v2/v3 (or v1-v3) through a pass-through inline (#2892's lever): the same code, one pointer.
// (g40, 2026-11-16) No better: triPlants escaped too (99, or 105 with numTriPlants), pCurrTriPlant set again before
// v2 and v3 (#2828's lever, 83), v1-v3 as `&triPlants[TriIdx].Vn` (83), v2/v3 declared in later blocks (99-106, as the
// const pointers fold into the call), and Android's `for` with the escaped limit (126).
// (asm13, 2026-11-16) The re-read limit is an address-taken parameter: `if (0) { EscapeTriPlantLocals(&numTriPlants); }`
// (#2712's escape, to a declared function) keeps TriIdx counting up in its slot against numTriPlants re-read from
// [esp+54h], as the original does, but still one pointer (81 masked; with v2 and v3 escaped too, 73, as slots the
// original has; with TriIdx or v1 escaped, 101-102; as a `for`, 126; v2 and v3 non-const, 81). So an escaped
// numTriPlants gives the limit half of the loop end; the three pointers are still open.
// (unroll, 2026-11-15) Partial, for the pair refusal: the C824 set is filled by the loop optimiser's
// induction-variable rewrite (C2 1074650f, which older notes call loop_unroll; it isn't the unroller), which adds two
// symbols per rewrite at 10747f70; it starts empty for each function, and inner loops are optimised first, so an
// inner loop's rewrite could put the outer loop's candidates in it (untested). The +21h&10h flag is bit 1000h of the flags word at
// +14h of the candidate's defining source operand, a bit the colouring also reads; its meaning wasn't decoded.
// (latch, 2026-11-15) A hook on C2's pairing routine (10742b27) shows ours has three same-stride candidates with
// one stride temporary, the same operation and block, none in the C824 set and all carrying the +21h&10h flag, so
// they merge into one pointer (symptom 2026-11-15-2130-*). Keeping three needs each pair refused: different stride
// temporaries, incompatible types, both in C824, or both without the +21h&10h flag. The original also re-reads
// numTriPlants from its slot on every trip, which #2682's rule ties to a limit C2 can't prove invariant. Android's
// text gives neither.
// (ivsr, 2026-11-15) What the original's loop end needs, from tiny cases of the loop optimiser (t1-t6): cl keeps a
// counter that counts up and compares it with the limit re-read from memory only when the counter is still needed
// (as a value, or as a scaled index of an array of 1-, 2-, 4- or 8-byte elements) or the limit isn't provably
// invariant (a global, or a parameter whose address is taken); otherwise it counts the trip down (`dec`). And it gives
// all addresses with the same stride from the same counter ONE pointer (offsets as leas or displacements), even for
// separate arrays (the second as a difference from the first) or separate `&t[k].V1`-style expressions; three pointer
// variables stepped by hand also share one (a second group, not merged with the counter's). Neither applies to
// Android's text, and no tested form gave three pointers with the same stride: the original's v1-v3 are three
// unmerged induction pointers (C2's pairing in 10742b27 refuses for a different basic induction variable, step or
// type, or when both candidates are flagged), which no natural source shape tried here produces.
// (fresh, 2026-11-15) 127 -> 79 masked instructions (642 -> 424 bytes): the outer loop as a `while` with TriIdx stepped
// in the body after the three pointers (Android's v1-v3 through pCurrTriPlant), so the front end doesn't lay it out
// increment-first and loop_find doesn't flag it (#2460). The fade, alpha and colour code and the whole inner loop now
// line up but for slots/registers. Stepping TriIdx in `&triPlants[TriIdx++]` or right after pCurrTriPlant gives 106,
// and before the far test 81; a `for (...; ...;)` with the step in the body 106. Left (the loop end): cl still makes
// ONE induction pointer (at V3, +18h) and counts the trip down (`dec tv416`), where the original keeps three pointers
// set up ahead of the loop (triPlants, +0Ch, +18h; esi and two slots), steps each by 5Ch and keeps TriIdx counting up
// against numTriPlants (`inc ebx; mov eax, ebx; cmp eax, [numTriPlants]`), so its loop's index is never replaced.
// Draft, but outside #ifdef NONMATCHING: cl only emits the statics setMatColourAndTextureCB and
// SetMaterialColourAndTexture (5dac10, 5dac40) for this function, which is all that uses them, so the matching build
// compiles it. Its asm is still what's linked (2026-11-11-1551).
// The code lines up, with GenPointInTriangle a call. The original keeps TriIdx on the stack and walks V1, V2 and V3 with a
// pointer each, in esi and two stack slots, and this walks one register at center.z, with a frame 8 bytes smaller
// (na4, 2026-11-12) The alpha is an if/else as the original's (srcAlpha stored in the fall-through arm, test ah, 5 / jp
// to the fade): 641 to 642 bytes, but the branch structure is now the original's. cl counts the outer loop down
// (dec / jne) where the original keeps TriIdx counting up against numTriPlants (re-read from its slot) and steps three
// pointers by 0x5c, which is most of the 0x33 bytes it's short by. No change from: v1-v3 through pCurrTriPlant, any mix
// of the two forms, or the three written into GenPointInTriangle's call without locals
// (gline, 2026-11-14) Android's DWARF has TriIdx at function scope (239) and the body's locals in the loop's block,
// as here, and the outer loop keeps an index counting up there too (`adds r1, #1; cmp r1, r0` with numTriPlants
// reloaded from the stack). But all three of those rows are at 242:3, the test's own column: r15c (W1) gives a `for`'s
// step the `++`'s column and a `while`'s step its own line, so the header doesn't say which form it is.
// (free3, 2026-11-13) 154 sequence-diff instructions. The original's loop end is `mov eax, 5Ch; add edx, eax; add
// ecx, eax; add esi, eax; inc ebx` with TriIdx reloaded from [esp+1c] and compared against numTriPlants read again
// from its slot: three induction pointers (pCurrTriPlant/v1 in esi, v2 and v3 in two slots, passed straight to
// GenPointInTriangle) and an index that cl didn't turn into a count-down. Ours makes one pointer at center.z, leas v2
// and v3 inside the inner loop and counts down. Same bytes for: v1-v3 and pCurrTriPlant declared at function scope,
// v1-v3 ahead of pCurrTriPlant, `triPlants + TriIdx` for v2/v3, uint32 TriIdx. An int16/uint16 TriIdx keeps the
// index counting up in a slot (115 instructions) but drops the pointers for `imul eax, 5Ch`, so it isn't the form.
// (arms, 2026-11-17) Still 79 (25 masked). farFadeLimit (and its continue) in both farDist arms 79/27, intensity's
// load in both alpha arms 80/26: a join isn't where this draft differs (the induction pointers are).
// (dad6, 2026-11-17) The pair routine's flag is on the latch copy `S = t` of each pointer's induction temporary (its
// source operand marked as t's last use). A logging-compiler probe that treats both as unmarked, on Android's `for` with
// TriIdx++ in the step, gives the original's head (`lea ecx, [esi+18h]; lea edx, [esi+0Ch]`) and latch (`mov eax, 5Ch`
// and three adds) exactly; only TriIdx's count-down is left. The mark isn't from the loop's liveness walk or an operand
// copy (copies clear it), so no source form for it is known yet (symptom 2026-11-17-1405).
// (dad7, 2026-11-17) The mark IS the liveness walk's: the outer loop's latch steps are made inside the unroller, and
// the liveness run just before the second pairing marks each copy's source as a last use, since nothing reads the
// stepped temporary after the copy (later reads are of the pointer itself). Only candidates made after that walk come
// out unmarked, and the pairing makes those itself when two same-stride candidates have different bases (a new
// shared index). All of this function's candidates share triPlants as their base, so no form tried here gets one
// (symptom 2026-11-17-1500).
RwBool CGrassRenderer::DrawTriPlants(PPTriPlant *triPlants, RwInt32 numTriPlants, RpAtomic **plantModelsTab,
                                     RwMatrix *pLTM)
{
    int32 TriIdx;

    TriIdx = 0;
    while (TriIdx < numTriPlants)
    {
        PPTriPlant *pCurrTriPlant = &triPlants[TriIdx];

        const CVector *v1 = &pCurrTriPlant->V1;
        const CVector *v2 = &pCurrTriPlant->V2;
        const CVector *v3 = &pCurrTriPlant->V3;

        CVector diff = pCurrTriPlant->center - m_vecCameraPos;
        const float dist = diff.Magnitude();

        float farDist;
        if (g_fx.GetFxQuality() >= FX_QUALITY_HIGH)
        {
            farDist = m_farDist;
        }
        else
        {
            farDist = m_farDist * 0.5f;
        }

        const float farFadeLimit = farDist + 20.0f;

        if (dist > farFadeLimit)
        {
            TriIdx++;
            continue;
        }

        RpAtomic *pAtomic = plantModelsTab[pCurrTriPlant->model_id];

        RwFrame *pFrame = RpAtomicGetFrame(pAtomic);

        RwMatrix *pRwMatrix = RwFrameGetMatrix(pFrame);

        srand(pCurrTriPlant->seed);

        RwRGBA PCcolour;
        const uint8 srcAlpha = pCurrTriPlant->color.alpha;
        if (dist < farDist)
            PCcolour.alpha = srcAlpha;
        else
        {
            int32 alpha = CMaths::Floor((farFadeLimit - dist) / 20.0f * srcAlpha);
            alpha = CMaths::Min(alpha, 255.0f);
            alpha = CMaths::Max(alpha, 0.0f);
            PCcolour.alpha = alpha;
        }

        const int16 intensityVar = pCurrTriPlant->intensity_var;
        uint16 intensity = pCurrTriPlant->intensity;
        intensity = CMaths::Min(intensity, 255.0f);

        PCcolour.red = (pCurrTriPlant->color.red * intensity) >> 8;
        PCcolour.green = (pCurrTriPlant->color.green * intensity) >> 8;
        PCcolour.blue = (pCurrTriPlant->color.blue * intensity) >> 8;

        SetMaterialColourAndTexture(pAtomic, PCcolour, pCurrTriPlant->texture_ptr);

        const int32 count = pCurrTriPlant->num_plants;
        for (int32 i = 0; i < count; i++)
        {
            const float s = CGeneral::GetRandomNumberInRange(0.0f, 1.0f);
            const float t = CGeneral::GetRandomNumberInRange(0.0f, 1.0f);
            CVector posPlant;
            GenPointInTriangle(&posPlant, v1, v2, v3, s, t);

            CVector diff = posPlant - m_vecCameraPos;
            const float dist = diff.Magnitude();

            const float nearFadeLimit = m_closeDist - 2.0f;
            if (dist < nearFadeLimit)
            {
                CGeneral::GetRandomNumberInRange(0.0f, 1.0f);
                CGeneral::GetRandomNumberInRange(0.0f, 1.0f);
                CGeneral::GetRandomNumberInRange(0.0f, 1.0f);
                continue;
            }

            RwFrameTranslate(pFrame, &posPlant, rwCOMBINEREPLACE);

            const float variationXY = pCurrTriPlant->scale_var_xy;
            const float scaleXY = pCurrTriPlant->scale.x + variationXY * CGeneral::GetRandomNumberInRange(0.0f, 1.0f);
            pRwMatrix->right.x *= scaleXY;
            pRwMatrix->up.y *= scaleXY;

            const float variationZ = pCurrTriPlant->scale_var_z;
            const float scaleZ = pCurrTriPlant->scale.y + variationZ * CGeneral::GetRandomNumberInRange(0.0f, 1.0f);
            pRwMatrix->at.z *= scaleZ;

            const float variationBend = pCurrTriPlant->wind_bend_var;
            const float bending = (1.0f + variationBend * CGeneral::GetRandomNumberInRange(0.0f, 1.0f)) *
                                  (m_windBending * pCurrTriPlant->wind_bend_scale);
            pRwMatrix->at.x = bending;
            pRwMatrix->at.y = bending;

            RwMatrixUpdate(pRwMatrix);

            RpAtomicRender(pAtomic);
        }
        TriIdx++;
    }

    return TRUE;
}

void CPPTriPlantBuffer::Flush()
{
    if (m_currentIndex > 0)
    {
        RpAtomic **plantModels;

        switch (m_plantModelsSet)
        {
        case 0:
            plantModels = m_pPlantModelsTab[0];
            break;
        case 1:
            plantModels = m_pPlantModelsTab[1];
            break;
        case 2:
            plantModels = m_pPlantModelsTab[2];
            break;
        case 3:
            plantModels = m_pPlantModelsTab[3];
            break;
        default:
            plantModels = NULL;
            break;
        }

        const uint32 nextSeed = CGeneral::GetRandomNumber();

        CGrassRenderer::DrawTriPlants(m_Buffer, m_currentIndex, plantModels, NULL);
        m_currentIndex = 0;

        srand(nextSeed);
    }
}

PPTriPlant *CPPTriPlantBuffer::GetPPTriPlantPtr(int32 amountToAdd)
{
    if (m_currentIndex + amountToAdd > 32)
        Flush();

    return &m_Buffer[m_currentIndex];
}

void CPPTriPlantBuffer::ChangeCurrentPlantModelsSet(int32 newSet)
{
    if (GetPlantModelsSet() != newSet)
    {
        Flush();
        SetPlantModelsSet(newSet);
    }
}

void CPPTriPlantBuffer::IncreaseBufferIndex(int32 pipeMode, int32 amount)
{
    if (GetPlantModelsSet() != pipeMode)
        return;

    m_currentIndex += amount;
    if (m_currentIndex >= 32)
        Flush();
}

bool8 CPPTriPlantBuffer::SetPlantModelsTab(uint32 index, RpAtomic **pPlantModels)
{
    if (index >= 4)
        return false;

    m_pPlantModelsTab[index] = pPlantModels;
    return true;
}

RpAtomic **CPPTriPlantBuffer::GetPlantModelsTab(uint32 index)
{
    if (index >= 4)
        return NULL;

    return m_pPlantModelsTab[index];
}
