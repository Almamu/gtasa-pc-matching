#include <rwcore.h>

/* The octree palette quantiser (the SDK's driver/common/palquant.obj in rwcore.lib, stamped 48 build 9044, which has the
   same bytes as the game). Android's palquant.cpp is another version of it (a fixed depth of 5, its own structures), so
   PC's comes from the asm, with the SDK header's structures and the SDK object's names, following Android's where the
   two agree */

typedef RwUInt32 OctantMap;

static RwUInt32 QuantDepth = 6;

/* splice[v] spreads v's QuantDepth bits one per nibble, most significant bit in the lowest nibble */
static OctantMap splice[256];

#ifdef NONMATCHING
static void RepresentativeColor(RwRGBA *color, _rwPalQuantLeafNode *Leaf);
#endif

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

/* AllocateToLeaf and CountLeafs match the original (compared with them made external), but are static, and only called
   from RwPalQuantAddImage and RwPalQuantResolvePalette, which are still asm: cl only emits them once those are compiled */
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

#ifdef NONMATCHING
/* Drafts, which nothing compiled calls yet (their callers RwPalQuantResolvePalette and RwPalQuantMatchImage are asm), so
   cl doesn't emit them and they aren't recorded. Compared with them made external:
   ExtractNodes: cl 13 keeps nodeIndex in edx across the call to RepresentativeColor, as it knows which registers that
   uses, where the original saves ebx and keeps it there.
   RepresentativeColor: the original loads each channel and multiplies it by the scale on the stack (fld [mem]; fmul
   st(1)), where cl 13 copies the scale and multiplies it by the channel (fld st; fmul [mem]), whichever way round the
   product is written (#431's float product order), and its fnstcw slot is at [esp+2], not [esp].
   GetIndex: the original's recursion is a tail call (a jmp back to its start through the argument slots), where cl 13
   makes it a loop */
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

static void RepresentativeColor(RwRGBA *color, _rwPalQuantLeafNode *Leaf)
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

static RwUInt8 GetIndex(_rwPalQuantOctNode *root, OctantMap Octs, RwInt32 depth)
{
    if (depth == 0)
    {
        return root->Leaf.palIndex;
    }

    return GetIndex(root->Branch.dir[Octs & 15], Octs >> 4, depth - 1);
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
