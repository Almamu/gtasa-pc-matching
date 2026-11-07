.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CKeyGen15GetUppercaseKeyEPKc:near
extern ClumpOffset:byte
public RpAnimBlendClumpGetAssociation
public loc_4d6891
public loc_4d689e
public loc_4d68a2
.text segment byte public use32 'CODE'
RpAnimBlendClumpGetAssociation:
mov edx, dword ptr [esp + 8]
mov eax, dword ptr [esp + 4]
mov ecx, dword ptr ds:[ClumpOffset]
push esi
mov esi, dword ptr [ecx + eax*1]
push edx
call near ptr _ZN7CKeyGen15GetUppercaseKeyEPKc
mov ecx, dword ptr [esi]
add esp, 4
test ecx, ecx
je short loc_4d689e
loc_4d6891:
mov edx, dword ptr [ecx + 010h]
cmp dword ptr [edx], eax
je short loc_4d68a2
mov ecx, dword ptr [ecx]
test ecx, ecx
jne short loc_4d6891
loc_4d689e:
xor eax, eax
pop esi
ret
loc_4d68a2:
lea eax, [ecx - 4]
pop esi
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
