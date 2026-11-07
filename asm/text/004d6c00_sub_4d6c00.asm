.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ClumpOffset:byte
public sub_4d6c00
public loc_4d6c14
public loc_4d6c23
public loc_4d6c2a
.text segment byte public use32 'CODE'
sub_4d6c00:
mov eax, dword ptr [esp + 4]
mov ecx, dword ptr ds:[ClumpOffset]
mov eax, dword ptr [ecx + eax*1]
mov eax, dword ptr [eax]
test eax, eax
je short loc_4d6c2a
push esi
loc_4d6c14:
mov esi, dword ptr [eax]
lea ecx, [eax - 4]
test ecx, ecx
je short loc_4d6c23
mov edx, dword ptr [ecx]
push 1
call dword ptr [edx]
loc_4d6c23:
test esi, esi
mov eax, esi
jne short loc_4d6c14
pop esi
loc_4d6c2a:
ret
db 090h,090h,090h,090h,090h
.text ends
end
