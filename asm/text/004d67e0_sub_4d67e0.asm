.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ClumpOffset:byte
public sub_4d67e0
public loc_4d67f8
public loc_4d6806
public loc_4d680d
public loc_4d6814
.text segment byte public use32 'CODE'
sub_4d67e0:
mov eax, dword ptr [esp + 4]
mov ecx, dword ptr ds:[ClumpOffset]
mov eax, dword ptr [ecx + eax*1]
mov eax, dword ptr [eax]
test eax, eax
je short loc_4d6814
mov edx, dword ptr [esp + 8]
push esi
loc_4d67f8:
test edx, edx
mov ecx, dword ptr [eax]
je short loc_4d6806
movzx esi, word ptr [eax + 02Ah]
db 085h,0F2h ; test edx, esi
je short loc_4d680d
loc_4d6806:
mov esi, dword ptr [esp + 010h]
mov dword ptr [eax + 018h], esi
loc_4d680d:
test ecx, ecx
mov eax, ecx
jne short loc_4d67f8
pop esi
loc_4d6814:
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
