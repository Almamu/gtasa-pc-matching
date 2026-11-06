.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly:near
extern _ZN7CEntity11GetColModelEv:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CGeneral11GetATanOfXYEff:near
extern fOne:byte
extern unk_858c80:byte
public _ZN11CAutomobile19PlaceOnRoadProperlyEv
public loc_6af468
public loc_6af480
public loc_6af499
public loc_6af4b1
public loc_6af4c9
public loc_6af4cc
public loc_6af548
public loc_6af5a4
public loc_6af5e1
public loc_6af5e5
public loc_6af5f8
public loc_6af604
public loc_6af607
public loc_6af684
public loc_6af6e4
public loc_6af71d
public loc_6af725
public loc_6af734
public loc_6af8d5
public loc_6af8e2
public loc_6af904
.text segment byte public use32 'CODE'
_ZN11CAutomobile19PlaceOnRoadProperlyEv:
sub esp, 084h
push esi
mov esi, ecx
call near ptr _ZN7CEntity11GetColModelEv
mov eax, dword ptr [eax + 02Ch]
mov eax, dword ptr [eax + 010h]
mov ecx, dword ptr [eax + 4]
fld dword ptr [eax + 064h]
mov eax, dword ptr [esi + 014h]
fchs
test eax, eax
fstp dword ptr [esp + 8]
mov dword ptr [esp + 010h], ecx
lea edx, [eax + 010h]
mov ecx, dword ptr [edx]
mov dword ptr [esp + 02Ch], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 030h], ecx
mov dword ptr [esp + 034h], edx
lea ecx, [eax + 030h]
jne short loc_6af468
lea ecx, [esi + 4]
loc_6af468:
test eax, eax
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 8]
fsubr dword ptr [ecx]
lea ecx, [eax + 030h]
fstp dword ptr [esp + 020h]
jne short loc_6af480
lea ecx, [esi + 4]
loc_6af480:
test eax, eax
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 8]
fsubr dword ptr [ecx + 4]
lea ecx, [eax + 030h]
fstp dword ptr [esp + 024h]
jne short loc_6af499
lea ecx, [esi + 4]
loc_6af499:
test eax, eax
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 010h]
fadd dword ptr [ecx]
lea ecx, [eax + 030h]
fstp dword ptr [esp + 014h]
jne short loc_6af4b1
lea ecx, [esi + 4]
loc_6af4b1:
test eax, eax
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 010h]
fadd dword ptr [ecx + 4]
fstp dword ptr [esp + 018h]
je short loc_6af4c9
add eax, 030h
jmp short loc_6af4cc
loc_6af4c9:
lea eax, [esi + 4]
loc_6af4cc:
mov eax, dword ptr [eax + 8]
push ebx
push 0
push 0
push 0
push 0
push 0
push 0
push 1
lea ecx, [esp + 02Ch]
mov dword ptr [esp + 03Ch], eax
fld dword ptr [esp + 03Ch]
fadd dword ptr ds:[unk_858c80]
push ecx
lea edx, [esp + 074h]
push edx
push ecx
lea eax, [esp + 040h]
fstp dword ptr [esp]
push eax
xor bl, bl
call near ptr _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly
add esp, 02Ch
test al, al
je short loc_6af548
mov eax, dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 05Ch]
mov edx, dword ptr [esi + 01Ch]
mov dword ptr [esp + 8], ecx
mov dword ptr [esi + 048Ch], eax
xor edx, dword ptr [eax + 01Ch]
mov ecx, dword ptr [esi + 01Ch]
and edx, 040000000h
xor ecx, edx
mov dword ptr [esi + 01Ch], ecx
mov edx, dword ptr [eax + 01Ch]
xor edx, ecx
mov ecx, dword ptr [eax + 01Ch]
and edx, 07FFFFFFFh
xor edx, ecx
mov bl, 1
mov dword ptr [esi + 01Ch], edx
loc_6af548:
fld dword ptr [esp + 020h]
push 0
fsub dword ptr ds:[unk_858c80]
push 0
push 0
push 0
push 0
push 0
push 1
lea eax, [esp + 02Ch]
push eax
lea ecx, [esp + 074h]
push ecx
push ecx
lea edx, [esp + 040h]
fstp dword ptr [esp]
push edx
call near ptr _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly
add esp, 02Ch
test al, al
je short loc_6af5e1
test bl, bl
je short loc_6af5a4
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 8]
fabs
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 05Ch]
fabs
fxch st(1)
fxch st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_6af5e5
loc_6af5a4:
mov eax, dword ptr [esp + 05Ch]
mov ecx, dword ptr [esi + 01Ch]
mov dword ptr [esp + 8], eax
mov eax, dword ptr [esp + 010h]
mov dword ptr [esi + 048Ch], eax
xor ecx, dword ptr [eax + 01Ch]
mov ebx, dword ptr [esi + 01Ch]
and ecx, 040000000h
xor ebx, ecx
mov dword ptr [esi + 01Ch], ebx
mov edx, dword ptr [eax + 01Ch]
mov ecx, ebx
xor edx, ecx
mov ecx, dword ptr [eax + 01Ch]
and edx, 07FFFFFFFh
xor edx, ecx
mov dword ptr [esi + 01Ch], edx
jmp short loc_6af5e5
loc_6af5e1:
test bl, bl
je short loc_6af5f8
loc_6af5e5:
movzx ecx, byte ptr [esp + 079h]
mov eax, dword ptr [esp + 8]
mov dword ptr [esp + 020h], eax
mov dword ptr [esi + 0544h], ecx
loc_6af5f8:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_6af604
add eax, 030h
jmp short loc_6af607
loc_6af604:
lea eax, [esi + 4]
loc_6af607:
mov edx, dword ptr [eax + 8]
push 0
push 0
push 0
push 0
push 0
push 0
push 1
mov dword ptr [esp + 048h], edx
fld dword ptr [esp + 048h]
fadd dword ptr ds:[unk_858c80]
lea eax, [esp + 02Ch]
push eax
lea ecx, [esp + 074h]
push ecx
push ecx
lea edx, [esp + 04Ch]
fstp dword ptr [esp]
push edx
xor bl, bl
call near ptr _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly
add esp, 02Ch
test al, al
je short loc_6af684
mov eax, dword ptr [esp + 05Ch]
mov ecx, dword ptr [esi + 01Ch]
mov dword ptr [esp + 8], eax
mov eax, dword ptr [esp + 010h]
mov dword ptr [esi + 048Ch], eax
xor ecx, dword ptr [eax + 01Ch]
mov edx, dword ptr [esi + 01Ch]
and ecx, 040000000h
xor edx, ecx
mov dword ptr [esi + 01Ch], edx
mov ecx, edx
mov edx, dword ptr [eax + 01Ch]
xor edx, ecx
mov ecx, dword ptr [eax + 01Ch]
and edx, 07FFFFFFFh
xor edx, ecx
mov bl, 1
mov dword ptr [esi + 01Ch], edx
loc_6af684:
fld dword ptr [esp + 02Ch]
push 0
fsub dword ptr ds:[unk_858c80]
push 0
push 0
push 0
push 0
push 0
push 1
lea eax, [esp + 02Ch]
push eax
lea ecx, [esp + 074h]
push ecx
push ecx
lea edx, [esp + 04Ch]
fstp dword ptr [esp]
push edx
call near ptr _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly
add esp, 02Ch
test al, al
je short loc_6af71d
test bl, bl
je short loc_6af6e4
fld dword ptr [esp + 8]
fld dword ptr [esp + 02Ch]
fsub st(0), st(1)
fabs
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 05Ch]
fabs
fxch st(1)
fxch st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_6af725
fstp st(0)
loc_6af6e4:
mov eax, dword ptr [esp + 010h]
fld dword ptr [esp + 05Ch]
mov ecx, dword ptr [esi + 01Ch]
mov dword ptr [esi + 048Ch], eax
xor ecx, dword ptr [eax + 01Ch]
mov ebx, dword ptr [esi + 01Ch]
and ecx, 040000000h
xor ebx, ecx
mov dword ptr [esi + 01Ch], ebx
mov edx, dword ptr [eax + 01Ch]
mov ecx, ebx
xor edx, ecx
mov ecx, dword ptr [eax + 01Ch]
and edx, 07FFFFFFFh
xor edx, ecx
mov dword ptr [esi + 01Ch], edx
jmp short loc_6af725
loc_6af71d:
test bl, bl
je short loc_6af734
fld dword ptr [esp + 8]
loc_6af725:
movzx eax, byte ptr [esp + 079h]
fstp dword ptr [esp + 02Ch]
mov dword ptr [esi + 0570h], eax
loc_6af734:
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 0D4h]
fadd dword ptr [esp + 020h]
mov eax, dword ptr [esi + 014h]
fstp dword ptr [esp + 020h]
fld dword ptr [esi + 089Ch]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 0Ch]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 8]
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 028h]
fdiv dword ptr [esp + 8]
fstp dword ptr [eax]
fld dword ptr [esp + 018h]
fsub dword ptr [esp + 024h]
mov ecx, dword ptr [esi + 014h]
fdiv dword ptr [esp + 8]
fchs
fstp dword ptr [ecx + 4]
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 8], 0
fld dword ptr [esp + 018h]
fsub dword ptr [esp + 024h]
lea ecx, [esp + 048h]
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 028h]
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 02Ch]
fstp dword ptr [esp + 050h]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [esp + 048h]
mov dword ptr [eax + 010h], ecx
mov edx, dword ptr [esi + 014h]
mov eax, dword ptr [esp + 04Ch]
mov dword ptr [edx + 014h], eax
mov ecx, dword ptr [esi + 014h]
mov edx, dword ptr [esp + 050h]
mov dword ptr [ecx + 018h], edx
mov eax, dword ptr [esi + 014h]
lea ecx, [eax + 010h]
push ecx
push eax
lea edx, [esp + 088h]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 03Ch], ecx
mov ecx, dword ptr [esi + 014h]
mov dword ptr [esp + 040h], edx
mov edx, dword ptr [esp + 03Ch]
mov dword ptr [ecx + 020h], edx
mov ecx, dword ptr [esp + 040h]
mov dword ptr [esp + 044h], eax
mov eax, dword ptr [esi + 014h]
mov dword ptr [eax + 024h], ecx
mov edx, dword ptr [esi + 014h]
mov eax, dword ptr [esp + 044h]
mov dword ptr [edx + 028h], eax
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 020h]
add esp, 0Ch
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 088h]
fld dword ptr [esp + 018h]
mov eax, dword ptr [esi + 014h]
test eax, eax
fmul dword ptr [esp + 0Ch]
fld dword ptr [esp + 01Ch]
pop ebx
fmul dword ptr [esp + 8]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 8]
fstp dword ptr [esp + 040h]
fadd st(0), st(2)
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 03Ch]
fadd st(0), st(1)
fstp dword ptr [esp + 030h]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 040h]
fadd dword ptr [esp + 084h]
fstp dword ptr [esp + 034h]
fld dword ptr ds:[fOne]
fdiv dword ptr [esp + 4]
fstp dword ptr [esp + 8]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 8]
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 8]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 034h]
mov edx, dword ptr [esp + 03Ch]
fmul dword ptr [esp + 8]
fstp dword ptr [esp + 040h]
je short loc_6af8d5
fstp dword ptr [eax + 030h]
mov ecx, dword ptr [esi + 014h]
mov dword ptr [ecx + 034h], edx
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [esp + 040h]
mov dword ptr [eax + 038h], ecx
jmp short loc_6af8e2
loc_6af8d5:
mov eax, dword ptr [esp + 040h]
fstp dword ptr [esi + 4]
mov dword ptr [esi + 8], edx
mov dword ptr [esi + 0Ch], eax
loc_6af8e2:
cmp dword ptr [esi + 0594h], 4
jne short loc_6af904
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [eax + 014h]
mov edx, dword ptr [eax + 010h]
push ecx
push edx
call near ptr _ZN8CGeneral11GetATanOfXYEff
fstp dword ptr [esi + 09A4h]
add esp, 8
loc_6af904:
pop esi
add esp, 084h
ret
db 090h,090h,090h,090h
.text ends
end
