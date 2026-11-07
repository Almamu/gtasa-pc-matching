.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ClumpOffset:byte
public _sub_4D6B60
public loc_4d6b75
public loc_4d6b7c
.text segment byte public use32 'CODE'
_sub_4D6B60:
mov eax, dword ptr [esp + 4]
mov ecx, dword ptr ds:[ClumpOffset]
mov ecx, dword ptr [ecx + eax*1]
mov ecx, dword ptr [ecx]
xor eax, eax
test ecx, ecx
je short loc_4d6b7c
loc_4d6b75:
mov ecx, dword ptr [ecx]
inc eax
test ecx, ecx
jne short loc_4d6b75
loc_4d6b7c:
ret
db 090h,090h,090h
.text ends
end
