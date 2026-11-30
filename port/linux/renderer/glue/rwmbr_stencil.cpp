// PC D3D9: the stencil test (rwmbr_stencil.h), for PC's stencil shadows (StencilShadows.cpp, #4451).
//
// The state has to reach GL on the render queue's thread, in order with the draws. The queue's commands are Android's
// fixed table (rq/RenderQueue.h, whose rqDebugMarker no code of the port queues), so the stencil state takes that
// command's slot: its handler here pops this file's four words and sets GL's stencil state. The queue's own command
// for it belongs in rq/ (#4633).
#include "rwmbr_stencil.h"

#include <GLES2/gl2.h>

#include "../RWMBR/SDK/rq/RenderQueue.h"

namespace {

enum StencilCall
{
    STENCIL_ENABLE,
    STENCIL_FUNC,
    STENCIL_OP,
    STENCIL_WRITEMASK,
};

// RenderWare's RwStencilOperation (D3D9's D3DSTENCILOP, in the same order): D3D9's INCR and DECR wrap, the SAT ones
// clamp
GLenum GLStencilOp(unsigned int op)
{
    switch (op)
    {
    case rwSTENCILOPERATIONZERO:
        return GL_ZERO;
    case rwSTENCILOPERATIONREPLACE:
        return GL_REPLACE;
    case rwSTENCILOPERATIONINCRSAT:
        return GL_INCR;
    case rwSTENCILOPERATIONDECRSAT:
        return GL_DECR;
    case rwSTENCILOPERATIONINVERT:
        return GL_INVERT;
    case rwSTENCILOPERATIONINCR:
        return GL_INCR_WRAP;
    case rwSTENCILOPERATIONDECR:
        return GL_DECR_WRAP;
    default:
        return GL_KEEP;
    }
}

// on the render queue's thread
void RQ_Command_PortStencil(char *&qData)
{
    const unsigned int call = RQ_PopFromQueue<unsigned int>(qData);
    const unsigned int a = RQ_PopFromQueue<unsigned int>(qData);
    const unsigned int b = RQ_PopFromQueue<unsigned int>(qData);
    const unsigned int c = RQ_PopFromQueue<unsigned int>(qData);

    switch (call)
    {
    case STENCIL_ENABLE:
        if (a)
            glEnable(GL_STENCIL_TEST);
        else
            glDisable(GL_STENCIL_TEST);
        break;
    case STENCIL_FUNC:
        // RenderWare's RwStencilFunction (D3D9's D3DCMPFUNC) is GL's comparisons' order from 1; both compare the
        // masked reference with the masked stencil value
        glStencilFunc(GL_NEVER + (a - rwSTENCILFUNCTIONNEVER), (GLint)b, c);
        break;
    case STENCIL_OP:
        glStencilOp(GLStencilOp(a), GLStencilOp(b), GLStencilOp(c));
        break;
    case STENCIL_WRITEMASK:
        glStencilMask(a);
        break;
    }
}

void Queue(StencilCall call, unsigned int a, unsigned int b, unsigned int c)
{
    // the table is filled when the queue is made; this takes the slot before the first stencil command is queued
    // (ApplyQueued publishes the command with a full barrier)
    renderQueue->commands[rqDebugMarker] = RQ_Command_PortStencil;

    const unsigned int data[4] = {(unsigned int)call, a, b, c};
    renderQueue->QueueCommand(rqDebugMarker);
    renderQueue->QueueData(data, sizeof(data));
    renderQueue->ApplyQueued();
}

}  // namespace

void PortStencilEnable(RwBool on) { Queue(STENCIL_ENABLE, on ? 1 : 0, 0, 0); }

void PortStencilFunc(RwStencilFunction func, RwInt32 ref, RwUInt32 mask)
{
    Queue(STENCIL_FUNC, (unsigned int)func, (unsigned int)ref, mask);
}

void PortStencilOp(RwStencilOperation fail, RwStencilOperation zFail, RwStencilOperation zPass)
{
    Queue(STENCIL_OP, (unsigned int)fail, (unsigned int)zFail, (unsigned int)zPass);
}

void PortStencilWriteMask(RwUInt32 mask) { Queue(STENCIL_WRITEMASK, mask, 0, 0); }
