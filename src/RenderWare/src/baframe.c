#include "baframe.h"

/* The SDK's own baframe.obj (rwcore.lib) has the game's bytes for every function here. config/functions.csv lists
 * RwFrameSetFreeListCreateParams to _rwFrameInit (7efed0-7f040f) under baim3d.cpp (#360), but they're this file's, in
 * this order, in the SDK's object as in Android. The rest of the file is #361's */

#define RWFRAMEGLOBAL(var) (RWPLUGINOFFSET(rwFrameGlobals, RwEngineInstance, frameModule.globalsOffset)->var)

static RwInt32 _rwFrameFreeListBlockSize = 50;
static RwInt32 _rwFrameFreeListPreallocBlocks = 1;

static RwModuleInfo frameModule;

/* Written out in every function that has it here, as cl 13 won't inline these two, defined before or after */
#define rwFrameUpdateObjectsMacro(_f) \
    { \
        RwUInt32 _oldFlags = rwObjectGetPrivateFlags(RwFrameGetRootMacro(_f)); \
        if (!(_oldFlags & (rwFRAMEPRIVATEHIERARCHYSYNCLTM | rwFRAMEPRIVATEHIERARCHYSYNCOBJ))) \
        { \
            rwLinkListAddLLLink(&RWSRCGLOBAL(dirtyFrameList), &RwFrameGetRootMacro(_f)->inDirtyListLink); \
        } \
        rwObjectSetPrivateFlags(RwFrameGetRootMacro(_f), \
                                _oldFlags | rwFRAMEPRIVATEHIERARCHYSYNCLTM | rwFRAMEPRIVATEHIERARCHYSYNCOBJ); \
        rwObjectSetPrivateFlags((_f), rwObjectGetPrivateFlags(_f) | rwFRAMEPRIVATESUBTREESYNCLTM | \
                                          rwFRAMEPRIVATESUBTREESYNCOBJ); \
    }

#define rwFrameRemoveChildMacro(_child) \
    { \
        RwFrame *_parent = RwFrameGetParent(_child); \
        RwFrame *_cur = _parent->child; \
        RwFrame *_next; \
        RwFrame *_sub; \
        if (_cur == (_child)) \
        { \
            _parent->child = (_child)->next; \
        } \
        else \
        { \
            while ((_next = _cur->next) != (_child)) \
            { \
                _cur = _next; \
            } \
            _cur->next = (_child)->next; \
        } \
        rwObjectSetParent((_child), NULL); \
        (_child)->next = NULL; \
        (_child)->root = (_child); \
        _sub = (_child)->child; \
        while (_sub) \
        { \
            rwSetHierarchyRoot(_sub, (_child)); \
            _sub = _sub->next; \
        } \
        rwFrameUpdateObjectsMacro(_child); \
    }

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

/* FAKEMATCH (#418): the pragma stops cl 13 inlining a level of this into the loops that call it, which the SDK's compiler
 * doesn't do */
#pragma auto_inline(off)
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
#pragma auto_inline(on)

#ifdef NONMATCHING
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

#endif

/* A draft, and out of the #ifdef for the rwSetHierarchyRoot it brings, which is static and matches */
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

#ifdef NONMATCHING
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

RwFrame *RwFrameCreate(void)
{
    RwFrame *frame;

    frame = (RwFrame *)RwFreeListAlloc(RWFRAMEGLOBAL(frames), rwMEMHINTDUR_EVENT | rwID_FRAMELIST);
    if (!frame)
    {
        return NULL;
    }

    _rwFrameInit(frame);

    return frame;
}

RwBool RwFrameInit(RwFrame *frame)
{
    _rwFrameInit(frame);
    rwObjectSetPrivateFlags(frame, rwObjectGetPrivateFlags(frame) | rwFRAMEPRIVATESTATIC);

    return TRUE;
}

/* The SDK's own baframe.obj has the game's bytes. One byte differs, in the loop of rwFrameRemoveChildMacro: after `mov ecx, eax`
 * the original loads through the new copy, mov eax, [ecx + 9ch], where cl 13 loads through eax. Tried: the loop as `while
 * (_cur->next != child)`, with a next pointer stepped in the body, and with it set in the condition. The same goes for
 * RwFrameDestroy, RwFrameDeInit, RwFrameAddChildNoUpdate, RwFrameAddChild and RwFrameRemoveChild */
#ifdef NONMATCHING
void _rwFrameInternalDeInit(RwFrame *frame)
{
    RwFrame *child;

    _rwPluginRegistryDeInitObject(&frameTKList, frame);

    if (RwFrameGetParent(frame))
    {
        rwFrameRemoveChildMacro(frame);
    }

    if (rwObjectTestPrivateFlags(frame, rwFRAMEPRIVATEHIERARCHYSYNCLTM | rwFRAMEPRIVATEHIERARCHYSYNCOBJ))
    {
        rwLinkListRemoveLLLink(&frame->inDirtyListLink);
    }

    child = frame->child;
    while (child)
    {
        rwObjectSetParent(child, NULL);
        child = child->next;
    }
}
#endif

#ifdef NONMATCHING
RwBool RwFrameDestroy(RwFrame *frame)
{
    _rwFrameInternalDeInit(frame);

    RwFreeListFree(RWFRAMEGLOBAL(frames), frame);

    return TRUE;
}
#endif

#ifdef NONMATCHING
RwBool RwFrameDeInit(RwFrame *frame)
{
    _rwFrameInternalDeInit(frame);

    return TRUE;
}
#endif

static void rwFrameDestroyRecurse(RwFrame *frame)
{
    if (frame)
    {
        RwFrame *child;

        child = frame->child;
        while (child)
        {
            RwFrame *next = child->next;

            rwFrameDestroyRecurse(child);
            child = next;
        }

        _rwPluginRegistryDeInitObject(&frameTKList, frame);

        if (rwObjectTestPrivateFlags(frame, rwFRAMEPRIVATEHIERARCHYSYNCLTM | rwFRAMEPRIVATEHIERARCHYSYNCOBJ))
        {
            rwLinkListRemoveLLLink(&frame->inDirtyListLink);
        }

        RwFreeListFree(RWFRAMEGLOBAL(frames), frame);
    }
}

RwBool RwFrameDestroyHierarchy(RwFrame *frame)
{
    rwFrameDestroyRecurse(frame);

    return TRUE;
}

RwFrame *RwFrameUpdateObjects(RwFrame *frame)
{
    rwFrameUpdateObjectsMacro(frame);

    return frame;
}

RwMatrix *RwFrameGetLTM(RwFrame *frame)
{
    if (rwObjectTestPrivateFlags(RwFrameGetRootMacro(frame), rwFRAMEPRIVATEHIERARCHYSYNCLTM))
    {
        _rwFrameSyncHierarchyLTM(RwFrameGetRootMacro(frame));
    }

    return &frame->ltm;
}

RwFrame *(RwFrameGetRoot)(const RwFrame *frame)
{
    return RwFrameGetRootMacro(frame);
}

#ifdef NONMATCHING
RwFrame *RwFrameAddChildNoUpdate(RwFrame *parent, RwFrame *child)
{
    RwFrame *grandChild;

    if (RwFrameGetParent(child))
    {
        rwFrameRemoveChildMacro(child);
    }

    child->next = parent->child;
    parent->child = child;
    rwObjectSetParent(child, parent);

    child->root = parent->root;
    grandChild = child->child;
    while (grandChild)
    {
        rwSetHierarchyRoot(grandChild, child->root);
        grandChild = grandChild->next;
    }

    return parent;
}
#endif

#ifdef NONMATCHING
RwFrame *RwFrameAddChild(RwFrame *parent, RwFrame *child)
{
    RwFrame *grandChild;

    if (RwFrameGetParent(child))
    {
        rwFrameRemoveChildMacro(child);
    }

    child->next = parent->child;
    parent->child = child;
    rwObjectSetParent(child, parent);

    child->root = parent->root;
    grandChild = child->child;
    while (grandChild)
    {
        rwSetHierarchyRoot(grandChild, child->root);
        grandChild = grandChild->next;
    }

    if (rwObjectTestPrivateFlags(child, rwFRAMEPRIVATEHIERARCHYSYNCLTM | rwFRAMEPRIVATEHIERARCHYSYNCOBJ))
    {
        rwLinkListRemoveLLLink(&child->inDirtyListLink);
        rwObjectSetPrivateFlags(child, rwObjectGetPrivateFlags(child) & ~(rwFRAMEPRIVATEHIERARCHYSYNCLTM |
                                                                          rwFRAMEPRIVATEHIERARCHYSYNCOBJ));
    }

    rwFrameUpdateObjectsMacro(child);

    return parent;
}
#endif

#ifdef NONMATCHING
RwFrame *RwFrameRemoveChild(RwFrame *child)
{
    rwFrameRemoveChildMacro(child);

    return child;
}
#endif

RwFrame *RwFrameForAllChildren(RwFrame *frame, RwFrameCallBack callBack, void *data)
{
    RwFrame *child;

    child = frame->child;
    while (child)
    {
        RwFrame *next = child->next;

        if (!callBack(child, data))
        {
            break;
        }

        child = next;
    }

    return frame;
}

RwInt32 RwFrameCount(RwFrame *frame)
{
    RwInt32 count = 1;
    RwFrame *child;

    child = frame->child;
    while (child)
    {
        count += RwFrameCount(child);
        child = child->next;
    }

    return count;
}

RwFrame *RwFrameTranslate(RwFrame *frame, const RwV3d *v, RwOpCombineType combine)
{
    RwMatrixTranslate(&frame->modelling, v, combine);
    rwFrameUpdateObjectsMacro(frame);

    return frame;
}

RwFrame *RwFrameScale(RwFrame *frame, const RwV3d *v, RwOpCombineType combine)
{
    RwMatrixScale(&frame->modelling, v, combine);
    rwFrameUpdateObjectsMacro(frame);

    return frame;
}

RwFrame *RwFrameTransform(RwFrame *frame, const RwMatrix *m, RwOpCombineType combine)
{
    RwMatrixTransform(&frame->modelling, m, combine);
    rwFrameUpdateObjectsMacro(frame);

    return frame;
}

RwFrame *RwFrameRotate(RwFrame *frame, const RwV3d *axis, RwReal angle, RwOpCombineType combine)
{
    RwMatrixRotate(&frame->modelling, axis, angle, combine);
    rwFrameUpdateObjectsMacro(frame);

    return frame;
}

RwFrame *RwFrameSetIdentity(RwFrame *frame)
{
    RwMatrixSetIdentityMacro(&frame->modelling);
    rwFrameUpdateObjectsMacro(frame);

    return frame;
}

RwFrame *RwFrameOrthoNormalize(RwFrame *frame)
{
    RwMatrixOrthoNormalize(&frame->modelling, &frame->modelling);
    rwFrameUpdateObjectsMacro(frame);

    return frame;
}

/* The original loads frame before saving the registers, in eax, with the early exit going to a shared mov eax, [esp + 14h].
 * A while keeps frame in ecx for the early exit, and a for loads it after the pushes */
#ifdef NONMATCHING
RwFrame *RwFrameForAllObjects(RwFrame *frame, RwObjectCallBack callBack, void *data)
{
    RwLLLink *cur, *end, *next;

    end = rwLinkListGetTerminator(&frame->objectList);

    for (cur = rwLinkListGetFirstLLLink(&frame->objectList); cur != end; cur = next)
    {
        RwObjectHasFrame *object = rwLLLinkGetData(cur, RwObjectHasFrame, lFrame);

        next = rwLLLinkGetNext(cur);

        if (!callBack((RwObject *)object, data))
        {
            return frame;
        }
    }

    return frame;
}
#endif

RwInt32 _rwFrameSetStaticPluginsSize(RwInt32 size)
{
    size = (size + 3) & ~3;

    return _rwPluginRegistrySetStaticPluginsSize(&frameTKList, size);
}

RwInt32 RwFrameRegisterPlugin(RwInt32 size, RwUInt32 pluginID, RwPluginObjectConstructor constructCB,
                              RwPluginObjectDestructor destructCB, RwPluginObjectCopy copyCB)
{
    return _rwPluginRegistryAddPlugin(&frameTKList, size, pluginID, constructCB, destructCB, copyCB);
}

RwInt32 RwFrameGetPluginOffset(RwUInt32 pluginID)
{
    return _rwPluginRegistryGetPluginOffset(&frameTKList, pluginID);
}

RwBool RwFrameValidatePlugins(const RwFrame *frame)
{
    return TRUE;
}
