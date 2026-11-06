.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
public sub_696ee0
public loc_696ef5
public loc_696ef8
public loc_696f08
public loc_696f0b
public loc_696f54
public loc_696f57
.text segment byte public use32 'CODE'
sub_696ee0:
sub esp, 024h
push esi
mov esi, ecx
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_696ef5
add ecx, 030h
jmp short loc_696ef8
loc_696ef5:
lea ecx, [eax + 4]
loc_696ef8:
mov edx, dword ptr [esp + 02Ch]
mov eax, dword ptr [edx + 014h]
test eax, eax
je short loc_696f08
add eax, 030h
jmp short loc_696f0b
loc_696f08:
lea eax, [edx + 4]
loc_696f0b:
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
fsub dword ptr [ecx]
lea ecx, [esp + 4]
mov dword ptr [esp + 0Ch], 0
fstp dword ptr [esp + 4]
fstp dword ptr [esp + 8]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 4]
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [eax + 014h]
db 0DCh,0C0h ; fadd st(0), st(0)
test ecx, ecx
fld dword ptr [esp + 8]
db 0DCh,0C0h ; fadd st(0), st(0)
pop esi
fld dword ptr [esp + 8]
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 020h]
je short loc_696f54
lea eax, [ecx + 030h]
jmp short loc_696f57
loc_696f54:
add eax, 4
loc_696f57:
fxch st(1)
fadd dword ptr [eax]
fstp dword ptr [esp + 0Ch]
mov ecx, dword ptr [esp + 0Ch]
fadd dword ptr [eax + 4]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 020h]
mov edx, dword ptr [esp + 010h]
fadd dword ptr [eax + 8]
mov eax, dword ptr [esp + 02Ch]
mov dword ptr [eax], ecx
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 014h]
mov dword ptr [eax + 8], ecx
add esp, 024h
ret 8
db 090h
.text ends
end
