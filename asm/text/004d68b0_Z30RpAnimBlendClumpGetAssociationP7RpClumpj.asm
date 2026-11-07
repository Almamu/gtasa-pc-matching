.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ClumpOffset:byte
public _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
public loc_4d68c7
public loc_4d68d5
public loc_4d68d8
.text segment byte public use32 'CODE'
_Z30RpAnimBlendClumpGetAssociationP7RpClumpj:
mov eax, dword ptr [esp + 4]
mov ecx, dword ptr ds:[ClumpOffset]
mov eax, dword ptr [ecx + eax*1]
mov eax, dword ptr [eax]
test eax, eax
je short loc_4d68d5
mov ecx, dword ptr [esp + 8]
loc_4d68c7:
movsx edx, word ptr [eax + 028h]
cmp edx, ecx
je short loc_4d68d8
mov eax, dword ptr [eax]
test eax, eax
jne short loc_4d68c7
loc_4d68d5:
xor eax, eax
ret
loc_4d68d8:
add eax, -4
ret
db 090h,090h,090h,090h
.text ends
end
