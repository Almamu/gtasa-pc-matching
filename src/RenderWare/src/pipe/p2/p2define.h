#pragma once

#include <rwcore.h>

/* Android's p2define.h, as far as this file's functions need it. The functions themselves are declared in rwcore.h,
 * but for the ones below. */

typedef struct P2MemoryLimits P2MemoryLimits;

struct P2MemoryLimits
{
    RwUInt8 *StalacTiteBase;
    RwUInt8 *StalacMiteBase;
};

/* Android's names, not RenderWare's (the macros aren't in the DWARF): the unlock's scratch allocations, and
 * _NodeClone's block parts, are rounded up to a pointer's size */
#define rxSTALACUNIT sizeof(void *)
#define rxSTALACMASK (rxSTALACUNIT - 1)
#define rxP2ALIGN(_size) (((_size) + rxSTALACMASK) & ~rxSTALACMASK)

typedef struct tagTopSortData TopSortData;

struct tagTopSortData
{
    RxPipeline *pipeline;
    RwUInt32 nodesArraySlot;
};

/* The dependency chase's types (Android's p2core.h): rwcore.h only names rxReq */
typedef struct RwReqEntry RwReqEntry;

typedef struct RwScopeTrace RwScopeTrace;

struct rxReq
{
    RwUInt32 numused;
    RwUInt32 numalloced;
    RwUInt32 unavailslots;
    RwReqEntry *reqentries;
    RxPipelineNode *node;
};

struct RwReqEntry
{
    RxClusterDefinition *clusterDef;
    RxClusterValidityReq required;
    RwUInt32 inputs;
    RwScopeTrace *st;
    RwReqEntry *next;
    rxReq *req;
    RwUInt32 outbf;
    RwUInt32 assignedslot;
    RxPipelineNode *originatingNode;
};

struct RwScopeTrace
{
    RwReqEntry *head;
    RwScopeTrace *continuation;
    RwScopeTrace *next;
    RwScopeTrace *parent;
};

/* functions (defined in p2define.c) */
void *StalacTiteAlloc(RwUInt32 size);
void *StalacMiteAlloc(RwUInt32 size);
RwUInt32 PipelineCalcNumUniqueClusters(RxPipeline *pipeline);
/* static in Android, external here (FAKEMATCH #475, in p2define.c) */
RwBool ReallocAndFixupSuperBlock(RxPipeline *pipeline, RwUInt32 newSize);
RwBool LockPipelineExpandData(RxPipeline *dstPipe, RxPipeline *srcPipe);
RwBool _NodeCreate(RxPipeline *pipeline, RxPipelineNode *node, RxNodeDefinition *nodespec);
void PipelineTopSort(TopSortData *data, RwUInt32 nodeIndex);

/* defined in p2core.c */
RxPipelineNode *PipelineNodeDestroy(RxPipelineNode *node, RxPipeline *pipeline);

/* defined in p2dep.c */
RwUInt32 _rxChaseDependencies(RxPipeline *pipeline);
