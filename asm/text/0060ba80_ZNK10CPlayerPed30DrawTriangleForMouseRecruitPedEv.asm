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
extern _ZN7CVector9NormaliseEv:near
extern __ftol2:near
extern fOne:byte
extern fZero:byte
extern sniperZoomValue:byte
extern unk_85862c:byte
extern unk_858b38:byte
extern unk_85a5c8:byte
extern unk_86d1dc:byte
extern unk_b6f02c:byte
extern unk_b6f038:byte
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
extern unk_c4d9a0:byte
extern unk_c4d9a4:byte
extern unk_c4d9a8:byte
extern unk_c4d9b8:byte
public _ZNK10CPlayerPed30DrawTriangleForMouseRecruitPedEv
public loc_60bb1a
public loc_60bb27
public loc_60bb72
public loc_60bb7c
public loc_60bb8b
public loc_60bb97
public loc_60bb9a
public loc_60bbdd
public loc_60bbfa
public loc_60bc30
public loc_60bc48
public loc_60bc8b
public loc_60bc8e
public loc_60bd7d
public loc_60bd86
public loc_60bd89
public loc_60be41
public loc_60be4d
public loc_60bea8
public loc_60bead
public loc_60bf20
public loc_60bf25
public loc_60c058
public loc_60c0b4
.text segment byte public use32 'CODE'
_ZNK10CPlayerPed30DrawTriangleForMouseRecruitPedEv:
sub esp, 058h
push edi
mov edi, ecx
mov eax, dword ptr [edi + 079Ch]
test eax, eax
je near ptr loc_60c0b4
mov eax, dword ptr ds:[_RwEngineInstance]
push ebx
push esi
push 0
push 8
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 1
push 6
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
push 1
push 0Ch
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 0
push 1
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 8
push 01Dh
call dword ptr [eax + 020h]
mov esi, dword ptr [edi + 079Ch]
fld dword ptr [esi + 0540h]
add esp, 038h
fdiv dword ptr [esi + 0544h]
fcom dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_60bb1a
fstp st(0)
fld dword ptr ds:[fOne]
jmp short loc_60bb27
loc_60bb1a:
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_60bb72
loc_60bb27:
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fld st(1)
fmul dword ptr ds:[fZero]
fld st(1)
fmul dword ptr ds:[sniperZoomValue]
fadd st(0), st(1)
call near ptr __ftol2
fxch st(1)
fmul dword ptr ds:[fZero]
mov byte ptr [esp + 0Eh], al
fxch st(2)
fmul dword ptr ds:[sniperZoomValue]
fadd st(0), st(2)
call near ptr __ftol2
fxch st(1)
fadd st(0), st(1)
mov byte ptr [esp + 0Fh], al
call near ptr __ftol2
mov bl, al
jmp short loc_60bb7c
loc_60bb72:
xor bl, bl
mov byte ptr [esp + 0Fh], bl
mov byte ptr [esp + 0Eh], bl
loc_60bb7c:
mov eax, dword ptr [edi + 014h]
fstp st(0)
test eax, eax
lea ecx, [eax + 030h]
jne short loc_60bb8b
lea ecx, [edi + 4]
loc_60bb8b:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_60bb97
add eax, 030h
jmp short loc_60bb9a
loc_60bb97:
lea eax, [esi + 4]
loc_60bb9a:
fld dword ptr [eax]
fsub dword ptr [ecx]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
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
fsub dword ptr ds:[unk_85862c]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_60bbdd
fstp st(0)
fld dword ptr ds:[fZero]
loc_60bbdd:
fmul dword ptr ds:[unk_858b38]
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_60bbfa
fstp st(0)
fld dword ptr ds:[fOne]
loc_60bbfa:
fmul dword ptr ds:[unk_86d1dc]
mov ecx, dword ptr ds:[unk_b6f03c]
test ecx, ecx
fadd dword ptr ds:[unk_85a5c8]
je short loc_60bc30
mov edx, ecx
mov eax, dword ptr [edx]
mov dword ptr [esp + 01Ch], eax
fld dword ptr [esp + 01Ch]
mov eax, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 020h], eax
fld dword ptr [esp + 020h]
mov dword ptr [esp + 024h], edx
jmp short loc_60bc48
loc_60bc30:
fld dword ptr ds:[unk_b6f038]
mov dword ptr [esp + 024h], 0
fcos
fld dword ptr ds:[unk_b6f038]
fsin
loc_60bc48:
mov eax, dword ptr [esi + 0598h]
fxch st(1)
fmul st(0), st(2)
cmp eax, 7
mov eax, dword ptr [esi + 014h]
fstp dword ptr [esp + 01Ch]
fmul st(0), st(1)
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 024h]
fmul st(0), st(1)
fstp dword ptr [esp + 024h]
fld dword ptr ds:[fZero]
fmul st(0), st(1)
fst dword ptr [esp + 04Ch]
fstp dword ptr [esp + 050h]
jne near ptr loc_60bd7d
test eax, eax
je short loc_60bc8b
add eax, 030h
jmp short loc_60bc8e
loc_60bc8b:
lea eax, [esi + 4]
loc_60bc8e:
fld dword ptr [eax + 4]
mov edx, dword ptr [eax]
fstp dword ptr [esp + 044h]
fld dword ptr [eax + 8]
mov dword ptr [esp + 040h], edx
fadd dword ptr ds:[fOne]
mov eax, edx
mov edx, dword ptr [esp + 044h]
mov dword ptr [esp + 034h], eax
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 040h]
mov eax, dword ptr [esp + 048h]
fsub dword ptr [esp + 01Ch]
mov dword ptr [esp + 038h], edx
mov dword ptr [esp + 03Ch], eax
fstp dword ptr [esp + 058h]
mov edx, dword ptr [esp + 058h]
fld dword ptr [esp + 044h]
mov dword ptr [esp + 010h], edx
fsub dword ptr [esp + 020h]
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 048h]
mov eax, dword ptr [esp + 05Ch]
fsub dword ptr [esp + 024h]
mov dword ptr [esp + 014h], eax
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 058h]
mov edx, dword ptr [esp + 060h]
fadd dword ptr [esp + 04Ch]
mov dword ptr [esp + 018h], edx
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 018h]
fadd st(0), st(1)
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 040h]
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 058h]
mov eax, dword ptr [esp + 058h]
fld dword ptr [esp + 044h]
mov dword ptr [esp + 01Ch], eax
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 048h]
mov edx, dword ptr [esp + 05Ch]
fadd dword ptr [esp + 024h]
mov dword ptr [esp + 020h], edx
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 058h]
mov eax, dword ptr [esp + 060h]
fadd dword ptr [esp + 04Ch]
mov dword ptr [esp + 024h], eax
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
jmp near ptr loc_60be41
loc_60bd7d:
test eax, eax
je short loc_60bd86
add eax, 030h
jmp short loc_60bd89
loc_60bd86:
lea eax, [esi + 4]
loc_60bd89:
fld dword ptr [eax]
fld dword ptr [eax + 4]
fld dword ptr [eax + 8]
fadd dword ptr ds:[fOne]
fstp dword ptr [esp + 048h]
fld st(1)
fadd dword ptr [esp + 04Ch]
fstp dword ptr [esp + 058h]
mov edx, dword ptr [esp + 058h]
fld dword ptr [esp + 050h]
mov dword ptr [esp + 034h], edx
fadd st(0), st(1)
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 048h]
mov eax, dword ptr [esp + 05Ch]
fadd st(0), st(3)
mov dword ptr [esp + 038h], eax
fstp dword ptr [esp + 060h]
mov edx, dword ptr [esp + 060h]
fld st(1)
fadd dword ptr [esp + 01Ch]
mov dword ptr [esp + 03Ch], edx
fstp dword ptr [esp + 058h]
mov eax, dword ptr [esp + 058h]
fld dword ptr [esp + 020h]
mov dword ptr [esp + 010h], eax
fadd st(0), st(1)
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 048h]
mov edx, dword ptr [esp + 05Ch]
fadd dword ptr [esp + 024h]
mov dword ptr [esp + 014h], edx
fstp dword ptr [esp + 060h]
mov eax, dword ptr [esp + 060h]
fxch st(1)
fsub dword ptr [esp + 01Ch]
mov dword ptr [esp + 018h], eax
fstp dword ptr [esp + 058h]
mov edx, dword ptr [esp + 058h]
mov dword ptr [esp + 01Ch], edx
fsub dword ptr [esp + 020h]
fstp dword ptr [esp + 05Ch]
mov eax, dword ptr [esp + 05Ch]
fstp st(0)
mov dword ptr [esp + 020h], eax
fld dword ptr [esp + 048h]
fsub dword ptr [esp + 024h]
fstp dword ptr [esp + 060h]
mov edx, dword ptr [esp + 060h]
mov dword ptr [esp + 024h], edx
loc_60be41:
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_60be4d
mov eax, offset unk_b6f02c
loc_60be4d:
fld dword ptr [eax + 8]
lea ecx, [esp + 028h]
fsub dword ptr [esp + 03Ch]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 038h]
fld dword ptr [eax]
fsub dword ptr [esp + 034h]
fstp dword ptr [esp + 028h]
fstp dword ptr [esp + 02Ch]
fstp dword ptr [esp + 030h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 028h]
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 02Ch]
fadd dword ptr [esp + 038h]
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 03Ch]
je short loc_60bea8
add eax, 030h
jmp short loc_60bead
loc_60bea8:
mov eax, offset unk_b6f02c
loc_60bead:
fld dword ptr [eax]
fsub dword ptr [esp + 010h]
fstp dword ptr [esp + 058h]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 014h]
fstp dword ptr [esp + 05Ch]
fld dword ptr [eax + 8]
mov ecx, dword ptr [esp + 05Ch]
fsub dword ptr [esp + 018h]
mov eax, dword ptr [esp + 058h]
mov dword ptr [esp + 02Ch], ecx
lea ecx, [esp + 028h]
fstp dword ptr [esp + 060h]
mov edx, dword ptr [esp + 060h]
mov dword ptr [esp + 028h], eax
mov dword ptr [esp + 030h], edx
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 010h]
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 02Ch]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
je short loc_60bf20
add eax, 030h
jmp short loc_60bf25
loc_60bf20:
mov eax, offset unk_b6f02c
loc_60bf25:
fld dword ptr [eax]
fsub dword ptr [esp + 01Ch]
fstp dword ptr [esp + 058h]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 020h]
fstp dword ptr [esp + 05Ch]
fld dword ptr [eax + 8]
mov ecx, dword ptr [esp + 05Ch]
fsub dword ptr [esp + 024h]
mov eax, dword ptr [esp + 058h]
mov dword ptr [esp + 02Ch], ecx
lea ecx, [esp + 028h]
fstp dword ptr [esp + 060h]
mov edx, dword ptr [esp + 060h]
mov dword ptr [esp + 028h], eax
mov dword ptr [esp + 030h], edx
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 028h]
mov eax, dword ptr [esp + 034h]
fadd dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 038h]
fld dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 03Ch]
fadd dword ptr [esp + 020h]
fld dword ptr [esp + 030h]
mov dword ptr ds:[TempVertexBuffer], eax
movzx eax, byte ptr [esp + 0Eh]
fadd dword ptr [esp + 024h]
mov esi, eax
or esi, 0FFFFFF00h
mov dword ptr ds:[unk_c4d95c], ecx
fstp dword ptr [esp + 024h]
movzx ecx, byte ptr [esp + 0Fh]
fxch st(1)
fstp dword ptr ds:[unk_c4d9a0]
shl esi, 8
fstp dword ptr ds:[unk_c4d9a4]
or esi, ecx
mov dword ptr ds:[unk_c4d960], edx
movzx edx, bl
shl esi, 8
or esi, edx
mov dword ptr ds:[unk_c4d970], esi
mov esi, dword ptr [esp + 010h]
shl eax, 8
or eax, ecx
mov ecx, dword ptr [esp + 024h]
push 018h
mov dword ptr ds:[unk_c4d97c], esi
mov esi, dword ptr [esp + 018h]
push 0
shl eax, 8
mov dword ptr ds:[unk_c4d980], esi
mov esi, dword ptr [esp + 020h]
or eax, edx
push 3
push offset TempVertexBuffer
mov dword ptr ds:[unk_c4d984], esi
mov dword ptr ds:[unk_c4d994], eax
mov dword ptr ds:[unk_c4d9a8], ecx
mov dword ptr ds:[unk_c4d9b8], eax
mov word ptr ds:[TempBufferRenderIndexList], 0
mov word ptr ds:[unk_c4b95a], 1
mov word ptr ds:[unk_c4b95c], 2
call near ptr _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj
add esp, 010h
test eax, eax
pop esi
pop ebx
je short loc_60c058
push 3
push offset TempBufferRenderIndexList
push 3
call near ptr _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti
add esp, 0Ch
call near ptr _Z9RwIm3DEndv
loc_60c058:
mov edx, dword ptr ds:[_RwEngineInstance]
push 0
push 1
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 1
push 8
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 1
push 6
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
push 0
push 0Ch
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 5
push 01Dh
call dword ptr [edx + 020h]
add esp, 038h
loc_60c0b4:
pop edi
add esp, 058h
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
