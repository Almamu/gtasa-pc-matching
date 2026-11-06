.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN11CWaterLevel13GetWaterLevelEfffPfbP7CVector:near
extern _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly:near
extern _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb:near
extern _ZN7CVector9NormaliseEv:near
extern __ftol2:near
extern _floor:near
extern fOne:byte
extern unk_858b8c:byte
extern unk_858c80:byte
extern unk_858ca0:byte
public sub_5f2f70
public loc_5f2fa7
public loc_5f2fb9
public loc_5f2fbc
public loc_5f303c
public loc_5f3096
public loc_5f30c0
public loc_5f314e
public loc_5f3155
public loc_5f318e
public loc_5f319b
public loc_5f31d5
public loc_5f31e5
public loc_5f31f5
public loc_5f3214
public loc_5f32b4
.text segment byte public use32 'CODE'
sub_5f2f70:
sub esp, 098h
push esi
mov esi, dword ptr [esp + 0A0h]
fld dword ptr [esi + 8]
push edi
mov edi, dword ptr [esp + 0A8h]
fsub dword ptr [edi + 8]
fabs
fcomp dword ptr [esp + 0ACh]
fnstsw ax
test ah, 041h
jne short loc_5f2fa7
pop edi
xor eax, eax
pop esi
add esp, 098h
ret
loc_5f2fa7:
fld dword ptr [esi + 8]
fcomp dword ptr [edi + 8]
fnstsw ax
test ah, 5
jp short loc_5f2fb9
fld dword ptr [esi + 8]
jmp short loc_5f2fbc
loc_5f2fb9:
fld dword ptr [edi + 8]
loc_5f2fbc:
mov eax, dword ptr [esi]
fst dword ptr [esp + 018h]
mov ecx, dword ptr [esi + 4]
fstp dword ptr [esp + 024h]
mov edx, dword ptr [edi]
push 0
push 0
push 0
mov dword ptr [esp + 01Ch], eax
mov eax, dword ptr [edi + 4]
mov dword ptr [esp + 020h], ecx
mov ecx, edx
push 0
mov dword ptr [esp + 02Ch], edx
mov edx, eax
push 0
mov dword ptr [esp + 03Ch], ecx
mov ecx, dword ptr [esp + 024h]
mov dword ptr [esp + 034h], eax
mov eax, dword ptr [esp + 038h]
mov dword ptr [esp + 040h], edx
mov edx, dword ptr [esp + 028h]
push 0
mov dword ptr [esp + 034h], ecx
push 1
lea ecx, [esp + 044h]
mov dword ptr [esp + 03Ch], edx
mov dword ptr [esp + 04Ch], eax
mov eax, dword ptr [esp + 034h]
push ecx
lea edx, [esp + 03Ch]
push edx
mov dword ptr [esp + 048h], eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
jne short loc_5f303c
pop edi
mov eax, 1
pop esi
add esp, 098h
ret
loc_5f303c:
fld dword ptr [edi]
push ebx
fsub dword ptr [esi]
push ebp
sub esp, 8
fstp dword ptr [esp + 020h]
fld dword ptr [edi + 4]
fsub dword ptr [esi + 4]
fstp dword ptr [esp + 024h]
fld dword ptr [edi + 8]
fsub dword ptr [esi + 8]
fst dword ptr [esp + 028h]
fmul dword ptr [esp + 028h]
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 024h]
faddp st(1), st(0)
fld dword ptr [esp + 020h]
fmul dword ptr [esp + 020h]
faddp st(1), st(0)
fsqrt
fstp qword ptr [esp]
call near ptr _floor
add esp, 8
call near ptr __ftol2
mov ebx, eax
mov eax, dword ptr [esp + 0B8h]
cmp ebx, eax
jle short loc_5f3096
mov ebx, eax
loc_5f3096:
test ebx, ebx
je near ptr loc_5f32b4
lea ecx, [esp + 018h]
call near ptr _ZN7CVector9NormaliseEv
mov ebp, 1
cmp ebx, ebp
mov dword ptr [esp + 010h], ebp
jle near ptr loc_5f319b
jmp short loc_5f30c0
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_5f30c0:
fild dword ptr [esp + 010h]
push 0
fld dword ptr [esp + 01Ch]
push 0
lea eax, [esp + 054h]
fmul st(0), st(1)
push eax
fld dword ptr [esp + 028h]
fmul st(0), st(2)
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 02Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 044h]
fadd dword ptr [esi]
fstp dword ptr [esp + 030h]
mov eax, dword ptr [esp + 030h]
fstp st(0)
fld dword ptr [esp + 040h]
fadd dword ptr [esi + 4]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 044h]
mov edx, dword ptr [esp + 034h]
fadd dword ptr [esi + 8]
fstp dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 038h]
push ecx
push edx
push eax
call near ptr _ZN11CWaterLevel13GetWaterLevelEfffPfbP7CVector
add esp, 018h
test al, al
je short loc_5f318e
fld dword ptr [esi + 8]
mov eax, dword ptr [esp + 04Ch]
fcomp dword ptr [edi + 8]
mov ecx, dword ptr [esp + 024h]
mov edx, dword ptr [esp + 028h]
mov dword ptr [esp + 048h], eax
mov dword ptr [esp + 040h], ecx
fnstsw ax
mov dword ptr [esp + 044h], edx
test ah, 041h
jne short loc_5f314e
mov ecx, dword ptr [esi + 8]
mov dword ptr [esp + 014h], ecx
jmp short loc_5f3155
loc_5f314e:
mov edx, dword ptr [edi + 8]
mov dword ptr [esp + 014h], edx
loc_5f3155:
mov edx, dword ptr [esp + 014h]
push 0
push 0
push 0
push 0
push 0
push 0
push 1
lea eax, [esp + 02Ch]
push eax
lea ecx, [esp + 09Ch]
push ecx
push edx
lea eax, [esp + 068h]
push eax
mov dword ptr [esp + 03Ch], 0
call near ptr _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly
add esp, 02Ch
test al, al
je short loc_5f31e5
loc_5f318e:
inc ebp
cmp ebp, ebx
mov dword ptr [esp + 010h], ebp
jl near ptr loc_5f30c0
loc_5f319b:
fld dword ptr [esi + 8]
push 0
fsub dword ptr ds:[unk_858c80]
push 0
push 0
push 0
push 0
push 0
push 1
lea ecx, [esp + 058h]
push ecx
lea edx, [esp + 070h]
push edx
push ecx
fstp dword ptr [esp]
push esi
mov dword ptr [esp + 068h], 0
call near ptr _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly
add esp, 02Ch
test al, al
jne short loc_5f31f5
loc_5f31d5:
pop ebp
pop ebx
pop edi
mov eax, 3
pop esi
add esp, 098h
ret
loc_5f31e5:
pop ebp
pop ebx
pop edi
mov eax, 2
pop esi
add esp, 098h
ret
loc_5f31f5:
fld dword ptr [esp + 058h]
mov edi, 1
cmp ebx, edi
fadd dword ptr ds:[unk_858b8c]
mov dword ptr [esp + 010h], edi
fstp dword ptr [esp + 014h]
jle near ptr loc_5f32b4
loc_5f3214:
fild dword ptr [esp + 010h]
mov eax, dword ptr [esp + 014h]
fld dword ptr [esp + 018h]
push 0
push 0
fmul st(0), st(1)
push 0
fld dword ptr [esp + 028h]
push 0
fmul st(0), st(2)
push 0
push 0
push 1
fstp dword ptr [esp + 050h]
lea ecx, [esp + 058h]
fadd dword ptr [esi]
push ecx
lea edx, [esp + 070h]
push edx
fstp dword ptr [esp + 064h]
push ecx
mov dword ptr [esp + 070h], eax
fstp st(0)
lea eax, [esp + 068h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esi + 4]
fstp dword ptr [esp + 06Ch]
fld dword ptr [esp + 03Ch]
fsub dword ptr ds:[unk_858ca0]
fstp dword ptr [esp]
push eax
call near ptr _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly
add esp, 02Ch
test al, al
je near ptr loc_5f31d5
fld dword ptr [esp + 058h]
fsub dword ptr [esp + 014h]
fabs
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
je near ptr loc_5f31d5
fld dword ptr [esp + 058h]
inc edi
cmp edi, ebx
fadd dword ptr ds:[unk_858b8c]
mov dword ptr [esp + 010h], edi
fstp dword ptr [esp + 014h]
jl near ptr loc_5f3214
loc_5f32b4:
pop ebp
pop ebx
pop edi
mov eax, 4
pop esi
add esp, 098h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
