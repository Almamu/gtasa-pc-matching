#include "baframe.h"

/* The SDK's own baframe.obj (rwcore.lib) has the game's bytes for every function here. config/functions.csv lists
 * RwFrameSetFreeListCreateParams to _rwFrameInit (7efed0-7f040f) under baim3d.cpp (#360), but they're this file's, in
 * this order, in the SDK's object as in Android. The rest of the file is #361's */

#define RWFRAMEGLOBAL(var) (RWPLUGINOFFSET(rwFrameGlobals, RwEngineInstance, frameModule.globalsOffset)->var)

static RwInt32 _rwFrameFreeListBlockSize = 50;
static RwInt32 _rwFrameFreeListPreallocBlocks = 1;

static RwModuleInfo frameModule;

void RwFrameSetFreeListCreateParams(RwInt32 blockSize, RwInt32 numBlocksToPrealloc)
{
    _rwFrameFreeListBlockSize = blockSize;
    _rwFrameFreeListPreallocBlocks = numBlocksToPrealloc;
}

void *_rwFrameOpen(void *instance, RwInt32 offset, RwInt32 size)
{
    static RwFreeList frameFreeList;

    frameModule.globalsOffset = offset;

    RWFRAMEGLOBAL(frames) =
        RwFreeListCreateAndPreallocateSpace(frameTKList.sizeOfStruct, _rwFrameFreeListBlockSize, sizeof(RwUInt32),
                                            _rwFrameFreeListPreallocBlocks, &frameFreeList,
                                            rwMEMHINTDUR_GLOBAL | rwID_FRAMELIST);
    if (!RWFRAMEGLOBAL(frames))
    {
        return NULL;
    }

    rwLinkListInitialize(&RWSRCGLOBAL(dirtyFrameList));

    frameModule.numInstances++;

    return instance;
}

void *_rwFrameClose(void *instance, RwInt32 offset, RwInt32 size)
{
    if (RWFRAMEGLOBAL(frames))
    {
        RwFreeListDestroy(RWFRAMEGLOBAL(frames));
        RWFRAMEGLOBAL(frames) = NULL;
    }

    frameModule.numInstances--;

    return instance;
}

#ifdef NONMATCHING
/* Matches, but only the drafts below call it, and cl doesn't emit a static function nothing calls */
static void rwSetHierarchyRoot(RwFrame *frame, RwFrame *root)
{
    frame->root = root;

    frame = frame->child;
    while (frame)
    {
        rwSetHierarchyRoot(frame, root);
        frame = frame->next;
    }
}

/* The SDK's own baframe.obj has the game's bytes. Its compiler inlines RwFrameDestroyHierarchy here, and with it the
 * first level of the recursive rwFrameDestroyRecurse (#418), which cl 13 doesn't. With that level written out by hand
 * the code is the same but for where ebp, esi and edi are saved and restored: that compiler pushes ebp and esi before the
 * allocation and pops edi before the loop over the children, cl 13 only around the code that uses them */
static RwFrame *rwFrameCloneRecurse(RwFrame *oldFrame, RwFrame *newRoot)
{
    RwFrame *newFrame;

    newFrame = (RwFrame *)RwFreeListAlloc(RWFRAMEGLOBAL(frames), rwMEMHINTDUR_EVENT | rwID_FRAMELIST);
    if (!newFrame)
    {
        return NULL;
    }

    if (!newRoot)
    {
        newRoot = newFrame;
    }

    newFrame->object.type = oldFrame->object.type;
    newFrame->object.subType = oldFrame->object.subType;
    newFrame->object.flags = oldFrame->object.flags;
    newFrame->object.privateFlags = oldFrame->object.privateFlags;

    rwLinkListInitialize(&newFrame->objectList);
    rwObjectSetParent(newFrame, NULL);

    newFrame->modelling = oldFrame->modelling;

    newFrame->child = NULL;
    newFrame->next = NULL;

    newFrame->root = newRoot;

    /* the old frame's root points at its clone while the hierarchy is cloned (_rwFramePurgeClone restores it) */
    oldFrame->root = newFrame;

    {
        RwFrame *child;

        child = oldFrame->child;
        while (child)
        {
            RwFrame *newChild = rwFrameCloneRecurse(child, newRoot);

            if (!newChild)
            {
                RwFrameDestroyHierarchy(newFrame);
                return NULL;
            }

            newChild->next = newFrame->child;
            newFrame->child = newChild;
            rwObjectSetParent(newChild, newFrame);

            child = child->next;
        }
    }

    _rwPluginRegistryInitObject(&frameTKList, newFrame);
    _rwPluginRegistryCopyObject(&frameTKList, newFrame, oldFrame);

    return newFrame;
}

/* The SDK's own baframe.obj has the game's bytes. Its compiler inlines RwFrameUpdateObjects (#361's, defined later in
 * the file), which cl 13 won't, defined before or after, or `__inline` */
RwFrame *_rwFrameCloneAndLinkClones(RwFrame *root)
{
    RwFrame *newFrame;

    newFrame = rwFrameCloneRecurse(root, NULL);

    if (newFrame)
    {
        rwObjectSetPrivateFlags(newFrame, rwObjectGetPrivateFlags(newFrame) &
                                              ~(rwFRAMEPRIVATEHIERARCHYSYNCLTM | rwFRAMEPRIVATEHIERARCHYSYNCOBJ));
        RwFrameUpdateObjects(newFrame);
    }

    return newFrame;
}

/* The SDK's own baframe.obj has the game's bytes. Its compiler inlines the first level of the recursive
 * rwSetHierarchyRoot here (#418), which cl 13 doesn't. Written out by hand, cl 13 inlines the next level too, at the
 * calls in the loops, and kept from that (`#pragma auto_inline(off)` on rwSetHierarchyRoot) it keeps the child and the
 * root in ecx and edx across the calls, as it knows which registers rwSetHierarchyRoot uses, where the SDK's object saves
 * ebx, esi and edi for them */
RwFrame *_rwFramePurgeClone(RwFrame *root)
{
    RwFrame *parent;

    parent = RwFrameGetParent(root);
    if (parent)
    {
        rwSetHierarchyRoot(root, parent->root);
    }
    else
    {
        rwSetHierarchyRoot(root, root);
    }

    return root;
}

/* The SDK's own baframe.obj has the game's bytes. It inlines _rwFrameCloneAndLinkClones and _rwFramePurgeClone, and
 * so differs as they do */
RwFrame *RwFrameCloneHierarchy(RwFrame *root)
{
    RwFrame *newFrame;

    newFrame = _rwFrameCloneAndLinkClones(root);

    _rwFramePurgeClone(root);

    return newFrame;
}
#endif

RwBool RwFrameDirty(const RwFrame *frame)
{
    RwBool ret;

    ret = rwObjectTestPrivateFlags(RwFrameGetRootMacro(frame),
                                   rwFRAMEPRIVATEHIERARCHYSYNCLTM | rwFRAMEPRIVATEHIERARCHYSYNCOBJ);

    return ret;
}

void _rwFrameInit(RwFrame *frame)
{
    rwObjectInitialize(frame, rwFRAME, 0);
    rwLinkListInitialize(&frame->objectList);

    rwMatrixInitializeIdentity(&frame->modelling, rwMATRIXTYPEORTHONORMAL);
    rwMatrixInitializeIdentity(&frame->ltm, rwMATRIXTYPEORTHONORMAL);

    frame->child = NULL;
    frame->next = NULL;

    frame->root = frame;

    _rwPluginRegistryInitObject(&frameTKList, frame);
}
