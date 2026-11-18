.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public __rpMatFXMaterialDataFreeListBlockSize
public __rpMatFXMaterialDataFreeListPreallocBlocks
_DATA segment byte public use32 'DATA'
__rpMatFXMaterialDataFreeListBlockSize:
db 080h,00h,00h,00h
__rpMatFXMaterialDataFreeListPreallocBlocks:
db 01h,00h,00h,00h
_DATA ends
end
