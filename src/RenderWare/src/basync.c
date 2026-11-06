#include <rwcore.h>

/* FAKEMATCH (#404): static in Android; the tools can't handle static here yet */
void FrameSyncHierarchyLTMRecurse(RwFrame *frame, RwInt32 flags)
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
