#include <rwcore.h>

extern RxHeap *_rxHeapGlobal; /* p2core.c */

void _rxPacketDestroy(RxPacket *packet)
{
    RxPipeline *pipeline;
    RwUInt32 n;
    RxCluster *cl;

    pipeline = packet->pipeline;
    pipeline->embeddedPacketState = rxPKST_UNUSED;

    n = packet->numClusters;
    cl = &packet->clusters[0];
    do
    {
        if (cl->clusterRef != NULL)
        {
            if (cl->data != NULL && !(cl->flags & rxCLFLAGS_EXTERNAL))
            {
                RxHeapFree(_rxHeapGlobal, cl->data);
            }
            /* flags and stride cleared as one word, as Android's */
            *(RwUInt32 *)&cl->flags = 0;
            cl->data = NULL;
            cl->numAlloced = 0;
            cl->numUsed = 0;
            cl->clusterRef = NULL;
        }
        cl++;
    } while (--n);

    packet->flags = 0;
}
