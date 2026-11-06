.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN9CPhysical14ApplyMoveForceE7CVector:near
extern _ZN9CPhysical14ApplyTurnForceE7CVectorS0_:near
extern _rand:near
extern fMinusOne:byte
extern fOne:byte
extern fZero:byte
extern g_blendDistInv_:byte
extern unk_858a48:byte
extern unk_858b1c:byte
extern unk_858b4c:byte
extern unk_858b58:byte
extern unk_858b8c:byte
extern unk_858c58:byte
extern unk_858c7c:byte
extern unk_858cc4:byte
extern unk_858cc8:byte
extern unk_85901c:byte
extern unk_8d34c8:byte
extern unk_8d34cc:byte
extern unk_8d34d0:byte
extern unk_c1cdaf:byte
extern unk_c1cdb0:byte
extern unk_c1cdb1:byte
extern unk_c1cdb2:byte
extern unk_c2b9cc:byte
public sub_6d73b0
public loc_6d7409
public loc_6d742f
public loc_6d7447
public loc_6d744e
public loc_6d7464
public loc_6d746a
public loc_6d7496
public loc_6d751a
public loc_6d7524
public loc_6d7581
public loc_6d7585
public loc_6d75bf
public loc_6d75ec
public loc_6d7637
public loc_6d7698
public loc_6d76c4
public loc_6d76e5
public loc_6d76eb
public loc_6d771a
public loc_6d772f
public loc_6d774c
public loc_6d774e
public loc_6d77a1
public loc_6d77a7
public loc_6d77bf
public loc_6d77f1
public loc_6d781a
public loc_6d784d
public loc_6d786f
public loc_6d7a47
public loc_6d7b1c
public loc_6d7bb2
.text segment byte public use32 'CODE'
sub_6d73b0:
sub esp, 040h
fld dword ptr ds:[fZero]
push ebx
push ebp
mov ebp, dword ptr [esp + 04Ch]
fld dword ptr [ebp + 4]
push esi
push edi
mov edi, ecx
mov ecx, dword ptr [esp + 05Ch]
fmul dword ptr [ecx + 4]
mov dword ptr [esp + 010h], 0
fld dword ptr [ecx + 8]
fmul dword ptr [ebp + 8]
faddp st(1), st(0)
fld dword ptr [ebp]
fmul dword ptr [ecx]
faddp st(1), st(0)
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 06Ch]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp short loc_6d7409
mov byte ptr ds:[unk_c1cdb2], 1
mov byte ptr ds:[unk_c1cdb1], 0
jmp short loc_6d7447
loc_6d7409:
fld dword ptr [esp + 068h]
mov byte ptr ds:[unk_c1cdb2], 0
fcomp dword ptr ds:[fZero]
mov byte ptr ds:[unk_c1cdb1], 1
fnstsw ax
test ah, 044h
jp short loc_6d742f
mov byte ptr ds:[unk_c1cdb1], 0
loc_6d742f:
fld dword ptr [esp + 068h]
mov byte ptr ds:[unk_c1cdb0], 1
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jnp short loc_6d744e
loc_6d7447:
mov byte ptr ds:[unk_c1cdb0], 0
loc_6d744e:
mov ebx, dword ptr [esp + 080h]
cmp dword ptr [ebx], 0
je short loc_6d7464
mov dl, 1
mov byte ptr ds:[unk_c1cdaf], dl
jmp short loc_6d746a
loc_6d7464:
mov dl, byte ptr ds:[unk_c1cdaf]
loc_6d746a:
test dl, dl
mov dword ptr [ebx], 0
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr [esp + 070h]
fstp dword ptr [esp + 070h]
je short loc_6d7496
fld dword ptr [esp + 070h]
mov eax, dword ptr [edi + 0384h]
fmul dword ptr [eax + 0A4h]
fstp dword ptr [esp + 070h]
loc_6d7496:
mov eax, dword ptr [esp + 084h]
cmp eax, 2
mov esi, dword ptr [esp + 058h]
je near ptr loc_6d7585
cmp eax, 3
je near ptr loc_6d7585
fld dword ptr [esi + 8]
fmul dword ptr [ecx + 8]
fld dword ptr [esi + 4]
fmul dword ptr [ecx + 4]
faddp st(1), st(0)
fld dword ptr [esi]
fmul dword ptr [ecx]
faddp st(1), st(0)
fst dword ptr [esp + 05Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_6d7585
cmp word ptr [esp + 088h], 1
fstp st(0)
fstp st(0)
fild dword ptr [esp + 064h]
fdivr dword ptr [esp + 05Ch]
fchs
fst dword ptr [esp + 058h]
jne near ptr loc_6d7581
fstp st(0)
fld dword ptr [esp + 054h]
fcomp dword ptr ds:[unk_8d34cc]
fnstsw ax
test ah, 5
jp short loc_6d751a
mov ecx, dword ptr [esp + 054h]
mov dword ptr [esp + 05Ch], ecx
jmp short loc_6d7524
loc_6d751a:
mov edx, dword ptr ds:[unk_8d34cc]
mov dword ptr [esp + 05Ch], edx
loc_6d7524:
fld dword ptr ds:[unk_8d34c8]
mov eax, dword ptr ds:[unk_8d34c8]
fmul dword ptr ds:[fMinusOne]
mov dword ptr [esp + 084h], eax
fstp dword ptr [esp + 088h]
call near ptr _rand
mov dl, byte ptr ds:[unk_c1cdaf]
mov dword ptr [esp + 080h], eax
fild dword ptr [esp + 080h]
fmul dword ptr ds:[unk_858c7c]
fld dword ptr [esp + 084h]
fsub dword ptr [esp + 088h]
fmulp st(1), st(0)
fadd dword ptr [esp + 088h]
fmul dword ptr [esp + 05Ch]
fadd dword ptr [esp + 058h]
loc_6d7581:
fld dword ptr [esp + 06Ch]
loc_6d7585:
mov al, byte ptr ds:[unk_c1cdb1]
test al, al
je short loc_6d75ec
mov ecx, dword ptr [esp + 068h]
fstp st(0)
fcom dword ptr ds:[fZero]
mov dword ptr [esp + 010h], ecx
fnstsw ax
test ah, 041h
jne short loc_6d75bf
fcom dword ptr [esp + 070h]
fnstsw ax
test ah, 041h
jne near ptr loc_6d774e
fstp st(0)
fld dword ptr [esp + 070h]
jmp near ptr loc_6d774e
loc_6d75bf:
fld dword ptr [esp + 070h]
fchs
fstp dword ptr [esp + 088h]
fcom dword ptr [esp + 088h]
fnstsw ax
test ah, 5
jp near ptr loc_6d774e
fstp st(0)
fld dword ptr [esp + 088h]
jmp near ptr loc_6d774e
loc_6d75ec:
fld dword ptr [esp + 054h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_6d774c
fild dword ptr [esp + 064h]
mov al, byte ptr ds:[unk_c1cdb2]
test al, al
fdivr dword ptr [esp + 054h]
fchs
fstp dword ptr [esp + 010h]
jne near ptr loc_6d76eb
fld dword ptr [edi + 049Ch]
fcomp dword ptr ds:[fZero]
fld dword ptr [edi + 049Ch]
fnstsw ax
test ah, 5
jp short loc_6d7637
fchs
loc_6d7637:
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 5
jp near ptr loc_6d76eb
cmp dword ptr [edi + 0594h], 0Ah
jne short loc_6d7698
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_85901c]
fnstsw ax
test ah, 041h
jne near ptr loc_6d76eb
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[g_blendDistInv_]
fnstsw ax
test ah, 5
jp short loc_6d76eb
mov eax, dword ptr [edi + 0384h]
fstp st(0)
fld dword ptr ds:[unk_c2b9cc]
fmul dword ptr ds:[unk_858b8c]
fld dword ptr [eax + 4]
fadd dword ptr ds:[unk_858a48]
fdivp st(1), st(0)
jmp short loc_6d76eb
loc_6d7698:
mov eax, dword ptr [edi + 0590h]
fstp st(0)
cmp eax, 9
mov ecx, dword ptr [edi + 0384h]
jne short loc_6d76c4
fld dword ptr ds:[unk_c2b9cc]
fmul dword ptr ds:[unk_858cc8]
fld dword ptr [ecx + 4]
fadd dword ptr ds:[unk_858a48]
fdivp st(1), st(0)
jmp short loc_6d76eb
loc_6d76c4:
fld dword ptr [ecx + 4]
fcomp dword ptr ds:[unk_858b58]
fld dword ptr ds:[unk_c2b9cc]
fdiv dword ptr [ecx + 4]
fnstsw ax
test ah, 5
jnp short loc_6d76e5
cmp word ptr [edi + 022h], 01B9h
jne short loc_6d76eb
loc_6d76e5:
fmul dword ptr ds:[unk_858cc4]
loc_6d76eb:
fcom dword ptr [esp + 070h]
fnstsw ax
test ah, 041h
jp short loc_6d772f
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6d771a
fld dword ptr [esp + 010h]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_6d774c
fstp dword ptr [esp + 010h]
jmp short loc_6d774e
loc_6d771a:
fchs
fld dword ptr [esp + 010h]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_6d774c
fstp dword ptr [esp + 010h]
jmp short loc_6d774e
loc_6d772f:
fstp st(0)
fld dword ptr [esp + 054h]
fabs
fcomp dword ptr ds:[unk_858b4c]
fnstsw ax
test ah, 041h
jne short loc_6d774e
mov dword ptr [ebx], 3
jmp short loc_6d774e
loc_6d774c:
fstp st(0)
loc_6d774e:
fld dword ptr [esp + 070h]
fmul dword ptr [esp + 070h]
fstp dword ptr [esp + 06Ch]
fld st(0)
fmul st(0), st(1)
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 010h]
faddp st(1), st(0)
fst dword ptr [esp + 088h]
fcomp dword ptr [esp + 06Ch]
fnstsw ax
test ah, 041h
jne short loc_6d77f1
cmp dword ptr [ebx], 3
je short loc_6d77a7
mov al, byte ptr ds:[unk_c1cdb1]
test al, al
je short loc_6d77a1
fld dword ptr [esp + 054h]
fcomp dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 5
jp short loc_6d77a1
mov dword ptr [ebx], 1
jmp short loc_6d77a7
loc_6d77a1:
mov dword ptr [ebx], 2
loc_6d77a7:
test dl, dl
mov eax, dword ptr [edi + 0384h]
fld dword ptr [eax + 0A4h]
je short loc_6d77bf
fstp st(0)
fld dword ptr ds:[fOne]
loc_6d77bf:
fld dword ptr [esp + 088h]
fsqrt
fdivp st(1), st(0)
fmul dword ptr [esp + 070h]
fld dword ptr [esp + 010h]
fmul st(0), st(1)
fstp dword ptr [esp + 010h]
fmulp st(1), st(0)
fld dword ptr [esp + 074h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp short loc_6d784d
fmul dword ptr [esp + 074h]
jmp short loc_6d784d
loc_6d77f1:
fld dword ptr [esp + 074h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp short loc_6d784d
test dl, dl
jne short loc_6d781a
fld dword ptr [esp + 074h]
mov ecx, dword ptr [edi + 0384h]
fmul dword ptr [ecx + 0A4h]
fstp dword ptr [esp + 074h]
loc_6d781a:
fld dword ptr [esp + 06Ch]
fmul dword ptr [esp + 074h]
fmul dword ptr [esp + 074h]
fcomp dword ptr [esp + 088h]
fnstsw ax
test ah, 5
jp short loc_6d784d
fld dword ptr [esp + 070h]
fmul dword ptr [esp + 074h]
fld dword ptr [esp + 088h]
fsqrt
fxch st(1)
fxch st(1)
fdivp st(1), st(0)
fmulp st(1), st(0)
loc_6d784d:
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_6d786f
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_6d7bb2
loc_6d786f:
fld dword ptr [esp + 010h]
fmul dword ptr [ebp]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 010h]
fmul dword ptr [ebp + 4]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 010h]
fmul dword ptr [ebp + 8]
fstp dword ptr [esp + 028h]
fld st(0)
fmul dword ptr [esi]
fstp dword ptr [esp + 02Ch]
fld st(0)
fmul dword ptr [esi + 4]
fstp dword ptr [esp + 030h]
fmul dword ptr [esi + 8]
fld dword ptr [esp + 02Ch]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 014h]
mov edx, dword ptr [esp + 014h]
fld dword ptr [esp + 030h]
mov dword ptr [esp + 020h], edx
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 018h]
mov eax, dword ptr [esp + 018h]
fadd dword ptr [esp + 028h]
mov dword ptr [esp + 024h], eax
fstp dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [esp + 028h], ecx
lea ecx, [esp + 020h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 01Ch]
mov esi, dword ptr [esp + 060h]
fld dword ptr [esp + 018h]
mov edx, dword ptr [edi + 08Ch]
fmul dword ptr [esp + 018h]
lea eax, [esp + 020h]
push eax
lea ecx, [esp + 048h]
faddp st(1), st(0)
push esi
fld dword ptr [esp + 01Ch]
push ecx
fmul dword ptr [esp + 020h]
mov dword ptr [esp + 07Ch], edx
faddp st(1), st(0)
fsqrt
fstp dword ptr [esp + 094h]
call near ptr _Z12CrossProductRK7CVectorS1_
fld dword ptr [esp + 07Ch]
fmul dword ptr [esp + 094h]
fld dword ptr [eax + 8]
fld dword ptr [eax + 4]
fld dword ptr [eax]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fdiv dword ptr [edi + 090h]
fld dword ptr ds:[fOne]
fdiv dword ptr [edi + 08Ch]
faddp st(1), st(0)
fdivr dword ptr ds:[fOne]
fmul dword ptr [esp + 094h]
mov edx, esp
fstp st(3)
fstp st(0)
fstp st(0)
fld dword ptr [esp + 02Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 038h]
mov eax, dword ptr [esp + 038h]
fld dword ptr [esp + 030h]
mov dword ptr [edx], eax
fmul st(0), st(2)
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 03Ch]
fmul st(0), st(2)
mov dword ptr [edx + 4], ecx
mov ecx, edi
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 040h]
fmul st(0), st(1)
mov dword ptr [edx + 8], eax
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 030h]
fmul st(0), st(1)
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 034h]
fmul st(0), st(1)
fstp dword ptr [esp + 028h]
fstp st(0)
fstp st(0)
call near ptr _ZN9CPhysical14ApplyMoveForceE7CVector
mov eax, dword ptr [edi + 014h]
fld dword ptr [esp + 01Ch]
fmul dword ptr [eax + 8]
mov cl, byte ptr [esp + 078h]
cmp cl, 1
fld dword ptr [esp + 018h]
fmul dword ptr [eax + 4]
faddp st(1), st(0)
fld dword ptr [esp + 014h]
fmul dword ptr [eax]
faddp st(1), st(0)
fstp dword ptr [esp + 088h]
fld dword ptr [eax + 4]
fmul dword ptr [esi + 4]
fld dword ptr [eax + 8]
fmul dword ptr [esi + 8]
faddp st(1), st(0)
fld dword ptr [esi]
fmul dword ptr [eax]
faddp st(1), st(0)
fstp dword ptr [esp + 070h]
fld dword ptr [eax + 014h]
fmul dword ptr [esi + 4]
fld dword ptr [eax + 018h]
fmul dword ptr [esi + 8]
faddp st(1), st(0)
fld dword ptr [esi]
fmul dword ptr [eax + 010h]
faddp st(1), st(0)
fstp dword ptr [esp + 074h]
jne short loc_6d7a47
mov cl, byte ptr ds:[unk_c1cdb2]
test cl, cl
jne near ptr loc_6d7b1c
mov cl, byte ptr ds:[unk_c1cdb0]
test cl, cl
jne near ptr loc_6d7b1c
loc_6d7a47:
fld dword ptr [esp + 070h]
sub esp, 0Ch
fmul dword ptr [eax]
mov ecx, esp
fld dword ptr [esp + 07Ch]
sub esp, 0Ch
fmul dword ptr [eax + 4]
fld dword ptr [esp + 088h]
fmul dword ptr [eax + 8]
fstp dword ptr [esp + 058h]
fld dword ptr [esi]
fsub st(0), st(2)
fstp dword ptr [esp + 044h]
mov edx, dword ptr [esp + 044h]
fld dword ptr [esi + 4]
mov dword ptr [ecx], edx
fsub st(0), st(1)
fstp dword ptr [esp + 048h]
fstp st(0)
fstp st(0)
fld dword ptr [esi + 8]
fsub dword ptr [esp + 058h]
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 0A0h]
mov edx, dword ptr [esp + 04Ch]
fmul dword ptr [eax]
fld dword ptr [esp + 0A0h]
fmul dword ptr [eax + 4]
fld dword ptr [esp + 0A0h]
fmul dword ptr [eax + 8]
mov eax, dword ptr [esp + 048h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 02Ch]
mov eax, esp
fsub st(0), st(2)
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 030h]
fsub st(0), st(1)
fstp st(2)
fstp st(0)
fld dword ptr [esp + 034h]
fsub dword ptr [esp + 058h]
fld dword ptr [esp + 05Ch]
fmul dword ptr ds:[unk_8d34d0]
fstp dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 02Ch]
fxch st(1)
mov dword ptr [eax], ecx
fmul dword ptr ds:[unk_8d34d0]
fstp dword ptr [esp + 030h]
mov edx, dword ptr [esp + 030h]
fmul dword ptr ds:[unk_8d34d0]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 034h]
mov dword ptr [eax + 8], ecx
mov ecx, edi
call near ptr _ZN9CPhysical14ApplyTurnForceE7CVectorS0_
loc_6d7b1c:
mov eax, dword ptr [edi + 014h]
fld dword ptr [esp + 074h]
fmul dword ptr [eax + 010h]
sub esp, 0Ch
mov edx, esp
sub esp, 0Ch
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 08Ch]
fmul dword ptr [eax + 014h]
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 08Ch]
mov ecx, dword ptr [esp + 048h]
fmul dword ptr [eax + 018h]
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 0A0h]
fmul dword ptr [eax]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 0A0h]
fmul dword ptr [eax + 4]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 0A0h]
fmul dword ptr [eax + 8]
mov eax, dword ptr [esp + 044h]
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 04Ch]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
mov edx, dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 030h]
mov ecx, esp
mov dword ptr [ecx], edx
fstp dword ptr [esp + 034h]
mov edx, dword ptr [esp + 034h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov ecx, edi
call near ptr _ZN9CPhysical14ApplyTurnForceE7CVectorS0_
pop edi
pop esi
pop ebp
pop ebx
add esp, 040h
ret 038h
loc_6d7bb2:
pop edi
fstp st(0)
pop esi
pop ebp
pop ebx
add esp, 040h
ret 038h
db 090h,090h
.text ends
end
