.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CTaskTimer11IsOutOfTimeEv:near
extern CTask_8700A8__m28:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN12CTaskManager16SetTaskSecondaryEP5CTaski:near
extern _ZN17CTaskSimpleUseGunC2EP7CEntity7CVectorash:near
extern _ZN4CPed14GetWeaponSkillEv:near
extern _ZN5CTasknwEj:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZNK12CTaskManager16GetTaskSecondaryEi:near
extern _eh_handler_672cb0:near
extern sub_61e040:near
extern unk_8d2eec:byte
extern unk_8d2ef0:byte
public _sub_672CB0
public loc_672d11
public loc_672dd1
public loc_672dd3
public loc_672ded
public loc_672e2c
public loc_672e32
public loc_672e3a
.text segment byte public use32 'CODE'
_sub_672CB0:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_672cb0
push eax
mov dword ptr fs:[0], esp
sub esp, 0Ch
push ebx
push ebp
push esi
mov esi, ecx
mov eax, dword ptr [esi + 060h]
xor ebx, ebx
cmp eax, ebx
push edi
mov edi, dword ptr [esp + 02Ch]
je near ptr loc_672e3a
mov eax, dword ptr [edi + 047Ch]
push ebx
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager16GetTaskSecondaryEi
mov ebp, eax
cmp ebp, ebx
jne near ptr loc_672ded
cmp byte ptr [esi + 06Ch], bl
je near ptr loc_672e3a
cmp byte ptr [esi + 06Dh], bl
je short loc_672d11
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 064h], eax
mov byte ptr [esi + 06Dh], bl
loc_672d11:
mov eax, dword ptr [esi + 064h]
mov ecx, dword ptr [esi + 068h]
mov ebp, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, eax
cmp ebp, ecx
sbb al, al
inc al
db 03Ah,0C3h ; cmp al, bl
je near ptr loc_672e3a
movsx edx, byte ptr [edi + 0718h]
imul edx, edx, 01Ch
mov ebp, dword ptr [edx + edi*1 + 05A0h]
lea eax, [edx + edi*1 + 05A0h]
mov ecx, edi
call near ptr _ZN4CPed14GetWeaponSkillEv
push eax
push ebp
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov eax, dword ptr [eax + 018h]
shr eax, 1
add esp, 8
test al, 1
je near ptr loc_672e3a
mov eax, dword ptr ds:[unk_8d2eec]
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
push 03Ch
mov dword ptr [esi + 064h], ecx
mov dword ptr [esi + 068h], eax
mov byte ptr [esi + 06Ch], 1
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 02Ch], eax
cmp eax, ebx
mov dword ptr [esp + 024h], ebx
je short loc_672dd1
push ebx
push 3
push 3
sub esp, 0Ch
mov edx, esp
mov dword ptr [esp + 028h], 0
mov ecx, dword ptr [esp + 028h]
mov dword ptr [edx], ecx
mov dword ptr [esp + 02Ch], 0
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [edx + 4], ecx
mov dword ptr [esp + 030h], 0
mov ecx, dword ptr [esp + 030h]
mov dword ptr [edx + 8], ecx
mov edx, dword ptr [esi + 060h]
push edx
mov ecx, eax
call near ptr _ZN17CTaskSimpleUseGunC2EP7CEntity7CVectorash
jmp short loc_672dd3
loc_672dd1:
xor eax, eax
loc_672dd3:
mov ecx, dword ptr [edi + 047Ch]
push ebx
push eax
add ecx, 4
mov dword ptr [esp + 02Ch], 0FFFFFFFFh
call near ptr _ZN12CTaskManager16SetTaskSecondaryEP5CTaski
jmp short loc_672e3a
loc_672ded:
mov eax, dword ptr [ebp]
mov ecx, ebp
call dword ptr [eax + 010h]
cmp eax, 03F9h
jne short loc_672e3a
lea ebx, [esi + 064h]
mov ecx, ebx
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
je short loc_672e2c
cmp byte ptr [ebp + 010h], 3
jne short loc_672e3a
mov eax, dword ptr ds:[unk_8d2ef0]
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [ebx], ecx
mov dword ptr [ebx + 4], eax
mov byte ptr [ebx + 8], 1
mov edx, dword ptr [esi + 060h]
push 6
push edx
jmp short loc_672e32
loc_672e2c:
mov eax, dword ptr [esi + 060h]
push 3
push eax
loc_672e32:
mov ecx, ebp
push edi
call near ptr sub_61e040
loc_672e3a:
push edi
mov ecx, esi
call near ptr CTask_8700A8__m28
mov ecx, dword ptr [esp + 01Ch]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 018h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
