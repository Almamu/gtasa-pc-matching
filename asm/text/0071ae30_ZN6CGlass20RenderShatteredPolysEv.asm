.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RwEngineInstance:byte
extern _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj:near
extern _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti:near
extern _Z9RwIm3DEndv:near
extern gpCrackedGlassTex:byte
extern unk_c4c958:byte
extern unk_c56958:byte
extern unk_c71b20:byte
extern unk_c71b24:byte
public _ZN6CGlass20RenderShatteredPolysEv
public loc_71aead
public loc_71aec1
.text segment byte public use32 'CODE'
_ZN6CGlass20RenderShatteredPolysEv:
cmp dword ptr ds:[unk_c71b20], 0400h
je near ptr loc_71aec1
mov eax, dword ptr ds:[gpCrackedGlassTex]
mov ecx, dword ptr [eax]
mov edx, dword ptr ds:[_RwEngineInstance]
push ecx
push 1
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 5
push 0Ah
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 6
push 0Bh
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[unk_c71b20]
push 1
push 0
add edx, 0FFFFFC00h
push edx
push offset unk_c56958
call near ptr _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj
add esp, 028h
test eax, eax
je short loc_71aead
mov eax, dword ptr ds:[unk_c71b24]
add eax, 0FFFFF800h
push eax
push offset unk_c4c958
push 3
call near ptr _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti
add esp, 0Ch
call near ptr _Z9RwIm3DEndv
loc_71aead:
mov dword ptr ds:[unk_c71b20], 0400h
mov dword ptr ds:[unk_c71b24], 0800h
loc_71aec1:
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
