.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern _ZmlRK7CMatrixRK7CVector:near
extern fZero:byte
extern unk_858f34:byte
extern unk_858f48:byte
public sub_699ff0
public loc_69a011
public loc_69a130
public loc_69a180
public loc_69a198
public loc_69a1ac
public loc_69a1c0
public loc_69a31e
public loc_69a32e
.text segment byte public use32 'CODE'
sub_699ff0:
fld dword ptr [esp + 010h]
sub esp, 070h
push esi
mov esi, dword ptr [esp + 088h]
fsub dword ptr [esi + 038h]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_69a011
fchs
loc_69a011:
fcomp dword ptr ds:[unk_858f48]
fnstsw ax
test ah, 5
jp near ptr loc_69a32e
push ebx
push ebp
push edi
mov edi, dword ptr [esp + 09Ch]
mov eax, dword ptr [edi]
mov ecx, dword ptr [edi + 4]
lea edx, [esp + 028h]
push edx
mov dword ptr [esp + 02Ch], eax
lea eax, [esp + 038h]
push esi
push eax
mov dword ptr [esp + 038h], ecx
mov dword ptr [esp + 03Ch], 0
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov ebx, dword ptr [esp + 0ACh]
mov dword ptr [esp + 05Ch], ecx
mov ecx, dword ptr [edi]
mov dword ptr [esp + 064h], eax
lea eax, [esp + 034h]
push eax
mov dword ptr [esp + 038h], ecx
mov dword ptr [esp + 064h], edx
mov edx, dword ptr [ebx + 4]
lea ecx, [esp + 044h]
push esi
push ecx
mov dword ptr [esp + 044h], edx
mov dword ptr [esp + 048h], 0
call near ptr _ZmlRK7CMatrixRK7CVector
mov edx, dword ptr [eax]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 074h], edx
mov edx, dword ptr [eax + 8]
mov eax, dword ptr [ebx]
mov dword ptr [esp + 07Ch], edx
lea edx, [esp + 040h]
push edx
mov dword ptr [esp + 044h], eax
mov dword ptr [esp + 07Ch], ecx
mov ecx, dword ptr [ebx + 4]
lea eax, [esp + 050h]
push esi
push eax
mov dword ptr [esp + 050h], ecx
mov dword ptr [esp + 054h], 0
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 08Ch], ecx
mov ecx, dword ptr [ebx]
mov dword ptr [esp + 094h], eax
lea eax, [esp + 04Ch]
push eax
mov dword ptr [esp + 050h], ecx
mov dword ptr [esp + 094h], edx
mov edx, dword ptr [edi + 4]
lea ecx, [esp + 05Ch]
push esi
push ecx
mov dword ptr [esp + 05Ch], edx
mov dword ptr [esp + 060h], 0
call near ptr _ZmlRK7CMatrixRK7CVector
mov edx, dword ptr [eax]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 0A4h], edx
mov edx, dword ptr [eax + 8]
add esp, 030h
mov dword ptr [esp + 078h], ecx
mov dword ptr [esp + 07Ch], edx
xor eax, eax
lea ecx, [esp + 050h]
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_69a130:
fld dword ptr [ecx]
inc eax
fsub dword ptr [esp + 088h]
add ecx, 0Ch
cmp eax, 4
fld dword ptr [ecx - 8]
fsub dword ptr [esp + 08Ch]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fstp dword ptr [esp + eax*4 + 03Ch]
jl short loc_69a130
fld dword ptr [esp + 040h]
xor edi, edi
fld dword ptr [esp + 044h]
fcomp dword ptr [esp + 040h]
fnstsw ax
test ah, 5
jp short loc_69a180
fstp st(0)
mov edi, 1
fld dword ptr [esp + 044h]
loc_69a180:
fld dword ptr [esp + 048h]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_69a198
fstp st(0)
mov edi, 2
fld dword ptr [esp + 048h]
loc_69a198:
fld dword ptr [esp + 04Ch]
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_69a1ac
mov edi, 3
loc_69a1ac:
mov esi, dword ptr [esp + 084h]
xor ebx, ebx
lea ebp, [esp + 050h]
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_69a1c0:
cmp ebx, edi
je near ptr loc_69a31e
lea eax, [ebx - 2]
and eax, 3
cmp eax, edi
je near ptr loc_69a31e
cmp dword ptr [esi], 018h
jge near ptr loc_69a31e
fld dword ptr [esp + ebx*4 + 040h]
fcomp dword ptr [esp + 0A4h]
fnstsw ax
test ah, 5
jp near ptr loc_69a31e
mov ecx, ebp
mov edx, dword ptr [ecx]
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 014h], eax
lea eax, [edi - 2]
and eax, 3
lea eax, [eax + eax*2]
fld dword ptr [esp + eax*4 + 050h]
lea eax, [esp + eax*4 + 050h]
mov dword ptr [esp + 010h], edx
fsub dword ptr [esp + 010h]
mov dword ptr [esp + 018h], ecx
lea ecx, [esp + 01Ch]
fstp dword ptr [esp + 01Ch]
mov dword ptr [esp + 024h], 0
fld dword ptr [eax + 4]
fsub dword ptr [esp + 014h]
fstp dword ptr [esp + 020h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 01Ch]
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 020h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 018h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 088h]
fstp dword ptr [esp + 028h]
mov edx, dword ptr [esp + 028h]
fld dword ptr [esp + 014h]
mov dword ptr [esp + 01Ch], edx
fsub dword ptr [esp + 08Ch]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 018h]
mov eax, dword ptr [esp + 02Ch]
fsub dword ptr [esp + 090h]
mov dword ptr [esp + 020h], eax
fstp dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 030h]
mov dword ptr [esp + 024h], ecx
lea ecx, [esp + 01Ch]
mov dword ptr [esp + 024h], 0
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858f34]
mov eax, dword ptr [esi]
cmp eax, 018h
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858f34]
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858f34]
fstp dword ptr [esp + 03Ch]
fxch st(1)
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 03Ch]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
jge short loc_69a31e
mov ecx, dword ptr [esp + 010h]
lea edx, [eax + eax*2]
lea eax, [esi + edx*4 + 4]
mov edx, dword ptr [esp + 014h]
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 018h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
inc dword ptr [esi]
loc_69a31e:
inc ebx
add ebp, 0Ch
cmp ebx, 4
jl near ptr loc_69a1c0
pop edi
pop ebp
pop ebx
loc_69a32e:
pop esi
add esp, 070h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
