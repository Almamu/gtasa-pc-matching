#include "CustomRoadsignMgr.h"

#include <string.h>

#include "color.h"
#include "../Maths/Vector.h"
#include "../RwStuff/TxdStore.h"

// in the reverse of the original's .bss order, as the precompiled header lays out the last defined first
// PC only: Shutdown unlocks the charset's palette if this is set, but nothing in this build sets it
// real name unknown: libGTASA's DWARF has a pLockedCharsetPalette (uint32 *) in this file; matched by use in Shutdown (was unk_c3ef8c)
static RwUInt8 *pLockedCharsetPalette;

static RwUInt8 *pLockedCharsetRaster;

RwTexture *CCustomRoadsignMgr::pCharsetTex;

bool8 CCustomRoadsignMgr::Initialise()
{
    int32 particleTxdId = CTxdStore::FindTxdSlot("particle");

    CTxdStore::PushCurrentTxd();
    CTxdStore::SetCurrentTxd(particleTxdId);

    {
        RwTexture *texture;
        texture = RwTextureRead("roadsignfont", NULL);
        RwTextureSetFilterMode(texture, rwFILTERNEAREST);
        RwTextureSetAddressing(texture, rwTEXTUREADDRESSCLAMP);
        pCharsetTex = texture;
    }

    CTxdStore::PopCurrentTxd();

    RwRaster *pCharsetRaster = RwTextureGetRaster(pCharsetTex);

    pLockedCharsetRaster = RwRasterLock(pCharsetRaster, 0, rwRASTERLOCKREAD);

    return TRUE;
}

void CCustomRoadsignMgr::Shutdown()
{
    if (pCharsetTex)
    {
        RwRaster *pCharsetRaster = RwTextureGetRaster(pCharsetTex);

        if (pLockedCharsetPalette)
        {
            pLockedCharsetPalette = NULL;
            RwRasterUnlockPalette(pCharsetRaster);
        }

        if (pLockedCharsetRaster)
        {
            pLockedCharsetRaster = NULL;
            RwRasterUnlock(pCharsetRaster);
        }

        RwTextureDestroy(pCharsetTex);
        pCharsetTex = NULL;
    }
}

bool8 CCustomRoadsignMgr::RenderTest(const CVector &campos)
{
    return TRUE;
}

void CCustomRoadsignMgr::DebugDrawInternalTexture()
{
}

static RpMaterial *SetTextureMatCB(RpMaterial *pMaterial, void *pData)
{
    RwTexture *pNewTexture = (RwTexture *)pData;
    RpMaterialSetTexture(pMaterial, pNewTexture);

    return pMaterial;
}

RpAtomic *CCustomRoadsignMgr::SetupRoadsignAtomic(RpAtomic *pAtomic, char *RoadsignText, int32 nNumLetters)
{
    RpGeometry *pGeometry = RpAtomicGetGeometry(pAtomic);

    RwTexture *pTexture = CreateRoadsignTexture(RoadsignText, nNumLetters);
    if (!pTexture)
        return NULL;

    RpGeometryForAllMaterials(pGeometry, SetTextureMatCB, pTexture);

    return pAtomic;
}

static RpMaterial *SetMaterialAlphaCB(RpMaterial *pMaterial, void *data)
{
    uint32 alpha = (uint32)data;
    RwRGBA *matCol = RpMaterialGetColor(pMaterial);
    RwRGBA color = *matCol;
    color.alpha = alpha;
    RpMaterialSetColor(pMaterial, &color);

    return pMaterial;
}

RpAtomic *CCustomRoadsignMgr::SetAtomicAlpha(RpAtomic *pAtomic, uint8 alpha)
{
    RpGeometry *pGeometry = RpAtomicGetGeometry(pAtomic);

    RpGeometryForAllMaterials(pGeometry, SetMaterialAlphaCB, (void *)(uint32)alpha);

    return pAtomic;
}

// (asm3, 2026-11-15) Accepted with v1tv's pad (40 dummy float locals ahead of the vertex loop), tagged FAKEMATCH #2671.
// (tvapply, 2026-11-15) #2579's late-temp log: tv1094 and tv1098 aren't made by the function VN walk but by the vertex
// loop's block VN, after the whole function's walk (405 entries), its store entries and the post-VN passes (455th of
// 1027). So a node ANYWHERE in the function moves them, not only ahead of the loop: they need +50 (tv1144/tv1148), or
// one more early pool (7 early temps) and +18. Writing the twelve scales as `v.c = (v.c * scale.c)` gives +46 (a pool
// and 14), but the brackets stop the vertex copies folding into the scales (frame 3c -> 48h, 671 bytes).
// (symnum, 2026-11-15) Redone with #2565's rule (numbers given at first use, in pass 1, never freed there), with the
// sym/free hooks: pass 1 numbers trans where `RwV3d trans = {...}` first refers to it, $238 with its members right after
// (x $239, y $241, z $243), scale at its initialiser ($184, y $187) and vtab's members before that (176-182). The adds
// need tv1094/tv1098 (the vertex values, late temporaries) ranked above trans (64 * (n mod 1024) against 32 * n) while
// trans.y stays above scale.y ($187): 2 * (tv mod 1024) > trans.y > 187. With tv1094 the upper bound is 140, below
// scale.y, so no first-use order of trans works, and scale can't drop under 140 either (c1's first pool is full by the
// function's line 54; pass 1 frees nothing). So this isn't trans's number (tri2's "trans lower" is out). The fix is the late
// temporaries: c0 has slack 6 before the late pass (7 more early temporaries open a pool, tv1094 -> tv1126, which is
// still short: 204 < 239), so it takes two pools (tv1158), about 39 more of C2's early temporaries ahead of the loop.
// That's what fin's 33+ bracket pairs and v1tv's 39-46 `fDummy++` locals did (their nodes, not their numbers).
// (w8g, 2026-11-14) LineHeight's two rows (the divide, then nNumLines' conversion) are 8 columns apart in libGTASA
// where `fRsHeight / nNumLines` gives 2: `float(nNumLines)` gives libGTASA's spacing (line-diff then has only a
// one-character shift there), `(float)nNumLines` 9, brackets 2, so the original converts with a functional cast. No
// byte changes (8 masked). Y4's macros: the copies and the scales as one comma-expression macro per vertex
// (`VERT_COPY(currVerts[0], vtab[0])`, `VERT_SCALE(currVerts[0], scale)`) are still 8; through pointers, RW-style
// (`(o)->x = (((a)->x) * ((b)->x))`), 105, as the constants no longer fold. The adds are RwV3dAdd, already a macro whose
// rows agree with libGTASA's. The scale's row (`* 0.95f`) is 12 characters further left in libGTASA; `{fRsWidth,
// LineHeight * 0.95f, 1.0f}` would leave 2, but SCALE_X/Y/Z are DWARF locals (821-823), so that's not it either.
// (x8g, 2026-11-14) No float getter to call: the original's DWARF lists no inlined call at all in this function, so
// X8's unbracketed-getter pool has nothing to come from here. line-diff (with line-diff-fixup's text) shows the
// vertex copies (853-856), scales (859-862) and adds (918-921) each as ONE row at the statement's start (column 3,
// two tabs) per vertex, the mark of a macro per vertex (W3), where ours has a row per member; the copies and scales
// fold away on PC (the loop stores constants times scale), so that's no code here. Also no change: the copies and
// scales as one comma expression per vertex, each member read bracketed (24 parens).
// (dlocals, 2026-11-14) The original's DWARF lists exactly these locals, block for block (one `i` per loop, the
// material loop's cleanup `i` at 775 only); the one difference is matColor's type, CRGBA (line 758 column 9 is
// `CRGBA matColor`): through the out-of-line constructor it's 995 bytes, default-constructed with member stores it's
// the same 16 bytes and tv1094/tv1098 don't move. Android's line table has one row per vertex for the copies (853-856),
// the scales (859-862) and the adds (918-921), and one line per switch case (759-768); our member-by-member statements
// give that code, while a whole-vertex copy (`currVerts[0] = vtab[0];` or RwV3dAssign) is 1459 bytes. vtab assigned
// after its declaration (members, Set, or CVector temporaries) moves the tvs but is 336-751 bytes. The 21 lines between
// vtab (824) and LineHeight (846) have no code and no locals in the DWARF, so the missing pool of C2 temporaries isn't
// a dropped local.
// (v1tv, 2026-11-14) Locals: 0-48 unused `int32 nUnusedN = 0;` change nothing (16 bytes), but 39 to 46
// `float fDummyN = 0.0f; fDummyN++;` locals MATCH (1-38 and 47-48 don't). Each such dummy adds about 2 front-end numbers
// (trans.y $241 -> $312 with 39) and every 32 C2 temporaries more move the vertex values' tvs by a pool (tv1098 ->
// tv1162 with 38, tv1194 with 39). The match comes when tv1194's hash (2*n mod 2048 = 340) passes trans.y's (312) while
// trans.y stays above scale.y ($290): the same "one more pool of C2 temporaries" as fin's bracket probes, so still a
// diagnostic, not a source form. The original's cause should be a statement that makes about 35-50 C2 temporaries ahead
// of the vertex loop.
// (fin, 2026-11-13, commute log) What's left needs about 35 more of C2's own temporaries ahead of the vertex loop, not a
// lower symbol for trans. The y sums need the order tv1098 > trans.y > scale.y at once (vertices 0/1 take the vertex
// value first, 2/3 keep `fld [scale.y]` second), and with hashes n*64 for a temporary and n*32 for trans.y ($241) and
// scale.y ($187) that only works by raising the vertex values' temporaries (tv1094/tv1098, 2*n mod 2048 above trans's
// number), not by renumbering trans. Measured with `(x * 1.0f)` bracket probes round fRsHeight in LineHeight (one
// temporary each, and both pools move in steps of 32): 10, 20 and 30 pairs leave the 16 bytes, 33, 36, 40, 50 and 60
// pairs MATCH (tv1190 against trans.x $303). So the original makes another pool's worth of temporaries before the
// vertex loop with the same code (an inline helper or a form the optimiser folds away). Not the cause: Android's CRGBA
// matColor (4 bytes longer), `{NULL, NULL, NULL, NULL}`, RwV3d or static vtab, trans assigned member by member, in
// either order, or declared before the loop.
// (x87a, 2026-11-12) Not #2054's case: both operands of each add are already on the x87 stack (fld st(i); fadd st(j)),
// not in memory, and the integer stores ahead of the switch are ordered differently too. Not tried further.
// (tiny3, 2026-11-12) The x87 stack holds the same values in the same slots as the original's at the join after the
// switch; only which operand of each add is copied (fld) differs, so the family is cl's commutative operand order,
// like FightHitCar's (61d0b0) products. Not worked further.
// Also tried (gp3b, 2026-11-12, batch variants, ~400 compiled): every gen.py generator with a 3-round greedy
// (break/return, else forms, arm flips, sinks/hoists, tail merges, `T x; x = e;`, adjacent swaps, brackets round every
// call of each callee, case splits, 1-8 valued-locals probes): no variant below 13 normalised instructions. With every
// combination of: the adds as `+=` per component or `trans.c + v.c` (37+), as CVector `+=` (30), trans before the loop
// (worse) or first in the body (16), trans set member by member, the scale written as `fRsWidth * SCALE_X`, the scale
// multiplies after the adds: none better.
// (tri2, 2026-11-13) 22 -> 16 bytes: the vertex stores tie in the scheduler (all 3072) and go in block order, and the
// original stores them vertex by vertex where the z = 0 stores came first here: it scales z too (`*= scale.z`, which
// also uses the scale's z). Left: RwV3dAdd's sums sort trans.x ($239, hash 1de0) ahead of the vertex values (tv1085
// 0f40, fRsWidth $9 0120, scale.y $187 1760) in the commute log, where the original has the vertex value first, so its
// trans had a lower symbol number than all three, or the values were a computed operand.
// Same size, registers and layout as the original; only the x87 operand order of the translation's adds differs. Where
// both values are on the FPU stack, the original copies the vertex value and adds trans (fld st(2) / fadd st(2) for
// x: vertex + trans), and this copies trans and adds the vertex (fld st(1) / fadd st(3)). The order of RwV3dAdd's
// operands, trans declared or set before the vertices, a CVector or scalar trans, plain member adds and += were tried:
// cl orders the operands the same way for each, or the change moves the hoisted constants instead.
// Also tried: the parentheses searches (wrapping each call argument, assignment, comparison side and product term,
// and removing each grouping).
// Also tried (p3a, 2026-11-12): one function-level counter for every loop, the cleanup loops with their own `j`, the
// vertex loop with its own name: no change.
RpAtomic *CCustomRoadsignMgr::CreateRoadsignAtomicA(float fRsWidth, float fRsHeight, int32 nNumLines,
                                                    char *RoadsignText1, char *RoadsignText2, char *RoadsignText3,
                                                    char *RoadsignText4, int32 nNumLettersInLine, uint8 nPalID)
{
    RpAtomic *pAtomic;
    RwFrame *pFrame;

    char *pTextsTab[4] = {RoadsignText1, RoadsignText2, RoadsignText3, RoadsignText4};
    RpMaterial *pMaterials[4] = {NULL};
    RpGeometry *pGeometry;

    for (int32 i = 0; i < nNumLines; i++)
    {
        RwTexture *pTexture;
        RpMaterial *pMaterial = RpMaterialCreate();
        if (!pMaterial)
        {
            for (int32 i = 0; i < 4; i++)
            {
                if (pMaterials[i])
                    RpMaterialDestroy(pMaterials[i]);
            }
            return NULL;
        }

        // the text's colour: 1 black, 2 grey, 3 red, anything else white
        // RV: libGTASA declares matColor as a CRGBA (DWARF line 758; Android's CRGBA matColor(255, 255, 255, 255));
        // declared so, it calls PC's out-of-line CRGBA::CRGBA(r, g, b, a) (7170c0), and PC's function makes no such
        // call, so PC's source didn't have it
        RwRGBA matColor = {255, 255, 255, 255};
        switch (nPalID)
        {
        case 1:
            matColor.red = 0;
            matColor.green = 0;
            matColor.blue = 0;
            break;
        case 2:
            matColor.red = 128;
            matColor.green = 128;
            matColor.blue = 128;
            break;
        case 3:
            matColor.red = 255;
            matColor.green = 0;
            matColor.blue = 0;
            break;
        default:
            matColor.red = 255;
            matColor.green = 255;
            matColor.blue = 255;
            break;
        }

        RpMaterialSetColor(pMaterial, &matColor);

        pTexture = CreateRoadsignTexture(pTextsTab[i], nNumLettersInLine);
        if (!pTexture)
        {
            for (int32 i = 0; i < 4; i++)
            {
                if (pMaterials[i])
                    RpMaterialDestroy(pMaterials[i]);
            }
            return NULL;
        }

        RpMaterialSetTexture(pMaterial, pTexture);
        RwTextureDestroy(pTexture);

        RwSurfaceProperties surfProp;
        surfProp.ambient = 0.3f;
        surfProp.specular = 0.3f;
        surfProp.diffuse = 0.7f;
        RpMaterialSetSurfaceProperties(pMaterial, &surfProp);

        pMaterials[i] = pMaterial;
    }

    const int32 numVerts = nNumLines * 4;
    const int32 numTris = nNumLines * 2;
    pGeometry =
        RpGeometryCreate(numVerts, numTris,
                         rpGEOMETRYPOSITIONS | rpGEOMETRYTEXTURED | rpGEOMETRYPRELIT | rpGEOMETRYMODULATEMATERIALCOLOR);
    if (!pGeometry)
    {
        for (int32 i = 0; i < 4; i++)
        {
            if (pMaterials[i])
                RpMaterialDestroy(pMaterials[i]);
        }
        return NULL;
    }

    RpMorphTarget *pMorphTarget = RpGeometryGetMorphTarget(pGeometry, 0);
    RwV3d *verts = RpMorphTargetGetVertices(pMorphTarget);

    const float SCALE_X = 1.0f;
    const float SCALE_Y = 1.0f;
    const float SCALE_Z = 1.0f;
    CVector vtab[4] = {CVector(0.0f, 0.0f, 0.0f), CVector(1.0f, 0.0f, 0.0f), CVector(1.0f, 1.0f, 0.0f),
                       CVector(0.0f, 1.0f, 0.0f)};

    const float LineHeight = fRsHeight / float(nNumLines);
    const RwV3d scale = {fRsWidth * SCALE_X, LineHeight * 0.95f * SCALE_Y, SCALE_Z};
    // FAKEMATCH (#2671): a pad of C2 temporaries, no code: the original has about one more pool of them ahead of the
    // vertex loop, which orders the translation's adds; the source that made them isn't known. 39 incremented floats
    // are the fewest that match (re-measured 2026-11-18: 0 to 38 don't)
    float fDummy0 = 0.0f, fDummy1 = 0.0f, fDummy2 = 0.0f, fDummy3 = 0.0f, fDummy4 = 0.0f, fDummy5 = 0.0f,
          fDummy6 = 0.0f, fDummy7 = 0.0f, fDummy8 = 0.0f, fDummy9 = 0.0f, fDummy10 = 0.0f, fDummy11 = 0.0f,
          fDummy12 = 0.0f, fDummy13 = 0.0f, fDummy14 = 0.0f, fDummy15 = 0.0f, fDummy16 = 0.0f, fDummy17 = 0.0f,
          fDummy18 = 0.0f, fDummy19 = 0.0f, fDummy20 = 0.0f, fDummy21 = 0.0f, fDummy22 = 0.0f, fDummy23 = 0.0f,
          fDummy24 = 0.0f, fDummy25 = 0.0f, fDummy26 = 0.0f, fDummy27 = 0.0f, fDummy28 = 0.0f, fDummy29 = 0.0f,
          fDummy30 = 0.0f, fDummy31 = 0.0f, fDummy32 = 0.0f, fDummy33 = 0.0f, fDummy34 = 0.0f, fDummy35 = 0.0f,
          fDummy36 = 0.0f, fDummy37 = 0.0f, fDummy38 = 0.0f;
    fDummy0++, fDummy1++, fDummy2++, fDummy3++, fDummy4++, fDummy5++, fDummy6++, fDummy7++, fDummy8++, fDummy9++,
    fDummy10++, fDummy11++, fDummy12++, fDummy13++, fDummy14++, fDummy15++, fDummy16++, fDummy17++, fDummy18++,
    fDummy19++, fDummy20++, fDummy21++, fDummy22++, fDummy23++, fDummy24++, fDummy25++, fDummy26++, fDummy27++,
    fDummy28++, fDummy29++, fDummy30++, fDummy31++, fDummy32++, fDummy33++, fDummy34++, fDummy35++, fDummy36++,
    fDummy37++, fDummy38++;

    for (int32 i = 0; i < nNumLines; i++)
    {
        RwV3d *currVerts = &verts[i * 4];

        currVerts[0].x = vtab[0].x;
        currVerts[0].y = vtab[0].y;
        currVerts[0].z = vtab[0].z;
        currVerts[1].x = vtab[1].x;
        currVerts[1].y = vtab[1].y;
        currVerts[1].z = vtab[1].z;
        currVerts[2].x = vtab[2].x;
        currVerts[2].y = vtab[2].y;
        currVerts[2].z = vtab[2].z;
        currVerts[3].x = vtab[3].x;
        currVerts[3].y = vtab[3].y;
        currVerts[3].z = vtab[3].z;

        currVerts[0].x *= scale.x;
        currVerts[0].y *= scale.y;
        currVerts[0].z *= scale.z;
        currVerts[1].x *= scale.x;
        currVerts[1].y *= scale.y;
        currVerts[1].z *= scale.z;
        currVerts[2].x *= scale.x;
        currVerts[2].y *= scale.y;
        currVerts[2].z *= scale.z;
        currVerts[3].x *= scale.x;
        currVerts[3].y *= scale.y;
        currVerts[3].z *= scale.z;

        RwV3d trans = {fRsWidth * -0.5f, 0.0f, 0.0f};
        const float TRANS_Y = -0.5f;

        // each line's height on the sign, the lines centred as a block
        switch (nNumLines)
        {
        case 4:
            switch (i)
            {
            case 0:
                trans.y = LineHeight * 1.0f;
                break;
            case 1:
                trans.y = LineHeight * 0.0f;
                break;
            case 2:
                trans.y = LineHeight * -1.0f;
                break;
            case 3:
                trans.y = LineHeight * -2.0f;
                break;
            }
            break;
        case 3:
            switch (i)
            {
            case 0:
                trans.y = LineHeight * 0.5f;
                break;
            case 1:
                trans.y = LineHeight * -0.5f;
                break;
            case 2:
                // PC multiplies by a double here
                trans.y = LineHeight * -1.5;
                break;
            }
            break;
        case 2:
            switch (i)
            {
            case 0:
                trans.y = LineHeight * 0.0f;
                break;
            case 1:
                trans.y = LineHeight * -1.0f;
                break;
            }
            break;
        case 1:
            trans.y = LineHeight * TRANS_Y;
            break;
        }

        RwV3dAdd(&currVerts[0], &currVerts[0], &trans);
        RwV3dAdd(&currVerts[1], &currVerts[1], &trans);
        RwV3dAdd(&currVerts[2], &currVerts[2], &trans);
        RwV3dAdd(&currVerts[3], &currVerts[3], &trans);
    }

    RwTexCoords *texCoord = RpGeometryGetVertexTexCoords(pGeometry, rwTEXTURECOORDINATEINDEX0);
    for (int32 i = 0; i < nNumLines; i++)
    {
        RwTexCoords *currTC = &texCoord[i * 4];

        currTC[0].u = 0.0f;
        currTC[0].v = 1.0f;
        currTC[1].u = 1.0f;
        currTC[1].v = 1.0f;
        currTC[2].u = 1.0f;
        currTC[2].v = 0.0f;
        currTC[3].u = 0.0f;
        currTC[3].v = 0.0f;
    }

    RwRGBA *prelitColors = RpGeometryGetPreLightColors(pGeometry);
    for (int32 i = 0; i < nNumLines; i++)
    {
        RwRGBA *currCol = &prelitColors[i * 4];

        currCol[0].blue = 255;
        currCol[0].green = 255;
        currCol[0].red = 255;
        currCol[0].alpha = 255;
        currCol[1].blue = 255;
        currCol[1].green = 255;
        currCol[1].red = 255;
        currCol[1].alpha = 255;
        currCol[2].blue = 255;
        currCol[2].green = 255;
        currCol[2].red = 255;
        currCol[2].alpha = 255;
        currCol[3].blue = 255;
        currCol[3].green = 255;
        currCol[3].red = 255;
        currCol[3].alpha = 255;
    }

    RpTriangle *tlist = RpGeometryGetTriangles(pGeometry);
    for (int32 i = 0; i < nNumLines; i++)
    {
        RpGeometryTriangleSetVertexIndices(pGeometry, &tlist[i * 2], i * 4, i * 4 + 1, i * 4 + 2);
        RpGeometryTriangleSetMaterial(pGeometry, &tlist[i * 2], pMaterials[i]);

        RpGeometryTriangleSetVertexIndices(pGeometry, &tlist[i * 2 + 1], i * 4, i * 4 + 2, i * 4 + 3);
        RpGeometryTriangleSetMaterial(pGeometry, &tlist[i * 2 + 1], pMaterials[i]);

        RpMaterialDestroy(pMaterials[i]);
        pMaterials[i] = NULL;
    }

    RwSphere boundingSphere;
    RpMorphTargetCalcBoundingSphere(pMorphTarget, &boundingSphere);
    RpMorphTargetSetBoundingSphere(pMorphTarget, &boundingSphere);

    RpGeometryUnlock(pGeometry);

    pAtomic = RpAtomicCreate();
    if (!pAtomic)
    {
        for (int32 i = 0; i < 4; i++)
        {
            if (pMaterials[i])
                RpMaterialDestroy(pMaterials[i]);
        }
        RpGeometryDestroy(pGeometry);
        return NULL;
    }

    if (!RpAtomicSetGeometry(pAtomic, pGeometry, 0))
    {
        for (int32 i = 0; i < 4; i++)
        {
            if (pMaterials[i])
                RpMaterialDestroy(pMaterials[i]);
        }
        RpGeometryDestroy(pGeometry);
        RpAtomicDestroy(pAtomic);
        return NULL;
    }

    RpGeometryDestroy(pGeometry);

    rwObjectSetFlags(pAtomic, rpATOMICRENDER);

    pFrame = RwFrameCreate();
    RwFrameSetIdentity(pFrame);
    RpAtomicSetFrame(pAtomic, pFrame);

    return pAtomic;
}

RpAtomic *CCustomRoadsignMgr::CreateRoadsignAtomic(float rsWidth, float rsHeight, int32 nNumLines, char *text1,
                                                   char *text2, char *text3, char *text4, int32 nNumLettersInLine,
                                                   uint8 nPalID)
{
    char dummyLine[16] = {' '};

    RpAtomic *pClump;
    RwFrame *clFrame;
    RpAtomic *pAtomic1;

    if (!text1)
        text1 = dummyLine;
    if (!text2)
        text2 = dummyLine;
    if (!text3)
        text3 = dummyLine;
    if (!text4)
        text4 = dummyLine;

    pAtomic1 =
        CreateRoadsignAtomicA(rsWidth, rsHeight, nNumLines, text1, text2, text3, text4, nNumLettersInLine, nPalID);

    return pAtomic1;
}

RpAtomic *CCustomRoadsignMgr::RenderRoadsignAtomic(RpAtomic *pAtomic, const CVector &camPos)
{
    RwFrame *pFrame = RpAtomicGetFrame(pAtomic);
    RwMatrix *pMat = RwFrameGetMatrix(pFrame);
    RwV3d *pAtmPos = RwMatrixGetPos(pMat);

    const CVector vecDist(camPos.x - pAtmPos->x, camPos.y - pAtmPos->y, camPos.z - pAtmPos->z);
    const float distSqr = vecDist.MagnitudeSqr();

    // libGTASA has one return (its epilogue on 1184's return row) and the far test's taken edge goes straight to it,
    // with no code of its own, while the near test is that test's `else if(` (1164:10/18, against 1160:5/13). Its
    // three lines (1161-1163) have no rows, so what the far arm held (a comment, nothing) is left open (aud14)
    if (distSqr > 250000.0f)
    {
    }
    else if (distSqr >= 1600.0f)
    {
        const float ratio = (250000.0f - distSqr) / 248400.0f;
        const uint8 alpha = ratio * 254.0f;
        SetAtomicAlpha(pAtomic, alpha);
        RpAtomicRender(pAtomic);
    }
    else
    {
        RwRenderStateSet(rwRENDERSTATEALPHATESTFUNCTIONREF, (void *)100);
        SetAtomicAlpha(pAtomic, 255);
        RpAtomicRender(pAtomic);
    }

    return pAtomic;
}

// PC gives the character's cell, which the caller scales: Android's scales it here
static void getCharPXPY(uint8 letter, int32 *PX, int32 *PY)
{
    int32 px, py;

    switch (letter)
    {
    case '!':
        px = 0;
        py = 0;
        break;
    case '&':
        px = 2;
        py = 0;
        break;
    case '(':
        px = 0;
        py = 1;
        break;
    case ')':
        px = 1;
        py = 1;
        break;
    case '+':
        px = 2;
        py = 1;
        break;
    case '-':
        px = 0;
        py = 2;
        break;
    case '.':
        px = 1;
        py = 2;
        break;
    case '0':
        px = 3;
        py = 2;
        break;
    case '1':
        px = 0;
        py = 3;
        break;
    case '2':
        px = 1;
        py = 3;
        break;
    case '3':
        px = 2;
        py = 3;
        break;
    case '4':
        px = 3;
        py = 3;
        break;
    case '5':
        px = 0;
        py = 4;
        break;
    case '6':
        px = 1;
        py = 4;
        break;
    case '7':
        px = 2;
        py = 4;
        break;
    case '8':
        px = 3;
        py = 4;
        break;
    case '9':
        px = 0;
        py = 5;
        break;
    case ';':
        px = 1;
        py = 5;
        break;
    case ':':
        px = 2;
        py = 5;
        break;
    case '?':
        px = 3;
        py = 5;
        break;
    case 'A':
        px = 0;
        py = 6;
        break;
    case 'B':
        px = 1;
        py = 6;
        break;
    case 'C':
        px = 2;
        py = 6;
        break;
    case 'D':
        px = 3;
        py = 6;
        break;
    case 'E':
        px = 0;
        py = 7;
        break;
    case 'F':
        px = 1;
        py = 7;
        break;
    case 'G':
        px = 2;
        py = 7;
        break;
    case 'H':
        px = 3;
        py = 7;
        break;
    case 'I':
        px = 0;
        py = 8;
        break;
    case 'J':
        px = 1;
        py = 8;
        break;
    case 'K':
        px = 2;
        py = 8;
        break;
    case 'L':
        px = 3;
        py = 8;
        break;
    case 'M':
        px = 0;
        py = 9;
        break;
    case 'N':
        px = 1;
        py = 9;
        break;
    case 'O':
        px = 2;
        py = 9;
        break;
    case 'P':
        px = 3;
        py = 9;
        break;
    case 'Q':
        px = 0;
        py = 10;
        break;
    case 'R':
        px = 1;
        py = 10;
        break;
    case 'S':
        px = 2;
        py = 10;
        break;
    case 'T':
        px = 3;
        py = 10;
        break;
    case 'U':
        px = 0;
        py = 11;
        break;
    case 'V':
        px = 1;
        py = 11;
        break;
    case 'W':
        px = 2;
        py = 11;
        break;
    case 'X':
        px = 3;
        py = 11;
        break;
    case 'Y':
        px = 0;
        py = 12;
        break;
    case 'Z':
        px = 1;
        py = 12;
        break;
    case '[':
        px = 2;
        py = 12;
        break;
    case ']':
        px = 0;
        py = 13;
        break;
    case 'a':
        px = 1;
        py = 13;
        break;
    case 'b':
        px = 2;
        py = 13;
        break;
    case 'c':
        px = 3;
        py = 13;
        break;
    case 'd':
        px = 0;
        py = 14;
        break;
    case 'e':
        px = 1;
        py = 14;
        break;
    case 'f':
        px = 2;
        py = 14;
        break;
    case 'g':
        px = 3;
        py = 14;
        break;
    case 'h':
        px = 0;
        py = 15;
        break;
    case 'i':
        px = 1;
        py = 15;
        break;
    case 'j':
        px = 2;
        py = 15;
        break;
    case 'k':
        px = 3;
        py = 15;
        break;
    case 'l':
        px = 0;
        py = 16;
        break;
    case 'm':
        px = 1;
        py = 16;
        break;
    case 'n':
        px = 2;
        py = 16;
        break;
    case 'o':
        px = 3;
        py = 16;
        break;
    case 'p':
        px = 0;
        py = 17;
        break;
    case 'q':
        px = 1;
        py = 17;
        break;
    case 'r':
        px = 2;
        py = 17;
        break;
    case 's':
        px = 3;
        py = 17;
        break;
    case 't':
        px = 0;
        py = 18;
        break;
    case 'u':
        px = 1;
        py = 18;
        break;
    case 'v':
        px = 2;
        py = 18;
        break;
    case 'w':
        px = 3;
        py = 18;
        break;
    case 'x':
        px = 0;
        py = 19;
        break;
    case 'y':
        px = 1;
        py = 19;
        break;
    case 'z':
        px = 2;
        py = 19;
        break;
    case '<':
        px = 2;
        py = 20;
        break;
    case '>':
        px = 3;
        py = 20;
        break;
    case '^':
        px = 0;
        py = 21;
        break;
    case '~':
        px = 1;
        py = 21;
        break;
    case '%':
        px = 2;
        py = 21;
        break;
    case '#':
        px = 3;
        py = 21;
        break;
    case '$':
        px = 0;
        py = 22;
        break;
    case '*':
        px = 1;
        py = 22;
        break;
    case '@':
        px = 2;
        py = 22;
        break;
    case '|':
        px = 3;
        py = 22;
        break;
    case '{':
        px = 0;
        py = 23;
        break;
    case '}':
        px = 2;
        py = 23;
        break;
    default:
        px = 0;
        py = 26;
        break;
    }

    *PX = px;
    *PY = py;
}

static bool8 drawPlateTextEE(char *TheText, int32 nNumLetters, RwRaster *pCharsetRaster, uint16 *pPalette1555,
                             RwRaster *pPlateRaster)
{
    uint8 *pDestRaster = RwRasterLock(pPlateRaster, 0, rwRASTERLOCKWRITE | rwRASTERLOCKNOFETCH);
    if (!pDestRaster)
        return FALSE;

    uint8 *pCharset = pLockedCharsetRaster;
    if (!pCharset)
        return FALSE;

    const int32 srcStride = RwRasterGetStride(pCharsetRaster);
    if (!srcStride)
        return FALSE;

    const int32 dstStride = RwRasterGetStride(pPlateRaster);
    if (!dstStride)
        return FALSE;

    for (int32 LETTER = 0; LETTER < nNumLetters; LETTER++)
    {
        int32 PX = 1, PY = 1;
        getCharPXPY(TheText[LETTER], &PX, &PY);

        uint8 *Src = pCharset + PY * 16 * 128 + PX * 32;
        uint8 *Dst = pDestRaster + LETTER * 32;

        for (int32 j = 0; j < 16; j++)
        {
            uint64 *_src64 = (uint64 *)Src;
            uint64 *_dst64 = (uint64 *)Dst;

            *_dst64++ = *_src64++;
            *_dst64++ = *_src64++;
            *_dst64++ = *_src64++;
            *_dst64++ = *_src64++;

            Src += srcStride;
            Dst += dstStride;
        }
    }

    RwRasterUnlock(pPlateRaster);

    return TRUE;
}

RwTexture *CCustomRoadsignMgr::CreateRoadsignTexture(char *PlateText, int32 numLettersInLine)
{
    RwRaster *plateRaster;
    const uint32 BPP = 32;
    const uint32 flags = rwRASTERTYPETEXTURE | rwRASTERFORMAT8888;

    plateRaster = RwRasterCreate(numLettersInLine * 8, 16, BPP, flags);
    if (!plateRaster)
        return NULL;

    RwRaster *pCharsetRaster = RwTextureGetRaster(pCharsetTex);
    if (!pCharsetRaster)
    {
        RwRasterDestroy(plateRaster);
        return NULL;
    }

    if (!drawPlateTextEE(PlateText, numLettersInLine, pCharsetRaster, NULL, plateRaster))
    {
        RwRasterDestroy(plateRaster);
        return NULL;
    }

    RwTexture *pTex = RwTextureCreate(plateRaster);
    if (!pTex)
    {
        RwRasterDestroy(plateRaster);
        return NULL;
    }

    char textName[11] = {0};
    strncpy(textName, PlateText, 10);

    RwTextureSetName(pTex, textName);
    RwTextureSetFilterMode(pTex, rwFILTERLINEAR);

    return pTex;
}
