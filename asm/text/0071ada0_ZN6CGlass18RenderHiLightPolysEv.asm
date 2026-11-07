.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern TempBufferRenderIndexList:byte
extern TempVertexBuffer:byte
extern _RwEngineInstance:byte
extern _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj:near
extern _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti:near
extern _Z9RwIm3DEndv:near
extern gpShadowExplosionTex:byte
extern unk_c71b28:byte
extern unk_c71b2c:byte
public _ZN6CGlass18RenderHiLightPolysEv
public loc_71ae0c
public loc_71ae20
.text segment byte public use32 'CODE'
_ZN6CGlass18RenderHiLightPolysEv:
mov eax, dword ptr ds:[unk_c71b28]
test eax, eax
je short loc_71ae20
mov eax, dword ptr ds:[_RwEngineInstance]
push 2
push 0Ah
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 2
push 0Bh
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[gpShadowExplosionTex]
mov eax, dword ptr [edx]
mov ecx, dword ptr ds:[_RwEngineInstance]
push eax
push 1
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[unk_c71b28]
push 1
push 0
push edx
push offset TempVertexBuffer
call near ptr _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj
add esp, 028h
test eax, eax
je short loc_71ae0c
mov eax, dword ptr ds:[unk_c71b2c]
push eax
push offset TempBufferRenderIndexList
push 3
call near ptr _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti
add esp, 0Ch
call near ptr _Z9RwIm3DEndv
loc_71ae0c:
mov dword ptr ds:[unk_c71b2c], 0
mov dword ptr ds:[unk_c71b28], 0
loc_71ae20:
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
