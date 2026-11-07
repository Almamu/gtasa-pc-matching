.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ClumpOffset:byte
extern fZero:byte
public sub_4d6910
public loc_4d6937
public loc_4d6963
public loc_4d6975
public loc_4d697b
public loc_4d6985
public loc_4d6994
.text segment byte public use32 'CODE'
sub_4d6910:
push ecx
mov ecx, dword ptr ds:[ClumpOffset]
fld dword ptr ds:[fZero]
mov eax, dword ptr [esp + 8]
mov eax, dword ptr [ecx + eax*1]
mov ecx, dword ptr [eax]
push esi
xor esi, esi
xor edx, edx
test ecx, ecx
mov dword ptr [esp + 4], 0
je short loc_4d697b
loc_4d6937:
mov al, byte ptr [ecx + 02Ah]
shr al, 4
test al, 1
jne short loc_4d6975
fld dword ptr [ecx + 014h]
fcomp dword ptr [esp + 4]
fnstsw ax
test ah, 041h
jne short loc_4d6963
mov eax, dword ptr [ecx + 014h]
fstp st(0)
fld dword ptr [esp + 4]
mov edx, esi
mov dword ptr [esp + 4], eax
lea esi, [ecx - 4]
jmp short loc_4d6975
loc_4d6963:
fcom dword ptr [ecx + 014h]
fnstsw ax
test ah, 5
jp short loc_4d6975
fstp st(0)
lea edx, [ecx - 4]
fld dword ptr [ecx + 014h]
loc_4d6975:
mov ecx, dword ptr [ecx]
test ecx, ecx
jne short loc_4d6937
loc_4d697b:
mov eax, dword ptr [esp + 010h]
test eax, eax
je short loc_4d6985
mov dword ptr [eax], edx
loc_4d6985:
mov eax, dword ptr [esp + 014h]
test eax, eax
je short loc_4d6994
fstp dword ptr [eax]
mov eax, esi
pop esi
pop ecx
ret
loc_4d6994:
mov eax, esi
fstp st(0)
pop esi
pop ecx
ret
db 090h,090h,090h,090h,090h
.text ends
end
