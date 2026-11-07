.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RwD3D9GetRenderState:near
extern _RwD3D9SetRenderState:near
extern _RwD3D9SetRenderTarget:near
extern __RwD3D9CurrentRasterTarget:byte
extern __RwD3D9QuadVerts:byte
extern __RwD3D9RasterExtOffset:byte
extern __RwD3DDevice:byte
extern __rwD3D9Im2DRenderPrimitive:near
extern __rwD3D9RWGetRenderState:near
extern __rwD3D9RWSetRasterStage:near
extern __rwD3D9RWSetRenderState:near
extern __rwD3D9RenderStateDestBlend:near
extern __rwD3D9RenderStateSrcBlend:near
extern __rwD3D9RenderStateVertexAlphaEnable:near
extern __rwD3D9SetDepthStencilSurface:near
extern __rwD3D9SetRenderTarget:near
extern __rwD3D9BeginScene:near
extern unk_b4e774:byte
extern unk_b4e778:byte
extern unk_b4e77c:byte
extern unk_b4e780:byte
extern unk_b4e784:byte
extern unk_b4e788:byte
extern unk_b4e78c:byte
extern unk_b4e790:byte
extern unk_b4e794:byte
extern unk_b4e798:byte
extern unk_b4e79c:byte
extern unk_b4e7a0:byte
extern unk_b4e7a4:byte
extern unk_b4e7a8:byte
extern unk_b4e7ac:byte
extern unk_b4e7b0:byte
extern unk_b4e7b4:byte
extern unk_b4e7b8:byte
extern unk_b4e7bc:byte
extern unk_b4e7c0:byte
extern unk_b4e7c4:byte
extern unk_b4e7c8:byte
extern unk_b4e7cc:byte
extern unk_b4e7d0:byte
extern unk_b4e7d4:byte
extern unk_b4e7d8:byte
extern unk_b4e7dc:byte
extern unk_c97c2c:byte
extern unk_c97c30:byte
extern unk_c9bff4:byte
public _rwD3D9RasterRenderGeneric
public loc_4ca5b3
public loc_4ca5e4
public loc_4ca5f5
public loc_4ca6cc
public loc_4ca725
public loc_4ca8fc
public loc_4ca906
public loc_4ca9c8
public loc_4ca9cc
public loc_4caa08
public loc_4caa13
public loc_4caa77
public loc_4caa84
public loc_4caab9
public loc_4caad5
.text segment byte public use32 'CODE'
_rwD3D9RasterRenderGeneric:
sub esp, 068h
mov eax, dword ptr [esi]
push ebp
mov ebp, dword ptr [esp + 070h]
push edi
mov dword ptr [esp + 0Ch], 0
loc_4ca5b3:
mov edi, eax
mov eax, dword ptr [edi]
cmp edi, eax
jne short loc_4ca5b3
mov eax, dword ptr ds:[__RwD3D9RasterExtOffset]
add eax, edi
mov dword ptr [esp + 8], eax
mov eax, dword ptr ds:[__RwD3D9CurrentRasterTarget]
cmp byte ptr [eax + 020h], 2
je short loc_4ca5e4
push eax
push 0
call near ptr _RwD3D9SetRenderTarget
add esp, 8
test eax, eax
mov dword ptr [esp + 0Ch], eax
jne short loc_4ca5f5
loc_4ca5e4:
mov ecx, dword ptr ds:[unk_c97c30]
push ecx
push 0
call near ptr __rwD3D9SetRenderTarget
add esp, 8
loc_4ca5f5:
push 0
call near ptr __rwD3D9SetDepthStencilSurface
mov eax, dword ptr ds:[__RwD3D9CurrentRasterTarget]
movsx edx, word ptr [eax + 01Ch]
mov dword ptr [esp + 05Ch], edx
movsx ecx, word ptr [eax + 01Eh]
mov dword ptr [esp + 060h], ecx
mov edx, dword ptr [eax + 0Ch]
mov dword ptr [esp + 064h], edx
mov eax, dword ptr [eax + 010h]
add esp, 4
mov dword ptr [esp + 064h], eax
mov eax, dword ptr ds:[__RwD3DDevice]
lea edx, [esp + 058h]
push edx
mov dword ptr [esp + 06Ch], 0
mov dword ptr [esp + 070h], 03F800000h
mov ecx, dword ptr [eax]
push eax
call dword ptr [ecx + 0BCh]
call near ptr __rwD3D9BeginScene
test eax, eax
je near ptr loc_4ca9c8
test ebx, ebx
fild dword ptr [ebp]
fstp dword ptr ds:[__RwD3D9QuadVerts]
fild dword ptr [ebp + 4]
fstp dword ptr ds:[unk_b4e774]
fild dword ptr [ebp]
fstp dword ptr ds:[unk_b4e78c]
je short loc_4ca6cc
mov ecx, dword ptr [ebp + 4]
mov eax, dword ptr [ebp + 0Ch]
add eax, ecx
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fstp dword ptr ds:[unk_b4e790]
mov edx, dword ptr [ebp]
mov ecx, dword ptr [ebp + 8]
add ecx, edx
mov dword ptr [esp + 010h], ecx
fild dword ptr [esp + 010h]
fstp dword ptr ds:[unk_b4e7a8]
fild dword ptr [ebp + 4]
fstp dword ptr ds:[unk_b4e7ac]
mov eax, dword ptr [ebp]
mov edx, dword ptr [ebp + 8]
add edx, eax
mov dword ptr [esp + 010h], edx
fild dword ptr [esp + 010h]
fstp dword ptr ds:[unk_b4e7c4]
mov eax, dword ptr [ebp + 0Ch]
add eax, dword ptr [ebp + 4]
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
jmp short loc_4ca725
loc_4ca6cc:
mov edx, dword ptr [ebp + 4]
mov ecx, dword ptr [esi + 010h]
add ecx, edx
mov dword ptr [esp + 010h], ecx
fild dword ptr [esp + 010h]
fstp dword ptr ds:[unk_b4e790]
mov eax, dword ptr [esi + 0Ch]
mov edx, dword ptr [ebp]
add edx, eax
mov dword ptr [esp + 010h], edx
fild dword ptr [esp + 010h]
fstp dword ptr ds:[unk_b4e7a8]
fild dword ptr [ebp + 4]
fstp dword ptr ds:[unk_b4e7ac]
mov ecx, dword ptr [esi + 0Ch]
mov eax, dword ptr [ebp]
add eax, ecx
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fstp dword ptr ds:[unk_b4e7c4]
mov ecx, dword ptr [esi + 010h]
add ecx, dword ptr [ebp + 4]
mov dword ptr [esp + 010h], ecx
fild dword ptr [esp + 010h]
loc_4ca725:
fstp dword ptr ds:[unk_b4e7c8]
mov dword ptr ds:[unk_b4e778], 0
mov dword ptr ds:[unk_b4e77c], 03F800000h
or eax, 0FFFFFFFFh
mov dword ptr ds:[unk_b4e780], eax
movsx edx, word ptr [esi + 01Ch]
mov dword ptr [esp + 010h], edx
fild dword ptr [esp + 010h]
fidiv dword ptr [edi + 0Ch]
fstp dword ptr ds:[unk_b4e784]
movsx ecx, word ptr [esi + 01Eh]
mov dword ptr [esp + 010h], ecx
fild dword ptr [esp + 010h]
fidiv dword ptr [edi + 010h]
mov dword ptr ds:[unk_b4e79c], eax
mov dword ptr ds:[unk_b4e794], 0
mov dword ptr ds:[unk_b4e798], 03F800000h
fstp dword ptr ds:[unk_b4e788]
movsx edx, word ptr [esi + 01Ch]
mov dword ptr [esp + 010h], edx
fild dword ptr [esp + 010h]
fidiv dword ptr [edi + 0Ch]
fstp dword ptr ds:[unk_b4e7a0]
movsx ecx, word ptr [esi + 01Eh]
add ecx, dword ptr [esi + 010h]
mov dword ptr [esp + 010h], ecx
fild dword ptr [esp + 010h]
fidiv dword ptr [edi + 010h]
mov dword ptr ds:[unk_b4e7b8], eax
mov dword ptr ds:[unk_b4e7b0], 0
mov dword ptr ds:[unk_b4e7b4], 03F800000h
fstp dword ptr ds:[unk_b4e7a4]
movsx edx, word ptr [esi + 01Ch]
add edx, dword ptr [esi + 0Ch]
mov dword ptr [esp + 010h], edx
fild dword ptr [esp + 010h]
fidiv dword ptr [edi + 0Ch]
fstp dword ptr ds:[unk_b4e7bc]
movsx ecx, word ptr [esi + 01Eh]
mov dword ptr [esp + 010h], ecx
lea ecx, [esp + 018h]
fild dword ptr [esp + 010h]
push ecx
push 0Ah
fidiv dword ptr [edi + 010h]
mov dword ptr ds:[unk_b4e7d4], eax
mov dword ptr ds:[unk_b4e7cc], 0
mov dword ptr ds:[unk_b4e7d0], 03F800000h
fstp dword ptr ds:[unk_b4e7c0]
movsx edx, word ptr [esi + 01Ch]
add edx, dword ptr [esi + 0Ch]
mov dword ptr [esp + 018h], edx
fild dword ptr [esp + 018h]
fidiv dword ptr [edi + 0Ch]
fstp dword ptr ds:[unk_b4e7d8]
movsx eax, word ptr [esi + 01Eh]
add eax, dword ptr [esi + 010h]
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
fidiv dword ptr [edi + 010h]
fstp dword ptr ds:[unk_b4e7dc]
call near ptr __rwD3D9RWGetRenderState
lea edx, [esp + 024h]
push edx
push 0Bh
call near ptr __rwD3D9RWGetRenderState
lea eax, [esp + 030h]
push eax
push 0Ch
call near ptr __rwD3D9RWGetRenderState
lea ecx, [esp + 03Ch]
push ecx
push 0Eh
call near ptr __rwD3D9RWGetRenderState
lea edx, [esp + 048h]
push edx
push 9
call near ptr __rwD3D9RWGetRenderState
lea eax, [esp + 058h]
push eax
push 3
call near ptr __rwD3D9RWGetRenderState
lea ecx, [esp + 064h]
push ecx
push 4
call near ptr __rwD3D9RWGetRenderState
lea edx, [esp + 064h]
push edx
push 1
call near ptr __rwD3D9RWGetRenderState
add esp, 040h
lea eax, [esp + 010h]
push eax
push 7
call near ptr _RwD3D9GetRenderState
lea ecx, [esp + 01Ch]
push ecx
push 016h
call near ptr _RwD3D9GetRenderState
push 0
push edi
call near ptr __rwD3D9RWSetRasterStage
mov eax, dword ptr [esp + 090h]
mov edi, dword ptr [esp + 020h]
add esp, 018h
test eax, eax
je short loc_4ca8fc
mov al, byte ptr [edi + 8]
test al, al
je short loc_4ca8fc
push 1
call near ptr __rwD3D9RenderStateVertexAlphaEnable
push 5
call near ptr __rwD3D9RenderStateSrcBlend
push 6
call near ptr __rwD3D9RenderStateDestBlend
add esp, 0Ch
jmp short loc_4ca906
loc_4ca8fc:
push 0
call near ptr __rwD3D9RenderStateVertexAlphaEnable
add esp, 4
loc_4ca906:
push 0
push 0Eh
call near ptr __rwD3D9RWSetRenderState
xor edx, edx
test ebx, ebx
setne dl
inc edx
push edx
push 9
call near ptr __rwD3D9RWSetRenderState
push 3
push 2
call near ptr __rwD3D9RWSetRenderState
push 0
push 7
call near ptr _RwD3D9SetRenderState
push 1
push 016h
call near ptr _RwD3D9SetRenderState
push 4
push offset __RwD3D9QuadVerts
push 4
call near ptr __rwD3D9Im2DRenderPrimitive
mov eax, dword ptr [esp + 044h]
push eax
push 7
call near ptr _RwD3D9SetRenderState
mov ecx, dword ptr [esp + 050h]
push ecx
push 016h
call near ptr _RwD3D9SetRenderState
mov edx, dword ptr [esp + 05Ch]
add esp, 044h
push edx
push 0Ah
call near ptr __rwD3D9RWSetRenderState
mov eax, dword ptr [esp + 024h]
push eax
push 0Bh
call near ptr __rwD3D9RWSetRenderState
mov ecx, dword ptr [esp + 030h]
push ecx
push 0Ch
call near ptr __rwD3D9RWSetRenderState
mov edx, dword ptr [esp + 03Ch]
push edx
push 0Eh
call near ptr __rwD3D9RWSetRenderState
mov eax, dword ptr [esp + 048h]
push eax
push 9
call near ptr __rwD3D9RWSetRenderState
mov ecx, dword ptr [esp + 054h]
push 0
push ecx
call near ptr __rwD3D9RWSetRasterStage
mov edx, dword ptr [esp + 060h]
push edx
push 3
call near ptr __rwD3D9RWSetRenderState
mov eax, dword ptr [esp + 06Ch]
push eax
push 4
call near ptr __rwD3D9RWSetRenderState
add esp, 040h
jmp short loc_4ca9cc
loc_4ca9c8:
mov edi, dword ptr [esp + 8]
loc_4ca9cc:
mov ecx, dword ptr ds:[__RwD3D9CurrentRasterTarget]
cmp byte ptr [ecx + 020h], 2
je near ptr loc_4caad5
mov eax, dword ptr [esp + 0Ch]
test eax, eax
jne near ptr loc_4caab9
mov cl, byte ptr [edi + 9]
test cl, 0Fh
mov eax, dword ptr [edi]
mov edx, dword ptr [eax]
je short loc_4caa08
movzx ecx, cl
lea edi, [esp + 8]
push edi
push 0
shr ecx, 4
push ecx
push eax
call dword ptr [edx + 048h]
jmp short loc_4caa13
loc_4caa08:
lea ecx, [esp + 8]
push ecx
push 0
push eax
call dword ptr [edx + 048h]
loc_4caa13:
mov eax, dword ptr ds:[__RwD3D9CurrentRasterTarget]
movsx ecx, word ptr [eax + 01Ch]
mov dword ptr [esp + 048h], ecx
movsx edx, word ptr [eax + 01Eh]
mov dword ptr [esp + 04Ch], edx
mov edi, dword ptr [eax + 0Ch]
add edi, ecx
movsx ecx, word ptr [esi + 01Eh]
mov dword ptr [esp + 050h], edi
mov eax, dword ptr [eax + 010h]
add eax, edx
mov edx, dword ptr [esi + 0Ch]
mov dword ptr [esp + 054h], eax
movsx eax, word ptr [esi + 01Ch]
add edx, eax
mov dword ptr [esp + 038h], eax
mov eax, dword ptr [esi + 010h]
add eax, ecx
mov dword ptr [esp + 044h], eax
xor eax, eax
test ebx, ebx
mov dword ptr [esp + 03Ch], ecx
mov ecx, dword ptr ds:[unk_c9bff4]
mov dword ptr [esp + 040h], edx
je short loc_4caa77
test ecx, 02000200h
je short loc_4caa84
mov eax, 2
jmp short loc_4caa84
loc_4caa77:
test ecx, 01000100h
je short loc_4caa84
mov eax, 1
loc_4caa84:
mov ecx, dword ptr ds:[__RwD3DDevice]
mov edx, dword ptr [ecx]
push eax
lea eax, [esp + 03Ch]
push eax
mov eax, dword ptr [esp + 010h]
push eax
lea eax, [esp + 054h]
push eax
mov eax, dword ptr ds:[unk_c97c30]
push eax
push ecx
call dword ptr [edx + 088h]
mov eax, dword ptr [esp + 8]
mov ecx, dword ptr [eax]
push eax
call dword ptr [ecx + 8]
pop edi
pop ebp
add esp, 068h
ret
loc_4caab9:
mov edx, dword ptr ds:[unk_c97c30]
push edx
push 0
call near ptr __rwD3D9SetRenderTarget
mov eax, dword ptr ds:[unk_c97c2c]
push eax
call near ptr __rwD3D9SetDepthStencilSurface
add esp, 0Ch
loc_4caad5:
pop edi
pop ebp
add esp, 068h
ret
db 090h,090h,090h,090h,090h
.text ends
end
