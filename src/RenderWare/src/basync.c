#include <rwcore.h>

/* Updates a dirty root's descendants: a frame's LTM is rebuilt from its parent's when it or an ancestor is marked
 * (the flags accumulate down the hierarchy), and its objects are synced */
static void FrameSyncHierarchyRecurse(RwFrame *frame, RwInt32 flags)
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

/* (sdkreg, 2026-11-13) The priorities, from the log's block lines: frame 4 + 12 + 72 - 13 = 75 (blocks where a range
   is live without a reference count against it: the preheader's 1 and the object loop's 12), the list's end 36 + 24 =
   60, so the original needs frame 15 lower or the end 16 higher (one more reference in the object loop, or that loop
   referring to five ranges: weight 20 takes 20 off frame and adds 16 to the end). The functions moved below
   _rwFrameSyncDirty (with prototypes), the sync pointer in a local, the terminator in the loop's test, a repeated
   guard test and the SDK object's rcsid string at the top change nothing. The FPO record agrees (1 parameter, 3
   registers, no locals). */
/* (free1, 2026-11-13) Confirms il3's reading from the other side: clearing the flag BEFORE the object loop (moving its
   refs out of the outer loop's last block) gives the original's registers exactly (frame ebp, end edi), so only that
   block's weight stands between this and a match; but the original clears it after the loop (its `and al, 0F7h` follows
   the loop's exit), so that isn't the form. The end read first with the first link as `end->next`, and the list through
   a `RwLinkList *` local, change nothing. */
/* (il3, 2026-11-12, VC6's logging C2) frame's priority is 75 against the list end's 60, so frame is coloured first and
   takes edi. 72 of the 75 come from the outer loop's last block (flags, child, next, test), weighing 2 x 3 as it refers to
   frame and to the temporaries of the constants 0 and 0F7h. At 59 or less (C2 patched in a scratch copy) the end takes edi,
   frame ebp (ebx carries 100 from the 0F7h temporary, which has only ebx), and this is the original byte for byte. All 25
   forms tried (do-whiles, a goto, recursion on next, for loops, locals, register, casts) gave the same blocks and numbers:
   the optimiser has made them one before the allocator. */
/* (na8, 2026-11-12) In a scratch file under VC6 the frame stays in edi with the child read into a local, the next
   frame read before the recursive call, a non-static, a guarded do-while, recursion on frame->next in place of the
   loop, and the first link read as frame->objectList.link.next. */
/* (rw5a) Nor (480 combinations): privateFlags cleared directly, a guarded do-while object loop, object at function
   level, the next link read before the callback, the child read before the step, RwFrameGetChild/RwFrameGetNext. */
/* (rw3a, VC6) Also no change: if/do-while, a for loop stepping frame, `!= NULL`, the child read into a local before
   the step, the object list through a local or a for loop, the terminator in the loop's condition, end declared first. */
/* A draft, compiled in the matching build too, as _rwFrameSyncDirty only matches with it there (as a static).
 * The SDK's basync.obj has the game's bytes. Its compiler keeps frame in ebp (pushed first) and the list's end in edi,
 * where cl 13 and VC6 swap them (frame in edi, end in ebp); the order of the end's and the first link's loads, or
 * testing the terminator in the loop's condition, didn't change that under cl 13 */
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

/* inlined into _rwFrameSyncDirty, with no address of its own */
static void FrameSyncHierarchy(RwFrame *frame)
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

        FrameSyncHierarchyRecurse(frame->child, oldFlags & rwFRAMEPRIVATESUBTREESYNCLTM);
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

        FrameSyncHierarchyRecurseNoLTM(frame->child);
    }

    rwObjectSetPrivateFlags(frame, oldFlags & ~(rwFRAMEPRIVATEHIERARCHYSYNCLTM | rwFRAMEPRIVATEHIERARCHYSYNCOBJ |
                                                rwFRAMEPRIVATESUBTREESYNCLTM | rwFRAMEPRIVATESUBTREESYNCOBJ));
}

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

    FrameSyncHierarchyLTMRecurse(frame->child, oldFlags);

    rwObjectSetPrivateFlags(frame, oldFlags & ~(rwFRAMEPRIVATEHIERARCHYSYNCLTM | rwFRAMEPRIVATESUBTREESYNCLTM));
}
