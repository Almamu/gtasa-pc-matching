#include "p2define.h"

#include <stdarg.h>
#include <string.h>

#include "../../plcore/baerr.h"

static P2MemoryLimits gMemoryLimits;

static RxNodeDefinition *_NodeClone(RxPipelineNode *node, RxClusterDefinition *cluster2add);

void *StalacTiteAlloc(RwUInt32 size)
{
    size = (size + rxSTALACMASK) & ~rxSTALACMASK;

    gMemoryLimits.StalacTiteBase -= size;

    if (gMemoryLimits.StalacTiteBase < gMemoryLimits.StalacMiteBase)
    {
        gMemoryLimits.StalacTiteBase += size;

        RWERRORCORE((E_RW_NOMEM, size));
        return NULL;
    }

    return gMemoryLimits.StalacTiteBase;
}

void *StalacMiteAlloc(RwUInt32 size)
{
    size = (size + rxSTALACMASK) & ~rxSTALACMASK;

    gMemoryLimits.StalacMiteBase += size;

    if (gMemoryLimits.StalacMiteBase > gMemoryLimits.StalacTiteBase)
    {
        gMemoryLimits.StalacMiteBase -= size;

        RWERRORCORE((E_RW_NOMEM, size));
        return NULL;
    }

    return gMemoryLimits.StalacMiteBase - size;
}

/* lastAddress is taken from newAddress at the top of the loop, as the original does: its back jump lands on that copy
 * (805968, mov ebp, edi), and the first pass copies the NULL newAddress starts with, from the register that also clears
 * the count. Android sets lastAddress to NULL before the loop and copies at the bottom, after the count, which VC6
 * compiles as a copy at the bottom and a separate xor ebp, ebp (72 bytes off, #1838) */
RwUInt32 PipelineCalcNumUniqueClusters(RxPipeline *pipeline)
{
    RxClusterDefinition *newAddress, *lastAddress;
    RwUInt32 numUniqueClusters;
    RwUInt32 i, j;

    numUniqueClusters = 0;
    newAddress = NULL;

    for (;;)
    {
        lastAddress = newAddress;
        newAddress = (RxClusterDefinition *)0xFFFFFFFF;

        for (i = 0; i < pipeline->numNodes; i++)
        {
            RxNodeDefinition *nodeDef = pipeline->nodes[i].nodeDef;

            for (j = 0; j < nodeDef->io.numClustersOfInterest; j++)
            {
                RxClusterDefinition *address = nodeDef->io.clustersOfInterest[j].clusterDef;

                if (address > lastAddress && address < newAddress)
                {
                    newAddress = address;
                }
            }
        }

        if (newAddress == (RxClusterDefinition *)0xFFFFFFFF)
        {
            break;
        }

        numUniqueClusters++;
    }

    return numUniqueClusters;
}

/* The drafts here (RxLockedPipeUnlock and its inlined helpers, RxLockedPipeAddFragment) are compiled in the
 * matching build too, though not linked: the static helpers are only kept out of line, as in the original, while all
 * their callers are compiled */
static RwBool ReallocAndFixupSuperBlock(RxPipeline *pipeline, RwUInt32 newSize)
{
    void *oldBlock, *newBlock;
    RwUInt32 i;

    oldBlock = pipeline->superBlock;
    newBlock = RwRealloc(oldBlock, newSize, rwMEMHINTFLAG_RESIZABLE | rwMEMHINTDUR_GLOBAL | rwID_PIPEMODULE);
    if (newBlock != NULL)
    {
        const RwUInt32 numNodes = pipeline->numNodes;
        RwInt32 diff;

        diff = (RwUInt8 *)newBlock - (RwUInt8 *)oldBlock;

        pipeline->superBlock = newBlock;
        pipeline->superBlockSize = newSize;

        pipeline->nodes = (RxPipelineNode *)newBlock;
        if (pipeline->embeddedPacket != NULL)
            pipeline->embeddedPacket = (RxPacket *)((RwUInt8 *)pipeline->embeddedPacket + diff);
        if (pipeline->inputRequirements != NULL)
            pipeline->inputRequirements = (RxPipelineRequiresCluster *)((RwUInt8 *)pipeline->inputRequirements + diff);

        for (i = 0; i < numNodes; i++)
        {
            if (pipeline->nodes[i].outputs != NULL)
                pipeline->nodes[i].outputs = (RwUInt32 *)((RwUInt8 *)pipeline->nodes[i].outputs + diff);
            if (pipeline->nodes[i].slotClusterRefs != NULL)
                pipeline->nodes[i].slotClusterRefs =
                    (RxPipelineCluster **)((RwUInt8 *)pipeline->nodes[i].slotClusterRefs + diff);
            if (pipeline->nodes[i].slotsContinue != NULL)
                pipeline->nodes[i].slotsContinue = (RwUInt32 *)((RwUInt8 *)pipeline->nodes[i].slotsContinue + diff);
            if (pipeline->nodes[i].privateData != NULL)
                pipeline->nodes[i].privateData = (void *)((RwUInt8 *)pipeline->nodes[i].privateData + diff);
            if (pipeline->nodes[i].inputToClusterSlot != NULL)
                pipeline->nodes[i].inputToClusterSlot =
                    (RwUInt32 *)((RwUInt8 *)pipeline->nodes[i].inputToClusterSlot + diff);
            if (pipeline->nodes[i].topSortData != NULL)
                pipeline->nodes[i].topSortData =
                    (RxPipelineNodeTopSortData *)((RwUInt8 *)pipeline->nodes[i].topSortData + diff);
        }

        return TRUE;
    }

    RWERRORCORE((E_RW_NOMEM, newSize));
    return FALSE;
}

/* The node copy is a memcpy: with a structure assignment VC6 writes the fields after it through [offset + nodes] */
static RwBool LockPipelineExpandData(RxPipeline *dstPipe, RxPipeline *srcPipe)
{
    RwInt32 i;
    RwUInt32 *outputs;
    RxPipelineNodeTopSortData *topSortArray;

    if (dstPipe != srcPipe)
    {
        for (i = srcPipe->numNodes - 1; i >= 0; i--)
        {
            memcpy(&dstPipe->nodes[i], &srcPipe->nodes[i], sizeof(RxPipelineNode));

            dstPipe->nodes[i].slotClusterRefs = NULL;
            dstPipe->nodes[i].slotsContinue = NULL;
            dstPipe->nodes[i].privateData = NULL;
            dstPipe->nodes[i].inputToClusterSlot = NULL;

            if (dstPipe->nodes[i].initializationDataSize > 0)
            {
                dstPipe->nodes[i].initializationData =
                    RwMalloc(dstPipe->nodes[i].initializationDataSize, rwMEMHINTDUR_EVENT | rwID_PIPEMODULE);
                if (dstPipe->nodes[i].initializationData == NULL)
                {
                    RWERRORCORE((E_RW_NOMEM, dstPipe->nodes[i].initializationDataSize));
                    return FALSE;
                }

                memcpy(dstPipe->nodes[i].initializationData, srcPipe->nodes[i].initializationData,
                       dstPipe->nodes[i].initializationDataSize);
            }
        }

        dstPipe->numNodes = srcPipe->numNodes;
    }

    outputs = (RwUInt32 *)&dstPipe->nodes[RXPIPELINEGLOBAL(maxNodesPerPipe)];

    for (i = srcPipe->numNodes - 1; i >= 0; i--)
    {
        dstPipe->nodes[i].outputs = &outputs[i * RXNODEMAXOUTPUTS];
        if (srcPipe->nodes[i].outputs != NULL)
        {
            memcpy(dstPipe->nodes[i].outputs, srcPipe->nodes[i].outputs, RXNODEMAXOUTPUTS * sizeof(RwUInt32));
        }
    }

    topSortArray = (RxPipelineNodeTopSortData *)&outputs[RXPIPELINEGLOBAL(maxNodesPerPipe) * RXNODEMAXOUTPUTS];

    for (i = 0; (RwUInt32)i < srcPipe->numNodes; i++)
    {
        topSortArray[i].numIns = 0;
        topSortArray[i].numInsVisited = 0;
        topSortArray[i].req = NULL;
        dstPipe->nodes[i].topSortData = &topSortArray[i];
    }

    return TRUE;
}

/* Inlined into RxLockedPipeUnlock, its only caller, so it goes with it */
static RwUInt32 CalcNodesOutputsCompactedMemSize(RxPipeline *pipeline)
{
    RwUInt32 i, size;

    size = pipeline->numNodes * sizeof(RxPipelineNode);
    for (i = 0; i < pipeline->numNodes; i++)
    {
        /* original bug: every pass adds the first node's output count, not node i's */
        size += pipeline->nodes->numOutputs * sizeof(RwUInt32);
    }

    return size;
}

/* Inlined into RxLockedPipeUnlock, its only caller, so it goes with it. Where Android adds each node's private data
 * size unconditionally and the packet only for a non-zero cluster count, PC's inlined copy tests the size and adds it
 * (`mov esi, [ecx+34h]; test esi, esi; je; add eax, esi`) and adds the packet with no test (lea eax, [eax + edx*4]
 * then the 14h of sizeof(RxPacket) - sizeof(RxCluster), straight into the block size) */
static RwUInt32 CalcUnlockPersistentMemSize(RxPipeline *pipeline, RwUInt32 numClusters)
{
    RwUInt32 i;
    RwUInt32 blockSize;

    blockSize = 0;

    blockSize += numClusters * sizeof(RxPipelineCluster);

    blockSize += numClusters * sizeof(RxPipelineRequiresCluster);

    blockSize += pipeline->numNodes * numClusters * sizeof(RxPipelineCluster *);

    blockSize += pipeline->numNodes * (numClusters + 1) * sizeof(RwUInt32);

    for (i = 0; i < pipeline->numNodes; i++)
    {
        if (pipeline->nodes[i].nodeDef->pipelineNodePrivateDataSize)
        {
            blockSize += pipeline->nodes[i].nodeDef->pipelineNodePrivateDataSize;
        }

        blockSize += pipeline->nodes[i].nodeDef->io.numClustersOfInterest * sizeof(RwUInt32);
    }

    blockSize += sizeof(RxPacket) + (numClusters - 1) * sizeof(RxCluster);

    return blockSize;
}

static RxNodeDefinition *_NodeClone(RxPipelineNode *node, RxClusterDefinition *cluster2add)
{
    RxNodeDefinition *result;
    RxNodeDefinition *source;
    RwUInt32 destnumcli, size, i;
    RwUInt8 *block;

    source = node->nodeDef;

    if (cluster2add == NULL)
    {
        destnumcli = source->io.numClustersOfInterest;
    }
    else
    {
        destnumcli = source->io.numClustersOfInterest + 1;
    }

    size = (sizeof(RxNodeDefinition) + rxP2ALIGN(strlen(source->name) + 1) +
            rxP2ALIGN(destnumcli * sizeof(RxClusterRef)));

    size += (rxP2ALIGN(destnumcli * sizeof(RxClusterValidityReq)) +
             rxP2ALIGN(source->io.numOutputs * sizeof(RxOutputSpec)));

    for (i = 0; i < source->io.numOutputs; i++)
    {
        size += rxP2ALIGN(strlen(source->io.outputs[i].name) + 1);
        size += rxP2ALIGN(destnumcli * sizeof(RxClusterValid));
    }

    block = (RwUInt8 *)RwMalloc(size, rwMEMHINTDUR_EVENT | rwID_PIPEMODULE);

    if (block != NULL)
    {
        result = (RxNodeDefinition *)block;
        block += sizeof(RxNodeDefinition);

        result->name = (RwChar *)block;
        block += rxP2ALIGN(strlen(source->name) + 1);
        strcpy(result->name, source->name);

        result->nodeMethods = source->nodeMethods;

        result->io.numClustersOfInterest = destnumcli;
        result->io.clustersOfInterest = (RxClusterRef *)block;
        block += rxP2ALIGN(destnumcli * sizeof(RxClusterRef));

        for (i = 0; i < source->io.numClustersOfInterest; i++)
        {
            result->io.clustersOfInterest[i].forcePresent = source->io.clustersOfInterest[i].forcePresent;

            result->io.clustersOfInterest[i].clusterDef = source->io.clustersOfInterest[i].clusterDef;

            result->io.clustersOfInterest[i].reserved = source->io.clustersOfInterest[i].reserved;
        }

        if (cluster2add != NULL)
        {
            result->io.clustersOfInterest[i].forcePresent = rxCLALLOWABSENT;

            result->io.clustersOfInterest[i].clusterDef = cluster2add;

            result->io.clustersOfInterest[i].reserved = 0;
        }

        result->io.inputRequirements = (RxClusterValidityReq *)block;
        block += rxP2ALIGN(destnumcli * sizeof(RxClusterValidityReq));
        memcpy(result->io.inputRequirements, source->io.inputRequirements,
               source->io.numClustersOfInterest * sizeof(RxClusterValidityReq));

        if (cluster2add != NULL)
        {
            result->io.inputRequirements[destnumcli - 1] = rxCLREQ_DONTWANT;
        }

        result->io.numOutputs = source->io.numOutputs;
        result->io.outputs = (RxOutputSpec *)block;
        block += rxP2ALIGN(source->io.numOutputs * sizeof(RxOutputSpec));

        for (i = 0; i < source->io.numOutputs; i++)
        {
            result->io.outputs[i].name = (RwChar *)block;
            block += rxP2ALIGN(strlen(source->io.outputs[i].name) + 1);
            strcpy(result->io.outputs[i].name, source->io.outputs[i].name);

            result->io.outputs[i].outputClusters = (RxClusterValid *)block;
            block += rxP2ALIGN(destnumcli * sizeof(RxClusterValid));
            memcpy(result->io.outputs[i].outputClusters, source->io.outputs[i].outputClusters,
                   source->io.numClustersOfInterest * sizeof(RxClusterValid));

            if (cluster2add != NULL)
            {
                result->io.outputs[i].outputClusters[destnumcli - 1] = source->io.outputs[i].allOtherClusters;
            }

            result->io.outputs[i].allOtherClusters = source->io.outputs[i].allOtherClusters;
        }

        result->pipelineNodePrivateDataSize = source->pipelineNodePrivateDataSize;
        result->editable = rxNODEDEFEDITABLE;

        result->InputPipesCnt = 0;

        if (source->InputPipesCnt == 0 && source->editable)
        {
            RwFree(source);
        }

        node->nodeDef = result;

        return result;
    }

    RWERRORCORE((E_RW_NOMEM, size));
    return NULL;
}

/* Inlined into RxPipelineNodeCloneDefinition, its only caller */
static RwUInt32 IoSpecSearchForCluster(RxIoSpec *iospec, RxClusterDefinition *clusterDef)
{
    RwUInt32 n, result = (RwUInt32)-1;

    for (n = 0; n < iospec->numClustersOfInterest; n++)
    {
        if (iospec->clustersOfInterest[n].clusterDef == clusterDef)
        {
            result = n;
            break;
        }
    }

    return result;
}

/* All three errors only set result, and the work is under one `if (result)` with one `return result;` after it (rwblk,
   VC6 blocks log). After the third error VC6 knows result is FALSE, so that path skips the result test and returns 0:
   `xor eax, eax` and a copy of the epilogue (`copy ... for jmp@<the if's line> cost=8`), as the original has it in
   place. The other two errors go through the third test, so the result test's `je` goes to the shared `mov eax, ebp`
   return, and result, also stored in the third error's block, keeps ebp (prio 25). Android's early returns (the third
   error's and `if (!result) return FALSE;`) gave the result test its own epilogue copy (132 bytes), and the work under
   the if with the third error still returning FALSE left result live through the work unreferenced, so it went to
   memory (257) */
static RwBool _NodeCreate(RxPipeline *pipeline, RxPipelineNode *node, RxNodeDefinition *nodespec)
{
    RxPipelineNodeTopSortData *topSortData;
    RwUInt32 *outputs;
    RwBool result = TRUE;
    RwUInt32 n;

    n = nodespec->io.numOutputs;

    memset(node, 0, sizeof(RxPipelineNode));

    if (n > RXNODEMAXOUTPUTS)
    {
        RWERRORCORE((E_RX_NODETOOMANYOUTPUTS));
        result = FALSE;
    }

    if (nodespec->io.numClustersOfInterest > RXNODEMAXCLUSTERSOFINTEREST)
    {
        RWERRORCORE((E_RX_NODETOOMANYCLUSTERSOFINTEREST));
        result = FALSE;
    }

    /* original bug: tests the new node's output count against the node limit, not pipeline->numNodes */
    if (n >= RXPIPELINEGLOBAL(maxNodesPerPipe))
    {
        RWERRORCORE((E_RX_PIPELINETOOMANYNODES));
        result = FALSE;
    }

    if (result)
    {
        outputs = (RwUInt32 *)&pipeline->nodes[RXPIPELINEGLOBAL(maxNodesPerPipe)];
        outputs += pipeline->numNodes * RXNODEMAXOUTPUTS;

        node->outputs = outputs;
        node->numOutputs = n;

        for (n = 0; n < node->numOutputs; n++)
        {
            *outputs++ = (RwUInt32)-1;
        }

        topSortData = (RxPipelineNodeTopSortData *)((RwUInt32 *)&pipeline->nodes[RXPIPELINEGLOBAL(maxNodesPerPipe)] +
                                                    RXPIPELINEGLOBAL(maxNodesPerPipe) * RXNODEMAXOUTPUTS);
        topSortData += pipeline->numNodes;

        topSortData->numIns = 0;
        topSortData->numInsVisited = 0;
        topSortData->req = NULL;

        node->topSortData = topSortData;
        node->initializationData = NULL;
        node->initializationDataSize = 0;

        node->nodeDef = nodespec;

        pipeline->numNodes++;
    }

    return result;
}

/* Inlined into PipelineUnlockTopSort, so it goes with it */
static void PipelineTallyInputs(RxPipeline *pipeline)
{
    RxPipelineNode *nodes;
    RwUInt32 i;

    nodes = pipeline->nodes;
    for (i = 0; i < pipeline->numNodes; i++)
    {
        if (nodes->nodeDef != NULL)
        {
            nodes->topSortData->numInsVisited = 0;

            nodes->topSortData->numIns = 0;
        }
        nodes++;
    }

    nodes = pipeline->nodes;
    for (i = 0; i < pipeline->numNodes; i++)
    {
        if (nodes->nodeDef != NULL)
        {
            if (nodes->numOutputs != 0)
            {
                int j;
                RwUInt32 *outputs = nodes->outputs;

                j = nodes->numOutputs;
                do
                {
                    if (*outputs != (RwUInt32)-1)
                    {
                        pipeline->nodes[*outputs].topSortData->numIns++;
                    }
                    outputs++;
                } while (--j);
            }
        }
        nodes++;
    }
}

/* The `curNode->numOutputs != 0` test around the last loop, which Android doesn't have, gives the original's extra test
 * and jump */
static void PipelineTopSort(TopSortData *data, RwUInt32 nodeIndex)
{
    RxPipelineNode *curNode;
    RwUInt32 i;
    RwUInt32 j;

    i = data->nodesArraySlot;

    if (i != nodeIndex)
    {
        RwUInt32 tmpOutput;
        RwUInt32 *outputsI, *outputsJ;
        RxPipelineNodeTopSortData tempTopSortData;
        RxPipelineNodeTopSortData *topSortDataI, *topSortDataJ;
        RxPipelineNode tmpNode;
        RwUInt32 k, l;

        outputsI = data->pipeline->nodes[i].outputs;
        outputsJ = data->pipeline->nodes[nodeIndex].outputs;
        for (k = 0; k < RXNODEMAXOUTPUTS; k++)
        {
            tmpOutput = outputsI[k];
            outputsI[k] = outputsJ[k];
            outputsJ[k] = tmpOutput;
        }

        data->pipeline->nodes[i].outputs = outputsJ;
        data->pipeline->nodes[nodeIndex].outputs = outputsI;

        topSortDataI = data->pipeline->nodes[i].topSortData;
        topSortDataJ = data->pipeline->nodes[nodeIndex].topSortData;
        tempTopSortData = *topSortDataI;
        *topSortDataI = *topSortDataJ;
        *topSortDataJ = tempTopSortData;

        data->pipeline->nodes[i].topSortData = topSortDataJ;
        data->pipeline->nodes[nodeIndex].topSortData = topSortDataI;

        tmpNode = data->pipeline->nodes[i];
        data->pipeline->nodes[i] = data->pipeline->nodes[nodeIndex];
        data->pipeline->nodes[nodeIndex] = tmpNode;

        for (k = 0; k < data->pipeline->numNodes; k++)
        {
            RxPipelineNode *node = &data->pipeline->nodes[k];

            for (l = 0; l < node->numOutputs; l++)
            {
                if (node->outputs[l] == i)
                {
                    node->outputs[l] = nodeIndex;
                }
                else if (node->outputs[l] == nodeIndex)
                {
                    node->outputs[l] = i;
                }
            }
        }
    }

    curNode = &data->pipeline->nodes[data->nodesArraySlot];
    data->nodesArraySlot++;

    if (curNode->numOutputs != 0)
    {
        for (j = 0; j < curNode->numOutputs; j++)
        {
            RwUInt32 outIndex = curNode->outputs[j];

            if (outIndex != (RwUInt32)-1)
            {
                RxPipelineNode *outNode = &data->pipeline->nodes[outIndex];

                outNode->topSortData->numInsVisited++;
                if (outNode->topSortData->numIns == outNode->topSortData->numInsVisited)
                {
                    PipelineTopSort(data, outIndex);
                }
            }
        }
    }
}

static RwUInt32 PipelineNode2Index(RxPipeline *pipeline, RxPipelineNode *node)
{
    RwUInt32 nodeIndex = node - pipeline->nodes;

    if (&pipeline->nodes[nodeIndex] == node && nodeIndex < pipeline->numNodes)
    {
        return nodeIndex;
    }

    return (RwUInt32)-1;
}

/* Inlined into RxLockedPipeUnlock, its only caller, so it goes with it. __forceinline, as cl scores it early=106 against a
 * limit of 105 at /d2inlS100 and keeps a call, and a static that isn't in the original has nowhere to go */
static __forceinline RxPipeline *PipelineUnlockTopSort(RxPipeline *pipeline)
{
    RwUInt32 i;
    TopSortData data;

    data.pipeline = pipeline;
    data.nodesArraySlot = 0;

    PipelineTallyInputs(pipeline);

    if (pipeline->nodes[pipeline->entryPoint].topSortData->numIns != 0)
    {
        RWERRORCORE((E_RX_INVALIDENTRYPOINT));
        return NULL;
    }

    for (i = 0; i < pipeline->numNodes; i++)
    {
        if (i != pipeline->entryPoint && pipeline->nodes[i].topSortData->numIns == 0)
        {
            RWERRORCORE((E_RX_FRAGMENTEDPIPELINE));
            return NULL;
        }
    }

    PipelineTopSort(&data, pipeline->entryPoint);

    for (i = 0; i < pipeline->numNodes; i++)
    {
        if (pipeline->nodes[i].topSortData->numIns != pipeline->nodes[i].topSortData->numInsVisited)
        {
            RWERRORCORE((E_RX_CYCLICPIPELINE));
            return NULL;
        }
    }

    pipeline->entryPoint = 0;

    return pipeline;
}

RxNodeDefinition *RxPipelineNodeCloneDefinition(RxPipelineNode *node, RxClusterDefinition *cluster2add)
{
    RxNodeDefinition *result = NULL;

    if (node != NULL)
    {
        /* PC tests the index after the search, where Android returns NULL from in it: the original's NULL comes from
           result, and its not-found path (the index's -1) is threaded straight to the clone */
        RwUInt32 clusterindex = (RwUInt32)-1;

        if (cluster2add != NULL)
        {
            clusterindex = IoSpecSearchForCluster(&node->nodeDef->io, cluster2add);
        }

        if (clusterindex == (RwUInt32)-1)
        {
            result = _NodeClone(node, cluster2add);
        }
    }

    return result;
}

RwUInt32 *RxPipelineNodeFindOutputByName(RxPipelineNode *node, const RwChar *outputname)
{
    if (node != NULL && node->nodeDef != NULL && outputname != NULL)
    {
        int n;
        int numouts = node->nodeDef->io.numOutputs;
        RxOutputSpec *out;

        for (n = 0, out = node->nodeDef->io.outputs; n < numouts; n++, out++)
        {
            if (!rwstrcmp(out->name, outputname))
            {
                return &node->outputs[n];
            }
        }
    }

    return NULL;
}

RwUInt32 *RxPipelineNodeFindOutputByIndex(RxPipelineNode *node, RwUInt32 outputindex)
{
    if (node != NULL && node->nodeDef != NULL && outputindex < node->numOutputs)
    {
        return &node->outputs[outputindex];
    }

    return NULL;
}

RxPipelineNode *RxPipelineNodeFindInput(RxPipelineNode *node)
{
    if (node != NULL && node->nodeDef != NULL)
    {
        return node;
    }

    return NULL;
}

RxPipeline *RxPipelineNodeRequestCluster(RxPipeline *pipeline, RxPipelineNode *node, RxClusterDefinition *clusterDef)
{
    if (pipeline != NULL && pipeline->locked && node != NULL && node->nodeDef != NULL && clusterDef != NULL)
    {
        RxIoSpec *iospec = &node->nodeDef->io;
        RxNodeDefinition *nodespec;
        RwUInt32 i;

        for (i = 0; i < iospec->numClustersOfInterest; i++)
        {
            if (iospec->clustersOfInterest[i].clusterDef == clusterDef)
            {
                return NULL;
            }
        }

        nodespec = _NodeClone(node, clusterDef);

        if (nodespec == NULL)
        {
            return NULL;
        }

        nodespec->io.inputRequirements[nodespec->io.numClustersOfInterest - 1] = rxCLREQ_OPTIONAL;

        return pipeline;
    }

    return NULL;
}

RxPipeline *RxPipelineNodeReplaceCluster(RxPipeline *pipeline, RxPipelineNode *node, RxClusterDefinition *oldClusterDef,
                                         RxClusterDefinition *newClusterDef)
{
    if (pipeline != NULL && pipeline->locked && node != NULL && node->nodeDef != NULL && oldClusterDef != NULL &&
        newClusterDef != NULL)
    {
        RxIoSpec *iospec = &node->nodeDef->io;
        RwUInt32 i;

        for (i = 0; i < iospec->numClustersOfInterest; i++)
        {
            if (iospec->clustersOfInterest[i].clusterDef == oldClusterDef)
            {
                break;
            }
        }

        if (i != iospec->numClustersOfInterest)
        {
            RxNodeDefinition *nodespec = _NodeClone(node, NULL);

            if (nodespec != NULL)
            {
                nodespec->io.clustersOfInterest[i].clusterDef = newClusterDef;

                return pipeline;
            }
        }
    }

    return NULL;
}

void *RxPipelineNodeCreateInitData(RxPipelineNode *node, RwUInt32 size)
{
    if (node->initializationData != NULL)
    {
        RwFree(node->initializationData);
        node->initializationData = NULL;
        node->initializationDataSize = 0;
    }

    node->initializationData = RwMalloc(size, rwMEMHINTDUR_EVENT | rwID_PIPEMODULE);
    if (node->initializationData == NULL)
    {
        RWERRORCORE((E_RW_NOMEM, size));
        return NULL;
    }

    node->initializationDataSize = size;

    return node->initializationData;
}

void *RxPipelineNodeGetInitData(RxPipelineNode *node)
{
    return node->initializationData;
}

/* (rwz2, 2026-11-15) #2542's result-variable rule: libGTASA's DWARF lists no result local in RxLockedPipeUnlock or
   in the inlined PipelineUnlockTopSort (only data, i and the three RWERROR blocks), and the gap is still the RwError
   slots (frame 0x20 against 0x14), which the inliner's parameters don't touch. Unchanged (211, 76 masked). */
/* (rwinl, 2026-11-14) The call list's difference (23 calls against the SDK object's 21: one __rwerror/RwErrorSet pair
   more) isn't an inline verdict: the exact replay gives the SDK object's calls. Ours has two blocks for error 0x24
   (push 24h, at 1eb and 52a) where the SDK object has one. With every RwError in one slot ([esp+20h] in the SDK
   object) the two blocks are identical and VC6 merges them, so the missing pair follows from the slot question
   below. */
/* (idavc6) Not the inliner: the exact replay of VC6's inliner (docs/symptoms/2026-11-14-1107-*) reproduces this
   function's log and gives rwcore.lib's calls. PipelineUnlockTopSort is the last call of the list (left=1), so whether
   it's charged (plain static: 292, and PipelineTallyInputs' 194 under it) or not (__forceinline: neither) changes no
   verdict. The RwError slots are given when the frame is laid out, after the copy is spliced in. */
/* (rwline2, 2026-11-14) The shared RwError slot: under VC6 the RWERROR blocks of an inlined helper never share a slot
   with each other (one of them can share the caller's), while the same blocks written in the caller all share one
   (scratch tests: plain static, __inline and __forceinline helpers, errors in or out of loops, one exit or several).
   With PipelineUnlockTopSort's body (and PipelineTallyInputs', which VC6 then calls unless it's also written in place)
   written into RxLockedPipeUnlock in a block, the frame is the original's 0x14 and the diff against rwcore.lib's object
   drops from 211 to 98 (45 with registers masked); left: the entry point error isn't cross-jumped into the
   fragmented one's tail, the zero register (edi) doesn't last to `pipeline->entryPoint = 0`, and the outputs loop's
   NULL arm comes first in the original. libGTASA has both helpers as inlined functions (a later revision?), so this
   form is a lead, not kept. Its columns also give the parameter test as `((RxPipeline *)NULL != pipeline) &&` /
   `(FALSE != pipeline->locked)` (both at column 29), which changes nothing here. */
/* (rwnull, 2026-11-14) No inline marking or size of the helper gives the shared slot. Scratch tests under VC6 (a helper
   with two or three RWERRORCORE blocks after one in the caller): plain static, `__inline`, the errors in an else
   chain, through a result local, in loops, each in a block of its own, or split into two nested helpers with one
   block each all leave the helper's second and later blocks a slot of their own (its first shares the caller's; with
   no error in the caller none share). All of those helpers are far under 175, so the limit isn't it either. The one
   inlined form that shares is a single `RwError` declared at the helper's top for all its errors, which RWERROR's
   own block local doesn't give; the body written in the function is still the only RWERROR form found. */
/* VC6 log (rwl2): neither the inliner nor the allocator comes first. The inliner makes the original's calls: the four
   size/sort helpers and PipelineTallyInputs inlined (1784 of a 2436 budget), ReallocAndFixupSuperBlock, PipelineTopSort
   and _rxChaseDependencies called. The first difference is the frame (no VC6 log stage), the RwError slots as below.
   The same shape is in _rwStringStreamFindAndRead (rwstring.c): the original shares RwError slots across the caller's
   and inlined helpers' error blocks in a way VC6's block scopes don't give us. */
/* (rw29) 886 bytes from 1287, with totalOutputs = 0 at its declaration (the original's zero store into its slot
   ahead of the entry point test) and CalcUnlockPersistentMemSize's two forms above: the code is the original's
   through the size computation, the realloc and the clean-up of the outputs, but for the frame (0x20 against 0x14).
   VC6 gives each RWERRORCORE inlined from PipelineUnlockTopSort its own RwError slot, where the original puts every
   RwError of the function in one slot (overlapping its other short-lived locals, as it does TopSortData with the
   unique-cluster count's loop counter), and so can cross-jump the entry point error into the cyclic one (push 24h;
   jmp); the stack offsets differ from there on. */
/* (rw8) PipelineUnlockTopSort plain static or static __inline (it was __forceinline), error/doneNodes assigned
   before the entry point test or after it instead of at their declarations: byte-identical (210) */
/* (rw7) 210 instructions off: the original's frame is 0x14 against VC6's 0x20, and it stores a zero local before the
   entry point test. Hoisting every declaration to the top, without or with initialisers, and nodeDef/node declared once
   for the three loops give byte-identical code */
/* The SDK's p2define.obj (48 build 9044) has the game's bytes. It inlines PipelineCalcNumUniqueClusters (itself a draft
 * for its scheduling), and the original's register allocation differs from the start: it keeps a zero in edi for the
 * tests and stores, and pipeline->numNodes in esi, through the whole size computation, where cl uses memory operands
 * and other registers. */
/* (rwsweep, 2026-11-15) FRAME LAYOUT: 211 off rwcore.lib's p2define.obj, 76 masked, and the first difference is the
   frame, 0x20 here against 0x14 (three 4-byte RwError slots fewer in the SDK object), which shifts every slot
   (0x34->0x28 x17, 0x20->0x1c x5) and the branch targets after it (12 instructions fewer). Requirement: the RwError
   blocks of the caller and the inlined helpers sharing slots as the SDK's do (see the rwnull rules); registers are
   not the gap */
RxPipeline *RxLockedPipeUnlock(RxPipeline *pipeline)
{
    if (pipeline != NULL && pipeline->locked)
    {
        if (pipeline->numNodes != 0)
        {
            RxPipelineNodeTopSortData *newTopSortData;
            RxPipelineNodeTopSortData *topSortData;
            RwUInt32 numUniqueClusters;
            RwUInt32 unlockStartBlockSize;
            RwUInt32 unlockEndBlockSize;
            RwUInt32 topSortBlockSize;
            RwUInt32 depChaseBlockSize;
            RwUInt32 totalOutputs = 0;
            RwUInt32 *newOutputs;
            RwUInt32 *outputs;
            RwBool error = FALSE;
            RwUInt32 doneNodes = 0;
            RwInt32 i;

            if (pipeline->entryPoint >= pipeline->numNodes || pipeline->nodes[pipeline->entryPoint].nodeDef == NULL)
            {
                RWERRORCORE((E_RX_INVALIDENTRYPOINT));
                return NULL;
            }

            numUniqueClusters = PipelineCalcNumUniqueClusters(pipeline);

            depChaseBlockSize = RXPIPELINEGLOBAL(maxNodesPerPipe) * sizeof(RxPipelineNodeTopSortData);
            topSortBlockSize =
                RXPIPELINEGLOBAL(maxNodesPerPipe) *
                (sizeof(RxPipelineNode) + RXNODEMAXOUTPUTS * sizeof(RwUInt32) + sizeof(RxPipelineNodeTopSortData));

            depChaseBlockSize += CalcNodesOutputsCompactedMemSize(pipeline);
            depChaseBlockSize += pipeline->numNodes * sizeof(rxReq);
            depChaseBlockSize += pipeline->numNodes * numUniqueClusters * sizeof(RwReqEntry);
            depChaseBlockSize += pipeline->numNodes * numUniqueClusters * sizeof(RwScopeTrace);
            depChaseBlockSize += CalcUnlockPersistentMemSize(pipeline, numUniqueClusters);

            unlockStartBlockSize = topSortBlockSize;
            if (depChaseBlockSize > unlockStartBlockSize)
            {
                unlockStartBlockSize = depChaseBlockSize;
            }

            if (unlockStartBlockSize > pipeline->superBlockSize)
            {
                if (!ReallocAndFixupSuperBlock(pipeline, unlockStartBlockSize))
                {
                    return NULL;
                }
            }

            gMemoryLimits.StalacTiteBase = (RwUInt8 *)pipeline->superBlock + unlockStartBlockSize;
            gMemoryLimits.StalacMiteBase = NULL;

            if (!PipelineUnlockTopSort(pipeline))
            {
                return NULL;
            }

            /* Move the nodes' top-sort data to the end of the block, then pack their outputs right after the nodes */
            outputs = (RwUInt32 *)&pipeline->nodes[RXPIPELINEGLOBAL(maxNodesPerPipe)];
            topSortData = (RxPipelineNodeTopSortData *)&outputs[RXPIPELINEGLOBAL(maxNodesPerPipe) * RXNODEMAXOUTPUTS];
            topSortData += pipeline->numNodes - 1;

            newTopSortData = (RxPipelineNodeTopSortData *)((RwUInt8 *)pipeline->superBlock + unlockStartBlockSize);
            newTopSortData -= 1;

            for (i = pipeline->numNodes - 1; i >= 0; i--)
            {
                *newTopSortData = *topSortData;

                pipeline->nodes[i].topSortData = newTopSortData;

                topSortData--;
                newTopSortData--;
            }

            newOutputs = (RwUInt32 *)&pipeline->nodes[pipeline->numNodes];
            for (i = 0; (RwUInt32)i < pipeline->numNodes; i++)
            {
                if (pipeline->nodes[i].numOutputs != 0)
                {
                    memcpy(newOutputs, outputs, pipeline->nodes[i].numOutputs * sizeof(RwUInt32));
                    pipeline->nodes[i].outputs = newOutputs;
                }
                else
                {
                    pipeline->nodes[i].outputs = NULL;
                }

                outputs += RXNODEMAXOUTPUTS;
                newOutputs += pipeline->nodes[i].numOutputs;
                totalOutputs += pipeline->nodes[i].numOutputs;
            }

            /* The dependency chase's stalagmites (the data the unlocked pipeline keeps) start at &outputs[totalOutputs],
             * past the old outputs' slots rather than after the packed outputs (newOutputs): the final block keeps the
             * space between unused. Its stalactites (scratch) grow down from below the moved top-sort data. */
            gMemoryLimits.StalacMiteBase = (RwUInt8 *)&outputs[totalOutputs];
            gMemoryLimits.StalacTiteBase = (RwUInt8 *)topSortData;

            if (_rxChaseDependencies(pipeline))
            {
                return NULL;
            }

            unlockEndBlockSize = gMemoryLimits.StalacMiteBase - (RwUInt8 *)pipeline->superBlock;

            if (!ReallocAndFixupSuperBlock(pipeline, unlockEndBlockSize))
            {
                goto failed;
            }

            for (i = 0; (RwUInt32)i < pipeline->numNodes; i++)
            {
                pipeline->nodes[i].topSortData = NULL;
            }

            /* Initialise the nodes, last to first: a definition's nodeInit runs when its first pipeline unlocks
             * (InputPipesCnt counts the unlocked pipelines using it), then the node's pipelineNodeInit. On a failure,
             * doneNodes counts the nodes after this one, which the clean-up below terminates again. */
            for (i = pipeline->numNodes - 1; i >= 0; i--)
            {
                RxNodeDefinition *nodeDef = pipeline->nodes[i].nodeDef;
                RxPipelineNode *node = &pipeline->nodes[i];

                if (nodeDef->InputPipesCnt++ == 0)
                {
                    if (NULL != nodeDef->nodeMethods.nodeInit)
                    {
                        if (!nodeDef->nodeMethods.nodeInit(nodeDef))
                        {
                            error = TRUE;
                            doneNodes = pipeline->numNodes - 1 - i;
                            break;
                        }
                    }
                }

                if (nodeDef->nodeMethods.pipelineNodeInit != NULL)
                {
                    if (!nodeDef->nodeMethods.pipelineNodeInit(node))
                    {
                        nodeDef->InputPipesCnt--;
                        if (nodeDef->InputPipesCnt == 0)
                        {
                            if (NULL != nodeDef->nodeMethods.nodeTerm)
                            {
                                nodeDef->nodeMethods.nodeTerm(nodeDef);
                            }
                        }

                        error = TRUE;
                        doneNodes = pipeline->numNodes - 1 - i;
                        break;
                    }
                }
            }

            if (!error)
            {
                for (i = pipeline->numNodes - 1; i >= 0; i--)
                {
                    RxNodeDefinition *nodeDef = pipeline->nodes[i].nodeDef;
                    RxPipelineNode *node = &pipeline->nodes[i];

                    if (nodeDef->nodeMethods.pipelineNodeConfig != NULL)
                    {
                        if (!nodeDef->nodeMethods.pipelineNodeConfig(node, pipeline))
                        {
                            error = TRUE;
                            doneNodes = pipeline->numNodes;
                            break;
                        }
                    }
                }
            }

            if (error)
            {
                for (i = pipeline->numNodes - doneNodes; (RwUInt32)i < pipeline->numNodes; i++)
                {
                    RxNodeDefinition *nodeDef = pipeline->nodes[i].nodeDef;
                    RxPipelineNode *node = &pipeline->nodes[i];

                    if (nodeDef->nodeMethods.pipelineNodeTerm != NULL)
                    {
                        nodeDef->nodeMethods.pipelineNodeTerm(node);
                    }

                    nodeDef->InputPipesCnt--;
                    if (nodeDef->InputPipesCnt == 0)
                    {
                        if (NULL != nodeDef->nodeMethods.nodeTerm)
                        {
                            nodeDef->nodeMethods.nodeTerm(nodeDef);
                        }
                    }
                }
                goto failed;
            }
        }

        pipeline->locked = FALSE;

        return pipeline;
    }

    if (pipeline == NULL)
    {
        RWERRORCORE((E_RW_NULLP));
    }
    else
    {
        RWERRORCORE((E_RX_UNLOCKEDPIPE));
    }

    return NULL;

failed:
    /* The pipeline stays locked: give its nodes their locked layout back */
    LockPipelineExpandData(pipeline, pipeline);

    return NULL;
}

RxPipeline *RxPipelineLock(RxPipeline *pipeline)
{
    if (!pipeline->locked)
    {
        RwUInt32 lockedBlockSize;

        lockedBlockSize =
            RXPIPELINEGLOBAL(maxNodesPerPipe) *
            (sizeof(RxPipelineNode) + RXNODEMAXOUTPUTS * sizeof(RwUInt32) + sizeof(RxPipelineNodeTopSortData));

        if (pipeline->nodes != NULL)
        {
            if (lockedBlockSize > pipeline->superBlockSize)
            {
                if (!ReallocAndFixupSuperBlock(pipeline, lockedBlockSize))
                {
                    return NULL;
                }
            }

            if (!LockPipelineExpandData(pipeline, pipeline))
            {
                return NULL;
            }
        }
        else
        {
            pipeline->superBlock = RwMalloc(lockedBlockSize, rwMEMHINTFLAG_RESIZABLE | rwMEMHINTDUR_EVENT | rwID_PIPEMODULE);
            if (pipeline->superBlock == NULL)
            {
                RWERRORCORE((E_RW_NOMEM, lockedBlockSize));
                return NULL;
            }

            pipeline->superBlockSize = lockedBlockSize;

            pipeline->nodes = (RxPipelineNode *)pipeline->superBlock;
        }

        pipeline->locked = TRUE;

        /* Terminate the nodes, undoing RxLockedPipeUnlock's initialisation */
        if (pipeline->nodes != NULL)
        {
            RwUInt32 n;

            for (n = 0; n < pipeline->numNodes; n++)
            {
                RxNodeMethods *nodeMethods = &pipeline->nodes[n].nodeDef->nodeMethods;

                if (nodeMethods->pipelineNodeTerm != NULL)
                {
                    nodeMethods->pipelineNodeTerm(&pipeline->nodes[n]);
                }

                pipeline->nodes[n].nodeDef->InputPipesCnt--;
                if (pipeline->nodes[n].nodeDef->InputPipesCnt == 0)
                {
                    if (nodeMethods->nodeTerm != NULL)
                    {
                        nodeMethods->nodeTerm(pipeline->nodes[n].nodeDef);
                    }
                }

                pipeline->nodes[n].slotClusterRefs = NULL;
            }
        }
    }

    return pipeline;
}

RxPipeline *RxPipelineClone(RxPipeline *pipeline)
{
    if (pipeline != NULL && !pipeline->locked)
    {
        RxPipeline *clonePipe;
        RxPipeline *result;

        clonePipe = RxPipelineCreate();

        if (clonePipe != NULL)
        {
            clonePipe->pluginId = pipeline->pluginId;
            clonePipe->pluginData = pipeline->pluginData;

            if (pipeline->numNodes == 0)
            {
                return clonePipe;
            }

            result = RxPipelineLock(clonePipe);

            if (result != NULL)
            {
                if (LockPipelineExpandData(clonePipe, pipeline))
                {
                    result = RxLockedPipeUnlock(clonePipe);

                    if (result != NULL)
                    {
                        return clonePipe;
                    }
                }
            }

            _rxPipelineDestroy(clonePipe);
        }
    }

    return NULL;
}

RxPipelineNode *RxPipelineFindNodeByName(RxPipeline *pipeline, const RwChar *name, RxPipelineNode *start,
                                         RwInt32 *nodeIndex)
{

    if (pipeline != NULL && name != NULL && pipeline->numNodes != 0)
    {
        RxPipelineNode *node = pipeline->nodes;
        RwInt32 n = pipeline->numNodes;

        if (start != NULL)
        {
            while (node != start && n > 0)
            {
                node++;
                n--;
            }

            node++;
            n--;
        }

        for (; n > 0; n--)
        {
            if (node->nodeDef != NULL)
            {
                if (!rwstrcmp(node->nodeDef->name, name))
                {
                    if (nodeIndex != NULL)
                    {
                        *nodeIndex = pipeline->numNodes - n;
                    }

                    return node;
                }
            }

            node++;
        }
    }

    if (nodeIndex != NULL)
    {
        *nodeIndex = -1;
    }

    return NULL;
}

RxPipelineNode *RxPipelineFindNodeByIndex(RxPipeline *pipeline, RwUInt32 nodeindex)
{
    if (pipeline != NULL && nodeindex < pipeline->numNodes)
    {
        return &pipeline->nodes[nodeindex];
    }

    return NULL;
}

/* The original inlines RxLockedPipeAddPath. prevnode is NULL from its declaration (the original zeroes it, in esi,
 * ahead of the too-many-nodes test; Android sets it after va_start): set after va_start, VC6 kept pipeline out of ebp
 * and merged the NULL pipeline's error into the other errors' code, where the original gives it its own. */
RxPipeline *RxLockedPipeAddFragment(RxPipeline *pipeline, RwUInt32 *firstIndex, RxNodeDefinition *nodeDef0, ...)
{
    if (pipeline != NULL && pipeline->locked)
    {
        va_list va;
        RxNodeDefinition *nodeDef;
        RwUInt32 fragLength;

        va_start(va, nodeDef0);
        fragLength = 0;
        for (nodeDef = nodeDef0; nodeDef != NULL; nodeDef = va_arg(va, RxNodeDefinition *))
        {
            fragLength++;
        }
        va_end(va);

        if (fragLength != 0)
        {
            RwUInt32 oldnumnodes, n;
            RxPipelineNode *prevnode = NULL;

            oldnumnodes = pipeline->numNodes;

            if (pipeline->numNodes + fragLength > RXPIPELINEGLOBAL(maxNodesPerPipe))
            {
                RWERRORCORE((E_RX_PIPELINETOOMANYNODES));
                return NULL;
            }

            va_start(va, nodeDef0);
            n = 0;
            for (nodeDef = nodeDef0; nodeDef != NULL; nodeDef = va_arg(va, RxNodeDefinition *))
            {
                RxPipelineNode *node = &pipeline->nodes[oldnumnodes + n];

                if (!_NodeCreate(pipeline, node, nodeDef))
                {
                    break;
                }

                if (prevnode != NULL)
                {
                    if (!RxLockedPipeAddPath(pipeline, RxPipelineNodeFindOutputByIndex(prevnode, 0),
                                             RxPipelineNodeFindInput(node)))
                    {
                        PipelineNodeDestroy(node, pipeline);
                        break;
                    }
                }

                prevnode = node;
                n++;
            }
            va_end(va);

            if (n == fragLength)
            {
                if (firstIndex != NULL)
                {
                    *firstIndex = oldnumnodes;
                }

                return pipeline;
            }
            else
            {
                while (n--)
                {
                    PipelineNodeDestroy(&pipeline->nodes[oldnumnodes + n], pipeline);
                }
            }
        }
    }
    else
    {
        if (pipeline == NULL)
        {
            RWERRORCORE((E_RW_NULLP));
        }
        else
        {
            RWERRORCORE((E_RX_UNLOCKEDPIPE));
        }
    }

    return NULL;
}

RxPipeline *RxLockedPipeReplaceNode(RxPipeline *pipeline, RxPipelineNode *node, RxNodeDefinition *nodeDef)
{
    if (pipeline != NULL && pipeline->locked && node != NULL && node->nodeDef != NULL && nodeDef != NULL)
    {
        RwUInt32 commonOuts, oldIndex, newIndex;
        RxPipelineNode *newNode;
        RwUInt32 i, j;

        newNode = &pipeline->nodes[pipeline->numNodes];
        if (!_NodeCreate(pipeline, newNode, nodeDef))
        {
            return NULL;
        }

        commonOuts = (newNode->numOutputs < node->numOutputs) ? newNode->numOutputs : node->numOutputs;

        if (commonOuts > 0)
        {
            memcpy(newNode->outputs, node->outputs, commonOuts * sizeof(RwUInt32));
        }

        /* original bug: clears the old node's surplus outputs, not newNode's (_NodeCreate already set those to -1) */
        if (commonOuts < newNode->numOutputs)
        {
            memset(&node->outputs[commonOuts], 0xFF, (newNode->numOutputs - commonOuts) * sizeof(RwUInt32));
        }

        newIndex = newNode - pipeline->nodes;
        oldIndex = node - pipeline->nodes;
        for (i = 0; i < pipeline->numNodes; i++)
        {
            for (j = 0; j < pipeline->nodes[i].numOutputs; j++)
            {
                if (pipeline->nodes[i].outputs[j] == oldIndex)
                {
                    pipeline->nodes[i].outputs[j] = newIndex;
                }
            }
        }

        PipelineNodeDestroy(node, pipeline);

        return pipeline;
    }

    return NULL;
}

RxPipeline *RxLockedPipeDeleteNode(RxPipeline *pipeline, RxPipelineNode *node)
{
    RwBool deletable;

    if (pipeline != NULL && pipeline->locked && node != NULL)
    {
        deletable = (node->nodeDef != NULL);

        if (deletable)
        {
            PipelineNodeDestroy(node, pipeline);

            return pipeline;
        }
    }

    return NULL;
}

RxPipeline *RxLockedPipeSetEntryPoint(RxPipeline *pipeline, RxPipelineNode *in)
{
    if (pipeline != NULL && pipeline->locked && in != NULL && in->nodeDef != NULL)
    {
        const RwUInt32 nodeIndex = PipelineNode2Index(pipeline, in);

        if (nodeIndex != (RwUInt32)-1)
        {
            pipeline->entryPoint = nodeIndex;

            return pipeline;
        }
    }

    return NULL;
}

RxPipelineNode *RxLockedPipeGetEntryPoint(RxPipeline *pipeline)
{
    RxPipelineNode *entryNode = NULL;

    if (pipeline != NULL && pipeline->locked && pipeline->entryPoint != (RwUInt32)-1)
    {
        entryNode = RxPipelineFindNodeByIndex(pipeline, pipeline->entryPoint);
    }

    return entryNode;
}

RxPipeline *RxLockedPipeAddPath(RxPipeline *pipeline, RwUInt32 *out, RxPipelineNode *in)
{
    if (pipeline != NULL && pipeline->locked && out != NULL && *out == (RwUInt32)-1 && in != NULL &&
        in->nodeDef != NULL)
    {
        const RwUInt32 nodeIndex = PipelineNode2Index(pipeline, in);

        if (nodeIndex != (RwUInt32)-1)
        {
            *out = nodeIndex;

            return pipeline;
        }
    }

    return NULL;
}

RxPipeline *RxLockedPipeDeletePath(RxPipeline *pipeline, RwUInt32 *out, RxPipelineNode *in)
{
    if (pipeline != NULL && pipeline->locked && out != NULL && in != NULL && &pipeline->nodes[*out] == in)
    {
        *out = (RwUInt32)-1;

        return pipeline;
    }

    return NULL;
}

RxPipeline *RxPipelineInsertDebugNode(RxPipeline *pipeline, RxPipelineNode *before, RxPipelineNode *after,
                                      RxNodeDefinition *debugNodeDef)
{
    if (pipeline != NULL && (before != NULL || after != NULL) && debugNodeDef != NULL)
    {
        RxLockedPipe *lpipe;
        RxPipelineNode *debugNode;
        RxClusterDefinition **clusterRefs;
        RwUInt32 i, j, numClustersToRequest;
        RwUInt32 outputNum = (RwUInt32)-1;
        RwUInt32 afterNum = (RwUInt32)-1;
        RwUInt32 debugNum = (RwUInt32)-1;

        if (before == NULL)
        {
            if (after != &pipeline->nodes[0])
            {
                return NULL;
            }
        }
        else
        {
            if (PipelineNode2Index(pipeline, before) == (RwUInt32)-1)
            {
                return NULL;
            }
        }

        if (after == NULL)
        {
            if (before->numOutputs != 0)
            {
                return NULL;
            }
        }
        else
        {
            afterNum = PipelineNode2Index(pipeline, after);
            if (afterNum == (RwUInt32)-1)
            {
                return NULL;
            }
        }

        if (before != NULL && after != NULL)
        {
            for (i = 0; i < before->numOutputs; i++)
            {
                if (before->outputs[i] == afterNum)
                {
                    outputNum = i;
                    i = before->numOutputs;
                }
            }

            if (outputNum == (RwUInt32)-1)
            {
                return NULL;
            }
        }

        clusterRefs =
            (RxClusterDefinition **)RwMalloc(pipeline->packetNumClusterSlots * 2 * sizeof(RxClusterDefinition *), rwMEMHINTDUR_FUNCTION | rwID_PIPEMODULE);
        if (clusterRefs == NULL)
        {
            RWERRORCORE((E_RW_NOMEM, pipeline->packetNumClusterSlots * 2 * sizeof(RxClusterDefinition *)));
            return NULL;
        }

        numClustersToRequest = 0;
        if (before != NULL)
        {
            for (i = 0; i < pipeline->packetNumClusterSlots; i++)
            {
                if (before->slotClusterRefs[i] != NULL)
                {
                    RxClusterDefinition *newClusterRef = before->slotClusterRefs[i]->clusterRef;

                    for (j = 0; j < numClustersToRequest; j++)
                    {
                        if (clusterRefs[j] == newClusterRef)
                        {
                            j = numClustersToRequest + 1;
                        }
                    }

                    if (j == numClustersToRequest)
                    {
                        clusterRefs[j] = newClusterRef;
                        numClustersToRequest++;
                    }
                }
            }
        }

        if (after != NULL)
        {
            for (i = 0; i < pipeline->packetNumClusterSlots; i++)
            {
                if (after->slotClusterRefs[i] != NULL)
                {
                    RxClusterDefinition *newClusterRef = after->slotClusterRefs[i]->clusterRef;

                    for (j = 0; j < numClustersToRequest; j++)
                    {
                        if (clusterRefs[j] == newClusterRef)
                        {
                            j = numClustersToRequest + 1;
                        }
                    }

                    if (j == numClustersToRequest)
                    {
                        clusterRefs[j] = newClusterRef;
                        numClustersToRequest++;
                    }
                }
            }
        }

        lpipe = RxPipelineLock(pipeline);
        if (lpipe != NULL)
        {
            /* original bug: a failed RxLockedPipeAddFragment leaves lpipe NULL, and it's used regardless */
            lpipe = RxLockedPipeAddFragment(lpipe, &debugNum, debugNodeDef, NULL);

            debugNode = &(lpipe->nodes[debugNum]);

            for (i = 0; i < numClustersToRequest; i++)
            {
                RxPipelineNodeRequestCluster(pipeline, debugNode, clusterRefs[i]);
            }

            if (before != NULL)
            {
                RxLockedPipeDeletePath(lpipe, RxPipelineNodeFindOutputByIndex(before, outputNum), after);
                RxLockedPipeAddPath(lpipe, RxPipelineNodeFindOutputByIndex(before, outputNum), debugNode);
            }

            if (after != NULL)
            {
                RxLockedPipeAddPath(lpipe, RxPipelineNodeFindOutputByIndex(debugNode, 0), after);
            }

            pipeline = RxLockedPipeUnlock(lpipe);
            if (pipeline == NULL)
            {
                _rxPipelineDestroy(lpipe);
            }

            RwFree(clusterRefs);

            return pipeline;
        }
    }

    return NULL;
}
