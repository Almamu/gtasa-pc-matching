.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK10CColSphere12IntersectRayERK7CVectorS2_RS0_S3_:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern fMinusOne:byte
extern fZero:byte
extern sub_5f1450:near
extern sub_5f1670:near
extern sub_5f1750:near
extern sub_5f1fa0:near
extern sub_5f3c20:near
extern unk_858b8c:byte
extern unk_858c84:byte
extern unk_858cc4:byte
extern unk_858fdc:byte
extern unk_8d22b0:byte
public sub_5f3dd0
public loc_5f3e0e
public loc_5f3e11
public loc_5f3e3c
public loc_5f3e3f
public loc_5f3ea0
public loc_5f3ef5
public loc_5f3f0a
public loc_5f3f0d
public loc_5f4000
public loc_5f4003
public loc_5f4027
public loc_5f402a
public loc_5f4100
public loc_5f4137
public loc_5f414d
public loc_5f414f
public loc_5f4189
public loc_5f41a2
public loc_5f41a4
public loc_5f41fc
public loc_5f424c
public loc_5f42f5
public loc_5f439f
public loc_5f446d
public loc_5f454e
public loc_5f462c
public loc_5f46ff
public loc_5f4701
public loc_5f477f
public loc_5f4860
public loc_5f4936
public loc_5f4938
public loc_5f49b6
public loc_5f4a97
public loc_5f4b6d
public loc_5f4b6f
public loc_5f4bed
public loc_5f4cce
public loc_5f4da4
public loc_5f4da6
public loc_5f4dc6
public loc_5f4dd6
public loc_5f4de5
public loc_5f4df5
public loc_5f4e60
public loc_5f4e6f
public loc_5f4ea7
public loc_5f4f40
public loc_5f4f4f
public loc_5f4f81
public loc_5f50c0
public loc_5f5184
public loc_5f5245
public loc_5f529c
public loc_5f52db
public loc_5f52e3
public loc_5f52e7
public loc_5f5317
public loc_5f5324
public loc_5f5328
public loc_5f532d
public loc_5f5390
public loc_5f5454
public loc_5f551b
public loc_5f557c
public loc_5f55bf
public loc_5f55ca
public loc_5f55d1
public loc_5f5601
public loc_5f5610
public loc_5f5612
public loc_5f5617
public loc_5f561b
public loc_5f5634
public loc_5f5665
public loc_5f5680
public loc_5f56b1
public loc_5f56c3
public loc_5f56d5
public loc_5f56e6
public loc_5f56f0
public loc_5f56f7
public loc_5f5702
public loc_5f5706
public loc_5f571a
public loc_5f5750
public loc_5f575e
public loc_5f5780
public loc_5f57a2
public loc_5f57aa
public loc_5f57af
public loc_5f57d0
public loc_5f57f2
public loc_5f57fa
public loc_5f5801
public loc_5f5828
public loc_5f59e0
public loc_5f5a01
public loc_5f5a04
public loc_5f5a1f
.text segment byte public use32 'CODE'
sub_5f3dd0:
sub esp, 01F0h
mov eax, dword ptr [esp + 0204h]
push ebx
push ebp
push esi
mov dword ptr [eax], 0
mov ecx, dword ptr ds:[unk_8d22b0]
push edi
mov edi, dword ptr [esp + 0204h]
mov dword ptr ds:[unk_8d22b0], 03E333333h
mov eax, dword ptr [edi + 014h]
test eax, eax
mov dword ptr [esp + 074h], ecx
je short loc_5f3e0e
add eax, 030h
jmp short loc_5f3e11
loc_5f3e0e:
lea eax, [edi + 4]
loc_5f3e11:
mov ebx, dword ptr [esp + 020Ch]
fld dword ptr [eax + 8]
lea edx, [esp + 0128h]
push edx
push ebx
push ecx
fstp dword ptr [esp]
call near ptr sub_5f1fa0
mov eax, dword ptr [edi + 014h]
add esp, 0Ch
test eax, eax
je short loc_5f3e3c
add eax, 030h
jmp short loc_5f3e3f
loc_5f3e3c:
lea eax, [edi + 4]
loc_5f3e3f:
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 01D0h]
push ecx
mov esi, eax
push ebx
push esi
mov dword ptr [esp + 058h], eax
call near ptr sub_5f1fa0
lea edx, [esp + 0A0h]
push edx
lea eax, [esp + 0B4h]
push eax
lea ecx, [esp + 01E4h]
push ecx
push esi
call near ptr sub_5f1670
mov edx, dword ptr [esp + 090h]
mov ebp, dword ptr [esp + 0224h]
mov esi, dword ptr [esp + 022Ch]
add esp, 01Ch
mov dword ptr ds:[unk_8d22b0], edx
xor edx, edx
lea ecx, [esp + 0A8h]
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_5f3ea0:
fld dword ptr [ecx + 4]
fmul dword ptr [ebp + 8]
fld dword ptr [ecx]
fmul dword ptr [ebp + 4]
faddp st(1), st(0)
fld dword ptr [ebp]
fmul dword ptr [ecx - 4]
faddp st(1), st(0)
fadd dword ptr [esp + edx*4 + 094h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_5f3ef5
fld dword ptr [esi + 8]
fmul dword ptr [ecx + 4]
fld dword ptr [esi + 4]
fmul dword ptr [ecx]
faddp st(1), st(0)
fld dword ptr [esi]
fmul dword ptr [ecx - 4]
faddp st(1), st(0)
fadd dword ptr [esp + edx*4 + 094h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je near ptr loc_5f5a1f
loc_5f3ef5:
inc edx
add ecx, 0Ch
cmp edx, 4
jl short loc_5f3ea0
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_5f3f0a
add eax, 030h
jmp short loc_5f3f0d
loc_5f3f0a:
lea eax, [edi + 4]
loc_5f3f0d:
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 0F8h]
push ecx
mov edx, eax
push ebx
push edx
mov dword ptr [esp + 058h], eax
call near ptr sub_5f1fa0
fld dword ptr [esp + 0108h]
fld dword ptr [esp + 0104h]
mov eax, dword ptr [esp + 058h]
fadd dword ptr [esp + 0110h]
lea ecx, [esp + 0E0h]
push ecx
lea edx, [esp + 01E0h]
fstp dword ptr [esp + 020h]
mov dword ptr [esp + 028h], eax
push edx
fadd dword ptr [esp + 011Ch]
lea eax, [esp + 024h]
fld dword ptr [esp + 024h]
push eax
fadd dword ptr [esp + 0128h]
lea ecx, [esp + 0110h]
fxch st(1)
push ecx
fadd dword ptr [esp + 0130h]
fstp dword ptr [esp + 030h]
fadd dword ptr [esp + 0138h]
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 013Ch]
fxch st(1)
fmul dword ptr ds:[unk_858c84]
fstp dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_858c84]
fstp dword ptr [esp + 030h]
call near ptr sub_5f1750
lea edx, [esp + 0F0h]
push edx
lea eax, [esp + 01F0h]
push eax
push ebp
call near ptr sub_5f1450
lea ecx, [esp + 0FCh]
push ecx
lea edx, [esp + 01FCh]
push edx
push esi
mov dword ptr [esp + 080h], eax
call near ptr sub_5f1450
mov ecx, dword ptr [esp + 080h]
add esp, 034h
cmp ecx, eax
je near ptr loc_5f5a1f
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_5f4000
add eax, 030h
jmp short loc_5f4003
loc_5f4000:
lea eax, [edi + 4]
loc_5f4003:
fld dword ptr [eax + 8]
lea ecx, [esp + 0128h]
push ecx
push ebx
push ecx
fstp dword ptr [esp]
call near ptr sub_5f1fa0
mov eax, dword ptr [edi + 014h]
add esp, 0Ch
test eax, eax
je short loc_5f4027
add eax, 030h
jmp short loc_5f402a
loc_5f4027:
lea eax, [edi + 4]
loc_5f402a:
mov edx, dword ptr [eax + 8]
mov ecx, dword ptr [esp + 020Ch]
lea eax, [esp + 01D0h]
push eax
push ecx
mov esi, edx
push esi
mov dword ptr [esp + 058h], edx
call near ptr sub_5f1fa0
lea edx, [esp + 0A0h]
push edx
lea eax, [esp + 0B4h]
push eax
lea ecx, [esp + 01E4h]
push ecx
push esi
call near ptr sub_5f1670
mov edx, ebp
mov eax, dword ptr [edx]
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 06Ch], eax
mov eax, dword ptr [esp + 022Ch]
mov dword ptr [esp + 070h], ecx
mov ecx, dword ptr [eax]
mov dword ptr [esp + 084h], ecx
fld dword ptr [esp + 084h]
fsub dword ptr [esp + 06Ch]
mov dword ptr [esp + 074h], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
fstp dword ptr [esp + 040h]
mov dword ptr [esp + 088h], edx
fld dword ptr [esp + 088h]
mov dword ptr [esp + 08Ch], eax
fsub dword ptr [esp + 070h]
add esp, 01Ch
lea ecx, [esp + 024h]
xor bl, bl
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 070h]
fsub dword ptr [esp + 058h]
fstp dword ptr [esp + 02Ch]
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [esp + 050h]
mov edx, dword ptr [esp + 054h]
mov eax, dword ptr [esp + 058h]
mov dword ptr [esp + 03Ch], ecx
mov dword ptr [esp + 040h], edx
mov dword ptr [esp + 044h], eax
xor edi, edi
lea ecx, [esp + 0A8h]
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_5f4100:
fld dword ptr [esp + 054h]
fmul dword ptr [ecx]
fld dword ptr [esp + 050h]
fmul dword ptr [ecx - 4]
faddp st(1), st(0)
fld dword ptr [esp + 058h]
fmul dword ptr [ecx + 4]
faddp st(1), st(0)
fadd dword ptr [esp + edi*4 + 094h]
fst dword ptr [esp + 074h]
fcomp dword ptr ds:[unk_858cc4]
fnstsw ax
test ah, 041h
jne short loc_5f4137
mov edx, 1
jmp short loc_5f414f
loc_5f4137:
fld dword ptr [esp + 074h]
fcomp dword ptr ds:[unk_858fdc]
fnstsw ax
test ah, 5
jp short loc_5f414d
or edx, 0FFFFFFFFh
jmp short loc_5f414f
loc_5f414d:
xor edx, edx
loc_5f414f:
fld dword ptr [esp + 06Ch]
fmul dword ptr [ecx]
fld dword ptr [esp + 068h]
fmul dword ptr [ecx - 4]
faddp st(1), st(0)
fld dword ptr [esp + 070h]
fmul dword ptr [ecx + 4]
faddp st(1), st(0)
fadd dword ptr [esp + edi*4 + 094h]
fst dword ptr [esp + 084h]
fcomp dword ptr ds:[unk_858cc4]
fnstsw ax
test ah, 041h
jne short loc_5f4189
mov esi, 1
jmp short loc_5f41a4
loc_5f4189:
fld dword ptr [esp + 084h]
fcomp dword ptr ds:[unk_858fdc]
fnstsw ax
test ah, 5
jp short loc_5f41a2
or esi, 0FFFFFFFFh
jmp short loc_5f41a4
loc_5f41a2:
xor esi, esi
loc_5f41a4:
cmp edx, -1
je near ptr loc_5f424c
cmp esi, -1
je near ptr loc_5f42f5
test edx, edx
mov bl, 1
jne short loc_5f41fc
fld dword ptr ds:[unk_858cc4]
fsub dword ptr [esp + 074h]
fld st(0)
fmul dword ptr [ecx - 4]
fld st(1)
fmul dword ptr [ecx]
fstp dword ptr [esp + 060h]
fxch st(1)
fmul dword ptr [ecx + 4]
fstp dword ptr [esp + 064h]
fadd dword ptr [esp + 050h]
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 060h]
fadd dword ptr [esp + 054h]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 064h]
fadd dword ptr [esp + 058h]
fstp dword ptr [esp + 058h]
loc_5f41fc:
test esi, esi
jne near ptr loc_5f439f
fld dword ptr ds:[unk_858cc4]
fsub dword ptr [esp + 084h]
fld st(0)
fmul dword ptr [ecx - 4]
fld st(1)
fmul dword ptr [ecx]
fstp dword ptr [esp + 034h]
fxch st(1)
fmul dword ptr [ecx + 4]
fstp dword ptr [esp + 038h]
fadd dword ptr [esp + 068h]
fstp dword ptr [esp + 068h]
fld dword ptr [esp + 034h]
fadd dword ptr [esp + 06Ch]
fstp dword ptr [esp + 06Ch]
fld dword ptr [esp + 038h]
fadd dword ptr [esp + 070h]
fstp dword ptr [esp + 070h]
jmp near ptr loc_5f439f
loc_5f424c:
cmp esi, 1
jne near ptr loc_5f439f
fld dword ptr [esp + 040h]
fmul dword ptr [ecx]
fld dword ptr [esp + 03Ch]
fmul dword ptr [ecx - 4]
faddp st(1), st(0)
fld dword ptr [esp + 044h]
fmul dword ptr [ecx + 4]
faddp st(1), st(0)
fadd dword ptr [esp + edi*4 + 094h]
fld dword ptr [esp + 028h]
fmul dword ptr [ecx]
fld dword ptr [esp + 024h]
fmul dword ptr [ecx - 4]
faddp st(1), st(0)
fld dword ptr [esp + 02Ch]
fmul dword ptr [ecx + 4]
faddp st(1), st(0)
fdivp st(1), st(0)
fchs
fld dword ptr [esp + 024h]
fmul st(0), st(1)
fld dword ptr [esp + 028h]
fmul st(0), st(2)
fstp dword ptr [esp + 0E8h]
fld dword ptr [esp + 02Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 0ECh]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 010h]
mov edx, dword ptr [esp + 010h]
mov dword ptr [esp + 068h], edx
fstp st(0)
fld dword ptr [esp + 0E8h]
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 0ECh]
mov eax, dword ptr [esp + 014h]
fadd dword ptr [esp + 044h]
mov dword ptr [esp + 06Ch], eax
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
mov dword ptr [esp + 070h], edx
jmp near ptr loc_5f439f
loc_5f42f5:
cmp edx, 1
jne near ptr loc_5f439f
fld dword ptr [esp + 040h]
fmul dword ptr [ecx]
fld dword ptr [esp + 03Ch]
fmul dword ptr [ecx - 4]
faddp st(1), st(0)
fld dword ptr [esp + 044h]
fmul dword ptr [ecx + 4]
faddp st(1), st(0)
fadd dword ptr [esp + edi*4 + 094h]
fld dword ptr [esp + 028h]
fmul dword ptr [ecx]
fld dword ptr [esp + 024h]
fmul dword ptr [ecx - 4]
faddp st(1), st(0)
fld dword ptr [esp + 02Ch]
fmul dword ptr [ecx + 4]
faddp st(1), st(0)
fdivp st(1), st(0)
fchs
fld dword ptr [esp + 024h]
fmul st(0), st(1)
fld dword ptr [esp + 028h]
fmul st(0), st(2)
fstp dword ptr [esp + 0D8h]
fld dword ptr [esp + 02Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 0DCh]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 078h]
mov eax, dword ptr [esp + 078h]
mov dword ptr [esp + 050h], eax
fstp st(0)
fld dword ptr [esp + 0D8h]
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 07Ch]
fld dword ptr [esp + 0DCh]
mov edx, dword ptr [esp + 07Ch]
fadd dword ptr [esp + 044h]
mov dword ptr [esp + 054h], edx
fstp dword ptr [esp + 080h]
mov eax, dword ptr [esp + 080h]
mov dword ptr [esp + 058h], eax
loc_5f439f:
inc edi
add ecx, 0Ch
cmp edi, 4
jl near ptr loc_5f4100
test bl, bl
jne near ptr loc_5f446d
mov edx, dword ptr [esp + 020Ch]
mov eax, dword ptr [esp + 0204h]
lea ecx, [esp + 0E4h]
push ecx
push edx
push eax
call near ptr sub_5f3c20
mov eax, dword ptr [esp + 021Ch]
fld dword ptr [eax]
add esp, 0Ch
fsub dword ptr [ebp]
mov dword ptr [esp + 018h], 0
fstp dword ptr [esp + 010h]
fld dword ptr [eax + 4]
fsub dword ptr [ebp + 4]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
faddp st(1), st(0)
fsqrt
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_5f5a1f
lea ecx, [esp + 010h]
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [ebp]
mov edx, dword ptr [ebp + 4]
mov eax, dword ptr [ebp + 8]
mov dword ptr [esp + 0D4h], ecx
lea ecx, [esp + 068h]
push ecx
mov dword ptr [esp + 0DCh], edx
lea edx, [esp + 054h]
mov dword ptr [esp + 0E0h], eax
push edx
lea eax, [esp + 018h]
push eax
lea ecx, [esp + 0E0h]
push ecx
lea ecx, [esp + 0F4h]
call near ptr _ZNK10CColSphere12IntersectRayERK7CVectorS2_RS0_S3_
test al, al
je near ptr loc_5f5a1f
loc_5f446d:
fld dword ptr [esp + 068h]
mov ecx, dword ptr [esp + 058h]
fsub dword ptr [esp + 050h]
mov edx, dword ptr [esp + 050h]
mov eax, dword ptr [esp + 054h]
mov dword ptr [esp + 044h], ecx
fstp dword ptr [esp + 010h]
mov dword ptr [esp + 03Ch], edx
fld dword ptr [esp + 06Ch]
mov edx, dword ptr [esp + 010h]
fsub dword ptr [esp + 054h]
mov dword ptr [esp + 040h], eax
or ebp, 0FFFFFFFFh
or edi, 0FFFFFFFFh
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 070h]
mov eax, dword ptr [esp + 014h]
fsub dword ptr [esp + 058h]
mov dword ptr [esp + 024h], edx
mov dword ptr [esp + 028h], eax
fstp dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 018h]
mov dword ptr [esp + 02Ch], ecx
lea ecx, [esp + 024h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 054h]
fmul dword ptr [esp + 0A8h]
fld dword ptr [esp + 058h]
fmul dword ptr [esp + 0ACh]
faddp st(1), st(0)
fld dword ptr [esp + 050h]
fmul dword ptr [esp + 0A4h]
faddp st(1), st(0)
fadd dword ptr [esp + 094h]
fld dword ptr [esp + 06Ch]
fmul dword ptr [esp + 0A8h]
fld dword ptr [esp + 070h]
fmul dword ptr [esp + 0ACh]
faddp st(1), st(0)
fld dword ptr [esp + 068h]
fmul dword ptr [esp + 0A4h]
faddp st(1), st(0)
fadd dword ptr [esp + 094h]
fstp dword ptr [esp + 01Ch]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_5f454e
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_5f46ff
loc_5f454e:
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 1
jne near ptr loc_5f462c
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp near ptr loc_5f462c
fstp st(0)
xor ebp, ebp
fld dword ptr [esp + 044h]
fmul dword ptr [esp + 0ACh]
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 0A8h]
faddp st(1), st(0)
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 0A4h]
faddp st(1), st(0)
fadd dword ptr [esp + 094h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 0ACh]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 0A8h]
faddp st(1), st(0)
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 0A4h]
faddp st(1), st(0)
fdivp st(1), st(0)
fchs
fld dword ptr [esp + 024h]
fmul st(0), st(1)
fld dword ptr [esp + 028h]
fmul st(0), st(2)
fstp dword ptr [esp + 07Ch]
fld dword ptr [esp + 02Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 080h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 030h]
mov edx, dword ptr [esp + 030h]
mov dword ptr [esp + 050h], edx
fstp st(0)
fld dword ptr [esp + 07Ch]
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 080h]
mov eax, dword ptr [esp + 034h]
fadd dword ptr [esp + 044h]
mov dword ptr [esp + 054h], eax
fstp dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 038h]
mov dword ptr [esp + 058h], ecx
jmp near ptr loc_5f4701
loc_5f462c:
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp near ptr loc_5f4701
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 1
jne near ptr loc_5f4701
fld dword ptr [esp + 044h]
xor edi, edi
fmul dword ptr [esp + 0ACh]
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 0A8h]
faddp st(1), st(0)
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 0A4h]
faddp st(1), st(0)
fadd dword ptr [esp + 094h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 0ACh]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 0A8h]
faddp st(1), st(0)
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 0A4h]
faddp st(1), st(0)
fdivp st(1), st(0)
fchs
fld dword ptr [esp + 024h]
fmul st(0), st(1)
fld dword ptr [esp + 028h]
fmul st(0), st(2)
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 02Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 018h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 05Ch]
mov edx, dword ptr [esp + 05Ch]
mov dword ptr [esp + 068h], edx
fstp st(0)
fld dword ptr [esp + 014h]
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 018h]
mov eax, dword ptr [esp + 060h]
fadd dword ptr [esp + 044h]
mov dword ptr [esp + 06Ch], eax
fstp dword ptr [esp + 064h]
mov ecx, dword ptr [esp + 064h]
mov dword ptr [esp + 070h], ecx
jmp short loc_5f4701
loc_5f46ff:
fstp st(0)
loc_5f4701:
fld dword ptr [esp + 0B0h]
fmul dword ptr [esp + 050h]
fld dword ptr [esp + 054h]
fmul dword ptr [esp + 0B4h]
faddp st(1), st(0)
fld dword ptr [esp + 0B8h]
fmul dword ptr [esp + 058h]
faddp st(1), st(0)
fadd dword ptr [esp + 098h]
fld dword ptr [esp + 0B0h]
fmul dword ptr [esp + 068h]
fld dword ptr [esp + 06Ch]
fmul dword ptr [esp + 0B4h]
faddp st(1), st(0)
fld dword ptr [esp + 070h]
fmul dword ptr [esp + 0B8h]
faddp st(1), st(0)
fadd dword ptr [esp + 098h]
fstp dword ptr [esp + 01Ch]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_5f477f
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_5f4936
loc_5f477f:
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 1
jne near ptr loc_5f4860
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp near ptr loc_5f4860
fstp st(0)
mov ebp, 1
fld dword ptr [esp + 0B0h]
fmul dword ptr [esp + 03Ch]
fld dword ptr [esp + 044h]
fmul dword ptr [esp + 0B8h]
faddp st(1), st(0)
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 0B4h]
faddp st(1), st(0)
fadd dword ptr [esp + 098h]
fld dword ptr [esp + 0B0h]
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 0B8h]
faddp st(1), st(0)
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 0B4h]
faddp st(1), st(0)
fdivp st(1), st(0)
fchs
fld dword ptr [esp + 024h]
fmul st(0), st(1)
fld dword ptr [esp + 028h]
fmul st(0), st(2)
fstp dword ptr [esp + 07Ch]
fld dword ptr [esp + 02Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 080h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 030h]
mov edx, dword ptr [esp + 030h]
mov dword ptr [esp + 050h], edx
fstp st(0)
fld dword ptr [esp + 07Ch]
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 080h]
mov eax, dword ptr [esp + 034h]
fadd dword ptr [esp + 044h]
mov dword ptr [esp + 054h], eax
fstp dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 038h]
mov dword ptr [esp + 058h], ecx
jmp near ptr loc_5f4938
loc_5f4860:
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp near ptr loc_5f4938
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 1
jne near ptr loc_5f4938
fld dword ptr [esp + 0B0h]
mov edi, 1
fmul dword ptr [esp + 03Ch]
fld dword ptr [esp + 044h]
fmul dword ptr [esp + 0B8h]
faddp st(1), st(0)
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 0B4h]
faddp st(1), st(0)
fadd dword ptr [esp + 098h]
fld dword ptr [esp + 0B0h]
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 0B8h]
faddp st(1), st(0)
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 0B4h]
faddp st(1), st(0)
fdivp st(1), st(0)
fchs
fld dword ptr [esp + 024h]
fmul st(0), st(1)
fld dword ptr [esp + 028h]
fmul st(0), st(2)
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 02Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 018h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 05Ch]
mov edx, dword ptr [esp + 05Ch]
mov dword ptr [esp + 068h], edx
fstp st(0)
fld dword ptr [esp + 014h]
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 018h]
mov eax, dword ptr [esp + 060h]
fadd dword ptr [esp + 044h]
mov dword ptr [esp + 06Ch], eax
fstp dword ptr [esp + 064h]
mov ecx, dword ptr [esp + 064h]
mov dword ptr [esp + 070h], ecx
jmp short loc_5f4938
loc_5f4936:
fstp st(0)
loc_5f4938:
fld dword ptr [esp + 0BCh]
fmul dword ptr [esp + 050h]
fld dword ptr [esp + 054h]
fmul dword ptr [esp + 0C0h]
faddp st(1), st(0)
fld dword ptr [esp + 0C4h]
fmul dword ptr [esp + 058h]
faddp st(1), st(0)
fadd dword ptr [esp + 09Ch]
fld dword ptr [esp + 0BCh]
fmul dword ptr [esp + 068h]
fld dword ptr [esp + 06Ch]
fmul dword ptr [esp + 0C0h]
faddp st(1), st(0)
fld dword ptr [esp + 070h]
fmul dword ptr [esp + 0C4h]
faddp st(1), st(0)
fadd dword ptr [esp + 09Ch]
fstp dword ptr [esp + 01Ch]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_5f49b6
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_5f4b6d
loc_5f49b6:
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 1
jne near ptr loc_5f4a97
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp near ptr loc_5f4a97
fstp st(0)
mov ebp, 2
fld dword ptr [esp + 0BCh]
fmul dword ptr [esp + 03Ch]
fld dword ptr [esp + 044h]
fmul dword ptr [esp + 0C4h]
faddp st(1), st(0)
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 0C0h]
faddp st(1), st(0)
fadd dword ptr [esp + 09Ch]
fld dword ptr [esp + 0BCh]
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 0C4h]
faddp st(1), st(0)
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 0C0h]
faddp st(1), st(0)
fdivp st(1), st(0)
fchs
fld dword ptr [esp + 024h]
fmul st(0), st(1)
fld dword ptr [esp + 028h]
fmul st(0), st(2)
fstp dword ptr [esp + 07Ch]
fld dword ptr [esp + 02Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 080h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 030h]
mov edx, dword ptr [esp + 030h]
mov dword ptr [esp + 050h], edx
fstp st(0)
fld dword ptr [esp + 07Ch]
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 080h]
mov eax, dword ptr [esp + 034h]
fadd dword ptr [esp + 044h]
mov dword ptr [esp + 054h], eax
fstp dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 038h]
mov dword ptr [esp + 058h], ecx
jmp near ptr loc_5f4b6f
loc_5f4a97:
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp near ptr loc_5f4b6f
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 1
jne near ptr loc_5f4b6f
fld dword ptr [esp + 0BCh]
mov edi, 2
fmul dword ptr [esp + 03Ch]
fld dword ptr [esp + 044h]
fmul dword ptr [esp + 0C4h]
faddp st(1), st(0)
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 0C0h]
faddp st(1), st(0)
fadd dword ptr [esp + 09Ch]
fld dword ptr [esp + 0BCh]
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 0C4h]
faddp st(1), st(0)
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 0C0h]
faddp st(1), st(0)
fdivp st(1), st(0)
fchs
fld dword ptr [esp + 024h]
fmul st(0), st(1)
fld dword ptr [esp + 028h]
fmul st(0), st(2)
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 02Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 018h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 05Ch]
mov edx, dword ptr [esp + 05Ch]
mov dword ptr [esp + 068h], edx
fstp st(0)
fld dword ptr [esp + 014h]
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 018h]
mov eax, dword ptr [esp + 060h]
fadd dword ptr [esp + 044h]
mov dword ptr [esp + 06Ch], eax
fstp dword ptr [esp + 064h]
mov ecx, dword ptr [esp + 064h]
mov dword ptr [esp + 070h], ecx
jmp short loc_5f4b6f
loc_5f4b6d:
fstp st(0)
loc_5f4b6f:
fld dword ptr [esp + 0C8h]
fmul dword ptr [esp + 050h]
fld dword ptr [esp + 054h]
fmul dword ptr [esp + 0CCh]
faddp st(1), st(0)
fld dword ptr [esp + 0D0h]
fmul dword ptr [esp + 058h]
faddp st(1), st(0)
fadd dword ptr [esp + 0A0h]
fld dword ptr [esp + 0C8h]
fmul dword ptr [esp + 068h]
fld dword ptr [esp + 06Ch]
fmul dword ptr [esp + 0CCh]
faddp st(1), st(0)
fld dword ptr [esp + 070h]
fmul dword ptr [esp + 0D0h]
faddp st(1), st(0)
fadd dword ptr [esp + 0A0h]
fstp dword ptr [esp + 01Ch]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_5f4bed
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_5f4da4
loc_5f4bed:
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 1
jne near ptr loc_5f4cce
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp near ptr loc_5f4cce
fstp st(0)
mov ebp, 3
fld dword ptr [esp + 0C8h]
fmul dword ptr [esp + 03Ch]
fld dword ptr [esp + 044h]
fmul dword ptr [esp + 0D0h]
faddp st(1), st(0)
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 0CCh]
faddp st(1), st(0)
fadd dword ptr [esp + 0A0h]
fld dword ptr [esp + 0C8h]
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 0D0h]
faddp st(1), st(0)
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 0CCh]
faddp st(1), st(0)
fdivp st(1), st(0)
fchs
fld dword ptr [esp + 024h]
fmul st(0), st(1)
fld dword ptr [esp + 028h]
fmul st(0), st(2)
fstp dword ptr [esp + 07Ch]
fld dword ptr [esp + 02Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 080h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 030h]
mov edx, dword ptr [esp + 030h]
mov dword ptr [esp + 050h], edx
fstp st(0)
fld dword ptr [esp + 07Ch]
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 080h]
mov eax, dword ptr [esp + 034h]
fadd dword ptr [esp + 044h]
mov dword ptr [esp + 054h], eax
fstp dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 038h]
mov dword ptr [esp + 058h], ecx
jmp near ptr loc_5f4da6
loc_5f4cce:
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp near ptr loc_5f4da6
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 1
jne near ptr loc_5f4da6
fld dword ptr [esp + 0C8h]
mov edi, 3
fmul dword ptr [esp + 03Ch]
fld dword ptr [esp + 044h]
fmul dword ptr [esp + 0D0h]
faddp st(1), st(0)
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 0CCh]
faddp st(1), st(0)
fadd dword ptr [esp + 0A0h]
fld dword ptr [esp + 0C8h]
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 0D0h]
faddp st(1), st(0)
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 0CCh]
faddp st(1), st(0)
fdivp st(1), st(0)
fchs
fld dword ptr [esp + 024h]
fmul st(0), st(1)
fld dword ptr [esp + 028h]
fmul st(0), st(2)
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 02Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 018h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 05Ch]
mov edx, dword ptr [esp + 05Ch]
mov dword ptr [esp + 068h], edx
fstp st(0)
fld dword ptr [esp + 014h]
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 018h]
mov eax, dword ptr [esp + 060h]
fadd dword ptr [esp + 044h]
mov dword ptr [esp + 06Ch], eax
fstp dword ptr [esp + 064h]
mov ecx, dword ptr [esp + 064h]
mov dword ptr [esp + 070h], ecx
jmp short loc_5f4da6
loc_5f4da4:
fstp st(0)
loc_5f4da6:
test edi, edi
jl near ptr loc_5f5a1f
test ebp, ebp
jl near ptr loc_5f5a1f
lea esi, [edi + 3]
and esi, 080000003h
jns short loc_5f4dc6
dec esi
or esi, 0FFFFFFFCh
inc esi
loc_5f4dc6:
lea edx, [edi + 4]
and edx, 080000003h
jns short loc_5f4dd6
dec edx
or edx, 0FFFFFFFCh
inc edx
loc_5f4dd6:
lea eax, [ebp + 3]
and eax, 080000003h
jns short loc_5f4de5
dec eax
or eax, 0FFFFFFFCh
inc eax
loc_5f4de5:
lea ecx, [ebp + 4]
and ecx, 080000003h
jns short loc_5f4df5
dec ecx
or ecx, 0FFFFFFFCh
inc ecx
loc_5f4df5:
cmp eax, edx
mov edi, dword ptr [esp + 0208h]
mov ebx, dword ptr [edi]
mov dword ptr [esp + 0194h], ebx
mov ebx, dword ptr [edi + 4]
mov edi, dword ptr [edi + 8]
mov dword ptr [esp + 019Ch], edi
lea edi, [eax + eax*2]
lea edi, [esp + edi*4 + 0128h]
mov dword ptr [esp + 0198h], ebx
mov ebx, dword ptr [edi]
mov dword ptr [esp + 01A0h], ebx
mov ebx, dword ptr [edi + 4]
mov edi, dword ptr [edi + 8]
mov dword ptr [esp + 01A4h], ebx
mov dword ptr [esp + 01A8h], edi
mov dword ptr [esp + 08Ch], 2
je short loc_5f4ea7
lea edi, [esp + 01ACh]
mov dword ptr [esp + 074h], edi
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_5f4e60:
add eax, 3
and eax, 080000003h
jns short loc_5f4e6f
dec eax
or eax, 0FFFFFFFCh
inc eax
loc_5f4e6f:
mov ebx, dword ptr [esp + 074h]
lea edi, [eax + eax*2]
lea edi, [esp + edi*4 + 0128h]
mov ebp, dword ptr [edi]
mov dword ptr [ebx], ebp
mov ebp, dword ptr [edi + 4]
mov edi, dword ptr [edi + 8]
mov dword ptr [ebx + 4], ebp
mov ebp, dword ptr [esp + 08Ch]
mov dword ptr [ebx + 8], edi
inc ebp
add ebx, 0Ch
cmp eax, edx
mov dword ptr [esp + 08Ch], ebp
mov dword ptr [esp + 074h], ebx
jne short loc_5f4e60
loc_5f4ea7:
mov edx, dword ptr [esp + 08Ch]
mov edi, dword ptr [esp + 0210h]
mov ebx, dword ptr [edi]
lea eax, [edx + edx*2]
lea eax, [esp + eax*4 + 0194h]
mov dword ptr [eax], ebx
mov ebx, dword ptr [edi + 4]
mov edi, dword ptr [edi + 8]
mov dword ptr [eax + 4], ebx
mov dword ptr [eax + 8], edi
mov eax, dword ptr [esp + 0208h]
mov edi, dword ptr [eax]
mov dword ptr [esp + 0158h], edi
mov edi, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 0160h], eax
lea eax, [ecx + ecx*2]
lea eax, [esp + eax*4 + 0128h]
mov dword ptr [esp + 015Ch], edi
mov edi, dword ptr [eax]
mov dword ptr [esp + 0164h], edi
mov edi, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
inc edx
cmp ecx, esi
mov dword ptr [esp + 016Ch], eax
mov dword ptr [esp + 08Ch], edx
mov dword ptr [esp + 0168h], edi
mov dword ptr [esp + 088h], 2
mov eax, ecx
je short loc_5f4f81
lea ecx, [esp + 0170h]
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_5f4f40:
add eax, 5
and eax, 080000003h
jns short loc_5f4f4f
dec eax
or eax, 0FFFFFFFCh
inc eax
loc_5f4f4f:
lea edi, [eax + eax*2]
lea edi, [esp + edi*4 + 0128h]
mov ebp, dword ptr [edi]
mov ebx, ecx
mov dword ptr [ebx], ebp
mov ebp, dword ptr [edi + 4]
mov edi, dword ptr [edi + 8]
mov dword ptr [ebx + 4], ebp
mov ebp, dword ptr [esp + 088h]
inc ebp
add ecx, 0Ch
cmp eax, esi
mov dword ptr [ebx + 8], edi
mov dword ptr [esp + 088h], ebp
jne short loc_5f4f40
loc_5f4f81:
mov eax, dword ptr [esp + 088h]
mov esi, dword ptr [esp + 0210h]
mov edi, dword ptr [esi]
lea ecx, [eax + eax*2]
lea ecx, [esp + ecx*4 + 0158h]
inc eax
mov dword ptr [ecx], edi
mov edi, dword ptr [esi + 4]
mov esi, dword ptr [esi + 8]
mov dword ptr [esp + 088h], eax
mov eax, dword ptr [esp + 0218h]
test eax, eax
mov dword ptr [ecx + 4], edi
mov dword ptr [ecx + 8], esi
jne near ptr loc_5f5750
fld dword ptr [esp + 0128h]
mov eax, dword ptr [esp + 0130h]
fld dword ptr [esp + 012Ch]
mov dword ptr [esp + 064h], eax
fxch st(1)
mov eax, dword ptr [esp + 0194h]
fadd dword ptr [esp + 0134h]
mov dword ptr [esp + 010h], eax
mov eax, dword ptr [esp + 0198h]
mov ebx, 1
fstp dword ptr [esp + 05Ch]
xor ecx, ecx
cmp edx, ebx
fadd dword ptr [esp + 0138h]
mov dword ptr [esp + 014h], eax
fld dword ptr [esp + 064h]
mov eax, dword ptr [esp + 019Ch]
fadd dword ptr [esp + 013Ch]
mov dword ptr [esp + 01Ch], ecx
fld dword ptr [esp + 05Ch]
mov dword ptr [esp + 074h], edx
fadd dword ptr [esp + 0140h]
mov byte ptr [esp + 04Bh], 1
mov dword ptr [esp + 018h], eax
mov dword ptr [esp + 090h], ebx
fstp dword ptr [esp + 05Ch]
fxch st(1)
fadd dword ptr [esp + 0144h]
fstp dword ptr [esp + 060h]
fadd dword ptr [esp + 0148h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 014Ch]
fld dword ptr [esp + 060h]
fadd dword ptr [esp + 0150h]
fstp dword ptr [esp + 060h]
fxch st(1)
fadd dword ptr [esp + 0154h]
fstp dword ptr [esp + 064h]
fmul dword ptr ds:[unk_858c84]
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 060h]
fmul dword ptr ds:[unk_858c84]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 064h]
fmul dword ptr ds:[unk_858c84]
fstp dword ptr [esp + 064h]
jle near ptr loc_5f532d
mov dword ptr [esp + 080h], ecx
lea edi, [esp + 01A4h]
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_5f50c0:
fld dword ptr [edi - 4]
lea esi, [edi - 4]
fsub dword ptr [esp + 010h]
lea ecx, [esp + 030h]
mov dword ptr [esp + 038h], 0
fstp dword ptr [esp + 030h]
fld dword ptr [edi]
fsub dword ptr [esp + 014h]
fstp dword ptr [esp + 034h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 030h]
fmul dword ptr ds:[unk_858b8c]
mov eax, dword ptr [esp + 080h]
fld dword ptr [esp + 034h]
mov dword ptr [esp + 038h], eax
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 078h]
mov ecx, dword ptr [esp + 078h]
mov dword ptr [esp + 030h], ecx
fchs
fstp dword ptr [esp + 07Ch]
fld dword ptr [esi]
mov edx, dword ptr [esp + 07Ch]
fsub dword ptr [esp + 05Ch]
mov dword ptr [esp + 034h], edx
fld dword ptr [edi]
fsub dword ptr [esp + 060h]
fld dword ptr [edi + 4]
fsub dword ptr [esp + 064h]
fxch st(2)
fmul dword ptr [esp + 078h]
fxch st(1)
fmul dword ptr [esp + 07Ch]
faddp st(1), st(0)
fxch st(1)
fmul dword ptr ds:[fZero]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_5f5184
fld dword ptr [esp + 078h]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 034h]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 038h]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 038h]
loc_5f5184:
fld dword ptr [esp + 010h]
push 0
fadd dword ptr [esp + 034h]
push 0
push 0
push 0
fstp dword ptr [esp + 0F4h]
push 1
fld dword ptr [esp + 028h]
push 1
fadd dword ptr [esp + 04Ch]
push 1
push 1
lea ecx, [esp + 03Ch]
fstp dword ptr [esp + 0108h]
fld dword ptr [esp + 038h]
push ecx
fadd dword ptr [esp + 05Ch]
lea edx, [esp + 0C8h]
push edx
lea eax, [esp + 038h]
fstp dword ptr [esp + 0114h]
fld dword ptr [esp + 058h]
push esi
fadd dword ptr [esi]
push eax
fstp dword ptr [esp + 0104h]
fld dword ptr [esp + 064h]
fadd dword ptr [edi]
fstp dword ptr [esp + 0108h]
fld dword ptr [esp + 068h]
fadd dword ptr [edi + 4]
fstp dword ptr [esp + 010Ch]
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
jne short loc_5f5245
push 0
push 0
push 0
push 0
push 1
push 1
push 1
push 1
lea ecx, [esp + 03Ch]
push ecx
lea edx, [esp + 0C8h]
push edx
lea eax, [esp + 0FCh]
push eax
lea ecx, [esp + 0110h]
push ecx
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
je near ptr loc_5f52e3
loc_5f5245:
mov ecx, dword ptr [esp + 01Ch]
cmp ecx, dword ptr [esp + 020Ch]
je near ptr loc_5f52db
cmp ecx, dword ptr [esp + 0204h]
je short loc_5f52db
mov dl, byte ptr [ecx + 036h]
and dl, 7
cmp dl, 3
jne near ptr loc_5f5324
cmp dword ptr [ecx + 0534h], 1
je near ptr loc_5f5324
mov eax, dword ptr [ecx + 014h]
test eax, eax
lea ebp, [ecx + 014h]
mov ebx, ecx
jne short loc_5f529c
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [ebp]
push eax
lea ecx, [ebx + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
mov ecx, dword ptr [esp + 01Ch]
loc_5f529c:
fld dword ptr [esi]
mov eax, dword ptr [ebp]
fsub dword ptr [esp + 010h]
add eax, 010h
fld dword ptr [edi]
fsub dword ptr [esp + 014h]
fld dword ptr [edi + 4]
fsub dword ptr [esp + 018h]
fmul dword ptr [eax + 8]
fxch st(1)
fmul dword ptr [eax + 4]
faddp st(1), st(0)
fxch st(1)
fmul dword ptr [eax]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jnp short loc_5f5317
mov ebx, dword ptr [esp + 090h]
jmp short loc_5f52e7
loc_5f52db:
xor ecx, ecx
mov dword ptr [esp + 01Ch], ecx
jmp short loc_5f52e7
loc_5f52e3:
mov ecx, dword ptr [esp + 01Ch]
loc_5f52e7:
mov eax, dword ptr [esi + 4]
mov edx, dword ptr [esi]
mov dword ptr [esp + 014h], eax
mov eax, dword ptr [esp + 08Ch]
inc ebx
mov dword ptr [esp + 010h], edx
mov edx, dword ptr [esi + 8]
add edi, 0Ch
cmp ebx, eax
mov dword ptr [esp + 018h], edx
mov dword ptr [esp + 090h], ebx
jl near ptr loc_5f50c0
jmp short loc_5f532d
loc_5f5317:
mov eax, dword ptr [esp + 090h]
mov dword ptr [esp + 074h], eax
jmp short loc_5f5328
loc_5f5324:
mov dword ptr [esp + 074h], ebx
loc_5f5328:
mov byte ptr [esp + 04Bh], 0
loc_5f532d:
mov eax, dword ptr [esp + 0158h]
mov ebp, dword ptr [esp + 088h]
mov dword ptr [esp + 010h], eax
mov eax, dword ptr [esp + 015Ch]
mov ebx, 1
xor edx, edx
cmp ebp, ebx
mov dword ptr [esp + 014h], eax
mov eax, dword ptr [esp + 0160h]
mov dword ptr [esp + 084h], edx
mov dword ptr [esp + 04Ch], ebp
mov byte ptr [esp + 023h], 1
mov dword ptr [esp + 018h], eax
mov dword ptr [esp + 090h], ebx
jle near ptr loc_5f561b
mov dword ptr [esp + 080h], edx
lea edi, [esp + 0168h]
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_5f5390:
fld dword ptr [edi - 4]
lea esi, [edi - 4]
fsub dword ptr [esp + 010h]
lea ecx, [esp + 030h]
mov dword ptr [esp + 038h], 0
fstp dword ptr [esp + 030h]
fld dword ptr [edi]
fsub dword ptr [esp + 014h]
fstp dword ptr [esp + 034h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 030h]
fmul dword ptr ds:[unk_858b8c]
mov eax, dword ptr [esp + 080h]
fld dword ptr [esp + 034h]
mov dword ptr [esp + 038h], eax
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 078h]
mov ecx, dword ptr [esp + 078h]
mov dword ptr [esp + 030h], ecx
fchs
fstp dword ptr [esp + 07Ch]
fld dword ptr [esi]
mov edx, dword ptr [esp + 07Ch]
fsub dword ptr [esp + 05Ch]
mov dword ptr [esp + 034h], edx
fld dword ptr [edi]
fsub dword ptr [esp + 060h]
fld dword ptr [edi + 4]
fsub dword ptr [esp + 064h]
fxch st(2)
fmul dword ptr [esp + 078h]
fxch st(1)
fmul dword ptr [esp + 07Ch]
faddp st(1), st(0)
fxch st(1)
fmul dword ptr ds:[fZero]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_5f5454
fld dword ptr [esp + 078h]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 034h]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 038h]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 038h]
loc_5f5454:
fld dword ptr [esp + 010h]
push 0
fadd dword ptr [esp + 034h]
push 0
push 0
push 0
fstp dword ptr [esp + 0F4h]
push 1
fld dword ptr [esp + 028h]
push 1
fadd dword ptr [esp + 04Ch]
push 1
push 1
lea ecx, [esp + 0A4h]
fstp dword ptr [esp + 0108h]
fld dword ptr [esp + 038h]
push ecx
fadd dword ptr [esp + 05Ch]
lea edx, [esp + 0C8h]
push edx
lea eax, [esp + 038h]
fstp dword ptr [esp + 0114h]
fld dword ptr [esp + 058h]
push esi
fadd dword ptr [esi]
push eax
fstp dword ptr [esp + 0104h]
fld dword ptr [esp + 064h]
fadd dword ptr [edi]
fstp dword ptr [esp + 0108h]
fld dword ptr [esp + 068h]
fadd dword ptr [edi + 4]
fstp dword ptr [esp + 010Ch]
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
jne short loc_5f551b
push 0
push 0
push 0
push 0
push 1
push 1
push 1
push 1
lea ecx, [esp + 0A4h]
push ecx
lea edx, [esp + 0C8h]
push edx
lea eax, [esp + 0FCh]
push eax
lea ecx, [esp + 0110h]
push ecx
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
je near ptr loc_5f55ca
loc_5f551b:
mov edx, dword ptr [esp + 084h]
cmp edx, dword ptr [esp + 020Ch]
je near ptr loc_5f55bf
cmp edx, dword ptr [esp + 0204h]
je near ptr loc_5f55bf
mov al, byte ptr [edx + 036h]
and al, 7
cmp al, 3
jne near ptr loc_5f5610
cmp dword ptr [edx + 0534h], 1
je near ptr loc_5f5610
mov eax, dword ptr [edx + 014h]
test eax, eax
lea ebp, [edx + 014h]
mov ebx, edx
jne short loc_5f557c
mov ecx, edx
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [ebp]
push ecx
lea ecx, [ebx + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
mov edx, dword ptr [esp + 084h]
loc_5f557c:
fld dword ptr [esi]
mov eax, dword ptr [ebp]
fsub dword ptr [esp + 010h]
add eax, 010h
fld dword ptr [edi]
fsub dword ptr [esp + 014h]
fld dword ptr [edi + 4]
fsub dword ptr [esp + 018h]
fmul dword ptr [eax + 8]
fxch st(1)
fmul dword ptr [eax + 4]
faddp st(1), st(0)
fxch st(1)
fmul dword ptr [eax]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jnp short loc_5f5601
mov ebp, dword ptr [esp + 04Ch]
mov ebx, dword ptr [esp + 090h]
jmp short loc_5f55d1
loc_5f55bf:
xor edx, edx
mov dword ptr [esp + 084h], edx
jmp short loc_5f55d1
loc_5f55ca:
mov edx, dword ptr [esp + 084h]
loc_5f55d1:
mov eax, dword ptr [esi]
mov ecx, dword ptr [esi + 4]
mov dword ptr [esp + 010h], eax
mov eax, dword ptr [esi + 8]
mov dword ptr [esp + 018h], eax
mov eax, dword ptr [esp + 088h]
inc ebx
add edi, 0Ch
cmp ebx, eax
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 090h], ebx
jl near ptr loc_5f5390
jmp short loc_5f5617
loc_5f5601:
mov ecx, dword ptr [esp + 090h]
mov dword ptr [esp + 04Ch], ecx
mov ebp, ecx
jmp short loc_5f5612
loc_5f5610:
mov ebp, ebx
loc_5f5612:
mov byte ptr [esp + 023h], 0
loc_5f5617:
mov ecx, dword ptr [esp + 01Ch]
loc_5f561b:
mov esi, dword ptr [esp + 08Ch]
fld dword ptr ds:[fZero]
dec esi
test esi, esi
jle short loc_5f5665
lea eax, [esp + 0198h]
loc_5f5634:
fld dword ptr [eax + 8]
add eax, 0Ch
dec esi
fsub dword ptr [eax - 010h]
fld dword ptr [eax]
fsub dword ptr [eax - 0Ch]
fld dword ptr [eax + 4]
fsub dword ptr [eax - 8]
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
faddp st(1), st(0)
jne short loc_5f5634
loc_5f5665:
mov esi, dword ptr [esp + 088h]
fld dword ptr ds:[fZero]
dec esi
test esi, esi
jle short loc_5f56b1
lea eax, [esp + 015Ch]
mov edi, edi
loc_5f5680:
fld dword ptr [eax + 8]
add eax, 0Ch
dec esi
fsub dword ptr [eax - 010h]
fld dword ptr [eax]
fsub dword ptr [eax - 0Ch]
fld dword ptr [eax + 4]
fsub dword ptr [eax - 8]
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
faddp st(1), st(0)
jne short loc_5f5680
loc_5f56b1:
mov al, byte ptr [esp + 04Bh]
test al, al
mov al, byte ptr [esp + 023h]
je short loc_5f56c3
test al, al
je short loc_5f56f7
jmp short loc_5f5706
loc_5f56c3:
test al, al
je short loc_5f56d5
fstp st(0)
mov ebx, 2
fstp st(0)
jmp near ptr loc_5f57af
loc_5f56d5:
mov eax, dword ptr [esp + 074h]
cmp eax, 1
jne short loc_5f56f0
cmp ebp, eax
jle short loc_5f5702
fstp st(0)
fstp st(0)
loc_5f56e6:
mov ebx, 2
jmp near ptr loc_5f57af
loc_5f56f0:
jle short loc_5f5702
cmp ebp, 1
jne short loc_5f5702
loc_5f56f7:
fstp st(0)
mov ebx, 1
fstp st(0)
jmp short loc_5f575e
loc_5f5702:
cmp ecx, edx
jne short loc_5f571a
loc_5f5706:
fxch st(1)
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_5f56e6
mov ebx, 1
jmp short loc_5f575e
loc_5f571a:
movsx eax, word ptr [ecx + 022h]
fstp st(0)
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
fstp st(0)
mov eax, dword ptr [ecx + 014h]
movsx ecx, word ptr [edx + 022h]
fld dword ptr [eax + 024h]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [edx + 014h]
fld dword ptr [eax + 024h]
fcompp
fnstsw ax
test ah, 041h
jne short loc_5f56e6
mov ebx, 1
jmp short loc_5f575e
loc_5f5750:
xor ebx, ebx
cmp eax, 1
setne bl
inc ebx
cmp ebx, 1
jne short loc_5f57aa
loc_5f575e:
mov eax, dword ptr [esp + 08Ch]
mov esi, dword ptr [esp + 0214h]
dec eax
cmp eax, 1
jle near ptr loc_5f5801
lea ecx, [esp + 01A0h]
lea edx, [eax - 1]
loc_5f5780:
mov eax, dword ptr [esi]
cmp eax, 8
jge short loc_5f57a2
lea eax, [eax + eax*2]
lea eax, [esi + eax*4 + 4]
mov edi, ecx
mov ebp, dword ptr [edi]
mov dword ptr [eax], ebp
mov ebp, dword ptr [edi + 4]
mov dword ptr [eax + 4], ebp
mov edi, dword ptr [edi + 8]
mov dword ptr [eax + 8], edi
inc dword ptr [esi]
loc_5f57a2:
add ecx, 0Ch
dec edx
jne short loc_5f5780
jmp short loc_5f5801
loc_5f57aa:
cmp ebx, 2
jne short loc_5f57fa
loc_5f57af:
mov eax, dword ptr [esp + 088h]
mov esi, dword ptr [esp + 0214h]
dec eax
cmp eax, 1
jle short loc_5f5801
lea ecx, [esp + 0164h]
lea edx, [eax - 1]
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_5f57d0:
mov eax, dword ptr [esi]
cmp eax, 8
jge short loc_5f57f2
lea eax, [eax + eax*2]
lea eax, [esi + eax*4 + 4]
mov edi, ecx
mov ebp, dword ptr [edi]
mov dword ptr [eax], ebp
mov ebp, dword ptr [edi + 4]
mov dword ptr [eax + 4], ebp
mov edi, dword ptr [edi + 8]
mov dword ptr [eax + 8], edi
inc dword ptr [esi]
loc_5f57f2:
add ecx, 0Ch
dec edx
jne short loc_5f57d0
jmp short loc_5f5801
loc_5f57fa:
mov esi, dword ptr [esp + 0214h]
loc_5f5801:
mov eax, dword ptr [esi]
cmp eax, 8
jge short loc_5f5828
lea ecx, [eax + eax*2]
mov eax, dword ptr [esp + 0210h]
lea edx, [esi + ecx*4 + 4]
mov ecx, dword ptr [eax]
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 8], eax
inc dword ptr [esi]
loc_5f5828:
cmp dword ptr [esi], 1
mov ebp, dword ptr [esp + 0214h]
jle near ptr loc_5f5a04
mov eax, dword ptr [esp + 020Ch]
mov edi, dword ptr [esp + 0208h]
mov ecx, dword ptr [edi + 8]
lea edx, [esp + 0F8h]
push edx
push eax
push ecx
lea esi, [ebp + 010h]
mov dword ptr [esp + 058h], ecx
call near ptr sub_5f1fa0
fld dword ptr [esp + 0108h]
fld dword ptr [esp + 0104h]
mov edx, dword ptr [esp + 058h]
fadd dword ptr [esp + 0110h]
lea eax, [esp + 0A0h]
push eax
lea ecx, [esp + 01E0h]
fstp dword ptr [esp + 020h]
mov dword ptr [esp + 028h], edx
push ecx
fadd dword ptr [esp + 011Ch]
lea edx, [esp + 024h]
fld dword ptr [esp + 024h]
push edx
fadd dword ptr [esp + 0128h]
lea eax, [esp + 0110h]
fxch st(1)
push eax
fadd dword ptr [esp + 0130h]
fstp dword ptr [esp + 030h]
fadd dword ptr [esp + 0138h]
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 013Ch]
fxch st(1)
fmul dword ptr ds:[unk_858c84]
fstp dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_858c84]
fstp dword ptr [esp + 030h]
call near ptr sub_5f1750
lea ecx, [esp + 0B0h]
push ecx
lea edx, [esp + 01F0h]
push edx
push edi
call near ptr sub_5f1450
mov edx, dword ptr [esp + 0234h]
lea ecx, [esp + 0120h]
push ecx
mov edi, eax
mov eax, dword ptr [esi + 8]
push edx
push eax
mov dword ptr [esp + 080h], eax
call near ptr sub_5f1fa0
fld dword ptr [esp + 0130h]
fld dword ptr [esp + 012Ch]
mov ecx, dword ptr [esp + 080h]
fadd dword ptr [esp + 0138h]
lea edx, [esp + 0C8h]
push edx
lea eax, [esp + 0208h]
fstp dword ptr [esp + 048h]
mov dword ptr [esp + 050h], ecx
push eax
fadd dword ptr [esp + 0144h]
lea ecx, [esp + 04Ch]
fld dword ptr [esp + 04Ch]
push ecx
fadd dword ptr [esp + 0150h]
lea edx, [esp + 0138h]
fxch st(1)
fadd dword ptr [esp + 0154h]
fstp dword ptr [esp + 054h]
fadd dword ptr [esp + 015Ch]
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 0160h]
fxch st(1)
fmul dword ptr ds:[unk_858c84]
fstp dword ptr [esp + 050h]
fmul dword ptr ds:[unk_858c84]
fstp dword ptr [esp + 054h]
push edx
call near ptr sub_5f1750
add esp, 044h
lea eax, [esp + 094h]
push eax
lea ecx, [esp + 01D4h]
push ecx
push esi
call near ptr sub_5f1450
add esp, 0Ch
cmp edi, eax
jne short loc_5f5a04
mov edx, dword ptr [ebp]
xor ecx, ecx
dec edx
test edx, edx
jle short loc_5f5a01
lea eax, [ebp + 4]
jmp short loc_5f59e0
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_5f59e0:
lea edx, [eax + 0Ch]
mov edi, dword ptr [edx]
mov esi, eax
mov dword ptr [esi], edi
mov edi, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esi + 4], edi
mov dword ptr [esi + 8], edx
mov edx, dword ptr [ebp]
inc ecx
add eax, 0Ch
dec edx
cmp ecx, edx
jl short loc_5f59e0
loc_5f5a01:
dec dword ptr [ebp]
loc_5f5a04:
mov esi, dword ptr [ebp]
dec esi
xor eax, eax
cmp ebx, 1
setne al
pop edi
mov dword ptr [ebp], esi
pop esi
pop ebp
pop ebx
inc eax
add esp, 01F0h
ret
loc_5f5a1f:
pop edi
pop esi
pop ebp
xor eax, eax
pop ebx
add esp, 01F0h
ret
db 090h,090h,090h,090h
.text ends
end
