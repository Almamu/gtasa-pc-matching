.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??_7CTaskSimpleStandStill@@6B@:byte
extern _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed:near
extern TheCamera:byte
extern _ZN10CPlayerPed17ClearWeaponTargetEv:near
extern _ZN11CTaskSimpleC2Ev:near
extern _ZN11CTaskSimpleD2Ev:near
extern _ZN18CTaskSimpleRunAnimC2E12AssocGroupId11AnimationIdfiPKcb:near
extern _ZN4CPed16SetCurrentWeaponE11eWeaponType:near
extern _ZN5CTasknwEj:near
extern _ZN7CCamera21ClearPlayerWeaponModeEv:near
extern _ZNK4CPed8IsPlayerEv:near
extern _eh_handler_634c10:near
extern aPhonein:byte
public CTaskComplexUseMobilePhone__m24
public loc_634c61
public loc_634c8d
public loc_634c9e
public loc_634cb3
public loc_634d2c
.text segment byte public use32 'CODE'
CTaskComplexUseMobilePhone__m24:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_634c10
push eax
mov dword ptr fs:[0], esp
sub esp, 020h
push ebx
push esi
mov esi, dword ptr [esp + 038h]
mov ebx, dword ptr [esi + 0478h]
mov edx, dword ptr [esi + 0474h]
or edx, 0400000h
or ebx, 2
mov ecx, esi
mov dword ptr [esi + 0478h], ebx
mov dword ptr [esi + 0474h], edx
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_634c61
mov ecx, esi
call near ptr _ZN10CPlayerPed17ClearWeaponTargetEv
loc_634c61:
mov eax, dword ptr [esi + 070Ch]
xor ebx, ebx
cmp eax, 037h
jne short loc_634c8d
movsx eax, byte ptr [esi + 0718h]
imul eax, eax, 01Ch
mov ecx, dword ptr [eax + esi*1 + 05A0h]
mov dword ptr [esi + 070Ch], ecx
push ebx
mov ecx, esi
call near ptr _ZN4CPed16SetCurrentWeaponE11eWeaponType
loc_634c8d:
mov eax, dword ptr [esi + 0480h]
cmp eax, ebx
je short loc_634c9e
mov byte ptr [eax + 085h], 1
loc_634c9e:
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_634cb3
mov ecx, offset TheCamera
call near ptr _ZN7CCamera21ClearPlayerWeaponModeEv
loc_634cb3:
lea ecx, [esp + 8]
call near ptr _ZN11CTaskSimpleC2Ev
mov dword ptr [esp + 8], offset ??_7CTaskSimpleStandStill@@6B@
mov dword ptr [esp + 010h], ebx
mov dword ptr [esp + 014h], ebx
mov dword ptr [esp + 018h], ebx
mov byte ptr [esp + 01Ch], bl
mov byte ptr [esp + 01Dh], bl
mov byte ptr [esp + 020h], bl
mov byte ptr [esp + 021h], bl
mov dword ptr [esp + 024h], 041000000h
push esi
lea ecx, [esp + 0Ch]
mov dword ptr [esp + 034h], ebx
call near ptr _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 038h], eax
cmp eax, ebx
mov byte ptr [esp + 030h], 1
je short loc_634d2c
push ebx
push offset aPhonein
push 0642h
push 040800000h
push 091h
push ebx
mov ecx, eax
call near ptr _ZN18CTaskSimpleRunAnimC2E12AssocGroupId11AnimationIdfiPKcb
mov ebx, eax
loc_634d2c:
lea ecx, [esp + 8]
mov dword ptr [esp + 030h], 0FFFFFFFFh
mov dword ptr [esp + 8], offset ??_7CTaskSimpleStandStill@@6B@
call near ptr _ZN11CTaskSimpleD2Ev
mov ecx, dword ptr [esp + 028h]
pop esi
mov eax, ebx
pop ebx
mov dword ptr fs:[0], ecx
add esp, 02Ch
ret 4
db 090h,090h,090h,090h,090h,090h
.text ends
end
