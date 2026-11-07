.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern TempBufferIndicesStored:byte
extern TempBufferRenderIndexList:byte
extern TempBufferVerticesStored:byte
extern TempVertexBuffer:byte
extern _RwEngineInstance:byte
extern _Z10LittleTestv:near
extern _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj:near
extern _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti:near
extern _Z9RwIm3DEndv:near
extern gpHandManTex:byte
extern sub_7221c0:near
extern unk_c4b94e:byte
extern unk_c4b952:byte
extern unk_c4b956:byte
extern unk_c4d95c:byte
extern unk_c4d960:byte
extern unk_c4d970:byte
extern unk_c4d974:byte
extern unk_c4d978:byte
extern unk_c4d97c:byte
extern unk_c4d980:byte
extern unk_c4d984:byte
extern unk_c4d994:byte
extern unk_c4d998:byte
extern unk_c4d99c:byte
extern unk_c4d9a0:byte
extern unk_c4d9a4:byte
extern unk_c4d9a8:byte
extern unk_c4d9b8:byte
extern unk_c4d9bc:byte
extern unk_c4d9c0:byte
extern unk_c4d9c4:byte
extern unk_c4d9c8:byte
extern unk_c4d9cc:byte
extern unk_c4d9dc:byte
extern unk_c4d9e0:byte
extern unk_c4d9e4:byte
extern unk_c7c6f8:byte
extern unk_c7d2ae:byte
public _ZN11CShinyTexts6RenderEv
public loc_724900
public loc_724910
public loc_724921
public loc_72497a
public loc_724ab4
public loc_724b07
public loc_724b13
public loc_724b14
public loc_724b54
.text segment byte public use32 'CODE'
_ZN11CShinyTexts6RenderEv:
sub esp, 8
mov eax, dword ptr ds:[unk_c7c6f8]
push ebp
xor ebp, ebp
cmp eax, ebp
mov dword ptr [esp + 8], ebp
je near ptr loc_724b54
mov eax, dword ptr ds:[_RwEngineInstance]
push edi
push 1
push 014h
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push ebp
push 8
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 2
push 0Ah
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 2
push 0Bh
call dword ptr [eax + 020h]
mov eax, dword ptr ds:[unk_c7c6f8]
xor edx, edx
xor edi, edi
add esp, 020h
cmp eax, ebp
mov dword ptr ds:[TempBufferIndicesStored], edx
mov dword ptr ds:[TempBufferVerticesStored], edi
jle near ptr loc_724b14
push esi
mov esi, offset unk_c7d2ae
push ebx
loc_724900:
cmp edx, 0FC0h
jg short loc_724910
cmp edi, 07C0h
jle short loc_724921
loc_724910:
call near ptr sub_7221c0
mov edx, dword ptr ds:[TempBufferIndicesStored]
mov edi, dword ptr ds:[TempBufferVerticesStored]
loc_724921:
mov al, byte ptr [esi + 1]
mov cl, byte ptr [esi]
mov bl, byte ptr [esi - 1]
mov byte ptr [esp + 013h], al
movzx eax, byte ptr [esi - 2]
dec eax
mov byte ptr [esp + 012h], cl
jne near ptr loc_724ab4
mov ecx, dword ptr ds:[gpHandManTex]
cmp dword ptr [esp + 014h], ecx
je short loc_72497a
call near ptr sub_7221c0
mov edx, dword ptr ds:[gpHandManTex]
mov eax, dword ptr [edx]
mov ecx, dword ptr ds:[_RwEngineInstance]
push eax
push 1
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[gpHandManTex]
mov edi, dword ptr ds:[TempBufferVerticesStored]
mov dword ptr [esp + 01Ch], edx
mov edx, dword ptr ds:[TempBufferIndicesStored]
add esp, 8
loc_72497a:
fld dword ptr [esi - 026h]
movzx eax, byte ptr [esp + 012h]
movzx ecx, bl
mov ebx, dword ptr [esi - 056h]
or ecx, 0FFFFFF00h
shl ecx, 8
or ecx, eax
movzx eax, byte ptr [esp + 013h]
shl ecx, 8
or ecx, eax
lea eax, [edi + edi*8]
shl eax, 2
mov dword ptr [eax + unk_c4d970], ecx
mov dword ptr [eax + TempVertexBuffer], ebx
mov ebx, dword ptr [esi - 052h]
mov dword ptr [eax + unk_c4d95c], ebx
mov ebx, dword ptr [esi - 04Eh]
mov dword ptr [eax + unk_c4d960], ebx
mov ebx, dword ptr [esi - 04Ah]
mov word ptr [edx*2 + TempBufferRenderIndexList], di
fstp dword ptr [eax + unk_c4d974]
add edx, 6
fld dword ptr [esi - 022h]
fstp dword ptr [eax + unk_c4d978]
mov dword ptr [eax + unk_c4d994], ecx
fld dword ptr [esi - 01Eh]
mov dword ptr [eax + unk_c4d97c], ebx
mov ebx, dword ptr [esi - 046h]
mov dword ptr [eax + unk_c4d980], ebx
mov ebx, dword ptr [esi - 042h]
mov dword ptr [eax + unk_c4d984], ebx
mov ebx, dword ptr [esi - 03Eh]
fstp dword ptr [eax + unk_c4d998]
fld dword ptr [esi - 01Ah]
mov dword ptr ds:[TempBufferIndicesStored], edx
fstp dword ptr [eax + unk_c4d99c]
fld dword ptr [esi - 016h]
mov dword ptr [eax + unk_c4d9b8], ecx
mov dword ptr [eax + unk_c4d9a0], ebx
mov ebx, dword ptr [esi - 03Ah]
mov dword ptr [eax + unk_c4d9a4], ebx
mov ebx, dword ptr [esi - 036h]
mov dword ptr [eax + unk_c4d9a8], ebx
fstp dword ptr [eax + unk_c4d9bc]
fld dword ptr [esi - 012h]
fstp dword ptr [eax + unk_c4d9c0]
fld dword ptr [esi - 0Eh]
mov dword ptr [eax + unk_c4d9dc], ecx
mov ecx, dword ptr [esi - 032h]
mov dword ptr [eax + unk_c4d9c4], ecx
mov ecx, dword ptr [esi - 02Eh]
mov dword ptr [eax + unk_c4d9c8], ecx
mov ecx, dword ptr [esi - 02Ah]
mov dword ptr [eax + unk_c4d9cc], ecx
fstp dword ptr [eax + unk_c4d9e0]
fld dword ptr [esi - 0Ah]
lea ecx, [edi + 2]
fstp dword ptr [eax + unk_c4d9e4]
lea eax, [edi + 1]
mov word ptr [edx*2 + unk_c4b94e], ax
mov word ptr [edx*2 + TempBufferVerticesStored], cx
mov word ptr [edx*2 + unk_c4b952], cx
mov word ptr [edx*2 + TempBufferIndicesStored], ax
lea eax, [edi + 3]
mov word ptr [edx*2 + unk_c4b956], ax
add edi, 4
mov dword ptr ds:[TempBufferVerticesStored], edi
loc_724ab4:
mov eax, dword ptr ds:[unk_c7c6f8]
inc ebp
add esi, 058h
cmp ebp, eax
jl near ptr loc_724900
test edx, edx
pop ebx
je short loc_724b13
call near ptr _Z10LittleTestv
mov ecx, dword ptr ds:[TempBufferVerticesStored]
push 1
xor esi, esi
push esi
push ecx
push offset TempVertexBuffer
call near ptr _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj
add esp, 010h
test eax, eax
je short loc_724b07
mov edx, dword ptr ds:[TempBufferIndicesStored]
push edx
push offset TempBufferRenderIndexList
push 3
call near ptr _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti
add esp, 0Ch
call near ptr _Z9RwIm3DEndv
loc_724b07:
mov dword ptr ds:[TempBufferVerticesStored], esi
mov dword ptr ds:[TempBufferIndicesStored], esi
loc_724b13:
pop esi
loc_724b14:
mov eax, dword ptr ds:[_RwEngineInstance]
push 0
push 0Ch
mov dword ptr ds:[unk_c7c6f8], 0
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 1
push 8
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 5
push 0Ah
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 6
push 0Bh
call dword ptr [eax + 020h]
add esp, 020h
pop edi
loc_724b54:
pop ebp
add esp, 8
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
