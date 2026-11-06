#include <rwcore.h>

/* Updates a dirty root's descendants: a frame's LTM is rebuilt from its parent's when it or an ancestor is marked
 * (the flags accumulate down the hierarchy), and its objects are synced */
/* FAKEMATCH (#495): static in Android and the SDK's object, but only _rwFrameSyncDirty, a draft, calls it, so cl drops
 * a static copy from the matching build; it's external there */
#ifdef NONMATCHING
static
#endif
void FrameSyncHierarchyRecurse(RwFrame *frame, RwInt32 flags)
{
    while (frame)
    {
        RwInt32 accumflags = flags | rwObjectGetPrivateFlags(frame);

        if (accumflags & rwFRAMEPRIVATESUBTREESYNCLTM)
        {
            RwMatrixMultiply(&frame->ltm, &frame->modelling, &RwFrameGetParent(frame)->ltm);
        }

        {
            RwLLLink *current, *end;

            current = rwLinkListGetFirstLLLink(&frame->objectList);
            end = rwLinkListGetTerminator(&frame->objectList);
            while (current != end)
            {
                RwObjectHasFrame *object = rwLLLinkGetData(current, RwObjectHasFrame, lFrame);

                object->sync(object);
                current = rwLLLinkGetNext(current);
            }
        }

        rwObjectSetPrivateFlags(frame, rwObjectGetPrivateFlags(frame) &
                                           ~(rwFRAMEPRIVATESUBTREESYNCLTM | rwFRAMEPRIVATESUBTREESYNCOBJ));

        FrameSyncHierarchyRecurse(frame->child, accumflags);

        frame = frame->next;
    }
}

#ifdef NONMATCHING
/* The SDK's basync.obj has the game's bytes. Its compiler keeps frame in ebp (pushed first) and the list's end in edi,
 * where cl swaps them (frame in edi, end in ebp); the order of the end's and the first link's loads, or testing the
 * terminator in the loop's condition, didn't change that */
static void FrameSyncHierarchyRecurseNoLTM(RwFrame *frame)
{
    while (frame)
    {
        RwLLLink *current, *end;

        current = rwLinkListGetFirstLLLink(&frame->objectList);
        end = rwLinkListGetTerminator(&frame->objectList);
        while (current != end)
        {
            RwObjectHasFrame *object = rwLLLinkGetData(current, RwObjectHasFrame, lFrame);

            object->sync(object);
            current = rwLLLinkGetNext(current);
        }

        rwObjectSetPrivateFlags(frame, rwObjectGetPrivateFlags(frame) & ~rwFRAMEPRIVATESUBTREESYNCOBJ);

        FrameSyncHierarchyRecurseNoLTM(frame->child);

        frame = frame->next;
    }
}

/* __forceinline: the original compiler inlines it into _rwFrameSyncDirty, which cl only does with it (only the draft
 * uses it, so there's no FAKEMATCH) */
static __forceinline void FrameSyncHierarchy(RwFrame *frame)
{
    RwInt32 oldFlags = rwObjectGetPrivateFlags(frame);

    if (oldFlags & rwFRAMEPRIVATEHIERARCHYSYNCLTM)
    {
        if (oldFlags & rwFRAMEPRIVATESUBTREESYNCLTM)
        {
            RwMatrixCopy(&frame->ltm, &frame->modelling);
        }

        {
            RwLLLink *current, *end;

            current = rwLinkListGetFirstLLLink(&frame->objectList);
            end = rwLinkListGetTerminator(&frame->objectList);
            while (current != end)
            {
                RwObjectHasFrame *object = rwLLLinkGetData(current, RwObjectHasFrame, lFrame);

                object->sync(object);
                current = rwLLLinkGetNext(current);
            }
        }

        /* FAKEMATCH (#418): Android calls FrameSyncHierarchyRecurse(frame->child, oldFlags & rwFRAMEPRIVATESUBTREESYNCLTM)
           here. The original compiler inlined one level of it, which cl 13 won't do for a recursive function, so that
           level is written out */
        {
            RwFrame *child = frame->child;
            RwInt32 flags = oldFlags & rwFRAMEPRIVATESUBTREESYNCLTM;

            while (child)
            {
                RwInt32 accumflags = flags | rwObjectGetPrivateFlags(child);

                if (accumflags & rwFRAMEPRIVATESUBTREESYNCLTM)
                {
                    RwMatrixMultiply(&child->ltm, &child->modelling, &RwFrameGetParent(child)->ltm);
                }

                {
                    RwLLLink *current, *end;

                    current = rwLinkListGetFirstLLLink(&child->objectList);
                    end = rwLinkListGetTerminator(&child->objectList);
                    while (current != end)
                    {
                        RwObjectHasFrame *object = rwLLLinkGetData(current, RwObjectHasFrame, lFrame);

                        object->sync(object);
                        current = rwLLLinkGetNext(current);
                    }
                }

                rwObjectSetPrivateFlags(child, rwObjectGetPrivateFlags(child) &
                                                   ~(rwFRAMEPRIVATESUBTREESYNCLTM | rwFRAMEPRIVATESUBTREESYNCOBJ));

                FrameSyncHierarchyRecurse(child->child, accumflags);

                child = child->next;
            }
        }
    }
    else
    {
        {
            RwLLLink *current, *end;

            current = rwLinkListGetFirstLLLink(&frame->objectList);
            end = rwLinkListGetTerminator(&frame->objectList);
            while (current != end)
            {
                RwObjectHasFrame *object = rwLLLinkGetData(current, RwObjectHasFrame, lFrame);

                object->sync(object);
                current = rwLLLinkGetNext(current);
            }
        }

        /* FAKEMATCH (#418): Android calls FrameSyncHierarchyRecurseNoLTM(frame->child) here; one level of it is written
           out, as above */
        {
            RwFrame *child = frame->child;

            while (child)
            {
                RwLLLink *current, *end;

                current = rwLinkListGetFirstLLLink(&child->objectList);
                end = rwLinkListGetTerminator(&child->objectList);
                while (current != end)
                {
                    RwObjectHasFrame *object = rwLLLinkGetData(current, RwObjectHasFrame, lFrame);

                    object->sync(object);
                    current = rwLLLinkGetNext(current);
                }

                rwObjectSetPrivateFlags(child, rwObjectGetPrivateFlags(child) & ~rwFRAMEPRIVATESUBTREESYNCOBJ);

                FrameSyncHierarchyRecurseNoLTM(child->child);

                child = child->next;
            }
        }
    }

    rwObjectSetPrivateFlags(frame, oldFlags & ~(rwFRAMEPRIVATEHIERARCHYSYNCLTM | rwFRAMEPRIVATEHIERARCHYSYNCOBJ |
                                                rwFRAMEPRIVATESUBTREESYNCLTM | rwFRAMEPRIVATESUBTREESYNCOBJ));
}

/* The SDK's basync.obj has the game's bytes. With FrameSyncHierarchy and one level of each recursion inlined, only
 * registers differ: the original takes ecx for the parent's LTM and eax for the frame's in the inlined
 * FrameSyncHierarchyRecurse's RwMatrixMultiply call (cl: eax and edx), loads the child before storing the flags, and uses
 * edx where cl uses ecx for two later values. A local for the child didn't change that */
RwBool _rwFrameSyncDirty(void)
{
    RwLLLink *lpFrameCur, *lpFrameEnd;

    lpFrameCur = rwLinkListGetFirstLLLink(&RWSRCGLOBAL(dirtyFrameList));
    lpFrameEnd = rwLinkListGetTerminator(&RWSRCGLOBAL(dirtyFrameList));
    while (lpFrameCur != lpFrameEnd)
    {
        RwFrame *rootFrame = rwLLLinkGetData(lpFrameCur, RwFrame, inDirtyListLink);

        FrameSyncHierarchy(rootFrame);

        lpFrameCur = rwLLLinkGetNext(lpFrameCur);
    }

    rwLinkListInitialize(&RWSRCGLOBAL(dirtyFrameList));

    return TRUE;
}
#endif

static void FrameSyncHierarchyLTMRecurse(RwFrame *frame, RwInt32 flags)
{
    while (frame)
    {
        RwInt32 accumflags = flags | rwObjectGetPrivateFlags(frame);

        if (accumflags & rwFRAMEPRIVATESUBTREESYNCLTM)
        {
            RwMatrixMultiply(&frame->ltm, &frame->modelling, &RwFrameGetParent(frame)->ltm);
            rwObjectSetPrivateFlags(frame, rwObjectGetPrivateFlags(frame) & ~rwFRAMEPRIVATESUBTREESYNCLTM);
        }

        FrameSyncHierarchyLTMRecurse(frame->child, accumflags);

        frame = frame->next;
    }
}

void _rwFrameSyncHierarchyLTM(RwFrame *frame)
{
    RwInt32 oldFlags = rwObjectGetPrivateFlags(frame);

    if (oldFlags & rwFRAMEPRIVATESUBTREESYNCLTM)
    {
        RwMatrixCopy(&frame->ltm, &frame->modelling);
    }

    /* FAKEMATCH (#418): Android calls FrameSyncHierarchyLTMRecurse(frame->child, oldFlags) here. The original compiler
       inlined one level of it, which cl 13 won't do for a recursive function, so that level is written out */
    {
        RwFrame *child = frame->child;

        while (child)
        {
            RwInt32 accumflags = oldFlags | rwObjectGetPrivateFlags(child);

            if (accumflags & rwFRAMEPRIVATESUBTREESYNCLTM)
            {
                RwMatrixMultiply(&child->ltm, &child->modelling, &RwFrameGetParent(child)->ltm);
                rwObjectSetPrivateFlags(child, rwObjectGetPrivateFlags(child) & ~rwFRAMEPRIVATESUBTREESYNCLTM);
            }

            FrameSyncHierarchyLTMRecurse(child->child, accumflags);

            child = child->next;
        }
    }

    rwObjectSetPrivateFlags(frame, oldFlags & ~(rwFRAMEPRIVATEHIERARCHYSYNCLTM | rwFRAMEPRIVATESUBTREESYNCLTM));
}
