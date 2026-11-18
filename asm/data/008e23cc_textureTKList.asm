.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _textureTKList
public _texDictTKList
public __rwTextureFreeListBlockSize
public __rwTextureFreeListPreallocBlocks
public __rwTexDictionaryFreeListBlockSize
public __rwTexDictionaryFreeListPreallocBlocks
_DATA segment byte public use32 'DATA'
_textureTKList:
db 058h,00h,00h,00h,058h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
_texDictTKList:
db 018h,00h,00h,00h,018h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
__rwTextureFreeListBlockSize:
db 080h,00h,00h,00h
__rwTextureFreeListPreallocBlocks:
db 01h,00h,00h,00h
__rwTexDictionaryFreeListBlockSize:
db 05h,00h,00h,00h
__rwTexDictionaryFreeListPreallocBlocks:
db 01h,00h,00h,00h
_DATA ends
end
