.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN21CTaskSimpleGunControlC2EP7CEntityPK7CVectorS4_asi:near
extern CTaskComplexMoveGoToPointAndStandStill__ctor:near
extern _ZN5CTasknwEj:near
extern _eh_handler_6688d0:near
public sub_6688d0
public loc_668901
public loc_668915
public loc_668948
public loc_668969
public loc_66898c
.text segment byte public use32 'CODE'
sub_6688d0:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_6688d0
push eax
mov eax, dword ptr [esp + 010h]
sub eax, 0387h
mov dword ptr fs:[0], esp
push esi
mov esi, ecx
je near ptr loc_66898c
sub eax, 075h
je short loc_668915
sub eax, 011Ah
loc_668901:
xor eax, eax
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
pop esi
add esp, 0Ch
ret 4
loc_668915:
mov eax, dword ptr [esi]
mov ecx, esi
call dword ptr [eax + 010h]
cmp eax, 0385h
push 03Ch
jne short loc_668948
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0Ch], 1
je short loc_668901
push 0927C0h
push 1
push 3
jmp short loc_668969
loc_668948:
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0Ch], 2
je short loc_668901
push 0927C0h
push 1
push 0
loc_668969:
mov edx, dword ptr [esi + 010h]
push 0
lea ecx, [esi + 014h]
push ecx
push edx
mov ecx, eax
call near ptr _ZN21CTaskSimpleGunControlC2EP7CEntityPK7CVectorS4_asi
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
pop esi
add esp, 0Ch
ret 4
loc_66898c:
push 028h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0Ch], 0
je near ptr loc_668901
mov ecx, dword ptr [esi + 030h]
mov edx, dword ptr [esi + 02Ch]
push 0
push 0
push ecx
push edx
mov edx, dword ptr [esi + 0Ch]
lea ecx, [esi + 020h]
push ecx
push edx
mov ecx, eax
call near ptr CTaskComplexMoveGoToPointAndStandStill__ctor
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
pop esi
add esp, 0Ch
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
