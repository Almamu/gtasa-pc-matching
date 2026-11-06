#include "p2define.h"

#include <string.h>

#include "../../plcore/baerr.h"

/* FAKEMATCH (#404): gMemoryLimits and _NodeClone are static in Android (and in the SDK's p2define.obj); the tools can't
 * handle static here yet */
P2MemoryLimits gMemoryLimits;

RxNodeDefinition *_NodeClone(RxPipelineNode *node, RxClusterDefinition *cluster2add);

#ifdef NONMATCHING
/* The SDK's p2define.obj (48 build 9044) has the game's bytes. Its compiler loads size into eax and StalacMiteBase into
 * edx first and aligns with lea ecx, [eax + 3], where cl loads size into ecx and adds 3; the RwError's address goes
 * through ecx and is taken before _rwerror's result is stored. Writing the alignment through a separate local, or the
 * subtraction as an assignment, changes nothing. */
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
#endif

#ifdef NONMATCHING
/* As StalacTiteAlloc: the same loads and lea, in the 9044 compiler's order */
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
#endif

#ifdef NONMATCHING
/* The SDK's p2define.obj (48 build 9044) has the game's bytes. With lastAddress taken from newAddress at the top of
 * the loop (Android sets it at the bottom, which gives other registers), only one load is left out of place: the
 * original reads numUniqueClusters from its stack slot before the newAddress == -1 test, and the break goes past the
 * load the numNodes == 0 path has; cl reads it after the test. Returning from the test, or testing for != -1 with an
 * else, changes nothing. */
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
#endif

#ifdef NONMATCHING
/* The SDK's p2define.obj (48 build 9044) has the game's bytes. Its compiler gives each strlen a repne scasb, where cl
 * 13 (/O2 /G5) writes a byte loop, so the function comes out 0x301 bytes against 0x2f0 and nothing lines up after the
 * first strlen. The other differences are in register choice: it saves edi with the others on entry and keeps the
 * malloc's result in edx before the test. */
RxNodeDefinition *_NodeClone(RxPipelineNode *node, RxClusterDefinition *cluster2add)
{
    RxNodeDefinition *result;
    RxNodeDefinition *source;
    RwUInt32 destnumcli, size, i;
    RwUInt8 *block;

    source = node->nodeDef;

    destnumcli = source->io.numClustersOfInterest;
    if (cluster2add != NULL)
    {
        destnumcli++;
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
#endif

#if 0
/* Inlined into RxPipelineNodeCloneDefinition, its only caller, so it goes with it */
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
#endif

#if 0
/* The SDK's p2define.obj (48 build 9044) has the game's bytes. Its compiler keeps cluster2add in ebx and node in edi,
 * pushing ebx, esi and edi, and duplicates the _NodeClone call into the end of the search loop; cl uses esi and edi
 * only and shares one call. Testing the search's result in the if, or a clusteralreadypresent flag tested after the
 * search, doesn't get closer. It's under #if 0, not NONMATCHING, with IoSpecSearchForCluster: recorded as a draft,
 * 0x19 bytes short, its call to _NodeClone reads the wrong target and try-func.py --all fails
 * RxPipelineNodeRequestCluster and RxPipelineNodeReplaceCluster for it; unrecorded, the non-matching build defines its
 * C name twice, as the asm's label is the same. */
RxNodeDefinition *RxPipelineNodeCloneDefinition(RxPipelineNode *node, RxClusterDefinition *cluster2add)
{
    RxNodeDefinition *result = NULL;

    if (node != NULL)
    {
        if (cluster2add != NULL)
        {
            RwUInt32 clusterindex = IoSpecSearchForCluster(&node->nodeDef->io, cluster2add);
            RwBool clusteralreadypresent = (clusterindex != (RwUInt32)-1);

            if (clusteralreadypresent)
            {
                return NULL;
            }
        }

        result = _NodeClone(node, cluster2add);
    }

    return result;
}
#endif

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
