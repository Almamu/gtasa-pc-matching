#ifndef SKIND3D9_H
#define SKIND3D9_H

#include <rwcore.h>
#include <rpworld.h>

/* What the skin plugin's D3D9 objects (the SDK's plugin/skin2/d3d9) share. The SDK's headers don't have the node's
   private data, so its type and field names are ours */

/* What the skinned atomic all-in-one node keeps in its private data (0x1c bytes, as nodeD3D9SkinAtomicAllInOneCSL says):
   the fixed function pipeline's callbacks, then the vertex shader pipeline's, which are NULL without vertex shaders */
typedef struct _rxD3D9SkinInstanceNodeData _rxD3D9SkinInstanceNodeData;

struct _rxD3D9SkinInstanceNodeData
{
    RxD3D9AllInOneRenderCallBack renderCallback;
    RxD3D9AllInOneLightingCallBack lightingCallback;

    _rxD3D9VertexShaderBeginCallBack vertexShaderBeginCallback;
    _rxD3D9VertexShaderLightingCallBack vertexShaderLightingCallback;
    _rxD3D9VertexShaderGetMaterialShaderCallBack vertexShaderGetMaterialShaderCallback;
    _rxD3D9VertexShaderMeshRenderCallBack vertexShaderMeshRenderCallback;
    _rxD3D9VertexShaderEndCallBack vertexShaderEndCallback;
};

/* The D3D9 world pipelines' default atomic lighting (nodeD3D9AtomicAllInOne.c) */
void _rwD3D9AtomicDefaultLightingCallback(void *object);

/* skind3d9.obj */
RwBool _rwSkinD3D9AtomicAllInOneNode(RxPipelineNode *self, const RxPipelineNodeParam *params);

/* skind3d9pipesshared.obj */
void _rpD3D9SkinVertexShaderBeginCallBack(void *object, RwUInt32 type, _rpD3D9VertexShaderDescriptor *desc);
RxPipeline *_rpSkinD3D9CreatePlainPipe(void);

/* skind3d9plain.obj */
RwBool _rwD3D9SkinNeedsAManagedVertexBuffer(const RpAtomic *atomic);
RwBool _rwD3D9SkinUseVertexShader(const RpAtomic *atomic);

#endif
