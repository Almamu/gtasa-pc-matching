.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ClumpOffset:byte
public sub_4d6a70
public loc_4d6a90
public loc_4d6aa1
public loc_4d6aa3
.text segment byte public use32 'CODE'
sub_4d6a70:
mov ecx, dword ptr ds:[ClumpOffset]
mov eax, dword ptr [esp + 4]
mov eax, dword ptr [ecx + eax*1]
mov ecx, dword ptr [eax]
test ecx, ecx
push esi
je short loc_4d6aa1
mov edx, dword ptr [esp + 0Ch]
jmp short loc_4d6a90
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_4d6a90:
movzx esi, word ptr [ecx + 02Ah]
db 085h,0F2h ; test edx, esi
lea eax, [ecx - 4]
jne short loc_4d6aa3
mov ecx, dword ptr [ecx]
test ecx, ecx
jne short loc_4d6a90
loc_4d6aa1:
xor eax, eax
loc_4d6aa3:
pop esi
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
