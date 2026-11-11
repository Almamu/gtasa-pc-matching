#include <rwcore.h>

/* The octree palette quantiser (the SDK's driver/common/palquant.obj in rwcore.lib, stamped 48 build 9044, which has the
   same bytes as the game). Android's palquant.cpp is another version of it (a fixed depth of 5, its own structures), so
   PC's comes from the asm, with the SDK header's structures and the SDK object's names, following Android's where the
   two agree */

typedef RwUInt32 OctantMap;

static RwUInt32 QuantDepth = 6;

/* splice[v] spreads v's QuantDepth bits one per nibble, most significant bit in the lowest nibble */
static OctantMap splice[256];

void RepresentativeColor(RwRGBA *color, _rwPalQuantLeafNode *Leaf);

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

/* FAKEMATCH (#1649): AllocateToLeaf and CountLeafs are static in the SDK's object, and only called from
   RwPalQuantAddImage and RwPalQuantResolvePalette, which are still asm or drafts: cl only emits a static once its caller is
   compiled, and gives it a register convention the SDK's compiler doesn't */
_rwPalQuantOctNode *AllocateToLeaf(RwPalQuant *pq, _rwPalQuantOctNode *root, OctantMap Octs, RwInt32 depth)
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

RwInt32 CountLeafs(_rwPalQuantOctNode *root, RwInt32 depth)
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

/* FAKEMATCH (#1649): assignindex, addvolume, StatsAdd, FindBestCut and CalcNodeWeights are static in the SDK's object,
   and only called from RwPalQuantResolvePalette and each other, like AllocateToLeaf */
void addvolume(_rwPalQuantOctNode *root, RwInt32 *origin, RwInt32 depth, _rwPalQuantRGBABox *region,
               _rwPalQuantLeafNode *volume);
void StatsAdd(_rwPalQuantLeafNode *dst, _rwPalQuantLeafNode *a, _rwPalQuantLeafNode *b);

#ifdef NONMATCHING
/* Drafts. assignindex, 20 bytes off: the original saves its four registers on entry, before the NULL test, where cl
   saves them after it and sends the test to the epilogue's add esp (the sunk pushes of
   2026-11-11-1048), and it adds width to each origin component as lea [eax + edx] where cl has lea [edx + eax]. The
   node's corners as a box, the corner copied from origin before width is worked out, and origin copied to a local
   (which lets cl keep origin[2] in its slot, as the original does) got the rest.

   Gives every leaf under root inside region the palette index palIndex. origin is the node's corner, in the colour
   space of QuantDepth bits a channel, and the node is 1 << depth wide */
void assignindex(_rwPalQuantOctNode *root, RwInt32 *originArg, RwInt32 depth, _rwPalQuantRGBABox *region,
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

#endif

/* A draft, but outside NONMATCHING: FindBestCut matches only while this body is compiled in the file, as cl then
   knows which registers addvolume uses (FAKEMATCH #1649, as ExtractNodes). It differs from the original in its frame
   and registers: the original keeps the node's far corner in locals and three of region->col1 in the slots of depth,
   region and a local, and cl the reverse (398 bytes). Writing the node's corners as a box, with origin copied to a
   local as in assignindex, gets closer to the original's slots but not its registers, and FindBestCut doesn't match
   with that body.

   Adds the stats of the leaves under root inside region to volume */
void addvolume(_rwPalQuantOctNode *root, RwInt32 *origin, RwInt32 depth, _rwPalQuantRGBABox *region,
               _rwPalQuantLeafNode *volume)
{
    RwInt32 width;
    RwInt32 i;

    if (!root)
    {
        return;
    }

    width = 1 << depth;

    if (origin[0] + width - region->col0[0] <= 0 || origin[1] + width - region->col0[1] <= 0 ||
        origin[2] + width - region->col0[2] <= 0 || origin[3] + width - region->col0[3] <= 0)
    {
        return;
    }

    if (origin[0] - region->col1[0] >= 0 || origin[1] - region->col1[1] >= 0 || origin[2] - region->col1[2] >= 0 ||
        origin[3] - region->col1[3] >= 0)
    {
        return;
    }

    /* All of the node is inside: its stats are its branch's sum */
    if (origin[0] - region->col0[0] >= 0 && origin[1] - region->col0[1] >= 0 && origin[2] - region->col0[2] >= 0 &&
        origin[3] - region->col0[3] >= 0 && region->col1[0] - (origin[0] + width) >= 0 &&
        region->col1[1] - (origin[1] + width) >= 0 && region->col1[2] - (origin[2] + width) >= 0 &&
        region->col1[3] - (origin[3] + width) >= 0)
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
void StatsAdd(_rwPalQuantLeafNode *dst, _rwPalQuantLeafNode *a, _rwPalQuantLeafNode *b)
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
   FAKEMATCH (#1649): matches only with addvolume's draft compiled ahead of it in this file; without a body for
   addvolume cl gives it another frame and registers */
RwReal FindBestCut(_rwPalQuantOctNode *root, _rwPalQuantRGBABox *cube, RwInt32 dir, RwInt32 *cut,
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

#ifdef NONMATCHING
/* Draft, 31 bytes off, at the end: the original adds the scaled colour to the leaf's by loading each of the leaf's
   channels and adding the scaled one to it (fld [esi + 8] / fadd st(2)), popping the leftover copies after, where cl
   adds the leaf's channel in memory to the scaled one, as in LeafAddPixel. RwRGBARealAdd either way round, the four
   adds written out, the leaf's colour through a pointer and the scale through another local didn't move it. Copying
   origin and depth to locals gets the original's slots for suborigin and the fild temporaries (they're kept in the
   dead slots of origin and depth). The NULL result in a local set at the top gets the original's xor eax, eax on entry
   and the shared epilogue.

   Sums the leaves' stats up the tree, turning each leaf's from its low bits to the whole colour on the way, and
   returns root's, or NULL */
_rwPalQuantLeafNode *CalcNodeWeights(_rwPalQuantOctNode *root, RwRGBA *origin, RwInt32 depth)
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
#endif

#ifdef NONMATCHING
/* LeafAddPixel: external, as the SDK's compiler passes a static's arguments on the stack where cl 13 uses registers,
   with color copied as in RpLightStreamRead (FAKEMATCH #563), which frees its argument slot for the fild temporaries as
   the original has them. Only the last adds differ (28 bytes): the original loads each accumulated channel and adds the
   scaled one to it (fld [eax + 8] / fadd st(2)), popping the leftover copies after, where cl adds the channel in memory
   to the scaled one (fxch / fadd [eax + 8]). RwRGBARealAdd with its operands either way round, the scale into another
   local, the products and sums written out, and the variance into a local first changed nothing.
   RwPalQuantAddImage: the code and frame are the original's in shape, with AllocateToLeaf's first level inlined, but the
   original computes the shift with mov eax, 8 / sub eax, edx and loads each pixel's red first, where cl gives
   mov al, 8 / sub al, dl and loads green first, so the registers differ (588 bytes). A shift local (RwUInt8 or int),
   & 0xff, temporaries for the four channels, a depth local, the Octs in one expression or four statements, and a helper
   for it didn't help. */
void LeafAddPixel(_rwPalQuantLeafNode *Leaf, RwRGBA *colorArg, RwReal weight)
{
    RwRGBA *color = colorArg;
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

                    Octs = splice[color->red >> (RwUInt8)(8 - QuantDepth)];
                    Octs = (Octs << 1) | splice[color->green >> (RwUInt8)(8 - QuantDepth)];
                    Octs = (Octs << 1) | splice[color->blue >> (RwUInt8)(8 - QuantDepth)];
                    Octs = (Octs << 1) | splice[color->alpha >> (RwUInt8)(8 - QuantDepth)];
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

                    Octs = splice[color->red >> (RwUInt8)(8 - QuantDepth)];
                    Octs = (Octs << 1) | splice[color->green >> (RwUInt8)(8 - QuantDepth)];
                    Octs = (Octs << 1) | splice[color->blue >> (RwUInt8)(8 - QuantDepth)];
                    Octs = (Octs << 1) | splice[color->alpha >> (RwUInt8)(8 - QuantDepth)];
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
#endif

/* FAKEMATCH (#1649): static in the SDK's object, like AllocateToLeaf. It matches only while RepresentativeColor is a
   draft: once cl has compiled that in this file, it keeps nodeIndex in edx across the call, as it knows which registers
   the callee uses, where the original saves ebx and keeps it there */
RwInt32 ExtractNodes(_rwPalQuantOctNode *root, RwRGBA *palette, RwInt32 nodeIndex, RwInt32 depth)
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

#ifdef NONMATCHING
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
#endif

#ifdef NONMATCHING
/* Drafts. RepresentativeColor: the original loads each channel and multiplies it by the scale on the stack (fld [mem];
   fmul st(1)), where cl 13 copies the scale and multiplies it by the channel (fld st; fmul [mem]), whichever way round the
   product is written (#431's float product order), and its fnstcw slot is at [esp+2], not [esp].
   GetIndex: the original's recursion is a tail call (a jmp back to its start through the argument slots), where cl 13
   makes it a loop */
void RepresentativeColor(RwRGBA *color, _rwPalQuantLeafNode *Leaf)
{
    RwReal scale;
    RwRGBAReal ac;
    RwInt32 red, green, blue, alpha;

    scale = 1.0f / Leaf->weight;
    ac.red = scale * Leaf->ac.red;
    ac.green = scale * Leaf->ac.green;
    ac.blue = scale * Leaf->ac.blue;
    ac.alpha = scale * Leaf->ac.alpha;

    /* undo the weighting of red and blue that LeafAddPixel applied */
    ac.red *= 1.9632107f;
    ac.blue *= 5.1491227f;

    red = RwInt32FromRealMacro(ac.red * 255.99f);
    green = RwInt32FromRealMacro(ac.green * 255.99f);
    blue = RwInt32FromRealMacro(ac.blue * 255.99f);
    alpha = RwInt32FromRealMacro(ac.alpha * 255.99f);

    color->red = (RwUInt8)((red < 255) ? red : 255);
    color->green = (RwUInt8)((green < 255) ? green : 255);
    color->blue = (RwUInt8)((blue < 255) ? blue : 255);
    color->alpha = (RwUInt8)((alpha < 255) ? alpha : 255);
}

RwUInt8 GetIndex(_rwPalQuantOctNode *root, OctantMap Octs, RwInt32 depth)
{
    if (depth == 0)
    {
        return root->Leaf.palIndex;
    }

    return GetIndex(root->Branch.dir[Octs & 15], Octs >> 4, depth - 1);
}
#endif

#ifdef NONMATCHING
#define PALQUANTOCTS(_color) \
    (Octs = splice[(_color)->red >> (RwUInt8)(8 - QuantDepth)], \
     Octs = (Octs << 1) | splice[(_color)->green >> (RwUInt8)(8 - QuantDepth)], \
     Octs = (Octs << 1) | splice[(_color)->blue >> (RwUInt8)(8 - QuantDepth)], \
     Octs = (Octs << 1) | splice[(_color)->alpha >> (RwUInt8)(8 - QuantDepth)])

#define MATCHPACKED(_color) \
    { \
        RwRGBA *color = _color; \
\
        PALQUANTOCTS(color); \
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

/* Gives each of img's pixels the palette index of its colour's leaf, into dstpixels, two to a byte if dstPacked.
   Draft, from Android's _rwPalQuantMatchImage with PC's QuantDepth (0x4f4 bytes against 0x510): the flow is the
   original's, with GetIndex inlined one level, but as in RwPalQuantAddImage the original works out the shift with
   mov edx, 8 / sub edx, edi from QuantDepth loaded for each pixel, where cl has mov bl, 8 / sub bl, cl, and the
   registers differ from there; the original also keeps x and dstLinePixels in the slots of dstPacked and dstdepth */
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

                        PALQUANTOCTS(color);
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
                        RwRGBA *color = srcLinePixels++;

                        PALQUANTOCTS(color);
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
#endif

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
