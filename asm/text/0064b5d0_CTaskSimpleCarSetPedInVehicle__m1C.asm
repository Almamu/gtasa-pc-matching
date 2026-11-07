.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CCarEnterExit__ComputeTargetDoorToExit:near
extern _Z13FindPlayerPedi:near
extern _ZN10CPlayerPed15ClearAdrenalineEv:near
extern _ZN12CTaskManager7SetTaskEP5CTaskib:near
extern _ZN19CTaskSimpleCarDriveC2EP8CVehicleP28CTaskUtilityLineUpPedWithCarb:near
extern _ZN23CTaskSimpleCarSetPedOut10ProcessPedEP4CPed:near
extern _ZN23CTaskSimpleCarSetPedOutC2EP8CVehicleib:near
extern _ZN23CTaskSimpleCarSetPedOutD2Ev:near
extern _ZN4CPed11SetPedStateE9ePedState:near
extern _ZN4CPed12SetMoveStateE10eMoveState:near
extern _ZN4CPed31RemoveWeaponWhenEnteringVehicleEi:near
extern _ZN5CTasknwEj:near
extern _ZN6CCrime11ReportCrimeE10eCrimeTypeP7CEntityP4CPed:near
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _ZN7CEntity19CleanUpOldReferenceEPPS_:near
extern _ZN8CVehicle19ClearGettingInFlagsEh:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern _ZNK4CPed8IsPlayerEv:near
extern _eh_handler_64b5d0:near
extern dummy_64F6E0:near
extern nullsub_42:near
extern sub_64f1e0:near
extern sub_64f720:near
extern sub_6513a0:near
extern sub_6d13a0:near
extern sub_6d14d0:near
public CTaskSimpleCarSetPedInVehicle__m1C
public _ZN33CTaskSimpleCarSetPedInAsPassenger10ProcessPedEP4CPed
public loc_64b60d
public loc_64b623
public loc_64b667
public loc_64b69f
public loc_64b6b2
public loc_64b7bc
public loc_64b7d2
public loc_64b7d5
public loc_64b7f5
public loc_64b7fe
public loc_64b80f
public loc_64b815
public loc_64b847
public loc_64b862
public loc_64b872
public loc_64b893
public loc_64b898
public loc_64b8c9
public loc_64b8f6
public loc_64b8f8
.text segment byte public use32 'CODE'
CTaskSimpleCarSetPedInVehicle__m1C:
_ZN33CTaskSimpleCarSetPedInAsPassenger10ProcessPedEP4CPed:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_64b5d0
push eax
mov dword ptr fs:[0], esp
sub esp, 018h
push ebx
push ebp
push esi
push edi
mov edi, dword ptr [esp + 038h]
mov eax, dword ptr [edi + 046Ch]
mov ebp, 0100h
db 085h,0C5h ; test ebp, eax
mov esi, ecx
je short loc_64b60d
mov ecx, dword ptr [esi + 4]
test ecx, ecx
je short loc_64b60d
mov eax, dword ptr [ecx]
call dword ptr [eax + 010h]
loc_64b60d:
mov ecx, dword ptr [edi + 058Ch]
test ecx, ecx
lea ebx, [edi + 058Ch]
je short loc_64b623
push ebx
call near ptr _ZN7CEntity19CleanUpOldReferenceEPPS_
loc_64b623:
mov ecx, dword ptr [esi + 010h]
push ebx
mov dword ptr [ebx], ecx
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
mov edx, dword ptr [edi + 046Ch]
mov ecx, dword ptr [edi + 0558h]
or edx, ebp
mov dword ptr [edi + 055Ch], ecx
mov ecx, edi
mov dword ptr [edi + 046Ch], edx
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_64b667
mov eax, dword ptr [edi + 0480h]
mov ecx, edi
mov byte ptr [eax + 08Dh], 1
call near ptr _ZN10CPlayerPed15ClearAdrenalineEv
loc_64b667:
mov ecx, edi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
mov bl, 2
je short loc_64b69f
mov ecx, dword ptr [esi + 010h]
mov al, byte ptr [ecx + 042Ah]
db 084h,0C3h ; test bl, al
jne short loc_64b69f
or al, bl
push -1
mov byte ptr [ecx + 042Ah], al
call near ptr _Z13FindPlayerPedi
mov edx, dword ptr [esi + 010h]
push eax
push edx
push 6
call near ptr _ZN6CCrime11ReportCrimeE10eCrimeTypeP7CEntityP4CPed
add esp, 010h
loc_64b69f:
mov eax, dword ptr [esi + 010h]
test byte ptr [eax + 0429h], bl
je short loc_64b6b2
or ebp, 0FFFFFFFFh
jmp near ptr loc_64b7bc
loc_64b6b2:
mov ecx, dword ptr [esi + 014h]
push ecx
push eax
call near ptr sub_64f1e0
mov ebp, eax
add esp, 8
cmp ebp, -1
je near ptr loc_64b7bc
mov edx, dword ptr [esi + 010h]
mov eax, dword ptr [edx + ebp*4 + 0464h]
cmp eax, edi
je near ptr loc_64b7bc
test eax, eax
je near ptr loc_64b7bc
mov eax, dword ptr [eax + 047Ch]
push 02C0h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
jne near ptr loc_64b7bc
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [eax + ebp*4 + 0464h]
mov eax, dword ptr [ecx + 047Ch]
push 0338h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
jne near ptr loc_64b7bc
mov edx, dword ptr [esi + 010h]
mov eax, dword ptr [edx + ebp*4 + 0464h]
mov eax, dword ptr [eax + 047Ch]
push 02C1h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
jne short loc_64b7bc
mov ecx, dword ptr [esi + 010h]
mov edx, dword ptr [ecx + ebp*4 + 0464h]
mov eax, dword ptr [edx + 047Ch]
push 033Ah
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
jne short loc_64b7bc
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [eax + ebp*4 + 0464h]
push 1
push ecx
push eax
call near ptr CCarEnterExit__ComputeTargetDoorToExit
mov edx, dword ptr [esi + 010h]
add esp, 8
push eax
push edx
lea ecx, [esp + 01Ch]
call near ptr _ZN23CTaskSimpleCarSetPedOutC2EP8CVehicleib
mov eax, dword ptr [esi + 010h]
mov byte ptr [esp + 021h], 1
mov ecx, dword ptr [eax + ebp*4 + 0464h]
push ecx
lea ecx, [esp + 014h]
mov dword ptr [esp + 034h], 0
call near ptr _ZN23CTaskSimpleCarSetPedOut10ProcessPedEP4CPed
lea ecx, [esp + 010h]
mov dword ptr [esp + 030h], 0FFFFFFFFh
call near ptr _ZN23CTaskSimpleCarSetPedOutD2Ev
loc_64b7bc:
mov al, byte ptr [esi + 01Ch]
test al, al
je short loc_64b7fe
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_64b7d2
lea eax, [ecx + 030h]
jmp short loc_64b7d5
loc_64b7d2:
add eax, 4
loc_64b7d5:
fld dword ptr [eax + 8]
fld dword ptr [eax + 4]
fld dword ptr [eax]
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_64b7f5
fstp dword ptr [eax + 030h]
mov edx, dword ptr [edi + 014h]
fstp dword ptr [edx + 034h]
mov eax, dword ptr [edi + 014h]
fstp dword ptr [eax + 038h]
jmp short loc_64b7fe
loc_64b7f5:
fstp dword ptr [edi + 4]
fstp dword ptr [edi + 8]
fstp dword ptr [edi + 0Ch]
loc_64b7fe:
cmp ebp, -1
mov ecx, dword ptr [esi + 010h]
je short loc_64b80f
push ebp
push edi
call near ptr sub_6d14d0
jmp short loc_64b815
loc_64b80f:
push edi
call near ptr sub_6d13a0
loc_64b815:
mov ecx, edi
call near ptr nullsub_42
push 0
mov ecx, edi
call near ptr _ZN4CPed12SetMoveStateE10eMoveState
mov edx, dword ptr [edi]
mov ecx, edi
call dword ptr [edx + 05Ch]
and dword ptr [edi + 01Ch], 0FFFFFFFEh
mov eax, dword ptr [esi + 010h]
db 066h,081h,0B8h,05Ch,04h,00h,00h,0FFh,0FFh ; cmp word ptr [eax + 0x45c], 0xffff
jne short loc_64b847
mov word ptr [eax + 045Ch], 03A98h
loc_64b847:
push 032h
mov ecx, edi
call near ptr _ZN4CPed11SetPedStateE9ePedState
xor eax, eax
mov al, byte ptr [esi + 01Dh]
test al, al
je short loc_64b862
mov ecx, dword ptr [esi + 010h]
push eax
call near ptr _ZN8CVehicle19ClearGettingInFlagsEh
loc_64b862:
mov cl, byte ptr [esi + 01Eh]
test cl, cl
je short loc_64b872
mov eax, dword ptr [esi + 010h]
sub byte ptr [eax + 0485h], cl
loc_64b872:
push 0
mov ecx, edi
call near ptr _ZN4CPed31RemoveWeaponWhenEnteringVehicleEi
mov eax, dword ptr [esi + 010h]
test byte ptr [eax + 0429h], bl
mov eax, dword ptr [edi + 046Ch]
je short loc_64b893
and eax, 0FFFFDFFFh
jmp short loc_64b898
loc_64b893:
or eax, 02000h
loc_64b898:
push edi
mov dword ptr [edi + 046Ch], eax
call near ptr dummy_64F6E0
mov ecx, dword ptr [esi + 010h]
push 0
push edi
push ecx
call near ptr sub_64f720
mov al, byte ptr [esi + 01Ch]
add esp, 010h
test al, al
jne short loc_64b8c9
mov edx, dword ptr [esi + 010h]
mov ecx, dword ptr [esi + 018h]
push 0
push edx
push edi
call near ptr sub_6513a0
loc_64b8c9:
push 060h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 038h], eax
test eax, eax
mov dword ptr [esp + 030h], 1
je short loc_64b8f6
mov ecx, dword ptr [esi + 018h]
mov edx, dword ptr [esi + 010h]
push 0
push ecx
push edx
mov ecx, eax
call near ptr _ZN19CTaskSimpleCarDriveC2EP8CVehicleP28CTaskUtilityLineUpPedWithCarb
jmp short loc_64b8f8
loc_64b8f6:
xor eax, eax
loc_64b8f8:
mov ecx, dword ptr [edi + 047Ch]
push 0
push 4
push eax
add ecx, 4
mov dword ptr [esp + 03Ch], 0FFFFFFFFh
call near ptr _ZN12CTaskManager7SetTaskEP5CTaskib
mov ecx, dword ptr [esp + 028h]
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
mov dword ptr fs:[0], ecx
add esp, 024h
ret 4
db 090h,090h,090h,090h,090h,090h
.text ends
end
