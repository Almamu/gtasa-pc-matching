.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern TempBufferIndicesStored:byte
extern TempBufferRenderIndexList:byte
extern TempBufferVerticesStored:byte
extern TempVertexBuffer:byte
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj:near
extern _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti:near
extern _Z9RwIm3DEndv:near
extern _ZN25CCustomBuildingDNPipeline17m_fDNBalanceParamE:byte
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffhhhhhfbfbfbb:near
extern _ZN8CShadows23StoreShadowToBeRenderedEhP9RwTextureP7CVectorffffshhhfbfP15CRealTimeShadowb:near
extern __ftol2:near
extern gpShadowExplosionTex:byte
extern fOne:byte
extern fZero:byte
extern g_blendDist_:byte
extern sniperZoomValue:byte
extern unk_858628:byte
extern unk_858a48:byte
extern unk_858b1c:byte
extern unk_858b3c:byte
extern unk_858b8c:byte
extern unk_858bf4:byte
extern unk_858c80:byte
extern unk_858cec:byte
extern unk_858f08:byte
extern unk_858fcc:byte
extern unk_858fe8:byte
extern unk_8717b4:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_c4b95a:byte
extern unk_c4b95c:byte
extern unk_c4d95c:byte
extern unk_c4d960:byte
extern unk_c4d970:byte
extern unk_c4d97c:byte
extern unk_c4d980:byte
extern unk_c4d984:byte
extern unk_c4d994:byte
public _ZN5CHeli15SearchLightConeEi7CVectorS0_ffhhPS0_S1_S1_bffff
public loc_6c59f7
public loc_6c5a57
public loc_6c5a5c
public loc_6c5abf
public loc_6c5b42
public loc_6c5e61
public loc_6c5e7b
public loc_6c5f5b
public loc_6c5f5d
public loc_6c601b
public loc_6c602e
public loc_6c60be
public loc_6c60f7
public loc_6c6211
public loc_6c6230
public loc_6c6280
public loc_6c62b5
public loc_6c6445
public loc_6c644a
public loc_6c6507
public loc_6c6509
.text segment byte public use32 'CODE'
_ZN5CHeli15SearchLightConeEi7CVectorS0_ffhhPS0_S1_S1_bffff:
sub esp, 0424h
fld dword ptr [esp + 0438h]
push ebx
fsub dword ptr [esp + 0430h]
fstp dword ptr [esp + 038h]
mov eax, dword ptr [esp + 038h]
fld dword ptr [esp + 0440h]
mov dword ptr [esp + 028h], eax
fsub dword ptr [esp + 0434h]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 0444h]
mov ecx, dword ptr [esp + 03Ch]
fsub dword ptr [esp + 0438h]
mov dword ptr [esp + 02Ch], ecx
lea ecx, [esp + 028h]
fstp dword ptr [esp + 040h]
mov edx, dword ptr [esp + 040h]
mov dword ptr [esp + 030h], edx
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858b3c]
xor ebx, ebx
fld dword ptr [esp + 02Ch]
push ebx
fmul dword ptr ds:[unk_858b3c]
push ebx
fld dword ptr [esp + 038h]
push ebx
fmul dword ptr ds:[unk_858b3c]
push ebx
push ebx
push ebx
fstp dword ptr [esp + 080h]
fxch st(1)
push ebx
fadd dword ptr [esp + 0458h]
push 1
lea eax, [esp + 0110h]
push eax
fstp dword ptr [esp + 0460h]
lea ecx, [esp + 0190h]
push ecx
fadd dword ptr [esp + 0468h]
lea edx, [esp + 0464h]
push edx
lea eax, [esp + 045Ch]
fstp dword ptr [esp + 046Ch]
push eax
fld dword ptr [esp + 098h]
fadd dword ptr [esp + 0474h]
fstp dword ptr [esp + 0474h]
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
je short loc_6c59f7
mov ecx, dword ptr [esp + 016Ch]
mov edx, dword ptr [esp + 0170h]
mov eax, dword ptr [esp + 0174h]
mov dword ptr [esp + 043Ch], ecx
mov dword ptr [esp + 0440h], edx
mov dword ptr [esp + 0444h], eax
loc_6c59f7:
fld dword ptr [esp + 028h]
mov eax, dword ptr ds:[unk_b6f03c]
cmp eax, ebx
fmul dword ptr ds:[unk_858628]
fld dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_858628]
fld dword ptr [esp + 030h]
fmul dword ptr ds:[unk_858628]
fstp dword ptr [esp + 068h]
fxch st(1)
fadd dword ptr [esp + 0430h]
fstp dword ptr [esp + 09Ch]
fadd dword ptr [esp + 0434h]
fstp dword ptr [esp + 0A0h]
fld dword ptr [esp + 068h]
fadd dword ptr [esp + 0438h]
fstp dword ptr [esp + 0A4h]
je short loc_6c5a57
add eax, 030h
jmp short loc_6c5a5c
loc_6c5a57:
mov eax, offset unk_b6f02c
loc_6c5a5c:
fld dword ptr [eax + 8]
lea ecx, [esp + 048h]
fsub dword ptr [esp + 0438h]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 0434h]
fld dword ptr [eax]
fsub dword ptr [esp + 0430h]
fstp dword ptr [esp + 048h]
fstp dword ptr [esp + 04Ch]
fstp dword ptr [esp + 050h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 048h]
fmul dword ptr [esp + 028h]
fld dword ptr [esp + 04Ch]
fmul dword ptr [esp + 02Ch]
faddp st(1), st(0)
fld dword ptr [esp + 050h]
fmul dword ptr [esp + 030h]
faddp st(1), st(0)
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_6c5abf
fstp st(0)
fld dword ptr ds:[fZero]
loc_6c5abf:
push esi
fld st(0)
push edi
fmul st(0), st(1)
push ebx
push ebx
push 041700000h
fmul st(0), st(1)
push ebx
push 03FC00000h
push ebx
fmul st(0), st(1)
push ebx
push ebx
push ebx
fmul st(0), st(1)
push 1
push ebx
fmulp st(1), st(0)
push ebx
fld dword ptr ds:[g_blendDist_]
push 042C80000h
fmul st(0), st(1)
push ecx
lea ecx, [esp + 0470h]
fstp dword ptr [esp]
push ecx
fmul dword ptr ds:[sniperZoomValue]
call near ptr __ftol2
mov edx, dword ptr [esp + 0470h]
push eax
push 0FFh
push 0C8h
push 0C8h
push ebx
push edx
call near ptr _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffhhhhhfbfbfbb
add esp, 054h
xor esi, esi
mov dword ptr [esp + 03Ch], 0
mov dword ptr ds:[TempBufferIndicesStored], ebx
mov dword ptr ds:[TempBufferVerticesStored], ebx
mov dword ptr [esp + 0Ch], esi
push ebp
loc_6c5b42:
lea eax, [esp + 0F0h]
push eax
lea ecx, [esp + 038h]
push ecx
lea edx, [esp + 098h]
push edx
mov dword ptr [esp + 0FCh], 0
mov dword ptr [esp + 0100h], 0
mov dword ptr [esp + 0104h], 03F800000h
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 090h]
call near ptr _ZN7CVector9NormaliseEv
lea eax, [esp + 034h]
push eax
lea ecx, [esp + 094h]
push ecx
lea edx, [esp + 0D4h]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 0CCh]
call near ptr _ZN7CVector9NormaliseEv
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_8717b4]
fld st(0)
fsin
fstp dword ptr [esp + 02Ch]
fcos
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 090h]
fmul dword ptr [esp + 02Ch]
fst dword ptr [esp + 0130h]
fld dword ptr [esp + 094h]
fmul dword ptr [esp + 02Ch]
fld st(0)
fld dword ptr [esp + 098h]
fmul dword ptr [esp + 02Ch]
fst dword ptr [esp + 02Ch]
fld dword ptr [esp + 0130h]
fmul dword ptr [esp + 0474h]
fstp dword ptr [esp + 0D8h]
fxch st(1)
fmul dword ptr [esp + 0474h]
fstp dword ptr [esp + 0DCh]
fmul dword ptr [esp + 0474h]
fld dword ptr [esp + 0D8h]
fadd dword ptr [esp + 043Ch]
fld dword ptr [esp + 0DCh]
fadd dword ptr [esp + 0440h]
fstp dword ptr [esp + 018h]
fxch st(1)
fadd dword ptr [esp + 0444h]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 0CCh]
fmul dword ptr [esp + 010h]
fst dword ptr [esp + 050h]
fld dword ptr [esp + 0D0h]
fmul dword ptr [esp + 010h]
fst dword ptr [esp + 030h]
fld dword ptr [esp + 0D4h]
fmul dword ptr [esp + 010h]
fst dword ptr [esp + 010h]
fstp dword ptr [esp + 0168h]
fxch st(1)
fmul dword ptr [esp + 0474h]
fstp dword ptr [esp + 0B4h]
fmul dword ptr [esp + 0474h]
fstp dword ptr [esp + 0B8h]
fld dword ptr [esp + 0168h]
fmul dword ptr [esp + 0474h]
fstp dword ptr [esp + 0BCh]
fld dword ptr [esp + 0B4h]
fadd st(0), st(1)
mov eax, dword ptr [esp + 010h]
mov dword ptr [esp + 0174h], eax
fstp dword ptr [esp + 014h]
fstp st(0)
fld dword ptr [esp + 0B8h]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 0BCh]
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 01Ch]
fxch st(1)
fstp dword ptr [esp + 0154h]
fld dword ptr [esp + 02Ch]
fld dword ptr [esp + 0154h]
fmul dword ptr [esp + 0454h]
fstp dword ptr [esp + 0E4h]
fxch st(1)
fmul dword ptr [esp + 0454h]
fstp dword ptr [esp + 0E8h]
fmul dword ptr [esp + 0454h]
fld dword ptr [esp + 0E4h]
fadd dword ptr [esp + 0A8h]
fld dword ptr [esp + 0E8h]
fadd dword ptr [esp + 0ACh]
fstp dword ptr [esp + 024h]
fxch st(1)
fadd dword ptr [esp + 0B0h]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 050h]
fld dword ptr [esp + 030h]
fxch st(1)
fmul dword ptr [esp + 0454h]
fstp dword ptr [esp + 084h]
fmul dword ptr [esp + 0454h]
fstp dword ptr [esp + 088h]
fld dword ptr [esp + 0174h]
fmul dword ptr [esp + 0454h]
fstp dword ptr [esp + 08Ch]
fadd dword ptr [esp + 084h]
fld dword ptr [esp + 088h]
fadd dword ptr [esp + 024h]
fld dword ptr [esp + 08Ch]
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 0450h]
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 028h]
fdivp st(1), st(0)
fstp dword ptr [esp + 010h]
fxch st(1)
fsub dword ptr [esp + 014h]
fstp dword ptr [esp + 0148h]
fsub dword ptr [esp + 018h]
fld dword ptr [esp + 028h]
fsub dword ptr [esp + 01Ch]
fld dword ptr [esp + 0148h]
fmul dword ptr [esp + 010h]
fstp dword ptr [esp + 06Ch]
fxch st(1)
fmul dword ptr [esp + 010h]
fstp dword ptr [esp + 070h]
fmul dword ptr [esp + 010h]
fld dword ptr [esp + 06Ch]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 070h]
fadd dword ptr [esp + 018h]
cmp esi, ebx
mov eax, dword ptr [esp + 060h]
fstp dword ptr [esp + 064h]
mov ecx, dword ptr [esp + 064h]
fadd dword ptr [esp + 01Ch]
mov dword ptr [esp + 020h], eax
mov dword ptr [esp + 024h], ecx
fstp dword ptr [esp + 068h]
mov edx, dword ptr [esp + 068h]
mov dword ptr [esp + 028h], edx
je short loc_6c5e7b
cmp esi, 0Ah
je short loc_6c5e7b
cmp esi, 014h
jne short loc_6c5e61
mov dword ptr [esp + 0118h], eax
mov dword ptr [esp + 011Ch], ecx
mov dword ptr [esp + 0120h], edx
jmp short loc_6c5e7b
loc_6c5e61:
cmp esi, 01Eh
jne short loc_6c5e7b
mov dword ptr [esp + 0124h], eax
mov dword ptr [esp + 0128h], ecx
mov dword ptr [esp + 012Ch], edx
loc_6c5e7b:
fld dword ptr [esp + 060h]
fsub dword ptr [esp + 014h]
fld st(0)
fld dword ptr [esp + 064h]
fsub dword ptr [esp + 018h]
fst dword ptr [esp + 030h]
fld dword ptr [esp + 068h]
fsub dword ptr [esp + 01Ch]
fst dword ptr [esp + 050h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fsqrt
fstp st(3)
fstp st(0)
fstp st(0)
fcomp dword ptr ds:[unk_858628]
fnstsw ax
test ah, 041h
jne near ptr loc_6c5f5b
mov ecx, dword ptr [esp + 030h]
fstp dword ptr [esp + 078h]
mov edx, dword ptr [esp + 050h]
mov dword ptr [esp + 07Ch], ecx
lea ecx, [esp + 078h]
mov dword ptr [esp + 080h], edx
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 078h]
fmul dword ptr ds:[unk_858628]
fld dword ptr [esp + 07Ch]
fmul dword ptr ds:[unk_858628]
fld dword ptr [esp + 080h]
fmul dword ptr ds:[unk_858628]
fstp dword ptr [esp + 0144h]
fxch st(1)
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 09Ch]
mov eax, dword ptr [esp + 09Ch]
mov dword ptr [esp + 020h], eax
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 0A0h]
fld dword ptr [esp + 0144h]
mov ecx, dword ptr [esp + 0A0h]
fadd dword ptr [esp + 01Ch]
mov dword ptr [esp + 024h], ecx
fstp dword ptr [esp + 0A4h]
mov edx, dword ptr [esp + 0A4h]
mov dword ptr [esp + 028h], edx
jmp short loc_6c5f5d
loc_6c5f5b:
fstp st(0)
loc_6c5f5d:
fld dword ptr ds:[_ZN25CCustomBuildingDNPipeline17m_fDNBalanceParamE]
mov eax, dword ptr ds:[TempBufferVerticesStored]
fmul dword ptr ds:[unk_858fcc]
mov ecx, dword ptr [esp + 014h]
mov edx, dword ptr [esp + 018h]
lea eax, [eax + eax*8]
fadd dword ptr ds:[unk_858b1c]
shl eax, 2
mov dword ptr [eax + TempVertexBuffer], ecx
mov ecx, dword ptr [esp + 01Ch]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 014h]
mov dword ptr [eax + unk_c4d95c], edx
fsub dword ptr [esp + 043Ch]
mov edx, dword ptr [esp + 020h]
mov dword ptr [eax + unk_c4d960], ecx
mov ecx, dword ptr [esp + 024h]
fstp dword ptr [esp + 044h]
mov dword ptr [eax + unk_c4d97c], edx
fld dword ptr [esp + 018h]
mov edx, dword ptr [esp + 028h]
fsub dword ptr [esp + 0440h]
mov dword ptr [eax + unk_c4d980], ecx
lea ecx, [esp + 044h]
mov dword ptr [eax + unk_c4d984], edx
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 0444h]
fstp dword ptr [esp + 04Ch]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 044h]
fmul dword ptr [esp + 054h]
fld dword ptr [esp + 04Ch]
fmul dword ptr [esp + 05Ch]
faddp st(1), st(0)
fld dword ptr [esp + 048h]
fmul dword ptr [esp + 058h]
faddp st(1), st(0)
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_6c601b
fchs
loc_6c601b:
fld st(0)
fmulp st(1), st(0)
fcom dword ptr [esp + 040h]
fnstsw ax
test ah, 041h
jne short loc_6c602e
fst dword ptr [esp + 040h]
loc_6c602e:
cmp esi, 028h
fld dword ptr [esp + 030h]
mov edi, dword ptr ds:[TempBufferVerticesStored]
mov ebp, dword ptr ds:[TempBufferIndicesStored]
fstp dword ptr [esp + edi*4 + 02ECh]
mov dword ptr [esp + edi*4 + 02F0h], ebx
fst dword ptr [esp + edi*4 + 01A4h]
fstp dword ptr [esp + edi*4 + 01A8h]
je short loc_6c60be
fld dword ptr [esp + 0474h]
mov word ptr [ebp*2 + TempBufferRenderIndexList], di
fcomp dword ptr ds:[fZero]
lea ecx, [edi + 3]
lea eax, [edi + 1]
mov word ptr [ebp*2 + unk_c4b95a], cx
mov word ptr [ebp*2 + unk_c4b95c], ax
fnstsw ax
add ebp, 3
mov dword ptr ds:[TempBufferIndicesStored], ebp
test ah, 041h
jne short loc_6c60be
mov word ptr [ebp*2 + TempBufferRenderIndexList], di
lea edx, [edi + 2]
mov word ptr [ebp*2 + unk_c4b95a], dx
mov word ptr [ebp*2 + unk_c4b95c], cx
add ebp, 3
mov dword ptr ds:[TempBufferIndicesStored], ebp
loc_6c60be:
add edi, 2
inc esi
cmp esi, 028h
mov dword ptr ds:[TempBufferVerticesStored], edi
mov dword ptr [esp + 010h], esi
jle near ptr loc_6c5b42
xor esi, esi
cmp edi, 4
jl near ptr loc_6c6211
fld dword ptr ds:[fOne]
mov dword ptr [esp + 010h], 3
fdiv dword ptr [esp + 040h]
mov ebp, offset unk_c4d994
loc_6c60f7:
fld dword ptr [esp + esi*4 + 01A4h]
fmul dword ptr [esp + esi*4 + 02ECh]
fmul st(0), st(1)
fld dword ptr ds:[unk_858a48]
fmul st(0), st(1)
call near ptr __ftol2
fmul dword ptr ds:[sniperZoomValue]
movzx eax, al
mov ebx, eax
shl ebx, 8
or ebx, eax
shl ebx, 8
call near ptr __ftol2
movzx eax, al
fld dword ptr [esp + esi*4 + 01A8h]
fmul dword ptr [esp + esi*4 + 02F0h]
or ebx, eax
mov dword ptr [ebp - 024h], ebx
fmul st(0), st(1)
fld dword ptr ds:[unk_858a48]
fmul st(0), st(1)
call near ptr __ftol2
fmul dword ptr ds:[sniperZoomValue]
movzx eax, al
mov ebx, eax
shl ebx, 8
or ebx, eax
shl ebx, 8
call near ptr __ftol2
movzx ecx, al
fld dword ptr [esp + esi*4 + 02F4h]
fmul dword ptr [esp + esi*4 + 01ACh]
or ebx, ecx
mov dword ptr [ebp], ebx
fmul st(0), st(1)
fld dword ptr ds:[unk_858a48]
fmul st(0), st(1)
call near ptr __ftol2
fmul dword ptr ds:[sniperZoomValue]
movzx eax, al
mov ebx, eax
shl ebx, 8
or ebx, eax
shl ebx, 8
call near ptr __ftol2
movzx edx, al
fld dword ptr [esp + esi*4 + 02F8h]
fmul dword ptr [esp + esi*4 + 01B0h]
or ebx, edx
mov dword ptr [ebp + 024h], ebx
fmul st(0), st(1)
fld dword ptr ds:[unk_858a48]
fmul st(0), st(1)
call near ptr __ftol2
fmul dword ptr ds:[sniperZoomValue]
movzx eax, al
mov ebx, eax
shl ebx, 8
or ebx, eax
shl ebx, 8
call near ptr __ftol2
movzx eax, al
or ebx, eax
mov eax, dword ptr [esp + 010h]
add eax, 4
mov dword ptr [ebp + 048h], ebx
add esi, 4
add ebp, 090h
cmp eax, edi
mov dword ptr [esp + 010h], eax
jl near ptr loc_6c60f7
mov ebp, dword ptr ds:[TempBufferIndicesStored]
fstp st(0)
xor ebx, ebx
loc_6c6211:
cmp esi, edi
jge short loc_6c6280
fld dword ptr ds:[fOne]
lea ecx, [esi + esi*8]
fdiv dword ptr [esp + 040h]
lea edx, [ecx*4 + unk_c4d970]
mov dword ptr [esp + 010h], edx
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_6c6230:
fld dword ptr [esp + esi*4 + 01A4h]
fmul dword ptr [esp + esi*4 + 02ECh]
fmul st(0), st(1)
fld dword ptr ds:[unk_858a48]
fmul st(0), st(1)
call near ptr __ftol2
fmul dword ptr ds:[sniperZoomValue]
movzx eax, al
mov ebx, eax
shl ebx, 8
or ebx, eax
shl ebx, 8
call near ptr __ftol2
movzx eax, al
or ebx, eax
mov eax, dword ptr [esp + 010h]
mov dword ptr [eax], ebx
inc esi
add eax, 024h
cmp esi, edi
mov dword ptr [esp + 010h], eax
jl short loc_6c6230
fstp st(0)
xor ebx, ebx
loc_6c6280:
cmp ebp, ebx
pop ebp
jle short loc_6c62b5
push 018h
push ebx
push edi
push offset TempVertexBuffer
call near ptr _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj
add esp, 010h
test eax, eax
je short loc_6c62b5
mov ecx, dword ptr ds:[TempBufferIndicesStored]
push ecx
push offset TempBufferRenderIndexList
push 3
call near ptr _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti
add esp, 0Ch
call near ptr _Z9RwIm3DEndv
loc_6c62b5:
fld dword ptr [esp + 0114h]
mov eax, dword ptr [esp + 0444h]
fsub dword ptr [esp + 0444h]
mov ecx, dword ptr [esp + 0448h]
mov esi, dword ptr [esp + 0460h]
mov edx, dword ptr [esp + 044Ch]
fstp dword ptr [esp + 010h]
mov dword ptr [esi], eax
fld dword ptr [esp + 0118h]
mov dword ptr [esi + 4], ecx
fsub dword ptr [esp + 0448h]
mov dword ptr [esi + 8], edx
mov dword ptr [esp + 0C4h], edx
mov edx, dword ptr [esp + 0464h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 011Ch]
mov dword ptr [esp + 0BCh], eax
fsub dword ptr [esp + 044Ch]
mov eax, dword ptr [esp + 010h]
mov dword ptr [edx], eax
mov dword ptr [esp + 0C0h], ecx
mov ecx, dword ptr [esp + 014h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 0120h]
mov eax, dword ptr [esp + 018h]
fsub dword ptr [esp + 0444h]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 0468h]
mov dword ptr [edx + 8], eax
fstp dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 01Ch]
fld dword ptr [esp + 0124h]
mov dword ptr [ecx], edx
fsub dword ptr [esp + 0448h]
pop edi
pop esi
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 0120h]
mov eax, dword ptr [esp + 018h]
fsub dword ptr [esp + 0444h]
mov dword ptr [ecx + 4], eax
mov al, byte ptr [esp + 0454h]
test al, al
fstp dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 01Ch]
mov dword ptr [ecx + 8], edx
je near ptr loc_6c6509
fld dword ptr [esp + 0444h]
fadd dword ptr ds:[unk_858c80]
fstp dword ptr [esp + 0BCh]
fld dword ptr [esp + 8]
fmul dword ptr ds:[unk_858f08]
fstp dword ptr [esp + 8]
fld dword ptr [esp + 0Ch]
fmul dword ptr ds:[unk_858f08]
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858f08]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858f08]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 8]
fmul dword ptr [esp + 8]
fld dword ptr [esp + 0Ch]
fmul dword ptr [esp + 0Ch]
faddp st(1), st(0)
fsqrt
fcomp dword ptr ds:[unk_858628]
fnstsw ax
test ah, 5
jp near ptr loc_6c6509
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 018h]
faddp st(1), st(0)
fsqrt
fcomp dword ptr ds:[unk_858628]
fnstsw ax
test ah, 5
jp near ptr loc_6c6509
mov eax, dword ptr ds:[unk_b6f03c]
cmp eax, ebx
je short loc_6c6445
add eax, 030h
jmp short loc_6c644a
loc_6c6445:
mov eax, offset unk_b6f02c
loc_6c644a:
fld dword ptr [esp + 043Ch]
fsub dword ptr [eax]
fld dword ptr [esp + 0440h]
fsub dword ptr [eax + 4]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcom dword ptr ds:[unk_858fe8]
fnstsw ax
test ah, 041h
je near ptr loc_6c6507
fmul dword ptr ds:[unk_858cec]
fsubr dword ptr ds:[fOne]
fmul dword ptr [esp + 044Ch]
fmul dword ptr ds:[unk_858b8c]
fld dword ptr ds:[unk_858a48]
fmul st(0), st(1)
call near ptr __ftol2
fld dword ptr ds:[sniperZoomValue]
push 0
fmul st(0), st(1)
push 0
push 03F800000h
push 1
mov bl, al
push 041700000h
call near ptr __ftol2
fmul dword ptr ds:[unk_858bf4]
push eax
push ebx
push ebx
call near ptr __ftol2
mov ecx, dword ptr [esp + 034h]
mov edx, dword ptr [esp + 02Ch]
push eax
mov eax, dword ptr [esp + 03Ch]
push eax
mov eax, dword ptr [esp + 030h]
push ecx
push edx
mov edx, dword ptr ds:[gpShadowExplosionTex]
push eax
lea ecx, [esp + 0E8h]
push ecx
push edx
push 2
call near ptr _ZN8CShadows23StoreShadowToBeRenderedEhP9RwTextureP7CVectorffffshhhfbfP15CRealTimeShadowb
add esp, 040h
pop ebx
add esp, 0424h
ret
loc_6c6507:
fstp st(0)
loc_6c6509:
pop ebx
add esp, 0424h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
