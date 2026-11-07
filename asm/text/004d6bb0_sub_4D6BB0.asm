.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ClumpOffset:byte
public _sub_4D6BB0
public loc_4d6bc5
public loc_4d6bd1
public loc_4d6bd7
.text segment byte public use32 'CODE'
_sub_4D6BB0:
mov eax, dword ptr [esp + 4]
mov ecx, dword ptr ds:[ClumpOffset]
mov ecx, dword ptr [ecx + eax*1]
mov ecx, dword ptr [ecx]
xor eax, eax
test ecx, ecx
je short loc_4d6bd7
loc_4d6bc5:
mov dl, byte ptr [ecx + 02Ah]
shr dl, 4
test dl, 1
jne short loc_4d6bd1
inc eax
loc_4d6bd1:
mov ecx, dword ptr [ecx]
test ecx, ecx
jne short loc_4d6bc5
loc_4d6bd7:
ret
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
