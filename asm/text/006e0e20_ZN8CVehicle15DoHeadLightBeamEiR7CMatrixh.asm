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
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj:near
extern _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti:near
extern _Z9RwIm3DEndv:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN7CVector15NormaliseAndMagEv:near
extern _ZN7CVector9NormaliseEv:near
extern _ZmlRK7CMatrixRK7CVector:near
extern __ftol2:near
extern fOne:byte
extern fZero:byte
extern g_blendDistInv_:byte
extern unk_858b1c:byte
extern unk_858b3c:byte
extern unk_858b8c:byte
extern unk_858cc4:byte
extern unk_858fcc:byte
extern unk_85950c:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_c4b95a:byte
extern unk_c4b95c:byte
extern unk_c4b95e:byte
extern unk_c4b960:byte
extern unk_c4b962:byte
extern unk_c4b964:byte
extern unk_c4b966:byte
extern unk_c4b968:byte
extern unk_c4b96a:byte
extern unk_c4b96c:byte
extern unk_c4b96e:byte
extern unk_c4d95c:byte
extern unk_c4d960:byte
extern unk_c4d970:byte
extern unk_c4d97c:byte
extern unk_c4d980:byte
extern unk_c4d984:byte
extern unk_c4d994:byte
extern unk_c4d9a0:byte
extern unk_c4d9a4:byte
extern unk_c4d9a8:byte
extern unk_c4d9b8:byte
extern unk_c4d9c4:byte
extern unk_c4d9c8:byte
extern unk_c4d9cc:byte
extern unk_c4d9dc:byte
extern unk_c4d9e8:byte
extern unk_c4d9ec:byte
extern unk_c4d9f0:byte
extern unk_c4da00:byte
public _ZN8CVehicle15DoHeadLightBeamEiR7CMatrixh
public loc_6e0e94
public loc_6e0efa
public loc_6e0f08
public loc_6e0f0d
public loc_6e100a
public loc_6e13d5
public loc_6e142f
.text segment byte public use32 'CODE'
_ZN8CVehicle15DoHeadLightBeamEiR7CMatrixh:
sub esp, 094h
push edi
mov edi, ecx
movsx eax, word ptr [edi + 022h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov ecx, dword ptr [ecx + 05Ch]
mov eax, dword ptr [esp + 09Ch]
cmp eax, 1
lea edx, [eax + eax*2]
lea edx, [ecx + edx*8]
mov ecx, dword ptr [edx]
mov dword ptr [esp + 054h], ecx
mov ecx, dword ptr [edx + 4]
mov dword ptr [esp + 058h], ecx
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 05Ch], edx
jne short loc_6e0e94
fld dword ptr [esp + 054h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_6e0e94
fld dword ptr [esp + 058h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_6e0e94
fld dword ptr [esp + 05Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_6e142f
loc_6e0e94:
push esi
mov esi, dword ptr [esp + 0A4h]
lea eax, [esp + 058h]
push eax
lea ecx, [esp + 0Ch]
push esi
push ecx
call near ptr _ZmlRK7CMatrixRK7CVector
mov al, byte ptr [esp + 0B4h]
add esp, 0Ch
test al, al
jne short loc_6e0efa
fld dword ptr [esp + 058h]
db 0DCh,0C0h ; fadd st(0), st(0)
fld st(0)
fmul dword ptr [esi]
fld st(1)
fmul dword ptr [esi + 4]
fstp dword ptr [esp + 018h]
fxch st(1)
fmul dword ptr [esi + 8]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 8]
fsub st(0), st(1)
fstp dword ptr [esp + 8]
fstp st(0)
fld dword ptr [esp + 0Ch]
fsub dword ptr [esp + 018h]
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 01Ch]
fstp dword ptr [esp + 010h]
loc_6e0efa:
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_6e0f08
add eax, 030h
jmp short loc_6e0f0d
loc_6e0f08:
mov eax, offset unk_b6f02c
loc_6e0f0d:
fld dword ptr [eax + 8]
push ebx
fsub dword ptr [esp + 014h]
lea ecx, [esp + 050h]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 010h]
fld dword ptr [eax]
fsub dword ptr [esp + 0Ch]
fstp dword ptr [esp + 050h]
fstp dword ptr [esp + 054h]
fstp dword ptr [esp + 058h]
call near ptr _ZN7CVector15NormaliseAndMagEv
mov edx, dword ptr ds:[_RwEngineInstance]
fstp st(0)
fld dword ptr [esp + 058h]
push 0
fmul dword ptr [esi + 018h]
push 8
fld dword ptr [esp + 05Ch]
fmul dword ptr [esi + 014h]
faddp st(1), st(0)
fld dword ptr [esp + 058h]
fmul dword ptr [esi + 010h]
faddp st(1), st(0)
fstp dword ptr [esp + 02Ch]
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 1
push 6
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
push 2
push 0Bh
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 2
push 7
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 0
push 1
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 1
push 014h
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
add esp, 040h
push 5
push 01Dh
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 0
push 01Eh
call dword ptr [edx + 020h]
fld dword ptr [esp + 034h]
fabs
add esp, 010h
fsubr dword ptr ds:[fOne]
fmul dword ptr ds:[unk_85950c]
call near ptr __ftol2
fld dword ptr ds:[unk_858fcc]
cmp word ptr [edi + 022h], 0212h
mov bl, al
jne short loc_6e100a
fstp st(0)
fld dword ptr ds:[unk_858b8c]
loc_6e100a:
fld st(0)
lea ecx, [esp + 040h]
fmul dword ptr [esi + 020h]
fstp dword ptr [esp + 018h]
fld st(0)
fmul dword ptr [esi + 024h]
fstp dword ptr [esp + 01Ch]
fmul dword ptr [esi + 028h]
fld dword ptr [esi + 010h]
fsub dword ptr [esp + 018h]
fstp dword ptr [esp + 040h]
fld dword ptr [esi + 014h]
fsub dword ptr [esp + 01Ch]
fstp dword ptr [esp + 044h]
fld dword ptr [esi + 018h]
fsub st(0), st(1)
fstp dword ptr [esp + 048h]
fstp st(0)
call near ptr _ZN7CVector9NormaliseEv
lea eax, [esp + 050h]
push eax
lea ecx, [esp + 044h]
push ecx
lea edx, [esp + 070h]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 068h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esi + 010h]
fmul dword ptr ds:[unk_858b1c]
fld dword ptr [esi + 014h]
fmul dword ptr ds:[unk_858b1c]
fld dword ptr [esi + 018h]
fmul dword ptr ds:[unk_858b1c]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 0Ch]
fsub st(0), st(2)
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 010h]
fsub st(0), st(1)
fstp dword ptr [esp + 010h]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 014h]
fsub dword ptr [esp + 020h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 068h]
fmul dword ptr ds:[g_blendDistInv_]
fst dword ptr [esp + 018h]
fld dword ptr [esp + 06Ch]
fmul dword ptr ds:[g_blendDistInv_]
fld st(0)
fld dword ptr [esp + 070h]
fmul dword ptr ds:[g_blendDistInv_]
fst dword ptr [esp + 024h]
fld dword ptr [esp + 0Ch]
mov eax, dword ptr [esp + 024h]
fsub dword ptr [esp + 018h]
mov dword ptr [esp + 030h], eax
fstp dword ptr [esp + 078h]
fld dword ptr [esp + 010h]
fsub st(0), st(2)
fstp dword ptr [esp + 07Ch]
fld dword ptr [esp + 014h]
fsub st(0), st(1)
fstp dword ptr [esp + 080h]
fstp st(0)
fstp st(0)
fxch st(1)
fstp dword ptr [esp + 028h]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 0Ch]
fld dword ptr [esp + 02Ch]
fadd dword ptr [esp + 010h]
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 09Ch]
fld dword ptr [esp + 068h]
fmul dword ptr ds:[unk_858b8c]
fst dword ptr [esp + 028h]
fld dword ptr [esp + 06Ch]
fmul dword ptr ds:[unk_858b8c]
fld st(0)
fld dword ptr [esp + 070h]
fmul dword ptr ds:[unk_858b8c]
fst dword ptr [esp + 074h]
fld dword ptr [esp + 040h]
fmul dword ptr ds:[unk_858b3c]
fst dword ptr [esp + 084h]
fld dword ptr [esp + 044h]
fmul dword ptr ds:[unk_858b3c]
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 048h]
mov ecx, dword ptr [esp + 04Ch]
fmul dword ptr ds:[unk_858b3c]
mov dword ptr [esp + 01Ch], ecx
fstp dword ptr [esp + 024h]
mov edx, dword ptr [esp + 024h]
fadd dword ptr [esp + 0Ch]
mov dword ptr [esp + 020h], edx
mov eax, edx
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 01Ch]
fadd dword ptr [esp + 010h]
fld dword ptr [esp + 020h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 034h]
fsub dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
fsub st(0), st(2)
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 03Ch]
mov dword ptr [esp + 03Ch], eax
fsub st(0), st(1)
fstp dword ptr [esp + 030h]
fstp st(0)
fstp st(0)
fxch st(1)
fstp dword ptr [esp + 088h]
fld dword ptr [esp + 074h]
fld dword ptr [esp + 084h]
fld dword ptr [esp + 04Ch]
fxch st(1)
fadd dword ptr [esp + 0Ch]
fstp dword ptr [esp + 018h]
fadd dword ptr [esp + 010h]
fld dword ptr [esp + 03Ch]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 018h]
fadd dword ptr [esp + 088h]
fstp dword ptr [esp + 034h]
fadd st(0), st(2)
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 020h]
fadd st(0), st(1)
fstp dword ptr [esp + 03Ch]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 040h]
fmul dword ptr ds:[unk_858cc4]
fld dword ptr [esp + 044h]
mov edx, dword ptr [esp + 07Ch]
fmul dword ptr ds:[unk_858cc4]
mov dword ptr ds:[unk_c4d95c], edx
fld dword ptr [esp + 048h]
mov edx, dword ptr [esp + 09Ch]
fmul dword ptr ds:[unk_858cc4]
mov dword ptr ds:[unk_c4d984], edx
mov edx, dword ptr [esp + 028h]
mov dword ptr ds:[unk_c4d9a0], edx
mov edx, dword ptr [esp + 02Ch]
fstp dword ptr [esp + 090h]
fxch st(1)
mov eax, 4
fadd dword ptr [esp + 0Ch]
mov word ptr ds:[unk_c4b95c], ax
mov word ptr ds:[unk_c4b962], ax
mov word ptr ds:[unk_c4b968], ax
fstp dword ptr [esp + 018h]
mov word ptr ds:[unk_c4b96e], ax
mov eax, dword ptr [esp + 080h]
fadd dword ptr [esp + 010h]
mov dword ptr ds:[unk_c4d9a4], edx
mov edx, dword ptr [esp + 030h]
mov ecx, 1
mov word ptr ds:[unk_c4b95a], cx
mov word ptr ds:[unk_c4b95e], cx
mov ecx, dword ptr [esp + 078h]
mov dword ptr ds:[unk_c4d960], eax
mov dword ptr ds:[unk_c4d9a8], edx
mov edx, dword ptr [esp + 034h]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 090h]
mov dword ptr ds:[TempVertexBuffer], ecx
fadd dword ptr [esp + 014h]
movzx eax, bl
mov dword ptr ds:[unk_c4d9c4], edx
mov edx, dword ptr [esp + 038h]
mov ecx, 0FFFFFFh
xor edi, edi
shl eax, 018h
or eax, ecx
push 018h
mov dword ptr ds:[unk_c4d9b8], ecx
mov dword ptr ds:[unk_c4d9c8], edx
mov edx, dword ptr [esp + 040h]
mov dword ptr ds:[unk_c4d9dc], ecx
mov ecx, dword ptr [esp + 01Ch]
push edi
fstp dword ptr [esp + 028h]
mov dword ptr ds:[unk_c4d9cc], edx
mov edx, dword ptr [esp + 024h]
fxch st(1)
fstp dword ptr ds:[unk_c4d97c]
mov dword ptr ds:[unk_c4d9e8], ecx
mov ecx, dword ptr [esp + 028h]
mov esi, 3
fstp dword ptr ds:[unk_c4d980]
push 5
push offset TempVertexBuffer
mov word ptr ds:[TempBufferRenderIndexList], di
mov word ptr ds:[unk_c4b960], si
mov word ptr ds:[unk_c4b964], 2
mov word ptr ds:[unk_c4b966], si
mov word ptr ds:[unk_c4b96a], di
mov word ptr ds:[unk_c4b96c], 2
mov dword ptr ds:[TempBufferIndicesStored], 0Ch
mov dword ptr ds:[unk_c4d970], eax
mov dword ptr ds:[unk_c4d994], eax
mov dword ptr ds:[unk_c4d9ec], edx
mov dword ptr ds:[unk_c4d9f0], ecx
mov dword ptr ds:[unk_c4da00], eax
mov dword ptr ds:[TempBufferVerticesStored], 5
call near ptr _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj
add esp, 010h
pop ebx
test eax, eax
je short loc_6e13d5
mov edx, dword ptr ds:[TempBufferIndicesStored]
push edx
push offset TempBufferRenderIndexList
push esi
call near ptr _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti
add esp, 0Ch
call near ptr _Z9RwIm3DEndv
loc_6e13d5:
mov eax, dword ptr ds:[_RwEngineInstance]
push edi
push 1
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 1
push 8
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 1
push 6
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 5
push 0Ah
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 6
push 0Bh
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push edi
push 0Ch
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 2
push 014h
call dword ptr [eax + 020h]
add esp, 038h
pop esi
loc_6e142f:
pop edi
add esp, 094h
ret 0Ch
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
