.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPlaceable14SetOrientationEfff:near
extern _ZN31CTaskComplexCarSlowBeDraggedOut24PrepareVehicleForPedExitEP4CPed:near
extern _ZN4CPed11SetPedStateE9ePedState:near
extern sub_648520:near
extern sub_64c6a0:near
public _ZN31CTaskComplexCarSlowBeDraggedOut18CreateFirstSubTaskEP4CPed
public loc_64c90e
public loc_64c91d
.text segment byte public use32 'CODE'
_ZN31CTaskComplexCarSlowBeDraggedOut18CreateFirstSubTaskEP4CPed:
push esi
mov esi, dword ptr [esp + 8]
mov eax, dword ptr [esi + 046Ch]
test ah, 1
push edi
mov edi, ecx
je short loc_64c91d
mov eax, dword ptr [esi + 058Ch]
test eax, eax
je short loc_64c91d
push esi
call near ptr _ZN31CTaskComplexCarSlowBeDraggedOut24PrepareVehicleForPedExitEP4CPed
mov eax, dword ptr [esi + 0558h]
push eax
push 0
push 0
mov ecx, esi
call near ptr _ZN10CPlaceable14SetOrientationEfff
push 0
mov ecx, esi
call near ptr _ZN4CPed11SetPedStateE9ePedState
push esi
mov ecx, edi
call near ptr sub_648520
mov al, byte ptr [edi + 014h]
test al, al
mov ecx, edi
je short loc_64c90e
push 0342h
call near ptr sub_64c6a0
pop edi
pop esi
ret 4
loc_64c90e:
push 0335h
call near ptr sub_64c6a0
pop edi
pop esi
ret 4
loc_64c91d:
pop edi
xor eax, eax
pop esi
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
