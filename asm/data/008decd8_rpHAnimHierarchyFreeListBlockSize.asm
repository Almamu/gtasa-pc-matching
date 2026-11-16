.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RpUVAnimAddRef:near
extern _RpUVAnimDestroy:near
extern _RpUVAnimGetName:near
extern _RpUVAnimKeyFrameStreamGetSize:near
extern _RpUVAnimKeyFrameStreamRead:near
extern _RpUVAnimKeyFrameStreamWrite:near
extern _RpUVAnimLinearKeyFrameAdd:near
extern _RpUVAnimLinearKeyFrameApply:near
extern _RpUVAnimLinearKeyFrameBlend:near
extern _RpUVAnimLinearKeyFrameInterpolate:near
extern _RpUVAnimLinearKeyFrameMulRecip:near
extern _RpUVAnimParamKeyFrameAdd:near
extern _RpUVAnimParamKeyFrameApply:near
extern _RpUVAnimParamKeyFrameBlend:near
extern _RpUVAnimParamKeyFrameInterpolate:near
extern _RpUVAnimParamKeyFrameMulRecip:near
extern _RtAnimAnimationStreamGetSize:near
extern _RtAnimAnimationStreamRead:near
extern _RtAnimAnimationStreamWrite:near
extern __rwSkinD3D9AtomicAllInOneNode:near
extern __rxSkinD3D9AtomicAllInOnePipelineInit:near
public __rpHAnimHierarchyFreeListBlockSize
public __rpHAnimHierarchyFreeListPreallocBlocks
public __rpSkinFreeListBlockSize
public __rpSkinFreeListPreallocBlocks
public aNoded3d9skinatomical
public ?nodeD3D9SkinAtomicAllInOneCSL@?1??RxNodeDefinitionGetD3D9SkinAtomicAllInOne@@9@9
public __rpUVAnimCustomDataFreeListBlockSize
public __rpUVAnimCustomDataFreeListPreallocBlocks
public __rpUVAnimDictSchema
public __rpUVAnimLinearInterpolatorInfo
public __rpUVAnimParamInterpolatorInfo
public aUvanim
public __rtAnimAnimationFreeListBlockSize
public __rtAnimAnimationFreeListPreallocBlocks
_DATA segment byte public use32 'DATA'
__rpHAnimHierarchyFreeListBlockSize:
db 080h,00h,00h,00h
__rpHAnimHierarchyFreeListPreallocBlocks:
db 01h,00h,00h,00h
__rpSkinFreeListBlockSize:
db 014h,00h,00h,00h
__rpSkinFreeListPreallocBlocks:
db 01h,00h,00h,00h
aNoded3d9skinatomical:
db 06Eh,06Fh,064h,065h,044h,033h,044h,039h,053h,06Bh,069h,06Eh,041h,074h,06Fh,06Dh
db 069h,063h,041h,06Ch,06Ch,049h,06Eh,04Fh,06Eh,065h,02Eh,063h,073h,06Ch,00h,00h
?nodeD3D9SkinAtomicAllInOneCSL@?1??RxNodeDefinitionGetD3D9SkinAtomicAllInOne@@9@9:
dd offset aNoded3d9skinatomical
dd offset __rwSkinD3D9AtomicAllInOneNode
db 00h,00h,00h,00h,00h,00h,00h,00h
dd offset __rxSkinD3D9AtomicAllInOnePipelineInit
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 01Ch,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
__rpUVAnimCustomDataFreeListBlockSize:
db 080h,00h,00h,00h
__rpUVAnimCustomDataFreeListPreallocBlocks:
db 01h,00h,00h,00h
__rpUVAnimDictSchema:
dd offset aUvanim
db 02Bh,00h,00h,00h,01Bh,00h,00h,00h,00h,060h,03h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h
dd offset _RpUVAnimAddRef
dd offset _RpUVAnimDestroy
dd offset _RpUVAnimGetName
dd offset _RtAnimAnimationStreamGetSize
dd offset _RtAnimAnimationStreamRead
db 00h,00h,00h,00h
dd offset _RtAnimAnimationStreamWrite
__rpUVAnimLinearInterpolatorInfo:
db 0C0h,01h,00h,00h,020h,00h,00h,00h,020h,00h,00h,00h
dd offset _RpUVAnimLinearKeyFrameApply
dd offset _RpUVAnimLinearKeyFrameBlend
dd offset _RpUVAnimLinearKeyFrameInterpolate
dd offset _RpUVAnimLinearKeyFrameAdd
dd offset _RpUVAnimLinearKeyFrameMulRecip
dd offset _RpUVAnimKeyFrameStreamRead
dd offset _RpUVAnimKeyFrameStreamWrite
dd offset _RpUVAnimKeyFrameStreamGetSize
db 044h,00h,00h,00h
__rpUVAnimParamInterpolatorInfo:
db 0C1h,01h,00h,00h,020h,00h,00h,00h,020h,00h,00h,00h
dd offset _RpUVAnimParamKeyFrameApply
dd offset _RpUVAnimParamKeyFrameBlend
dd offset _RpUVAnimParamKeyFrameInterpolate
dd offset _RpUVAnimParamKeyFrameAdd
dd offset _RpUVAnimParamKeyFrameMulRecip
dd offset _RpUVAnimKeyFrameStreamRead
dd offset _RpUVAnimKeyFrameStreamWrite
dd offset _RpUVAnimKeyFrameStreamGetSize
db 044h,00h,00h,00h
aUvanim:
db 055h,056h,041h,06Eh,069h,06Dh,00h,00h
__rtAnimAnimationFreeListBlockSize:
db 080h,00h,00h,00h
__rtAnimAnimationFreeListPreallocBlocks:
db 01h,00h,00h,00h
_DATA ends
end
