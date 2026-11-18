.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _D3D9System:near
extern __rwD3D9Im2DRenderIndexedPrimitive:near
extern __rwD3D9Im2DRenderLine:near
extern __rwD3D9Im2DRenderPrimitive:near
extern __rwD3D9Im2DRenderTriangle:near
extern __rwD3D9RWGetRenderState:near
extern __rwD3D9RWSetRenderState:near
public _AmbientSaturated
public unk_8e241c
public unk_8e2420
public unk_8e2424
public __RwD3DAdapterType
public _MaxMultisamplingLevels
public _SelectedMultisamplingLevels
public _MaxMultisamplingLevelsNonMask
public _SelectedMultisamplingLevelsNonMask
public _FullScreenRefreshRateInHz
public __rwD3D9LastFVFUsed
public __rwD3D9LastVertexDeclarationUsed
public __rwD3D9LastVertexShaderUsed
public __rwD3D9LastPixelShaderUsed
public __rwD3D9LastIndexBufferUsed
public __RwD3D9D3D9ProjTransform
public unk_8e246c
public unk_8e2478
public unk_8e247c
public unk_8e2480
public unk_8e2484
public unk_8e2488
public unk_8e248c
public unk_8e2490
public unk_8e2494
public ?rwD3D9DriverDevice@?1??_rwDeviceGetHandle@@9@9
public unk_8e24d0
public unk_8e24d4
public unk_8e24d8
public unk_8e24e0
public unk_8e24e4
public unk_8e24e8
public unk_8e24f0
public unk_8e24f4
public unk_8e24f8
public unk_8e2500
public unk_8e2504
public unk_8e2508
_DATA segment byte public use32 'DATA'
_AmbientSaturated:
db 00h,00h,00h,00h
unk_8e241c:
db 00h,00h,00h,00h
unk_8e2420:
db 00h,00h,00h,00h
unk_8e2424:
db 00h,00h,080h,03Fh
__RwD3DAdapterType:
db 01h,00h,00h,00h
_MaxMultisamplingLevels:
db 01h,00h,00h,00h
_SelectedMultisamplingLevels:
db 01h,00h,00h,00h
_MaxMultisamplingLevelsNonMask:
db 01h,00h,00h,00h
_SelectedMultisamplingLevelsNonMask:
db 01h,00h,00h,00h
_FullScreenRefreshRateInHz:
db 0FFh,0FFh,0FFh,0FFh
__rwD3D9LastFVFUsed:
db 0FFh,0FFh,0FFh,0FFh
__rwD3D9LastVertexDeclarationUsed:
db 0FFh,0FFh,0FFh,0FFh
__rwD3D9LastVertexShaderUsed:
db 0FFh,0FFh,0FFh,0FFh
__rwD3D9LastPixelShaderUsed:
db 0FFh,0FFh,0FFh,0FFh
__rwD3D9LastIndexBufferUsed:
db 0FFh,0FFh,0FFh,0FFh,00h,00h,00h,00h
__RwD3D9D3D9ProjTransform:
db 00h,00h,080h,03Fh,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h
unk_8e246c:
db 00h,00h,080h,03Fh,00h,00h,00h,00h,00h,00h,00h,00h
unk_8e2478:
db 00h,00h,00h,00h
unk_8e247c:
db 00h,00h,00h,00h
unk_8e2480:
db 00h,00h,080h,03Fh
unk_8e2484:
db 00h,00h,00h,00h
unk_8e2488:
db 00h,00h,00h,00h
unk_8e248c:
db 00h,00h,00h,00h
unk_8e2490:
db 00h,00h,00h,00h
unk_8e2494:
db 00h,00h,080h,03Fh
?rwD3D9DriverDevice@?1??_rwDeviceGetHandle@@9@9:
db 00h,00h,080h,03Fh
dd offset _D3D9System
db 00h,00h,00h,00h,00h,00h,080h,03Fh
dd offset __rwD3D9RWSetRenderState
dd offset __rwD3D9RWGetRenderState
dd offset __rwD3D9Im2DRenderLine
dd offset __rwD3D9Im2DRenderTriangle
dd offset __rwD3D9Im2DRenderPrimitive
dd offset __rwD3D9Im2DRenderIndexedPrimitive
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
unk_8e24d0:
db 00h,00h,00h,00h
unk_8e24d4:
db 00h,00h,00h,00h
unk_8e24d8:
db 00h,00h,00h,00h,00h,00h,00h,00h
unk_8e24e0:
db 00h,00h,00h,00h
unk_8e24e4:
db 00h,00h,00h,00h
unk_8e24e8:
db 00h,00h,00h,00h,00h,00h,00h,00h
unk_8e24f0:
db 00h,00h,00h,00h
unk_8e24f4:
db 00h,00h,00h,00h
unk_8e24f8:
db 00h,00h,00h,00h,00h,00h,00h,00h
unk_8e2500:
db 00h,00h,00h,00h
unk_8e2504:
db 00h,00h,00h,00h
unk_8e2508:
db 00h,00h,00h,00h,00h,00h,080h,03Fh
_DATA ends
end
