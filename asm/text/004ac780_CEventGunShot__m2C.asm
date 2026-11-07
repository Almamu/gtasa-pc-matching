.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK4CPed8IsPlayerEv:near
public CEventGunShot__m2C
public _ZNK13CEventGunShot17TakesPriorityOverEv
public loc_4ac7b6
public loc_4ac7b8
public loc_4ac7d1
public loc_4ac7d3
public loc_4ac7e2
public loc_4ac7ea
.text segment byte public use32 'CODE'
CEventGunShot__m2C:
_ZNK13CEventGunShot17TakesPriorityOverEv:
push ebx
push esi
push edi
mov edi, dword ptr [esp + 010h]
mov eax, dword ptr [edi]
mov esi, ecx
mov ecx, edi
call dword ptr [eax + 4]
mov edx, dword ptr [esi]
mov ecx, esi
mov ebx, eax
call dword ptr [edx + 4]
cmp ebx, eax
jne short loc_4ac7ea
mov ecx, dword ptr [esi + 014h]
test ecx, ecx
je short loc_4ac7b6
mov al, byte ptr [ecx + 036h]
and al, 7
cmp al, 3
jne short loc_4ac7b6
call near ptr _ZNK4CPed8IsPlayerEv
mov bl, al
jmp short loc_4ac7b8
loc_4ac7b6:
xor bl, bl
loc_4ac7b8:
mov ecx, dword ptr [edi + 014h]
test ecx, ecx
je short loc_4ac7d1
mov dl, byte ptr [ecx + 036h]
and dl, 7
cmp dl, 3
jne short loc_4ac7d1
call near ptr _ZNK4CPed8IsPlayerEv
jmp short loc_4ac7d3
loc_4ac7d1:
xor al, al
loc_4ac7d3:
test bl, bl
je short loc_4ac7e2
pop edi
test al, al
pop esi
sete al
pop ebx
ret 4
loc_4ac7e2:
pop edi
pop esi
xor al, al
pop ebx
ret 4
loc_4ac7ea:
mov eax, dword ptr [edi]
mov ecx, edi
call dword ptr [eax + 8]
mov edx, dword ptr [esi]
mov ecx, esi
mov edi, eax
call dword ptr [edx + 8]
xor ecx, ecx
cmp eax, edi
pop edi
setge cl
pop esi
mov al, cl
pop ebx
ret 4
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
