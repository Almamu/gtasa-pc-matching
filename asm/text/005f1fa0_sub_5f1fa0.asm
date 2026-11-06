.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN17InteriorManager_c14GetBoundingBoxEP7CEntityP7CVecto:near
extern _ZN7CVector12FromMultiplyERK7CMatrixRKS_:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern fOne:byte
extern fZero:byte
extern g_interiorMan:byte
extern unk_858b8c:byte
extern unk_86c6a8:byte
extern unk_8d22b0:byte
public sub_5f1fa0
public loc_5f1fe0
public loc_5f1ffa
public loc_5f2001
public loc_5f201b
public loc_5f2048
public loc_5f204a
public loc_5f207b
public loc_5f20e0
public loc_5f212a
public loc_5f214f
public loc_5f216b
public loc_5f2185
public loc_5f219f
public loc_5f21b9
public loc_5f21d3
public loc_5f21ed
public loc_5f21f1
public loc_5f2201
public loc_5f2210
public loc_5f22e5
public loc_5f230a
public loc_5f2329
public loc_5f2346
public loc_5f2363
public loc_5f237f
public loc_5f239c
public loc_5f23b9
public loc_5f23bd
public loc_5f23cc
public loc_5f23d3
public loc_5f2656
public loc_5f2688
public loc_5f268a
public loc_5f27cb
public loc_5f28ec
public loc_5f290b
public loc_5f2922
public loc_5f2941
public loc_5f2958
.text segment byte public use32 'CODE'
sub_5f1fa0:
sub esp, 084h
push ebx
mov ebx, dword ptr [esp + 090h]
mov al, byte ptr [ebx + 036h]
and al, 7
cmp al, 1
push ebp
jne short loc_5f1ffa
test dword ptr [ebx + 01Ch], 0400000h
je short loc_5f1ffa
mov ebp, dword ptr [esp + 098h]
push ebp
push ebx
mov ecx, offset g_interiorMan
call near ptr _ZN17InteriorManager_c14GetBoundingBoxEP7CEntityP7CVecto
test al, al
je short loc_5f2001
lea eax, [ebp + 8]
mov ecx, 4
loc_5f1fe0:
mov edx, dword ptr [esp + 090h]
mov dword ptr [eax], edx
add eax, 0Ch
dec ecx
jne short loc_5f1fe0
pop ebp
mov al, 1
pop ebx
add esp, 084h
ret
loc_5f1ffa:
mov ebp, dword ptr [esp + 098h]
loc_5f2001:
mov eax, dword ptr [ebx + 014h]
test eax, eax
jne short loc_5f201b
mov ecx, ebx
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [ebx + 014h]
push eax
lea ecx, [ebx + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5f201b:
movsx ecx, word ptr [ebx + 022h]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov ecx, dword ptr [edx + 014h]
push esi
mov esi, dword ptr [ecx + 02Ch]
fld dword ptr [ecx + 014h]
push edi
fsub dword ptr [ecx + 8]
mov edi, dword ptr [ebx + 014h]
fcomp dword ptr ds:[unk_86c6a8]
fnstsw ax
test ah, 041h
jne short loc_5f2048
mov al, 1
jmp short loc_5f204a
loc_5f2048:
xor al, al
loc_5f204a:
mov dl, byte ptr [ebx + 036h]
and dl, 7
cmp dl, 4
jne near ptr loc_5f2656
test esi, esi
je near ptr loc_5f2656
test al, al
je near ptr loc_5f2656
mov ax, word ptr [esi + 2]
test ax, ax
jne short loc_5f207b
cmp word ptr [esi], ax
je near ptr loc_5f2656
loc_5f207b:
fld dword ptr [esp + 098h]
xor ebp, ebp
test ax, ax
fsub dword ptr ds:[fOne]
mov dword ptr [esp + 03Ch], 07F7FFFFFh
mov dword ptr [esp + 038h], 07F7FFFFFh
fstp dword ptr [esp + 01Ch]
mov dword ptr [esp + 034h], 07F7FFFFFh
fld dword ptr [esp + 098h]
mov dword ptr [esp + 030h], 0FF7FFFFFh
fadd dword ptr ds:[fOne]
mov dword ptr [esp + 02Ch], 0FF7FFFFFh
mov dword ptr [esp + 028h], 0FF7FFFFFh
fstp dword ptr [esp + 020h]
jle near ptr loc_5f2201
xor ebx, ebx
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_5f20e0:
mov eax, dword ptr [esi + 0Ch]
add eax, ebx
push eax
push edi
lea ecx, [esp + 084h]
call near ptr _ZN7CVector12FromMultiplyERK7CMatrixRKS_
mov ecx, dword ptr [esi + 0Ch]
lea edx, [ebx + ecx*1 + 0Ch]
push edx
push edi
lea ecx, [esp + 018h]
call near ptr _ZN7CVector12FromMultiplyERK7CMatrixRKS_
fld dword ptr [esp + 084h]
fcomp dword ptr [esp + 01Ch]
fnstsw ax
test ah, 5
jp short loc_5f212a
fld dword ptr [esp + 018h]
fcomp dword ptr [esp + 01Ch]
fnstsw ax
test ah, 5
jnp near ptr loc_5f21f1
loc_5f212a:
fld dword ptr [esp + 084h]
fcomp dword ptr [esp + 020h]
fnstsw ax
test ah, 041h
jne short loc_5f214f
fld dword ptr [esp + 018h]
fcomp dword ptr [esp + 020h]
fnstsw ax
test ah, 041h
je near ptr loc_5f21f1
loc_5f214f:
mov eax, dword ptr [esi + 0Ch]
fld dword ptr [ebx + eax*1]
lea ecx, [ebx + eax*1]
fld dword ptr [esp + 034h]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_5f216b
fstp st(0)
fld dword ptr [esp + 034h]
loc_5f216b:
fstp dword ptr [esp + 034h]
fld dword ptr [ecx + 4]
fld dword ptr [esp + 038h]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_5f2185
fstp st(0)
fld dword ptr [esp + 038h]
loc_5f2185:
fstp dword ptr [esp + 038h]
fld dword ptr [ecx + 8]
fld dword ptr [esp + 03Ch]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_5f219f
fstp st(0)
fld dword ptr [esp + 03Ch]
loc_5f219f:
fstp dword ptr [esp + 03Ch]
fld dword ptr [ecx + 0Ch]
fld dword ptr [esp + 028h]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_5f21b9
fstp st(0)
fld dword ptr [esp + 028h]
loc_5f21b9:
fstp dword ptr [esp + 028h]
fld dword ptr [ecx + 010h]
fld dword ptr [esp + 02Ch]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_5f21d3
fstp st(0)
fld dword ptr [esp + 02Ch]
loc_5f21d3:
fstp dword ptr [esp + 02Ch]
fld dword ptr [ecx + 014h]
fld dword ptr [esp + 030h]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_5f21ed
fstp st(0)
fld dword ptr [esp + 030h]
loc_5f21ed:
fstp dword ptr [esp + 030h]
loc_5f21f1:
movsx ecx, word ptr [esi + 2]
inc ebp
add ebx, 01Ch
cmp ebp, ecx
jl near ptr loc_5f20e0
loc_5f2201:
xor ebp, ebp
cmp word ptr [esi], bp
jle near ptr loc_5f23cc
xor ebx, ebx
mov edi, edi
loc_5f2210:
mov edx, dword ptr [esi + 8]
lea eax, [edx + ebx*1]
mov ecx, eax
mov edx, dword ptr [ecx]
mov dword ptr [esp + 088h], edx
fld dword ptr [esp + 088h]
mov edx, dword ptr [ecx + 4]
mov dword ptr [esp + 08Ch], edx
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 090h], ecx
fsub dword ptr [eax + 0Ch]
mov edx, eax
fstp dword ptr [esp + 088h]
fld dword ptr [esp + 08Ch]
fsub dword ptr [eax + 0Ch]
fstp dword ptr [esp + 08Ch]
fld dword ptr [esp + 090h]
fsub dword ptr [eax + 0Ch]
fstp dword ptr [esp + 090h]
mov ecx, dword ptr [edx]
mov dword ptr [esp + 050h], ecx
fld dword ptr [esp + 050h]
mov ecx, dword ptr [edx + 4]
mov dword ptr [esp + 054h], ecx
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 058h], edx
fadd dword ptr [eax + 0Ch]
lea ecx, [esp + 07Ch]
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 054h]
fadd dword ptr [eax + 0Ch]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 058h]
fadd dword ptr [eax + 0Ch]
lea eax, [esp + 088h]
push eax
push edi
fstp dword ptr [esp + 060h]
call near ptr _ZN7CVector12FromMultiplyERK7CMatrixRKS_
lea ecx, [esp + 050h]
push ecx
push edi
lea ecx, [esp + 018h]
call near ptr _ZN7CVector12FromMultiplyERK7CMatrixRKS_
fld dword ptr [esp + 084h]
fcomp dword ptr [esp + 01Ch]
fnstsw ax
test ah, 5
jp short loc_5f22e5
fld dword ptr [esp + 018h]
fcomp dword ptr [esp + 01Ch]
fnstsw ax
test ah, 5
jnp near ptr loc_5f23bd
loc_5f22e5:
fld dword ptr [esp + 084h]
fcomp dword ptr [esp + 020h]
fnstsw ax
test ah, 041h
jne short loc_5f230a
fld dword ptr [esp + 018h]
fcomp dword ptr [esp + 020h]
fnstsw ax
test ah, 041h
je near ptr loc_5f23bd
loc_5f230a:
mov edx, dword ptr [esi + 8]
fld dword ptr [edx + ebx*1]
lea ecx, [edx + ebx*1]
fsub dword ptr [ecx + 0Ch]
fld dword ptr [esp + 034h]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_5f2329
fstp st(0)
fld dword ptr [esp + 034h]
loc_5f2329:
fstp dword ptr [esp + 034h]
fld dword ptr [ecx + 4]
fsub dword ptr [ecx + 0Ch]
fld dword ptr [esp + 038h]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_5f2346
fstp st(0)
fld dword ptr [esp + 038h]
loc_5f2346:
fstp dword ptr [esp + 038h]
fld dword ptr [ecx + 8]
fsub dword ptr [ecx + 0Ch]
fld dword ptr [esp + 03Ch]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_5f2363
fstp st(0)
fld dword ptr [esp + 03Ch]
loc_5f2363:
fstp dword ptr [esp + 03Ch]
fld dword ptr [ecx + 0Ch]
fadd dword ptr [ecx]
fld dword ptr [esp + 028h]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_5f237f
fstp st(0)
fld dword ptr [esp + 028h]
loc_5f237f:
fstp dword ptr [esp + 028h]
fld dword ptr [ecx + 0Ch]
fadd dword ptr [ecx + 4]
fld dword ptr [esp + 02Ch]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_5f239c
fstp st(0)
fld dword ptr [esp + 02Ch]
loc_5f239c:
fstp dword ptr [esp + 02Ch]
fld dword ptr [ecx + 0Ch]
fadd dword ptr [ecx + 8]
fld dword ptr [esp + 030h]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_5f23b9
fstp st(0)
fld dword ptr [esp + 030h]
loc_5f23b9:
fstp dword ptr [esp + 030h]
loc_5f23bd:
movsx eax, word ptr [esi]
inc ebp
add ebx, 014h
cmp ebp, eax
jl near ptr loc_5f2210
loc_5f23cc:
mov ebp, dword ptr [esp + 0A0h]
loc_5f23d3:
fld dword ptr [esp + 034h]
fsub dword ptr ds:[unk_8d22b0]
fld dword ptr [esp + 038h]
fsub dword ptr ds:[unk_8d22b0]
fld dword ptr [esp + 03Ch]
fsub dword ptr ds:[unk_8d22b0]
fstp dword ptr [esp + 03Ch]
fld dword ptr ds:[unk_8d22b0]
fadd dword ptr [esp + 028h]
fld dword ptr ds:[unk_8d22b0]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 02Ch]
fld dword ptr ds:[unk_8d22b0]
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 030h]
fld dword ptr [edi + 4]
fld dword ptr [edi]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fstp dword ptr [esp + 078h]
fstp st(0)
fstp st(0)
fld dword ptr [edi + 014h]
fld dword ptr [edi + 010h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fstp dword ptr [esp + 01Ch]
fstp st(0)
fstp st(0)
fld dword ptr [edi + 024h]
fld dword ptr [edi + 020h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fstp dword ptr [esp + 05Ch]
fstp st(0)
fstp st(0)
fld st(0)
fsub st(0), st(3)
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 02Ch]
fsub st(0), st(2)
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 03Ch]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 04Ch]
fadd st(0), st(2)
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 02Ch]
fadd st(0), st(1)
fstp st(2)
fstp st(0)
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 03Ch]
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 060h]
fxch st(1)
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 064h]
fmul dword ptr ds:[unk_858b8c]
lea ecx, [esp + 060h]
push ecx
fstp dword ptr [esp + 06Ch]
push edi
lea ecx, [esp + 074h]
call near ptr _ZN7CVector12FromMultiplyERK7CMatrixRKS_
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 078h]
db 0DCh,0C0h ; fadd st(0), st(0)
fld dword ptr [esp + 020h]
fmul dword ptr [esp + 01Ch]
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 04Ch]
fmul dword ptr [esp + 05Ch]
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 078h]
fcom dword ptr [esp + 01Ch]
fnstsw ax
test ah, 041h
jne near ptr loc_5f2688
fcomp dword ptr [esp + 078h]
fnstsw ax
test ah, 041h
jne near ptr loc_5f268a
mov edx, dword ptr [edi]
mov eax, dword ptr [edi + 4]
mov dword ptr [esp + 050h], edx
fld dword ptr [esp + 050h]
fmul dword ptr [esp + 024h]
mov dword ptr [esp + 054h], eax
mov ecx, edx
mov dword ptr [esp + 040h], ecx
fst dword ptr [esp + 010h]
mov edx, eax
fld dword ptr [esp + 054h]
mov dword ptr [esp + 044h], edx
fmul dword ptr [esp + 024h]
mov dword ptr [esp + 058h], 0
mov eax, dword ptr [esp + 058h]
mov dword ptr [esp + 048h], eax
fld st(0)
fld dword ptr [esp + 024h]
fmul dword ptr ds:[fZero]
fst dword ptr [esp + 05Ch]
fld dword ptr [esp + 010h]
fadd dword ptr [esp + 06Ch]
fstp dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 010h]
fld dword ptr [esp + 070h]
mov dword ptr [esp + 028h], ecx
fadd st(0), st(2)
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 074h]
mov edx, dword ptr [esp + 014h]
fadd st(0), st(1)
mov dword ptr [esp + 02Ch], edx
fstp dword ptr [esp + 018h]
mov eax, dword ptr [esp + 018h]
fstp st(0)
mov dword ptr [esp + 030h], eax
fstp st(0)
fxch st(1)
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 05Ch]
fld dword ptr [esp + 06Ch]
fsub dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 010h]
fld dword ptr [esp + 070h]
mov dword ptr [esp + 034h], ecx
fsub st(0), st(2)
lea ecx, [esp + 040h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 074h]
mov edx, dword ptr [esp + 014h]
fsub st(0), st(1)
mov dword ptr [esp + 038h], edx
fstp dword ptr [esp + 018h]
mov eax, dword ptr [esp + 018h]
fstp st(0)
mov dword ptr [esp + 03Ch], eax
fstp st(0)
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 040h]
fmul dword ptr [edi + 010h]
fld dword ptr [esp + 044h]
fmul dword ptr [edi + 014h]
faddp st(1), st(0)
fmul dword ptr [esp + 020h]
fld dword ptr [esp + 040h]
fmul dword ptr [edi + 014h]
fld dword ptr [esp + 044h]
fmul dword ptr [edi + 010h]
fsubp st(1), st(0)
fmul dword ptr [esp + 020h]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 040h]
fmul dword ptr [edi + 020h]
fld dword ptr [esp + 044h]
fmul dword ptr [edi + 024h]
faddp st(1), st(0)
fmul dword ptr [esp + 04Ch]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 040h]
fmul dword ptr [edi + 024h]
fld dword ptr [esp + 044h]
fmul dword ptr [edi + 020h]
fsubp st(1), st(0)
fmul dword ptr [esp + 04Ch]
jmp near ptr loc_5f28ec
loc_5f2656:
mov edx, ecx
mov eax, dword ptr [edx]
mov dword ptr [esp + 034h], eax
mov eax, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
add ecx, 0Ch
mov dword ptr [esp + 038h], eax
mov eax, dword ptr [ecx]
mov dword ptr [esp + 03Ch], edx
mov edx, dword ptr [ecx + 4]
mov dword ptr [esp + 028h], eax
mov eax, dword ptr [ecx + 8]
mov dword ptr [esp + 02Ch], edx
mov dword ptr [esp + 030h], eax
jmp near ptr loc_5f23d3
loc_5f2688:
fstp st(0)
loc_5f268a:
fld dword ptr [esp + 01Ch]
mov dword ptr [esp + 058h], 0
fcomp dword ptr [esp + 078h]
fnstsw ax
test ah, 041h
jne near ptr loc_5f27cb
mov ecx, dword ptr [edi + 010h]
mov edx, dword ptr [edi + 014h]
mov dword ptr [esp + 050h], ecx
fld dword ptr [esp + 050h]
fmul dword ptr [esp + 020h]
mov dword ptr [esp + 054h], edx
mov eax, ecx
mov dword ptr [esp + 040h], eax
fst dword ptr [esp + 010h]
mov ecx, edx
fld dword ptr [esp + 054h]
mov edx, dword ptr [esp + 058h]
fmul dword ptr [esp + 020h]
mov dword ptr [esp + 044h], ecx
mov dword ptr [esp + 048h], edx
fld st(0)
fld dword ptr [esp + 020h]
fmul dword ptr ds:[fZero]
fst dword ptr [esp + 05Ch]
fld dword ptr [esp + 010h]
fadd dword ptr [esp + 06Ch]
fstp dword ptr [esp + 010h]
mov eax, dword ptr [esp + 010h]
fxch st(1)
mov dword ptr [esp + 028h], eax
fadd dword ptr [esp + 070h]
fstp dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 014h]
fadd dword ptr [esp + 074h]
mov dword ptr [esp + 02Ch], ecx
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
fxch st(1)
fstp dword ptr [esp + 010h]
mov dword ptr [esp + 030h], edx
fld dword ptr [esp + 05Ch]
fld dword ptr [esp + 06Ch]
fsub dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
mov eax, dword ptr [esp + 010h]
fld dword ptr [esp + 070h]
mov dword ptr [esp + 034h], eax
fsub st(0), st(2)
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 074h]
mov ecx, dword ptr [esp + 014h]
fsub st(0), st(1)
mov dword ptr [esp + 038h], ecx
lea ecx, [esp + 040h]
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
fstp st(0)
mov dword ptr [esp + 03Ch], edx
fstp st(0)
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 044h]
fmul dword ptr [edi + 4]
fld dword ptr [esp + 040h]
fmul dword ptr [edi]
faddp st(1), st(0)
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 040h]
fmul dword ptr [edi + 4]
fld dword ptr [esp + 044h]
fmul dword ptr [edi]
fsubp st(1), st(0)
fmul dword ptr [esp + 024h]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 040h]
fmul dword ptr [edi + 020h]
fld dword ptr [esp + 044h]
fmul dword ptr [edi + 024h]
faddp st(1), st(0)
fmul dword ptr [esp + 04Ch]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 040h]
fmul dword ptr [edi + 024h]
fld dword ptr [esp + 044h]
fmul dword ptr [edi + 020h]
fsubp st(1), st(0)
fmul dword ptr [esp + 04Ch]
jmp near ptr loc_5f28ec
loc_5f27cb:
mov eax, dword ptr [edi + 020h]
mov ecx, dword ptr [edi + 024h]
mov dword ptr [esp + 050h], eax
fld dword ptr [esp + 050h]
fmul dword ptr [esp + 04Ch]
mov dword ptr [esp + 054h], ecx
mov edx, eax
mov dword ptr [esp + 040h], edx
fst dword ptr [esp + 010h]
mov eax, ecx
fld dword ptr [esp + 054h]
mov ecx, dword ptr [esp + 058h]
fmul dword ptr [esp + 04Ch]
mov dword ptr [esp + 044h], eax
mov dword ptr [esp + 048h], ecx
fld st(0)
fld dword ptr [esp + 04Ch]
fmul dword ptr ds:[fZero]
fst dword ptr [esp + 05Ch]
fld dword ptr [esp + 010h]
fadd dword ptr [esp + 06Ch]
fstp dword ptr [esp + 010h]
mov edx, dword ptr [esp + 010h]
fxch st(1)
mov dword ptr [esp + 028h], edx
fadd dword ptr [esp + 070h]
fstp dword ptr [esp + 014h]
mov eax, dword ptr [esp + 014h]
fadd dword ptr [esp + 074h]
mov dword ptr [esp + 02Ch], eax
fstp dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 018h]
fxch st(1)
fstp dword ptr [esp + 010h]
mov dword ptr [esp + 030h], ecx
fld dword ptr [esp + 05Ch]
fld dword ptr [esp + 06Ch]
fsub dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
mov edx, dword ptr [esp + 010h]
fld dword ptr [esp + 070h]
mov dword ptr [esp + 034h], edx
fsub st(0), st(2)
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 074h]
mov eax, dword ptr [esp + 014h]
fsub st(0), st(1)
mov dword ptr [esp + 038h], eax
fstp dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 018h]
mov dword ptr [esp + 03Ch], ecx
fstp st(0)
lea ecx, [esp + 040h]
fstp st(0)
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 044h]
fmul dword ptr [edi + 4]
fld dword ptr [esp + 040h]
fmul dword ptr [edi]
faddp st(1), st(0)
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 040h]
fmul dword ptr [edi + 4]
fld dword ptr [esp + 044h]
fmul dword ptr [edi]
fsubp st(1), st(0)
fmul dword ptr [esp + 024h]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 040h]
fmul dword ptr [edi + 010h]
fld dword ptr [esp + 044h]
fmul dword ptr [edi + 014h]
faddp st(1), st(0)
fmul dword ptr [esp + 020h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 040h]
fmul dword ptr [edi + 014h]
fld dword ptr [esp + 044h]
fmul dword ptr [edi + 010h]
fsubp st(1), st(0)
fmul dword ptr [esp + 020h]
loc_5f28ec:
fstp dword ptr [esp + 020h]
pop edi
fld dword ptr [esp + 03Ch]
pop esi
fchs
fstp dword ptr [esp + 05Ch]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_5f290b
fchs
loc_5f290b:
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 01Ch]
fnstsw ax
test ah, 5
jp short loc_5f2922
fchs
loc_5f2922:
fadd st(0), st(1)
fstp dword ptr [esp + 01Ch]
fstp st(0)
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 014h]
fnstsw ax
test ah, 5
jp short loc_5f2941
fchs
loc_5f2941:
fld dword ptr [esp + 018h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 018h]
fnstsw ax
test ah, 5
jp short loc_5f2958
fchs
loc_5f2958:
fadd st(0), st(1)
mov edx, ebp
fstp dword ptr [esp + 014h]
fstp st(0)
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 03Ch]
fst dword ptr [esp + 074h]
fld dword ptr [esp + 05Ch]
fmul dword ptr [esp + 014h]
fld st(0)
fld dword ptr [esp + 014h]
fmul dword ptr ds:[fZero]
fst dword ptr [esp + 014h]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 038h]
fst dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 03Ch]
fst dword ptr [esp + 044h]
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 01Ch]
fst dword ptr [esp + 01Ch]
fstp dword ptr [esp + 010h]
fxch st(1)
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 024h]
fadd st(0), st(1)
fxch st(1)
fstp st(0)
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 058h]
fsub dword ptr [esp + 074h]
fstp dword ptr [esp + 8]
mov eax, dword ptr [esp + 8]
mov dword ptr [edx], eax
fsub st(0), st(2)
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 060h]
mov ecx, dword ptr [esp + 0Ch]
fsub st(0), st(1)
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 014h]
mov dword ptr [esp + 07Ch], ecx
fstp dword ptr [esp + 010h]
mov eax, dword ptr [esp + 010h]
fstp st(0)
mov dword ptr [edx + 8], eax
fstp st(0)
mov edx, dword ptr [esp + 01Ch]
fld st(1)
mov dword ptr [esp + 010h], edx
fld st(1)
fld dword ptr [esp + 018h]
fld dword ptr [esp + 044h]
fld dword ptr [esp + 02Ch]
fsub st(0), st(2)
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 030h]
fsub st(0), st(1)
fstp st(2)
fstp st(0)
fld dword ptr [esp + 034h]
fsub dword ptr [esp + 010h]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 058h]
fsub st(0), st(3)
fstp dword ptr [esp + 8]
fsub st(0), st(1)
fstp dword ptr [esp + 0Ch]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 060h]
mov ecx, dword ptr [esp + 8]
fsub dword ptr [esp + 07Ch]
mov edx, dword ptr [esp + 0Ch]
lea eax, [ebp + 0Ch]
mov dword ptr [eax], ecx
fstp dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 010h]
fld st(1)
fld st(1)
mov dword ptr [eax + 4], edx
fld dword ptr [esp + 018h]
mov dword ptr [eax + 8], ecx
fld dword ptr [esp + 044h]
mov eax, dword ptr [esp + 01Ch]
fld dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 014h]
fsub st(0), st(2)
mov dword ptr [esp + 010h], eax
mov dword ptr [esp + 07Ch], edx
lea ecx, [ebp + 018h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 030h]
fsub st(0), st(1)
fstp st(2)
fstp st(0)
fld dword ptr [esp + 034h]
fsub dword ptr [esp + 010h]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 058h]
fadd st(0), st(3)
fstp dword ptr [esp + 8]
mov edx, dword ptr [esp + 8]
mov dword ptr [ecx], edx
fadd st(0), st(1)
fstp dword ptr [esp + 0Ch]
mov eax, dword ptr [esp + 0Ch]
fstp st(0)
mov dword ptr [ecx + 4], eax
fstp st(0)
mov eax, dword ptr [esp + 01Ch]
fld dword ptr [esp + 060h]
fadd dword ptr [esp + 07Ch]
fstp dword ptr [esp + 010h]
mov edx, dword ptr [esp + 010h]
fxch st(1)
fstp dword ptr [esp + 074h]
mov dword ptr [esp + 010h], eax
fld dword ptr [esp + 014h]
mov dword ptr [ecx + 8], edx
fld dword ptr [esp + 018h]
lea ecx, [ebp + 024h]
fld dword ptr [esp + 044h]
fxch st(1)
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 058h]
fadd dword ptr [esp + 024h]
fld dword ptr [esp + 010h]
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 074h]
fstp dword ptr [esp + 8]
mov edx, dword ptr [esp + 8]
mov dword ptr [ecx], edx
fadd st(0), st(2)
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 060h]
fadd st(0), st(1)
fstp dword ptr [esp + 010h]
fstp st(0)
fstp st(0)
mov eax, dword ptr [esp + 0Ch]
mov edx, dword ptr [esp + 010h]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 090h]
mov dword ptr [ecx + 8], edx
mov ecx, eax
mov edx, eax
mov dword ptr [ebp + 02Ch], eax
mov dword ptr [ebp + 8], eax
mov dword ptr [ebp + 020h], ecx
mov dword ptr [ebp + 014h], edx
pop ebp
mov al, 1
pop ebx
add esp, 084h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
