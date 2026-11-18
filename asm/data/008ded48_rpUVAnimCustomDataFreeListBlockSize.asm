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
extern aUvanim:byte
public __rpUVAnimCustomDataFreeListBlockSize
public __rpUVAnimCustomDataFreeListPreallocBlocks
public __rpUVAnimDictSchema
public __rpUVAnimLinearInterpolatorInfo
public __rpUVAnimParamInterpolatorInfo
_DATA segment byte public use32 'DATA'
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
_DATA ends
end
