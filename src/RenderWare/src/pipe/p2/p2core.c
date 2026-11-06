#include <rwcore.h>

#include <string.h>

#include "../../plcore/baerr.h"

/* _rxHeapInitialSize (4096) and _rxPipelineMaxNodes (64) are only declared, in rwcore.h, as a C definition has the asm
 * label's own name and the build would have two of it. The asm has the same values. */

RwBool RxPipelineInstanced = FALSE;

RxHeap *_rxHeapGlobal = NULL;

/* FAKEMATCH (#404): _rxPipesFreeListBlockSize, _rxPipesFreeListPreallocBlocks and _rxPipesFreeList are static in Android;
 * the tools can't handle static here yet. The first two are only declared, as their asm labels have their own names:
 * Android and the asm both have 64 and 1. */
extern RwInt32 _rxPipesFreeListBlockSize;
extern RwInt32 _rxPipesFreeListPreallocBlocks;
RwFreeList _rxPipesFreeList;

RxPipelineNode *PipelineNodeDestroy(RxPipelineNode *node, RxPipeline *pipeline);

RwBool _rxPipelineClose(void)
{
    if (RxPipelineInstanced)
    {
        RwFreeListDestroy(RXPIPELINEGLOBAL(pipesFreeList));
        RXPIPELINEGLOBAL(pipesFreeList) = NULL;

        RxHeapDestroy(_rxHeapGlobal);
        _rxHeapGlobal = NULL;

        RxPipelineInstanced = FALSE;
    }

    return TRUE;
}

void RxPipelineSetFreeListCreateParams(RwInt32 blockSize, RwInt32 numBlocksToPrealloc)
{
    _rxPipesFreeListBlockSize = blockSize;
    _rxPipesFreeListPreallocBlocks = numBlocksToPrealloc;
}

RwBool _rxPipelineOpen(void)
{
    if (RxPipelineInstanced)
    {
        return FALSE;
    }

    _rxHeapGlobal = RxHeapCreate(_rxHeapInitialSize);

    if (_rxHeapGlobal == NULL)
    {
        return FALSE;
    }

    RXPIPELINEGLOBAL(pipesFreeList) =
        RwFreeListCreateAndPreallocateSpace(sizeof(RxPipeline), _rxPipesFreeListBlockSize, sizeof(RwUInt32),
                                            _rxPipesFreeListPreallocBlocks, &_rxPipesFreeList,
                                            rwMEMHINTDUR_GLOBAL | rwID_PIPEMODULE);

    if (RXPIPELINEGLOBAL(pipesFreeList) == NULL)
    {
        RxHeapDestroy(_rxHeapGlobal);
        _rxHeapGlobal = NULL;

        return FALSE;
    }

    RXPIPELINEGLOBAL(maxNodesPerPipe) = _rxPipelineMaxNodes;

    RxRenderStateVectorSetDefaultRenderStateVector(&RXPIPELINEGLOBAL(defaultRenderState));

    RXPIPELINEGLOBAL(allPipelines).link.prev = NULL;
    RXPIPELINEGLOBAL(allPipelines).link.next = NULL;

    RxPipelineInstanced = TRUE;

    return TRUE;
}

#ifdef NONMATCHING
/* The SDK's p2core.obj (48 build 9044) has the game's bytes. Its compiler pushes ebp on entry, with ebx, esi and edi;
 * cl pushes ebp only on the locked path, after the division that gives nodeIndex, and pops it in another order. Two
 * register choices differ as well: the node copy's source and destination addresses come from separate leas there
 * (cl makes the source from the destination), and the last loop keeps pipeline->nodes in eax where cl reloads it into
 * ecx. A struct assignment in place of the node memcpy gives the same code. */
RxPipelineNode *PipelineNodeDestroy(RxPipelineNode *node, RxPipeline *pipeline)
{
    if (pipeline->locked == FALSE)
    {
        if (node->nodeDef->nodeMethods.pipelineNodeTerm != NULL)
        {
            node->nodeDef->nodeMethods.pipelineNodeTerm(node);
        }

        node->nodeDef->InputPipesCnt--;

        if (node->nodeDef->InputPipesCnt == 0)
        {
            if (node->nodeDef->nodeMethods.nodeTerm != NULL)
            {
                node->nodeDef->nodeMethods.nodeTerm(node->nodeDef);
            }

            if (node->nodeDef->editable)
            {
                RwFree(node->nodeDef);
                node->nodeDef = NULL;
            }
        }

        if (node->initializationData != NULL)
        {
            RwFree(node->initializationData);
            node->initializationData = NULL;
            node->initializationDataSize = 0;
        }

        memset(node, 0, sizeof(RxPipelineNode));
    }
    else
    {
        RwInt32 nodeIndex;

        if (node->initializationData != NULL)
        {
            RwFree(node->initializationData);
            node->initializationData = NULL;
            node->initializationDataSize = 0;
        }

        if (node->nodeDef->InputPipesCnt == 0)
        {
            if (node->nodeDef->editable)
            {
                RwFree(node->nodeDef);
                node->nodeDef = NULL;
            }
        }

        nodeIndex = node - pipeline->nodes;

        if ((RwUInt32)nodeIndex < pipeline->numNodes - 1)
        {
            RxPipelineNodeTopSortData *topSortData, *nextTopSortData;
            RwUInt32 *output, *nextOutput;
            RwUInt32 i, j;

            output = (RwUInt32 *)&pipeline->nodes[RXPIPELINEGLOBAL(maxNodesPerPipe)] + nodeIndex * RXNODEMAXOUTPUTS;
            nextOutput = output + RXNODEMAXOUTPUTS;
            for (i = nodeIndex; i < pipeline->numNodes - 1; i++)
            {
                memcpy(output, nextOutput, RXNODEMAXOUTPUTS * sizeof(RwUInt32));

                output = nextOutput;
                nextOutput += RXNODEMAXOUTPUTS;
            }

            /* The original starts at the first node's sort data, not nodeIndex's */
            topSortData =
                (RxPipelineNodeTopSortData *)((RwUInt32 *)&pipeline->nodes[RXPIPELINEGLOBAL(maxNodesPerPipe)] +
                                              RXPIPELINEGLOBAL(maxNodesPerPipe) * RXNODEMAXOUTPUTS);
            nextTopSortData = topSortData + 1;
            for (i = nodeIndex; i < pipeline->numNodes - 1; i++)
            {
                *topSortData = *nextTopSortData;

                topSortData = nextTopSortData;
                nextTopSortData++;
            }

            for (i = nodeIndex; i < pipeline->numNodes - 1; i++)
            {
                memcpy(&(pipeline->nodes[i]), &(pipeline->nodes[i + 1]), sizeof(RxPipelineNode));

                pipeline->nodes[i].outputs -= RXNODEMAXOUTPUTS;
                pipeline->nodes[i].topSortData -= 1;
            }

            for (i = 0; i < pipeline->numNodes - 1; i++)
            {
                for (j = 0; j < pipeline->nodes[i].numOutputs; j++)
                {
                    if (pipeline->nodes[i].outputs[j] >= (RwUInt32)nodeIndex)
                    {
                        if (pipeline->nodes[i].outputs[j] == (RwUInt32)nodeIndex)
                        {
                            pipeline->nodes[i].outputs[j] = (RwUInt32)-1;
                        }
                        else
                        {
                            pipeline->nodes[i].outputs[j]--;
                        }
                    }
                }
            }
        }
    }

    pipeline->numNodes--;

    return node;
}
#endif

RxHeap *RxHeapGetGlobalHeap(void)
{
    return _rxHeapGlobal;
}

RxPacket *RxPacketCreate(RxPipelineNode *self)
{
    RxPacket *createdPacket;

    _rxExecCtxGlobal.pipeline->embeddedPacketState = rxPKST_INUSE;
    createdPacket = _rxExecCtxGlobal.pipeline->embeddedPacket;

    createdPacket->inputToClusterSlot = self->inputToClusterSlot;
    createdPacket->slotsContinue = self->slotsContinue;
    createdPacket->slotClusterRefs = self->slotClusterRefs;

    return createdPacket;
}

RxCluster *RxClusterSetStride(RxCluster *cluster, RwInt32 stride)
{
    cluster->stride = (RwUInt16)stride;

    return cluster;
}

RxCluster *RxClusterSetExternalData(RxCluster *cluster, void *data, RwInt32 stride, RwInt32 numElements)
{
    if (cluster->data != NULL && !(cluster->flags & rxCLFLAGS_EXTERNAL) && cluster->data != data)
    {
        RxHeapFree(_rxHeapGlobal, cluster->data);
        cluster->data = NULL;
    }

    cluster->data = data;
    cluster->currentData = data;

    cluster->stride = (RwUInt16)stride;

    cluster->flags |= (rxCLFLAGS_CLUSTERVALID | rxCLFLAGS_EXTERNAL);
    cluster->numAlloced = numElements;
    cluster->numUsed = numElements;

    return cluster;
}

RxCluster *RxClusterSetData(RxCluster *cluster, void *data, RwInt32 stride, RwInt32 numElements)
{
    if (cluster->data != NULL && !(cluster->flags & rxCLFLAGS_EXTERNAL) && cluster->data != data)
    {
        RxHeapFree(_rxHeapGlobal, cluster->data);
        cluster->data = NULL;
    }

    cluster->data = data;
    cluster->currentData = data;

    cluster->stride = (RwUInt16)stride;
    cluster->flags |= rxCLFLAGS_CLUSTERVALID;
    cluster->numAlloced = numElements;
    cluster->numUsed = numElements;

    return cluster;
}

/* FAKEMATCH (#430): a plain function in Android; cl only inlines it into RxClusterLockWrite as __forceinline */
__forceinline RxCluster *RxClusterInitializeData(RxCluster *cluster, RwUInt32 numElements, RwUInt16 stride)
{
    void *allocResult;
    RwUInt32 size = numElements * stride;

    if (cluster->data != NULL && !(cluster->flags & rxCLFLAGS_EXTERNAL))
    {
        RxHeapFree(_rxHeapGlobal, cluster->data);
    }

    allocResult = RxHeapAlloc(_rxHeapGlobal, size);

    cluster->data = allocResult;
    cluster->currentData = allocResult;

    cluster->numAlloced = numElements;
    cluster->numUsed = 0;

    cluster->flags |= rxCLFLAGS_CLUSTERVALID;
    cluster->stride = stride;

    return cluster;
}

RxCluster *RxClusterResizeData(RxCluster *cluster, RwUInt32 numElements)
{
    RwUInt32 newSize = cluster->stride * numElements;
    void *allocresult;

    allocresult = RxHeapRealloc(_rxHeapGlobal, cluster->data, newSize, TRUE);

    cluster->data = allocresult;
    cluster->currentData = allocresult;

    cluster->flags |= rxCLFLAGS_CLUSTERVALID;

    if (cluster->numUsed > numElements)
    {
        cluster->numUsed = numElements;
    }

    cluster->numAlloced = numElements;

    return cluster;
}

RxCluster *RxClusterDestroyData(RxCluster *cluster)
{
    if (!(cluster->flags & rxCLFLAGS_EXTERNAL))
    {
        RxHeapFree(_rxHeapGlobal, cluster->data);
    }

    cluster->data = NULL;

    cluster->numAlloced = 0;
    cluster->numUsed = 0;

    cluster->flags = rxCLFLAGS_NULL;

    return NULL;
}

RxCluster *RxClusterLockWrite(RxPacket *packet, RwUInt32 clusterIndex, RxPipelineNode *node)
{
    RwUInt32 slot = packet->inputToClusterSlot[clusterIndex];

    if (slot != (RwUInt32)-1)
    {
        RxCluster *cluster = &packet->clusters[slot];

        if (cluster->clusterRef == NULL)
        {
            RxPipelineCluster *pipelineClusterRef = packet->slotClusterRefs[slot];

            cluster->clusterRef = pipelineClusterRef;
            cluster->attributes = pipelineClusterRef->creationAttributes;
        }

        cluster->flags |= rxCLFLAGS_MODIFIED;

        if ((cluster->flags & rxCLFLAGS_EXTERNALMODIFIABLE) == rxCLFLAGS_EXTERNAL)
        {
            void *p = cluster->data;
            RwUInt32 numAlloced = cluster->numAlloced;
            RwUInt32 numUsed = cluster->numUsed;

            cluster->flags &= ~rxCLFLAGS_EXTERNAL;
            cluster->data = NULL;

            RxClusterInitializeData(cluster, numAlloced, cluster->stride);

            cluster->numUsed = numUsed;

            memcpy(cluster->data, p, numUsed * cluster->stride);
        }

        cluster->currentData = cluster->data;

        return cluster;
    }

    return NULL;
}

void RxClusterUnlock(RxCluster *cluster)
{
}

RwUInt32 RxPipelineNodeSendConfigMsg(RxPipelineNode *dest, RwUInt32 msg, RwUInt32 intparam, void *ptrparam)
{
    if (dest != NULL)
    {
        RxConfigMsgHandlerFn configmsghandler = dest->nodeDef->nodeMethods.configMsgHandler;

        if (configmsghandler != NULL)
        {
            return configmsghandler(dest, msg, intparam, ptrparam);
        }

        return 0;
    }

    return (RwUInt32)-1;
}

#ifdef NONMATCHING
/* The SDK's p2core.obj (48 build 9044) has the game's bytes. Its compiler pushes ebp before testing node->numOutputs
 * and pops it on the way out of an empty loop too; cl pushes it after the test, so an empty loop skips it. The rest is
 * the same. Merging the two ifs in the loop changes nothing. */
RxPipelineNode *RxPipelineNodeForAllConnectedOutputs(RxPipelineNode *node, RxPipeline *pipeline,
                                                     RxPipelineNodeOutputCallBack callbackfn, void *callbackdata)
{
    if (node != NULL && pipeline != NULL)
    {
        if (node >= pipeline->nodes && node < &pipeline->nodes[pipeline->numNodes] && callbackfn != NULL)
        {
            RwUInt32 n;

            for (n = 0; n < node->numOutputs; n++)
            {
                RwUInt32 outputindex = node->outputs[n];

                if (outputindex < pipeline->numNodes)
                {
                    if (callbackfn(node, &pipeline->nodes[outputindex], callbackdata) == NULL)
                    {
                        break;
                    }
                }
            }

            return node;
        }
    }

    return NULL;
}
#endif

void _rwPipelineCheckForTramplingOfNodePrivateSpace(RxPipeline *pipeline)
{
}

RxPipelineCluster *RxPipelineNodeGetPipelineCluster(RxPipelineNode *node, RwUInt32 clustersOfInterestIndex)
{
    RxPipelineCluster *result = NULL;

    if (node != NULL && clustersOfInterestIndex < node->nodeDef->io.numClustersOfInterest)
    {
        RwUInt32 packetSlotIndex = node->inputToClusterSlot[clustersOfInterestIndex];

        if (packetSlotIndex != (RwUInt32)-1)
        {
            result = node->slotClusterRefs[packetSlotIndex];
        }
    }

    return result;
}

RwUInt32 RxPipelineClusterGetCreationAttributes(RxPipelineCluster *cluster)
{
    RwUInt32 result = (RwUInt32)-1;

    if (cluster != NULL)
    {
        result = cluster->creationAttributes;
    }

    return result;
}

RxPipelineCluster *RxPipelineClusterSetCreationAttributes(RxPipelineCluster *cluster, RwUInt32 creationAttributes)
{
    RxPipelineCluster *result = NULL;

    if (cluster != NULL)
    {
        cluster->creationAttributes = creationAttributes;
        result = cluster;
    }

    return result;
}

RwUInt32 RxClusterGetAttributes(RxCluster *cluster)
{
    RwUInt32 result = (RwUInt32)-1;

    if (cluster != NULL)
    {
        result = cluster->attributes;
    }

    return result;
}

RxCluster *RxClusterSetAttributes(RxCluster *cluster, RwUInt32 attributes)
{
    RxCluster *result = NULL;

    if (cluster != NULL)
    {
        cluster->attributes = attributes;
        result = cluster;
    }

    return result;
}

RxPipeline *RxPipelineExecute(RxPipeline *pipeline, void *data, RwBool heapReset)
{
    RxPipelineNode *node;

    if (heapReset)
    {
        if (_rxHeapGlobal->dirty)
        {
            _rxHeapReset(_rxHeapGlobal);
        }
    }

    _rxExecCtxGlobal.exitCode = TRUE;
    _rxExecCtxGlobal.pipeline = pipeline;
    _rxExecCtxGlobal.params.dataParam = data;
    _rxExecCtxGlobal.params.heap = RxHeapGetGlobalHeap();

    pipeline->embeddedPacketState = rxPKST_PACKETLESS;

    node = &pipeline->nodes[0];

    {
        const RxNodeDefinition *nodeDef = node->nodeDef;
        RwUInt32 exitCode = nodeDef->nodeMethods.nodeBody(node, &_rxExecCtxGlobal.params);

        /* FAKEMATCH (#446): Android stores FALSE; the original compares the result with the edi that holds 0 and
         * stores that, which cl does only when the store is the result itself */
        if (!exitCode)
        {
            _rxExecCtxGlobal.exitCode = exitCode;
        }

        if (pipeline->embeddedPacketState > rxPKST_UNUSED)
        {
            pipeline->embeddedPacketState = rxPKST_INUSE;
            _rxPacketDestroy(pipeline->embeddedPacket);
        }
    }

    _rxExecCtxGlobal.pipeline = NULL;
    _rxExecCtxGlobal.params.dataParam = NULL;
    _rxExecCtxGlobal.params.heap = NULL;

    if (!_rxExecCtxGlobal.exitCode)
    {
        return NULL;
    }

    return pipeline;
}

RxPipeline *RxPipelineCreate(void)
{
    RxPipeline *pipeline;

    pipeline = (RxPipeline *)RwFreeListAlloc(RXPIPELINEGLOBAL(pipesFreeList), rwMEMHINTDUR_EVENT | rwID_PIPEMODULE);

    if (pipeline != NULL)
    {
        memset(pipeline, 0, sizeof(RxPipeline));
        pipeline->locked = FALSE;

        return pipeline;
    }

    RWERRORCORE((E_RW_NOMEM, sizeof(RxPipeline)));
    return NULL;
}

void _rxPipelineDestroy(RxPipeline *Pipeline)
{
    if (Pipeline != NULL)
    {
        RwUInt32 i, numNodes;
        RxPipelineNode *Node;

        Node = Pipeline->nodes;

        numNodes = Pipeline->numNodes;
        for (i = 0; i < numNodes; i++)
        {
            PipelineNodeDestroy(Node, Pipeline);
            Node++;
        }

        Pipeline->nodes = NULL;

        if (Pipeline->superBlock != NULL)
        {
            RwFree(Pipeline->superBlock);
            Pipeline->superBlock = NULL;
            Pipeline->superBlockSize = 0;
        }

        RwFreeListFree(RXPIPELINEGLOBAL(pipesFreeList), Pipeline);
    }
}
