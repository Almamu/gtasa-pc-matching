.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN7CVector9NormaliseEv:near
extern fZero:byte
extern unk_858a48:byte
extern unk_858b40:byte
public sub_422e10
public loc_422e46
public loc_422e49
public loc_422f6b
.text segment byte public use32 'CODE'
sub_422e10:
sub esp, 078h
mov eax, dword ptr [esp + 07Ch]
fld dword ptr [eax + 044h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
fmul dword ptr ds:[unk_858b40]
fstp dword ptr [esp + 010h]
fld dword ptr [eax + 048h]
fmul dword ptr ds:[unk_858b40]
fstp dword ptr [esp + 014h]
fld dword ptr [eax + 04Ch]
fmul dword ptr ds:[unk_858b40]
je short loc_422e46
lea eax, [ecx + 030h]
jmp short loc_422e49
loc_422e46:
add eax, 4
loc_422e49:
fadd dword ptr [eax + 8]
lea ecx, [esp + 4]
fld dword ptr [esp + 014h]
fadd dword ptr [eax + 4]
fld dword ptr [esp + 010h]
fadd dword ptr [eax]
mov dword ptr [esp + 0Ch], 0
fstp dword ptr [esp + 010h]
fstp dword ptr [esp + 014h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 084h]
fcos
fstp dword ptr [esp + 4]
fld dword ptr [esp + 084h]
fsin
fstp dword ptr [esp + 8]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 080h]
fsin
push 1
push 0
push 0
push 0
push 0
push 0
push 0
push 1
lea eax, [esp + 020h]
fld dword ptr ds:[fZero]
fmul st(0), st(1)
fst dword ptr [esp + 048h]
fxch st(1)
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 0A0h]
fcos
fld dword ptr [esp + 024h]
fmul st(0), st(1)
fld dword ptr [esp + 028h]
fmul st(0), st(2)
fstp dword ptr [esp + 040h]
fxch st(1)
fmul dword ptr [esp + 02Ch]
fstp dword ptr [esp + 044h]
fadd dword ptr [esp + 048h]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 040h]
fadd st(0), st(1)
fxch st(1)
fstp st(0)
fld dword ptr [esp + 044h]
fadd dword ptr [esp + 050h]
fld dword ptr [esp + 060h]
fmul dword ptr ds:[unk_858a48]
fstp dword ptr [esp + 048h]
fxch st(1)
fmul dword ptr ds:[unk_858a48]
fstp dword ptr [esp + 04Ch]
fmul dword ptr ds:[unk_858a48]
fld dword ptr [esp + 048h]
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 04Ch]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 058h]
fadd dword ptr [esp + 038h]
fstp dword ptr [esp + 05Ch]
push eax
lea ecx, [esp + 070h]
push ecx
lea edx, [esp + 05Ch]
push edx
lea eax, [esp + 03Ch]
push eax
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
je short loc_422f6b
fld dword ptr [esp + 054h]
mov ecx, dword ptr [esp + 088h]
fstp dword ptr [ecx]
mov al, 1
add esp, 078h
ret
loc_422f6b:
xor al, al
add esp, 078h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
