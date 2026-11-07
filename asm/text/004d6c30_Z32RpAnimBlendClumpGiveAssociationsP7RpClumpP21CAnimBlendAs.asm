.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ClumpOffset:byte
public _Z32RpAnimBlendClumpGiveAssociationsP7RpClumpP21CAnimBlendAssociation
public loc_4d6c45
public loc_4d6c54
public loc_4d6c5b
.text segment byte public use32 'CODE'
_Z32RpAnimBlendClumpGiveAssociationsP7RpClumpP21CAnimBlendAssociation:
mov eax, dword ptr [esp + 4]
mov ecx, dword ptr ds:[ClumpOffset]
push edi
mov edi, dword ptr [ecx + eax*1]
mov eax, dword ptr [edi]
test eax, eax
je short loc_4d6c5b
push esi
loc_4d6c45:
mov esi, dword ptr [eax]
lea ecx, [eax - 4]
test ecx, ecx
je short loc_4d6c54
mov edx, dword ptr [ecx]
push 1
call dword ptr [edx]
loc_4d6c54:
test esi, esi
mov eax, esi
jne short loc_4d6c45
pop esi
loc_4d6c5b:
mov eax, dword ptr [esp + 0Ch]
lea ecx, [eax + 4]
mov dword ptr [edi], ecx
mov dword ptr [eax + 8], edi
pop edi
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
