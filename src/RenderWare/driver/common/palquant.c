#include <rwcore.h>

/* The octree palette quantiser (the SDK's driver/common/palquant.obj in rwcore.lib, stamped 48 build 9044, which has the
   same bytes as the game). Android's palquant.cpp is another version of it (a fixed depth of 5, its own structures), so
   PC's comes from the asm, with the SDK header's structures and the SDK object's names, following Android's where the
   two agree */

typedef RwUInt32 OctantMap;

static RwUInt32 QuantDepth = 6;

/* splice[v] spreads v's QuantDepth bits one per nibble, most significant bit in the lowest nibble */
static OctantMap splice[256];

static void RepresentativeColor(RwRGBA *color, _rwPalQuantLeafNode *Leaf);

void RwPalQuantSetMaxDepth(RwUInt32 depth)
{
    QuantDepth = (RwUInt8)depth;
}

RwUInt32 RwPalQuantGetMaxDepth(void)
{
    return QuantDepth;
}

static void InitLeaf(_rwPalQuantLeafNode *Leaf)
{
    Leaf->palIndex = 0;
    Leaf->weight = 0.0f;
    Leaf->ac.red = 0.0f;
    Leaf->ac.green = 0.0f;
    Leaf->ac.blue = 0.0f;
    Leaf->ac.alpha = 0.0f;
    Leaf->var = 0.0f;
}

static void InitBranch(_rwPalQuantBranchNode *node)
{
    RwInt32 i;

    for (i = 0; i < 16; i++)
    {
        node->dir[i] = NULL;
    }
}

static _rwPalQuantOctNode *CreateCube(RwPalQuant *pq)
{
    return (_rwPalQuantOctNode *)RwFreeListAlloc(pq->cubefreelist, rwMEMHINTDUR_EVENT | rwID_DRIVERMODULE);
}

static _rwPalQuantOctNode *AllocateToLeaf(RwPalQuant *pq, _rwPalQuantOctNode *root, OctantMap Octs, RwInt32 depth)
{
    if (depth == 0)
    {
        return root;
    }

    if (!root->Branch.dir[Octs & 15])
    {
        _rwPalQuantOctNode *node;

        node = CreateCube(pq);
        root->Branch.dir[Octs & 15] = node;
        InitBranch(&node->Branch);
        if (depth == 1)
        {
            InitLeaf(&node->Leaf);
        }
    }

    return AllocateToLeaf(pq, root->Branch.dir[Octs & 15], Octs >> 4, depth - 1);
}

static RwInt32 CountLeafs(_rwPalQuantOctNode *root, RwInt32 depth)
{
    RwInt32 n = 0;

    if (root)
    {
        if (depth > 0)
        {
            RwInt32 i;

            for (i = 0; i < 16; i++)
            {
                n += CountLeafs(root->Branch.dir[i], depth - 1);
            }
        }
        else
        {
            return 1;
        }
    }

    return n;
}

/* The helpers are all static, as in the SDK's object. Their callers' drafts (assignindex, addvolume,
   RwPalQuantResolvePalette, RwPalQuantMatchImage) are compiled in the matching build too, though not linked, so that
   VC6 emits the statics only they call (#1649); FindBestCut also needs addvolume's body ahead of it, see there */
static void addvolume(_rwPalQuantOctNode *root, RwInt32 *origin, RwInt32 depth, _rwPalQuantRGBABox *region,
               _rwPalQuantLeafNode *volume);
static void StatsAdd(_rwPalQuantLeafNode *dst, _rwPalQuantLeafNode *a, _rwPalQuantLeafNode *b);

/* (rword, 2026-11-13) Not the function order (#2285). VC6 emits a static only after its first caller, depth first in
   definition order (docs/symptoms/2026-11-13-1535-*), so the object comes out in the binary's order with
   LeafAddPixel defined ahead of AllocateToLeaf, RepresentativeColor ahead of assignindex and CountLeafs after
   CalcNodeWeights. In that order every matched function still matches and the four drafts are unchanged (1110, 2,
   398 and 919 bytes) */
/* (sdkreg, 2026-11-13) assignindex against rwcore.lib's own palquant.obj (the same VC6): only the two leas differ, and
   its FPO record agrees with ours (9 dwords of locals, 5 parameters, 4 registers). VC6 numbers a function's
   parameters (last to first) and then its locals in the order of their FIRST USE, and its operand sort puts the
   higher-ranked operand first, a symbol ranking 32 times its number and a C2 temporary 64 times (tv339 0x54c0 against
   width's $12, 0x180), which is what matched ImagePathForAllFullNames and _rwD3D9CameraClear. So the original's
   [width + corner] needs both corners held in symbols numbered before width, not in C2 temporaries. The box's split
   members do that (col1 from col0, solo1's note) but give a 0x20 frame; the corners in two RwInt32[4] arrays (23
   instructions off) or eight scalars (124) don't. The SDK object's rcsid string, defined at the top, changes nothing. */
/* (solo1, 2026-11-13, VC6 commute log) The sums' order is the operand sort's: `add tv339 width` puts the corner's C2
   temporary (hash 54c0) ahead of width ($12, 0180), and no temporary hashes below a variable's here. With
   col1 summed from col0 (`node.col1[0] = node.col0[0] + width`) the corners are the box's split members ($6-$10), width
   ($11) sorts first and all four sums are the original's, but the corners no longer take originArg's dead slot and the
   frame is 0x20 against 0x24 (29 bytes, 3 instructions: the frame size). Same with width in a block, as `width +`,
   (1 << depth) written in, col1 copied from col0 then `+= width`, origin as the parameter; col1 before col0 or
   interleaved is far worse (304) */
/* (rwl, VC6 log) The lea's base is the range with the higher number, as na15 found for _rwD3D9CameraClear: width is
   range 14 (named locals are numbered first), the corner loads C2's tv339 and tv347 (20 and 22), so the corners are the
   base; the original's [eax + edx] needs width numbered after them. width's declaration first, last or after node, or
   i or node first, changes nothing, as the named locals keep their place ahead of C2's temporaries. */
/* (na12, 2026-11-12) Also unchanged: width as RwUInt32 (the original's lea is width + origin, VC6's origin + width) */
/* (rw6a) A batch over every order of the col0 and col1 statements, width set where declared, at the top or after the
   root test, `width = 1; width <<= depth;`, the sums as origin + width, width + origin or from col0, and origin used
   as the parameter: the same 2 instructions */
/* (rw5b) Also unchanged: (1 << depth) written into each sum (either side) instead of width, bracketed sums, the
   corners read as *(origin + n); width worked out before the corners are copied makes the frame 0x20 */
/* (rw4) Under VC6 still the two lea base/index swaps (2 instructions); left, as #1928 found VC6's swaps follow the
   function's registers rather than the address form */
/* Drafts, compiled in the matching build too (see above). assignindex, 2 bytes off under VC6: it adds width to the origin components as lea [eax + edx] where VC6 has
   lea [edx + eax] (width + origin, node.col0 + width, static, and origin used straight from the argument don't change
   it). The node's corners as a box and the corner copied from origin before width is worked out got the rest. Also
   unchanged: width worked out first, col0 and col1 interleaved, width + origin in some of the four, a loop for the
   corners, and col1 summed from col0.

   Gives every leaf under root inside region the palette index palIndex. origin is the node's corner, in the colour
   space of QuantDepth bits a channel, and the node is 1 << depth wide */
static void assignindex(_rwPalQuantOctNode *root, RwInt32 *originArg, RwInt32 depth, _rwPalQuantRGBABox *region,
                 RwInt32 palIndex)
{
    RwInt32 *origin = originArg;
    RwInt32 width;
    RwInt32 i;
    _rwPalQuantRGBABox node;

    if (!root)
    {
        return;
    }

    node.col0[0] = origin[0];
    node.col0[1] = origin[1];
    node.col0[2] = origin[2];
    node.col0[3] = origin[3];
    width = 1 << depth;
    node.col1[0] = origin[0] + width;
    node.col1[1] = origin[1] + width;
    node.col1[2] = origin[2] + width;
    node.col1[3] = origin[3] + width;

    if (node.col1[0] - region->col0[0] <= 0 || node.col1[1] - region->col0[1] <= 0 ||
        node.col1[2] - region->col0[2] <= 0 || node.col1[3] - region->col0[3] <= 0)
    {
        return;
    }

    if (node.col0[0] - region->col1[0] >= 0 || node.col0[1] - region->col1[1] >= 0 ||
        node.col0[2] - region->col1[2] >= 0 || node.col0[3] - region->col1[3] >= 0)
    {
        return;
    }

    if (depth == 0)
    {
        root->Leaf.palIndex = (RwUInt8)palIndex;
        return;
    }

    depth--;
    for (i = 0; i < 16; i++)
    {
        RwInt32 suborigin[4];

        suborigin[0] = origin[0] + (((i >> 3) & 1) << depth);
        suborigin[1] = origin[1] + (((i >> 2) & 1) << depth);
        suborigin[2] = origin[2] + (((i >> 1) & 1) << depth);
        suborigin[3] = origin[3] + ((i & 1) << depth);

        assignindex(root->Branch.dir[i], suborigin, depth, region, palIndex);
    }
}

/* (rword, 2026-11-13) Not the function order (#2285). VC6 emits a static only after its first caller, depth first in
   definition order (docs/symptoms/2026-11-13-1535-*), so the object comes out in the binary's order with
   LeafAddPixel defined ahead of AllocateToLeaf, RepresentativeColor ahead of assignindex and CountLeafs after
   CalcNodeWeights. In that order every matched function still matches and the four drafts are unchanged (1110, 2,
   398 and 919 bytes) */
/* (rw4) Under VC6: 148 instructions off, frame 0x20 against the original's 0x28 (Android's addvolume is another
   version, with dr..dA locals and a depth test, so it doesn't carry over) */
/* (rw24) With the node as a box, col0 copied from origin and col1 = origin + width, as assignindex's draft has it,
   every instruction is the original's but where the corners are summed (12 instructions): the original sums the
   first three with lea [width + origin] and the last with add on width, VC6 sums the third onto origin's register
   first and the others with lea [origin + width]. width + origin, width worked out before the copies, col1 from col0,
   col1 first, the copies interleaved or origin[3] first don't do better. With the corner and origin's components in
   scalars the frame is right too, but 69 instructions are off. FindBestCut still matches with the box under VC6. */
/* A draft, but outside NONMATCHING: FindBestCut matches only while this body is compiled in the file, as cl then
   knows which registers addvolume uses. It differs from the original in its frame
   and registers: the original keeps the node's far corner in locals and three of region->col1 in the slots of depth,
   region and a local, and cl the reverse (398 bytes). Writing the node's corners as a box, with origin copied to a
   local as in assignindex, gets closer to the original's slots but not its registers, and FindBestCut doesn't match
   with that body.

   Adds the stats of the leaves under root inside region to volume */
static void addvolume(_rwPalQuantOctNode *root, RwInt32 *origin, RwInt32 depth, _rwPalQuantRGBABox *region,
               _rwPalQuantLeafNode *volume)
{
    RwInt32 width;
    RwInt32 i;
    _rwPalQuantRGBABox node;

    if (!root)
    {
        return;
    }

    node.col0[0] = origin[0];
    node.col0[1] = origin[1];
    node.col0[2] = origin[2];
    node.col0[3] = origin[3];
    width = 1 << depth;
    node.col1[0] = origin[0] + width;
    node.col1[1] = origin[1] + width;
    node.col1[2] = origin[2] + width;
    node.col1[3] = origin[3] + width;

    if (node.col1[0] - region->col0[0] <= 0 || node.col1[1] - region->col0[1] <= 0 || node.col1[2] - region->col0[2] <= 0 ||
        node.col1[3] - region->col0[3] <= 0)
    {
        return;
    }

    if (node.col0[0] - region->col1[0] >= 0 || node.col0[1] - region->col1[1] >= 0 || node.col0[2] - region->col1[2] >= 0 ||
        node.col0[3] - region->col1[3] >= 0)
    {
        return;
    }

    /* All of the node is inside: its stats are its branch's sum */
    if (node.col0[0] - region->col0[0] >= 0 && node.col0[1] - region->col0[1] >= 0 && node.col0[2] - region->col0[2] >= 0 &&
        node.col0[3] - region->col0[3] >= 0 && region->col1[0] - node.col1[0] >= 0 && region->col1[1] - node.col1[1] >= 0 &&
        region->col1[2] - node.col1[2] >= 0 && region->col1[3] - node.col1[3] >= 0)
    {
        StatsAdd(volume, volume, &root->Leaf);
        return;
    }

    if (depth > 0)
    {
        depth--;
        for (i = 0; i < 16; i++)
        {
            RwInt32 suborigin[4];

            suborigin[0] = origin[0] + (((i >> 3) & 1) << depth);
            suborigin[1] = origin[1] + (((i >> 2) & 1) << depth);
            suborigin[2] = origin[2] + (((i >> 1) & 1) << depth);
            suborigin[3] = origin[3] + ((i & 1) << depth);

            addvolume(root->Branch.dir[i], suborigin, depth, region, volume);
        }
    }
}

/* dst = a + b: the weights and colours add, and the variance gains the spread of the two means */
static void StatsAdd(_rwPalQuantLeafNode *dst, _rwPalQuantLeafNode *a, _rwPalQuantLeafNode *b)
{
    RwReal var;

    var = a->var + b->var;
    dst->var = var;

    if (a->weight > 0.0f && b->weight > 0.0f)
    {
        RwReal ia = 1.0f / a->weight;
        RwReal ib = 1.0f / b->weight;
        RwRGBAReal ma, mb;

        RwRGBARealScale(&ma, &a->ac, ia);
        RwRGBARealScale(&mb, &b->ac, ib);
        RwRGBARealSub(&ma, &ma, &mb);

        dst->var = var + (ma.red * ma.red + ma.green * ma.green + ma.blue * ma.blue + ma.alpha * ma.alpha) / (ia + ib);
    }

    RwRGBARealAdd(&dst->ac, &a->ac, &b->ac);
    dst->weight = a->weight + b->weight;
}

/* dst = a - b, StatsAdd the other way round. Only ever inlined into FindBestCut, so the SDK's object has no symbol
   for it and the name is a placeholder; written inline there, cl multiplies each mean the other way round */
static void sub_80ba30_inline(_rwPalQuantLeafNode *dst, _rwPalQuantLeafNode *a, _rwPalQuantLeafNode *b)
{
    RwReal var;

    dst->weight = a->weight - b->weight;
    RwRGBARealSub(&dst->ac, &a->ac, &b->ac);
    var = a->var - b->var;

    if (dst->weight > 0.0f && b->weight > 0.0f)
    {
        RwReal ib = 1.0f / b->weight;
        RwReal id = 1.0f / dst->weight;
        RwRGBAReal mb, md;

        RwRGBARealScale(&mb, &b->ac, ib);
        RwRGBARealScale(&md, &dst->ac, id);
        RwRGBARealSub(&mb, &mb, &md);

        var -= (mb.red * mb.red + mb.green * mb.green + mb.blue * mb.blue + mb.alpha * mb.alpha) / (ib + id);
    }

    dst->var = var;
}

/* Halves cube along dir until the two sides' variances balance, keeping the cut with the least total in cut[dir].
   It matches only with addvolume's draft compiled ahead of it in this file; without a body for addvolume VC6 gives it
   another frame and registers */
static RwReal FindBestCut(_rwPalQuantOctNode *root, _rwPalQuantRGBABox *cube, RwInt32 dir, RwInt32 *cut,
                   _rwPalQuantLeafNode *whole)
{
    _rwPalQuantRGBABox infcube;
    RwReal best;
    RwInt32 lo, hi;

    best = whole->var;
    infcube = *cube;

    lo = cube->col0[dir];
    hi = cube->col1[dir];

    while (hi - lo > 1)
    {
        RwInt32 origin[4] = {0, 0, 0, 0};
        _rwPalQuantLeafNode left, right;
        RwInt32 mid;

        mid = lo + ((hi - lo) >> 1);
        infcube.col1[dir] = mid;

        InitLeaf(&left);
        addvolume(root, origin, QuantDepth, &infcube, &left);

        sub_80ba30_inline(&right, whole, &left);

        if (left.weight == 0.0f)
        {
            lo = mid;
        }
        else if (right.weight == 0.0f)
        {
            hi = mid;
        }
        else
        {
            if (left.var + right.var < best)
            {
                best = left.var + right.var;
                cut[dir] = infcube.col1[dir];
            }

            if (left.var < right.var)
            {
                lo = mid;
            }
            else
            {
                hi = mid;
            }
        }
    }

    return best;
}

/* Sums the leaves' stats up the tree, turning each leaf's from its low bits to the whole colour on the way, and
   returns root's, or NULL. The NULL result in a local set at the top gets the original's xor eax, eax on entry and the
   shared epilogue, where returning NULL straight away doesn't */
static _rwPalQuantLeafNode *CalcNodeWeights(_rwPalQuantOctNode *root, RwRGBA *origin, RwInt32 depth)
{
    _rwPalQuantLeafNode *result = NULL;

    if (root)
    {
    if (depth > 0)
    {
        RwInt32 i;

        InitLeaf(&root->Leaf);

        for (i = 0; i < 16; i++)
        {
            RwRGBA suborigin;
            RwInt32 shift = depth - QuantDepth + 7;
            _rwPalQuantLeafNode *leaf;

            suborigin.red = origin->red + (((i >> 3) & 1) << shift);
            suborigin.green = origin->green + (((i >> 2) & 1) << shift);
            suborigin.blue = origin->blue + (((i >> 1) & 1) << shift);
            suborigin.alpha = origin->alpha + ((i & 1) << shift);

            leaf = CalcNodeWeights(root->Branch.dir[i], &suborigin, depth - 1);
            if (leaf)
            {
                StatsAdd(&root->Leaf, &root->Leaf, leaf);
            }
        }
    }
    else
    {
        RwRGBAReal c;

        {
            RwRGBAReal *ac = &root->Leaf.ac;

            root->Leaf.var -= (ac->red * ac->red + ac->green * ac->green + ac->blue * ac->blue + ac->alpha * ac->alpha) /
                              root->Leaf.weight;
        }
        if (root->Leaf.var < 0.0f)
        {
            root->Leaf.var = 0.0f;
        }

        RwRGBARealFromRwRGBA(&c, origin);

        c.red *= 0.50936967f;
        c.blue *= 0.19420783f;

        RwRGBARealScale(&c, &c, root->Leaf.weight);
        RwRGBARealAdd(&root->Leaf.ac, &root->Leaf.ac, &c);
    }

    result = &root->Leaf;
    }

    return result;
}

static void LeafAddPixel(_rwPalQuantLeafNode *Leaf, RwRGBA *color, RwReal weight)
{
    RwUInt8 mask;
    RwRGBA low;
    RwRGBAReal c;

    mask = (1 << (8 - QuantDepth)) - 1;
    low.red = color->red & mask;
    low.green = color->green & mask;
    low.blue = color->blue & mask;
    low.alpha = color->alpha & mask;

    RwRGBARealFromRwRGBA(&c, &low);

    c.red *= 0.50936967f;
    c.blue *= 0.19420783f;

    Leaf->weight += weight;
    Leaf->var += (c.red * c.red + c.green * c.green + c.blue * c.blue + c.alpha * c.alpha) * weight;
    RwRGBARealScale(&c, &c, weight);
    RwRGBARealAdd(&Leaf->ac, &Leaf->ac, &c);
}


/* The pixel's octant address at every level of the tree (Android's GetOctAdr), inlined into RwPalQuantAddImage */
static OctantMap GetOctAdr(RwRGBA *c)
{
    int cs = 8 - QuantDepth;

    return (splice[c->red >> cs] << 3) | (splice[c->green >> cs] << 2) | (splice[c->blue >> cs] << 1) |
           splice[c->alpha >> cs];
}

/* AllocateToLeaf's first level is inlined */
void RwPalQuantAddImage(RwPalQuant *pq, RwImage *img, RwReal weight)
{
    RwInt32 stride = img->stride;
    RwRGBA *palette = img->palette;
    RwUInt8 *pixels = img->cpPixels;
    RwInt32 height = img->height;
    RwInt32 x, y;

    switch (img->depth)
    {
        case 4:
        case 8:
        {
            y = height;
            while (y--)
            {
                RwUInt8 *pixel = pixels;

                x = img->width;
                while (x--)
                {
                    RwRGBA *color = &palette[*pixel];
                    OctantMap Octs;
                    _rwPalQuantOctNode *leaf;

                    Octs = GetOctAdr(color);
                    leaf = AllocateToLeaf(pq, pq->root, Octs, QuantDepth);

                    LeafAddPixel(&leaf->Leaf, color, weight);
                    pixel++;
                }

                pixels += stride;
            }
            break;
        }
        case 32:
        {
            y = height;
            while (y--)
            {
                RwRGBA *color = (RwRGBA *)pixels;

                x = img->width;
                while (x--)
                {
                    OctantMap Octs;
                    _rwPalQuantOctNode *leaf;

                    Octs = GetOctAdr(color);
                    leaf = AllocateToLeaf(pq, pq->root, Octs, QuantDepth);

                    LeafAddPixel(&leaf->Leaf, color, weight);
                    color++;
                }

                pixels += stride;
            }
            break;
        }
    }
}

static RwInt32 ExtractNodes(_rwPalQuantOctNode *root, RwRGBA *palette, RwInt32 nodeIndex, RwInt32 depth)
{
    if (root)
    {
        if (depth > 0)
        {
            RwInt32 i;

            for (i = 0; i < 16; i++)
            {
                nodeIndex = ExtractNodes(root->Branch.dir[i], palette, nodeIndex, depth - 1);
            }
        }
        else
        {
            RepresentativeColor(&palette[nodeIndex], &root->Leaf);
            root->Leaf.palIndex = (RwUInt8)nodeIndex;
            nodeIndex++;
        }
    }

    return nodeIndex;
}

/* (rword, 2026-11-13) Not the function order (#2285). VC6 emits a static only after its first caller, depth first in
   definition order (docs/symptoms/2026-11-13-1535-*), so the object comes out in the binary's order with
   LeafAddPixel defined ahead of AllocateToLeaf, RepresentativeColor ahead of assignindex and CountLeafs after
   CalcNodeWeights. In that order every matched function still matches and the four drafts are unchanged (1110, 2,
   398 and 919 bytes) */
/* A draft, compiled in the matching build for the statics only it calls (#1649) */
/* (rw4) Under VC6: 370 of 386 instructions off, frame 0x5c against the original's 0x68; not tried further */
/* Picks at most maxcols colours: every leaf's, if there are few enough, or else the means of maxcols boxes cut out of
   the colour space, each cut taken from the box with the most variance, along the channel that leaves the least.
   Returns the number of colours.
   Draft (0x55d bytes against 0x530): the shape is the original's, with CountLeafs and ExtractNodes inlined one level
   and the palette cleared from palette + 2 as the original does, but the original reloads QuantDepth after every call
   and store (the 9044 compiler's file statics, 2026-11-07-1253) where cl keeps it in ebp, and it walks Mcube[i],
   Mvv[i], Mvol[i] and Mvol[i].var as four pointers in the frame, stepping them back with i when a box can't be cut,
   where cl indexes. Not tried further */
RwInt32 RwPalQuantResolvePalette(RwRGBA *palette, RwInt32 maxcols, RwPalQuant *pq)
{
    RwRGBA rootOrigin;
    RwInt32 numcols;
    RwInt32 i;

    rootOrigin.red = 0;
    rootOrigin.green = 0;
    rootOrigin.blue = 0;
    rootOrigin.alpha = 0;
    CalcNodeWeights(pq->root, &rootOrigin, QuantDepth);

    for (i = 0; i < maxcols; i++)
    {
        palette[i].red = 0;
        palette[i].green = 0;
        palette[i].blue = 0;
        palette[i].alpha = 0;
    }

    numcols = CountLeafs(pq->root, QuantDepth);
    if (numcols <= maxcols)
    {
        ExtractNodes(pq->root, palette, 0, QuantDepth);

        return numcols;
    }

    {
        RwInt32 origin[4] = {0, 0, 0, 0};
        RwInt32 k;

        pq->Mcube[0].col0[0] = 0;
        pq->Mcube[0].col0[1] = 0;
        pq->Mcube[0].col0[2] = 0;
        pq->Mcube[0].col0[3] = 0;
        pq->Mcube[0].col1[0] = 1 << QuantDepth;
        pq->Mcube[0].col1[1] = 1 << QuantDepth;
        pq->Mcube[0].col1[2] = 1 << QuantDepth;
        pq->Mcube[0].col1[3] = 1 << QuantDepth;

        InitLeaf(&pq->Mvol[0]);
        addvolume(pq->root, origin, QuantDepth, &pq->Mcube[0], &pq->Mvol[0]);
        pq->Mvv[0] = pq->Mvol[0].var;

        for (i = 1; i < maxcols; i++)
        {
            RwReal maxvar = 0.0f;
            RwInt32 which = -1;
            RwReal cutvar[4];
            RwInt32 cut[4];
            RwInt32 dir;

            for (k = 0; k < i; k++)
            {
                if (pq->Mvv[k] > maxvar)
                {
                    maxvar = pq->Mvv[k];
                    which = k;
                }
            }

            if (which == -1)
            {
                break;
            }

            cutvar[0] = FindBestCut(pq->root, &pq->Mcube[which], 0, cut, &pq->Mvol[which]);
            cutvar[1] = FindBestCut(pq->root, &pq->Mcube[which], 1, cut, &pq->Mvol[which]);
            cutvar[2] = FindBestCut(pq->root, &pq->Mcube[which], 2, cut, &pq->Mvol[which]);
            cutvar[3] = FindBestCut(pq->root, &pq->Mcube[which], 3, cut, &pq->Mvol[which]);

            dir = 0;
            for (k = 0; k < 4; k++)
            {
                if (cutvar[k] < cutvar[dir])
                {
                    dir = k;
                }
            }

            if (cutvar[dir] < pq->Mvol[which].var)
            {
                RwInt32 subOrigin[4] = {0, 0, 0, 0};

                pq->Mcube[i] = pq->Mcube[which];
                pq->Mcube[i].col0[dir] = pq->Mcube[which].col1[dir] = (RwUInt8)cut[dir];

                InitLeaf(&pq->Mvol[which]);
                addvolume(pq->root, subOrigin, QuantDepth, &pq->Mcube[which], &pq->Mvol[which]);

                InitLeaf(&pq->Mvol[i]);
                {
                    RwInt32 subOrigin2[4] = {0, 0, 0, 0};

                    addvolume(pq->root, subOrigin2, QuantDepth, &pq->Mcube[i], &pq->Mvol[i]);
                }

                pq->Mvv[which] = pq->Mvol[which].var;
                pq->Mvv[i] = pq->Mvol[i].var;
            }
            else
            {
                /* No cut helps: this box is done, and the colour goes to another one */
                pq->Mvv[which] = 0.0f;
                i--;
            }
        }
    }

    for (i = 0; i < maxcols; i++)
    {
        RwInt32 origin[4] = {0, 0, 0, 0};

        assignindex(pq->root, origin, QuantDepth, &pq->Mcube[i], i);
        RepresentativeColor(&palette[i], &pq->Mvol[i]);
    }

    return maxcols;
}

/* RepresentativeColor matches under VC6 with the scale applied by RwRGBARealScale (the SDK macro's brackets make VC6 load
   each channel and multiply it by the scale on the stack, as the original does), and each channel clamped by storing
   255 and then storing the value if it's below that */
static void RepresentativeColor(RwRGBA *color, _rwPalQuantLeafNode *Leaf)
{
    RwReal scale;
    RwRGBAReal ac;
    RwInt32 red, green, blue, alpha;

    scale = 1.0f / Leaf->weight;
    RwRGBARealScale(&ac, &Leaf->ac, scale);

    /* undo the weighting of red and blue that LeafAddPixel applied */
    ac.red *= 1.9632107f;
    ac.blue *= 5.1491227f;

    red = RwInt32FromRealMacro(ac.red * 255.99f);
    green = RwInt32FromRealMacro(ac.green * 255.99f);
    blue = RwInt32FromRealMacro(ac.blue * 255.99f);
    alpha = RwInt32FromRealMacro(ac.alpha * 255.99f);

    color->red = 255;
    if (red < 255)
        color->red = (RwUInt8)red;
    color->green = 255;
    if (green < 255)
        color->green = (RwUInt8)green;
    color->blue = 255;
    if (blue < 255)
        color->blue = (RwUInt8)blue;
    color->alpha = 255;
    if (alpha < 255)
        color->alpha = (RwUInt8)alpha;
}

/* Android's form, with a result local; VC6 makes the recursion a tail call as the original does */
static RwUInt8 GetIndex(_rwPalQuantOctNode *root, OctantMap Octs, RwInt32 depth)
{
    RwUInt8 result;

    if (depth == 0)
    {
        result = root->Leaf.palIndex;
    }
    else
    {
        result = GetIndex(root->Branch.dir[Octs & 15], Octs >> 4, depth - 1);
    }

    return result;
}

/* A draft, compiled in the matching build for GetIndex, the static only it calls (#1649) */
#define MATCHPACKED(_color) \
    { \
        RwRGBA *color = _color; \
\
        Octs = GetOctAdr(color); \
        nodeIndex = GetIndex(pq->root, Octs, QuantDepth); \
        if (x & 1) \
        { \
            *dstLinePixels = (*dstLinePixels & 0x0f) | (nodeIndex << 4); \
            dstLinePixels++; \
        } \
        else \
        { \
            *dstLinePixels = (*dstLinePixels & 0xf0) | (nodeIndex & 0x0f); \
        } \
    }

/* (rword, 2026-11-13) Not the function order (#2285). VC6 emits a static only after its first caller, depth first in
   definition order (docs/symptoms/2026-11-13-1535-*), so the object comes out in the binary's order with
   LeafAddPixel defined ahead of AllocateToLeaf, RepresentativeColor ahead of assignindex and CountLeafs after
   CalcNodeWeights. In that order every matched function still matches and the four drafts are unchanged (1110, 2,
   398 and 919 bytes) */
/* (rw7) 30 instructions off: the unpacked 32-bit loop passes srcLinePixels++ to GetOctAdr directly (its red/green loads
   were swapped through a color local). Left: the packed store, where the original loads *dstLinePixels before the
   x & 1 test and loads it again in the else; the byte read into a local first hoists it but VC6 then reuses it in the
   else (36 forms of both arms with the local, *p or p[0], tried) */
/* (rw4) 34 instructions off (from 100) with GetOctAdr inlined as Android writes it (as RwPalQuantAddImage does): left is
   the packed branch, where the original loads *dstLinePixels into bl ahead of the x & 1 test and reloads it in the
   else, and the 32-bit loops' register choice. Unchanged: the test negated, a pointer local for dstLinePixels, the
   else written as an xor, a ?: store, the step as += x & 1, `dstPacked` without == TRUE, Android's unused maxcol */
/* Gives each of img's pixels the palette index of its colour's leaf, into dstpixels, two to a byte if dstPacked.
   Draft, from Android's _rwPalQuantMatchImage with PC's QuantDepth (0x4f4 bytes against 0x510): the flow is the
   original's, with GetIndex inlined one level; the original works out the shift with mov edx, 8 / sub edx, edi from
   QuantDepth loaded for each pixel (GetOctAdr's int cs gives that), and keeps x and dstLinePixels in the slots of
   dstPacked and dstdepth */
void RwPalQuantMatchImage(RwUInt8 *dstpixels, RwInt32 dststride, RwInt32 dstdepth, RwBool dstPacked, RwPalQuant *pq,
                          RwImage *img)
{
    RwUInt32 x, width, height, stride;
    RwUInt8 *pixels, *dstLinePixels;
    RwUInt8 nodeIndex;
    OctantMap Octs;

    stride = img->stride;
    pixels = img->cpPixels;

    if (dstdepth == 4 && dstPacked == TRUE)
    {
        switch (img->depth)
        {
            case 4:
            case 8:
            {
                RwRGBA *palette = img->palette;

                height = img->height;
                while (height--)
                {
                    RwUInt8 *srcLinePixels = pixels;

                    dstLinePixels = dstpixels;
                    width = img->width;
                    for (x = 0; x < width; x++)
                        MATCHPACKED(&palette[*srcLinePixels++]);

                    pixels += stride;
                    dstpixels += dststride;
                }
                break;
            }
            case 32:
            {
                height = img->height;
                while (height--)
                {
                    RwRGBA *srcLinePixels = (RwRGBA *)pixels;

                    dstLinePixels = dstpixels;
                    width = img->width;
                    for (x = 0; x < width; x++)
                        MATCHPACKED(srcLinePixels++);

                    pixels += stride;
                    dstpixels += dststride;
                }
                break;
            }
        }
    }
    else
    {
        switch (img->depth)
        {
            case 4:
            case 8:
            {
                RwRGBA *palette = img->palette;

                height = img->height;
                while (height--)
                {
                    RwUInt8 *srcLinePixels = pixels;

                    dstLinePixels = dstpixels;
                    width = img->width;
                    while (width--)
                    {
                        RwRGBA *color = &palette[*srcLinePixels++];

                        Octs = GetOctAdr(color);
                        nodeIndex = GetIndex(pq->root, Octs, QuantDepth);
                        *dstLinePixels++ = nodeIndex;
                    }

                    pixels += stride;
                    dstpixels += dststride;
                }
                break;
            }
            case 32:
            {
                height = img->height;
                while (height--)
                {
                    RwRGBA *srcLinePixels = (RwRGBA *)pixels;

                    dstLinePixels = dstpixels;
                    width = img->width;
                    while (width--)
                    {
                        Octs = GetOctAdr(srcLinePixels++);
                        nodeIndex = GetIndex(pq->root, Octs, QuantDepth);
                        *dstLinePixels++ = nodeIndex;
                    }

                    pixels += stride;
                    dstpixels += dststride;
                }
                break;
            }
        }
    }
}

RwBool RwPalQuantInit(RwPalQuant *pq)
{
    RwUInt32 i, j, maxval;

    maxval = 1 << QuantDepth;
    for (i = 0; i < maxval; i++)
    {
        OctantMap mask = 0;

        for (j = 0; j < QuantDepth; j++)
        {
            mask |= (i & (1 << j)) ? (1 << ((QuantDepth - 1 - j) * 4)) : 0;
        }

        splice[i] = mask;
    }

    pq->cubefreelist = RwFreeListCreate(sizeof(_rwPalQuantOctNode), 1024, sizeof(RwUInt32),
                                        rwMEMHINTDUR_EVENT | rwID_DRIVERMODULE);
    pq->root = CreateCube(pq);
    InitBranch(&pq->root->Branch);

    return TRUE;
}

static void DeleteOctTree(RwPalQuant *pq, _rwPalQuantOctNode *root, RwInt32 depth)
{
    if (root)
    {
        if (depth > 0)
        {
            RwInt32 i;

            for (i = 0; i < 16; i++)
            {
                DeleteOctTree(pq, root->Branch.dir[i], depth - 1);
            }
        }

        RwFreeListFree(pq->cubefreelist, root);
    }
}

void RwPalQuantTerm(RwPalQuant *pq)
{
    DeleteOctTree(pq, pq->root, QuantDepth);
    pq->root = NULL;
    RwFreeListDestroy(pq->cubefreelist);
}
