.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ClumpOffset:byte
public sub_4d68e0
public loc_4d68f7
public loc_4d6902
public loc_4d6905
.text segment byte public use32 'CODE'
sub_4d68e0:
mov eax, dword ptr [esp + 4]
mov ecx, dword ptr ds:[ClumpOffset]
mov eax, dword ptr [ecx + eax*1]
mov eax, dword ptr [eax]
test eax, eax
je short loc_4d6902
mov ecx, dword ptr [esp + 0Ch]
loc_4d68f7:
cmp dword ptr [eax + 010h], ecx
je short loc_4d6905
mov eax, dword ptr [eax]
test eax, eax
jne short loc_4d68f7
loc_4d6902:
xor eax, eax
ret
loc_4d6905:
add eax, -4
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
