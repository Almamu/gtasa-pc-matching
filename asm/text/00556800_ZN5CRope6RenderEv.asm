.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CCamera__IsSphereVisible_Internal:near
extern RopeIndices:byte
extern TempVertexBuffer:byte
extern TheCamera:byte
extern _RwEngineInstance:byte
extern _Z12DefinedStatev:near
extern _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj:near
extern _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti:near
extern _Z9RwIm3DEndv:near
extern unk_858bb0:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b6f998:byte
extern unk_b6fa74:byte
extern unk_b6fabc:byte
extern unk_c4d95c:byte
extern unk_c4d960:byte
extern unk_c4d970:byte
extern unk_c4d97c:byte
extern unk_c4d980:byte
extern unk_c4d984:byte
extern unk_c4d994:byte
extern unk_c4ddd8:byte
public _ZN5CRope6RenderEv
public loc_55684d
public loc_55685b
public loc_556860
public loc_5568a0
public loc_556939
public loc_5569b4
public loc_5569b5
.text segment byte public use32 'CODE'
_ZN5CRope6RenderEv:
push esi
push edi
mov esi, ecx
push offset unk_b6fa74
push 041A00000h
lea edi, [esi + 0C0h]
push edi
mov ecx, offset TheCamera
call near ptr CCamera__IsSphereVisible_Internal
test al, al
jne short loc_55684d
mov al, byte ptr ds:[unk_b6f998]
test al, al
je near ptr loc_5569b5
push offset unk_b6fabc
push 041A00000h
push edi
mov ecx, offset TheCamera
call near ptr CCamera__IsSphereVisible_Internal
test al, al
je near ptr loc_5569b5
loc_55684d:
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_55685b
add eax, 030h
jmp short loc_556860
loc_55685b:
mov eax, offset unk_b6f02c
loc_556860:
fld dword ptr [eax]
fsub dword ptr [esi]
fld dword ptr [eax + 4]
fsub dword ptr [esi + 4]
fld st(1)
fmulp st(2), st(0)
fld st(0)
fmul st(0), st(1)
faddp st(2), st(0)
fxch st(1)
fsqrt
fstp st(1)
fcomp dword ptr ds:[unk_858bb0]
fnstsw ax
test ah, 5
jp near ptr loc_5569b5
push ebx
call near ptr _Z12DefinedStatev
lea ebx, [esi + 8]
mov eax, offset TempVertexBuffer
mov ecx, ebx
mov edi, 080000000h
loc_5568a0:
mov dword ptr [eax + 018h], edi
mov edx, dword ptr [ecx - 8]
mov dword ptr [eax], edx
mov edx, dword ptr [ecx - 4]
mov dword ptr [eax + 4], edx
mov edx, dword ptr [ecx]
mov dword ptr [eax + 8], edx
add eax, 024h
add ecx, 0Ch
cmp eax, offset unk_c4ddd8
jl short loc_5568a0
mov eax, dword ptr ds:[_RwEngineInstance]
push 1
push 8
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 1
push 0Ch
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 5
push 0Ah
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 6
push 0Bh
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 2
push 9
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 0
push 1
call dword ptr [edx + 020h]
push 0
push 0
push 020h
push offset TempVertexBuffer
call near ptr _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj
add esp, 040h
test eax, eax
je short loc_556939
push 03Eh
push offset RopeIndices
push 1
call near ptr _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti
add esp, 0Ch
call near ptr _Z9RwIm3DEndv
loc_556939:
cmp byte ptr [esi + 0325h], 6
jne short loc_5569b4
mov dword ptr ds:[unk_c4d970], edi
mov eax, dword ptr [esi]
push 0
mov dword ptr ds:[TempVertexBuffer], eax
mov ecx, dword ptr [esi + 4]
push 0
mov dword ptr ds:[unk_c4d95c], ecx
mov edx, dword ptr [ebx]
push 2
push offset TempVertexBuffer
mov dword ptr ds:[unk_c4d960], edx
mov dword ptr ds:[unk_c4d994], edi
mov dword ptr ds:[unk_c4d97c], 04431547Bh
mov dword ptr ds:[unk_c4d980], 044650CCDh
mov dword ptr ds:[unk_c4d984], 042540000h
call near ptr _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj
add esp, 010h
test eax, eax
je short loc_5569b4
push 2
push offset RopeIndices
push 1
call near ptr _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti
add esp, 0Ch
pop ebx
pop edi
pop esi
jmp near ptr _Z9RwIm3DEndv
loc_5569b4:
pop ebx
loc_5569b5:
pop edi
pop esi
ret
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
