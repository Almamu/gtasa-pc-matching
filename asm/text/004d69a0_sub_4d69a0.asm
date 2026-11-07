.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ClumpOffset:byte
extern fZero:byte
public sub_4d69a0
public loc_4d69c0
public loc_4d69dc
public loc_4d69e2
.text segment byte public use32 'CODE'
sub_4d69a0:
mov ecx, dword ptr ds:[ClumpOffset]
fld dword ptr ds:[fZero]
mov eax, dword ptr [esp + 4]
mov eax, dword ptr [ecx + eax*1]
mov ecx, dword ptr [eax]
xor edx, edx
test ecx, ecx
je short loc_4d69e2
jmp short loc_4d69c0
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_4d69c0:
mov al, byte ptr [ecx + 02Ah]
shr al, 4
test al, 1
je short loc_4d69dc
fcom dword ptr [ecx + 014h]
fnstsw ax
test ah, 5
jp short loc_4d69dc
fstp st(0)
lea edx, [ecx - 4]
fld dword ptr [ecx + 014h]
loc_4d69dc:
mov ecx, dword ptr [ecx]
test ecx, ecx
jne short loc_4d69c0
loc_4d69e2:
fstp st(0)
mov eax, edx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
