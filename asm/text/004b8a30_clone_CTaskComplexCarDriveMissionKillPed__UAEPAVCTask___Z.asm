.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskComplexCarDriveMission@@QAE@PAVCVehicle@@PAV2@IIM@Z:near
extern ??_7CTaskComplexCarDriveMissionKillPed@@6B@:byte
extern _ZN5CTasknwEj:near
extern _eh_handler_4b8a30:near
public _ZNK34CTaskComplexCarDriveMissionKillPed5CloneEv
public loc_4b8a84
.text segment byte public use32 'CODE'
_ZNK34CTaskComplexCarDriveMissionKillPed5CloneEv:
push -1
push offset _eh_handler_4b8a30
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push esi
push edi
push 02Ch
mov edi, ecx
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 8], esi
xor eax, eax
cmp esi, eax
mov dword ptr [esp + 014h], eax
je short loc_4b8a84
mov eax, dword ptr [edi + 024h]
mov ecx, dword ptr [edi + 0Ch]
push 042200000h
push 3
push 036h
push eax
push ecx
mov ecx, esi
call near ptr ??0CTaskComplexCarDriveMission@@QAE@PAVCVehicle@@PAV2@IIM@Z
mov dword ptr [esi], offset ??_7CTaskComplexCarDriveMissionKillPed@@6B@
mov eax, esi
loc_4b8a84:
mov ecx, dword ptr [esp + 0Ch]
pop edi
pop esi
mov dword ptr fs:[0], ecx
add esp, 010h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
