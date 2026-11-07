.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN27CTaskComplexSmartFleeEntity14ControlSubTaskEP4CPed:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN12CTaskManager16SetTaskSecondaryEP5CTaski:near
extern _ZN17CTaskSimpleUseGunC2EP7CEntity7CVectorash:near
extern _ZN4CPed14GetWeaponSkillEv:near
extern _ZN5CTasknwEj:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZNK12CTaskManager16GetTaskSecondaryEi:near
extern _eh_handler_65ca90:near
extern sub_61e040:near
public _ZN24CTaskComplexFleeShooting14ControlSubTaskEP4CPed
public loc_65caf0
public loc_65cbb3
public loc_65cbb5
public loc_65cbd0
public loc_65cc00
public loc_65cc33
public loc_65cc39
public loc_65cc41
.text segment byte public use32 'CODE'
_ZN24CTaskComplexFleeShooting14ControlSubTaskEP4CPed:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_65ca90
push eax
mov dword ptr fs:[0], esp
sub esp, 0Ch
push ebp
mov ebp, dword ptr [esp + 020h]
mov eax, dword ptr [ebp + 047Ch]
push esi
push edi
mov esi, ecx
push 0
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager16GetTaskSecondaryEi
mov edi, eax
test edi, edi
jne near ptr loc_65cbd0
mov dword ptr [esi + 030h], 7
mov al, byte ptr [esi + 050h]
test al, al
je near ptr loc_65cc41
mov al, byte ptr [esi + 051h]
test al, al
je short loc_65caf0
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 048h], eax
mov byte ptr [esi + 051h], 0
loc_65caf0:
mov eax, dword ptr [esi + 048h]
mov ecx, dword ptr [esi + 04Ch]
mov edi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, eax
cmp edi, ecx
sbb al, al
inc al
test al, al
je near ptr loc_65cc41
movsx edx, byte ptr [ebp + 0718h]
imul edx, edx, 01Ch
mov edi, dword ptr [edx + ebp*1 + 05A0h]
lea eax, [edx + ebp*1 + 05A0h]
mov ecx, ebp
call near ptr _ZN4CPed14GetWeaponSkillEv
push eax
push edi
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov eax, dword ptr [eax + 018h]
shr eax, 1
add esp, 8
test al, 1
je near ptr loc_65cc41
mov eax, dword ptr [esi + 040h]
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
push 03Ch
mov dword ptr [esi + 048h], ecx
mov dword ptr [esi + 04Ch], eax
mov byte ptr [esi + 050h], 1
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 028h], eax
test eax, eax
mov dword ptr [esp + 020h], 0
je short loc_65cbb3
push 0
push 3
push 3
sub esp, 0Ch
mov edx, esp
mov dword ptr [esp + 024h], 0
mov ecx, dword ptr [esp + 024h]
mov dword ptr [edx], ecx
mov dword ptr [esp + 028h], 0
mov ecx, dword ptr [esp + 028h]
mov dword ptr [edx + 4], ecx
mov dword ptr [esp + 02Ch], 0
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [edx + 8], ecx
mov edx, dword ptr [esi + 0Ch]
push edx
mov ecx, eax
call near ptr _ZN17CTaskSimpleUseGunC2EP7CEntity7CVectorash
jmp short loc_65cbb5
loc_65cbb3:
xor eax, eax
loc_65cbb5:
mov ecx, dword ptr [ebp + 047Ch]
push 0
push eax
add ecx, 4
mov dword ptr [esp + 028h], 0FFFFFFFFh
call near ptr _ZN12CTaskManager16SetTaskSecondaryEP5CTaski
jmp short loc_65cc41
loc_65cbd0:
mov dword ptr [esi + 030h], 6
mov eax, dword ptr [edi]
mov ecx, edi
call dword ptr [eax + 010h]
cmp eax, 03F9h
jne short loc_65cc41
mov al, byte ptr [esi + 050h]
test al, al
je short loc_65cc33
mov al, byte ptr [esi + 051h]
test al, al
je short loc_65cc00
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 048h], ecx
mov byte ptr [esi + 051h], 0
loc_65cc00:
mov ecx, dword ptr [esi + 048h]
mov edx, dword ptr [esi + 04Ch]
add edx, ecx
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
cmp ecx, edx
sbb al, al
inc al
test al, al
je short loc_65cc33
cmp byte ptr [edi + 010h], 3
jne short loc_65cc41
mov eax, dword ptr [esi + 044h]
mov dword ptr [esi + 048h], ecx
mov dword ptr [esi + 04Ch], eax
mov byte ptr [esi + 050h], 1
mov eax, dword ptr [esi + 0Ch]
push 6
push eax
jmp short loc_65cc39
loc_65cc33:
mov ecx, dword ptr [esi + 0Ch]
push 3
push ecx
loc_65cc39:
mov ecx, edi
push ebp
call near ptr sub_61e040
loc_65cc41:
push ebp
mov ecx, esi
call near ptr _ZN27CTaskComplexSmartFleeEntity14ControlSubTaskEP4CPed
mov ecx, dword ptr [esp + 018h]
pop edi
pop esi
mov dword ptr fs:[0], ecx
pop ebp
add esp, 018h
ret 4
db 090h,090h,090h
.text ends
end
