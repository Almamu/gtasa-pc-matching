.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN17ProcSurfaceInfo_c9AddObjectE7CVectorS0_h:near
extern _ZN7CVector9NormaliseEv:near
extern __ftol2:near
extern _rand:near
extern _srand:near
extern fOne:byte
extern fZero:byte
extern sub_5a2f80:near
extern unk_858b8c:byte
extern unk_858c7c:byte
extern unk_867028:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
public _ZN17ProcSurfaceInfo_c10AddObjectsEP12CPlantLocTri
public loc_5a38bf
public loc_5a38c4
public loc_5a3904
public loc_5a399c
public loc_5a399e
public loc_5a39b3
public loc_5a39c5
public loc_5a39c8
public loc_5a39dd
public loc_5a39ec
public loc_5a39ee
public loc_5a3a03
public loc_5a3a15
public loc_5a3a18
public loc_5a3a27
public loc_5a3af0
public loc_5a3b07
public loc_5a3be1
public loc_5a3bfb
public loc_5a3c23
public loc_5a3ca0
public loc_5a3ccc
public loc_5a3ddb
public loc_5a3dfa
public loc_5a3e03
.text segment byte public use32 'CODE'
_ZN17ProcSurfaceInfo_c10AddObjectsEP12CPlantLocTri:
sub esp, 07Ch
push ebx
push ebp
push esi
mov esi, dword ptr [esp + 08Ch]
fld dword ptr [esi]
lea ebx, [esi + 0Ch]
fadd dword ptr [ebx]
lea ebp, [esi + 018h]
fld dword ptr [ebx + 4]
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
fadd dword ptr [esi + 4]
fld dword ptr [ebx + 8]
push edi
fadd dword ptr [esi + 8]
mov edi, ecx
fstp dword ptr [esp + 07Ch]
fxch st(1)
fadd dword ptr [ebp]
fstp dword ptr [esp + 068h]
fadd dword ptr [ebp + 4]
fld dword ptr [esp + 07Ch]
fadd dword ptr [ebp + 8]
fld dword ptr [esp + 068h]
fmul dword ptr ds:[unk_867028]
fstp dword ptr [esp + 038h]
fxch st(1)
fmul dword ptr ds:[unk_867028]
fstp dword ptr [esp + 03Ch]
fmul dword ptr ds:[unk_867028]
fstp dword ptr [esp + 040h]
je short loc_5a38bf
add eax, 030h
jmp short loc_5a38c4
loc_5a38bf:
mov eax, offset unk_b6f02c
loc_5a38c4:
fld dword ptr [eax]
fsub dword ptr [esp + 038h]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 03Ch]
fld dword ptr [eax + 8]
fsub dword ptr [esp + 040h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fcomp dword ptr [edi + 010h]
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 5
fstp st(0)
jp short loc_5a3904
xor eax, eax
pop edi
pop esi
pop ebp
pop ebx
add esp, 07Ch
ret 4
loc_5a3904:
fld dword ptr [ebx]
lea eax, [esp + 038h]
fsub dword ptr [esi]
push eax
lea ecx, [esp + 06Ch]
push ecx
fstp dword ptr [esp + 040h]
lea edx, [esp + 034h]
fld dword ptr [ebx + 4]
push edx
fsub dword ptr [esi + 4]
fstp dword ptr [esp + 048h]
fld dword ptr [ebx + 8]
fsub dword ptr [esi + 8]
fstp dword ptr [esp + 04Ch]
fld dword ptr [ebp]
fsub dword ptr [ebx]
fstp dword ptr [esp + 050h]
fld dword ptr [ebp + 4]
fsub dword ptr [ebx + 4]
fstp dword ptr [esp + 054h]
fld dword ptr [ebp + 8]
fsub dword ptr [ebx + 8]
fstp dword ptr [esp + 058h]
fld dword ptr [ebp]
fsub dword ptr [esi]
fstp dword ptr [esp + 074h]
fld dword ptr [ebp + 4]
fsub dword ptr [esi + 4]
fstp dword ptr [esp + 078h]
fld dword ptr [ebp + 8]
fsub dword ptr [esi + 8]
fstp dword ptr [esp + 07Ch]
call near ptr _Z12CrossProductRK7CVectorS1_
fld dword ptr [edi + 038h]
fcomp dword ptr ds:[fZero]
add esp, 0Ch
mov dword ptr [esp + 018h], 0
fnstsw ax
test ah, 044h
jnp near ptr loc_5a3c23
fld dword ptr [esi]
fcomp dword ptr [ebx]
fnstsw ax
test ah, 5
jp short loc_5a399c
fld dword ptr [esi]
jmp short loc_5a399e
loc_5a399c:
fld dword ptr [ebx]
loc_5a399e:
fst dword ptr [esp + 014h]
fcomp dword ptr [ebp]
fnstsw ax
test ah, 5
jnp short loc_5a39b3
mov eax, dword ptr [ebp]
mov dword ptr [esp + 014h], eax
loc_5a39b3:
fld dword ptr [esi + 4]
fcomp dword ptr [esi + 010h]
fnstsw ax
test ah, 5
jp short loc_5a39c5
fld dword ptr [esi + 4]
jmp short loc_5a39c8
loc_5a39c5:
fld dword ptr [esi + 010h]
loc_5a39c8:
fst dword ptr [esp + 01Ch]
fcomp dword ptr [esi + 01Ch]
fnstsw ax
test ah, 5
jnp short loc_5a39dd
mov ecx, dword ptr [esi + 01Ch]
mov dword ptr [esp + 01Ch], ecx
loc_5a39dd:
fld dword ptr [esi]
fcomp dword ptr [ebx]
fnstsw ax
test ah, 041h
jne short loc_5a39ec
fld dword ptr [esi]
jmp short loc_5a39ee
loc_5a39ec:
fld dword ptr [ebx]
loc_5a39ee:
fst dword ptr [esp + 010h]
fcomp dword ptr [ebp]
fnstsw ax
test ah, 041h
je short loc_5a3a03
mov edx, dword ptr [ebp]
mov dword ptr [esp + 010h], edx
loc_5a3a03:
fld dword ptr [esi + 4]
fcomp dword ptr [esi + 010h]
fnstsw ax
test ah, 041h
jne short loc_5a3a15
fld dword ptr [esi + 4]
jmp short loc_5a3a18
loc_5a3a15:
fld dword ptr [esi + 010h]
loc_5a3a18:
fcom dword ptr [esi + 01Ch]
fnstsw ax
test ah, 041h
je short loc_5a3a27
fstp st(0)
fld dword ptr [esi + 01Ch]
loc_5a3a27:
fld dword ptr ds:[fOne]
fdiv dword ptr [edi + 8]
fld dword ptr [esp + 014h]
fmul st(0), st(1)
call near ptr __ftol2
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 020h]
fmul dword ptr [edi + 8]
call near ptr __ftol2
fld dword ptr [esp + 010h]
fmul st(0), st(1)
mov dword ptr [esp + 014h], eax
call near ptr __ftol2
inc eax
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 020h]
fmul dword ptr [edi + 8]
call near ptr __ftol2
fld dword ptr [esp + 01Ch]
fmul st(0), st(1)
mov dword ptr [esp + 024h], eax
call near ptr __ftol2
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 020h]
fmul dword ptr [edi + 8]
call near ptr __ftol2
fmul st(0), st(1)
mov dword ptr [esp + 01Ch], eax
call near ptr __ftol2
fstp st(0)
inc eax
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 020h]
fmul dword ptr [edi + 8]
call near ptr __ftol2
lea ecx, [esp + 02Ch]
mov dword ptr [esp + 028h], eax
call near ptr _ZN7CVector9NormaliseEv
fild dword ptr [esp + 014h]
fstp dword ptr [esp + 010h]
fild dword ptr [esp + 024h]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 010h]
fcomp dword ptr [esp + 020h]
fnstsw ax
test ah, 5
jp near ptr loc_5a3e03
fild dword ptr [esp + 01Ch]
fstp dword ptr [esp + 024h]
fild dword ptr [esp + 028h]
fstp dword ptr [esp + 01Ch]
jmp short loc_5a3af0
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_5a3af0:
fld dword ptr [esp + 024h]
fst dword ptr [esp + 014h]
fcomp dword ptr [esp + 01Ch]
fnstsw ax
test ah, 5
jp near ptr loc_5a3bfb
loc_5a3b07:
mov edx, dword ptr [esp + 02Ch]
lea eax, [esp + 028h]
push eax
mov eax, dword ptr [esp + 034h]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 044h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
sub esp, 0Ch
mov ecx, esp
mov eax, ebp
mov edx, dword ptr [eax]
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
sub esp, 0Ch
mov edx, esp
mov ecx, ebx
mov eax, dword ptr [ecx]
mov dword ptr [edx], eax
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [edx + 4], eax
mov dword ptr [edx + 8], ecx
sub esp, 0Ch
mov eax, esp
mov edx, esi
mov ecx, dword ptr [edx]
mov dword ptr [eax], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [eax + 4], ecx
mov ecx, dword ptr [esp + 044h]
mov dword ptr [eax + 8], edx
mov eax, dword ptr [esp + 048h]
push eax
push ecx
mov ecx, edi
call near ptr sub_5a2f80
test al, al
je short loc_5a3be1
mov edx, dword ptr [esp + 010h]
mov eax, dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 028h]
mov dword ptr [esp + 044h], edx
xor edx, edx
mov dl, byte ptr [esi + 047h]
mov dword ptr [esp + 048h], eax
mov dword ptr [esp + 04Ch], ecx
mov ecx, dword ptr [esp + 02Ch]
push edx
mov edx, dword ptr [esp + 034h]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 044h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov eax, dword ptr [esp + 054h]
mov ecx, dword ptr [esp + 058h]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 068h]
mov dword ptr [edx + 4], ecx
mov ecx, edi
mov dword ptr [edx + 8], eax
call near ptr _ZN17ProcSurfaceInfo_c9AddObjectE7CVectorS0_h
test eax, eax
je short loc_5a3be1
inc dword ptr [esp + 018h]
mov dword ptr [eax + 0Ch], esi
loc_5a3be1:
fld dword ptr [esp + 014h]
fadd dword ptr [edi + 8]
fst dword ptr [esp + 014h]
fcomp dword ptr [esp + 01Ch]
fnstsw ax
test ah, 5
jnp near ptr loc_5a3b07
loc_5a3bfb:
fld dword ptr [esp + 010h]
fadd dword ptr [edi + 8]
fst dword ptr [esp + 010h]
fcomp dword ptr [esp + 020h]
fnstsw ax
test ah, 5
jnp near ptr loc_5a3af0
mov eax, dword ptr [esp + 018h]
pop edi
pop esi
pop ebp
pop ebx
add esp, 07Ch
ret 4
loc_5a3c23:
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 034h]
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 030h]
faddp st(1), st(0)
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 02Ch]
faddp st(1), st(0)
fsqrt
fmul dword ptr ds:[unk_858b8c]
fmul dword ptr [edi + 0Ch]
fstp dword ptr [esp + 010h]
fld dword ptr [esi + 020h]
fadd dword ptr [esi + 01Ch]
fadd dword ptr [ebp]
fld dword ptr [esi + 014h]
fadd dword ptr [esi + 010h]
fadd dword ptr [ebx]
faddp st(1), st(0)
fld dword ptr [esi + 8]
fadd dword ptr [esi + 4]
fadd dword ptr [esi]
faddp st(1), st(0)
fiadd dword ptr [edi + 4]
call near ptr __ftol2
mov ebx, eax
call near ptr _rand
push ebx
mov ebp, eax
call near ptr _srand
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
add esp, 4
fnstsw ax
test ah, 041h
jne near ptr loc_5a3dfa
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_5a3ca0:
fld dword ptr ds:[fOne]
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp short loc_5a3ccc
fstp st(0)
call near ptr _rand
mov dword ptr [esp + 028h], eax
fild dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858c7c]
loc_5a3ccc:
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jp near ptr loc_5a3ddb
call near ptr _rand
mov dword ptr [esp + 028h], eax
fild dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858c7c]
fstp dword ptr [esp + 014h]
call near ptr _rand
mov dword ptr [esp + 028h], eax
fild dword ptr [esp + 028h]
lea ecx, [esp + 02Ch]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 044h]
fmul st(0), st(1)
fld dword ptr [esp + 048h]
fmul st(0), st(2)
fstp dword ptr [esp + 078h]
fld dword ptr [esp + 04Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 07Ch]
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 088h]
fxch st(1)
fadd dword ptr [esi]
fstp dword ptr [esp + 050h]
fadd dword ptr [esi + 4]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 088h]
fadd dword ptr [esi + 8]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 050h]
fadd st(0), st(1)
fstp dword ptr [esp + 05Ch]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 078h]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 07Ch]
fstp dword ptr [esp + 064h]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esp + 02Ch]
xor ecx, ecx
mov cl, byte ptr [esi + 047h]
push ecx
mov ecx, dword ptr [esp + 034h]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 044h]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
mov edx, dword ptr [esp + 06Ch]
mov eax, dword ptr [esp + 070h]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 080h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov ecx, edi
call near ptr _ZN17ProcSurfaceInfo_c9AddObjectE7CVectorS0_h
test eax, eax
je short loc_5a3ddb
inc dword ptr [esp + 018h]
mov dword ptr [eax + 0Ch], esi
loc_5a3ddb:
fld dword ptr [esp + 010h]
fsub dword ptr ds:[fOne]
fst dword ptr [esp + 010h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je near ptr loc_5a3ca0
loc_5a3dfa:
push ebp
call near ptr _srand
add esp, 4
loc_5a3e03:
mov eax, dword ptr [esp + 018h]
pop edi
pop esi
pop ebp
pop ebx
add esp, 07Ch
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
