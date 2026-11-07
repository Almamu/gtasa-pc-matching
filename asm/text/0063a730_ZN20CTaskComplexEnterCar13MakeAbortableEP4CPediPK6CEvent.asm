.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??1CTaskSimpleStandStill@@UAE@XZ:near
extern _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed:near
extern CTaskSimpleCarCloseDoorFromOutside__ctor:near
extern CTaskSimpleCarCloseDoorFromOutside__dtor:near
extern CTaskSimpleCarCloseDoorFromOutside__m18:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _ZN23CTaskSimpleCarSetPedOut10ProcessPedEP4CPed:near
extern _ZN23CTaskSimpleCarSetPedOutC2EP8CVehicleib:near
extern _ZN23CTaskSimpleCarSetPedOutD2Ev:near
extern _eh_handler_63a730:near
extern sub_64ee10:near
public _ZN20CTaskComplexEnterCar13MakeAbortableEP4CPediPK6CEvent
public loc_63a76a
public loc_63a7de
public loc_63a827
public loc_63a84f
public loc_63a870
.text segment byte public use32 'CODE'
_ZN20CTaskComplexEnterCar13MakeAbortableEP4CPediPK6CEvent:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_63a730
push eax
mov dword ptr fs:[0], esp
sub esp, 03Ch
push ebx
push esi
mov esi, ecx
mov eax, dword ptr [esi + 0Ch]
xor ebx, ebx
cmp eax, ebx
jne short loc_63a76a
pop esi
mov al, 1
pop ebx
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr fs:[0], ecx
add esp, 048h
ret 0Ch
loc_63a76a:
mov ecx, dword ptr [esi + 8]
push edi
mov edi, dword ptr [esp + 05Ch]
cmp edi, 2
jne near ptr loc_63a84f
mov eax, dword ptr [ecx]
push ebp
mov ebp, dword ptr [esp + 064h]
push ebp
push edi
mov edi, dword ptr [esp + 064h]
push edi
call dword ptr [eax + 018h]
push 041000000h
push ebx
push ebx
push -1
lea ecx, [esp + 03Ch]
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
push edi
lea ecx, [esp + 030h]
mov dword ptr [esp + 058h], ebx
call near ptr _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed
mov eax, dword ptr [esi + 014h]
cmp eax, ebx
je short loc_63a7de
mov ecx, dword ptr [esi + 0Ch]
push ebx
push eax
push ecx
lea ecx, [esp + 01Ch]
call near ptr _ZN23CTaskSimpleCarSetPedOutC2EP8CVehicleib
push edi
lea ecx, [esp + 014h]
mov byte ptr [esp + 058h], 1
call near ptr _ZN23CTaskSimpleCarSetPedOut10ProcessPedEP4CPed
lea ecx, [esp + 010h]
mov byte ptr [esp + 054h], bl
call near ptr _ZN23CTaskSimpleCarSetPedOutD2Ev
loc_63a7de:
mov eax, dword ptr [esi + 014h]
cmp eax, ebx
je short loc_63a827
mov edx, dword ptr [esi + 0Ch]
push eax
push edx
call near ptr sub_64ee10
add esp, 8
test al, al
je short loc_63a827
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [esi + 0Ch]
push ebx
push eax
push ecx
lea ecx, [esp + 01Ch]
call near ptr CTaskSimpleCarCloseDoorFromOutside__ctor
push ebp
push 2
push edi
lea ecx, [esp + 01Ch]
mov byte ptr [esp + 060h], 2
call near ptr CTaskSimpleCarCloseDoorFromOutside__m18
lea ecx, [esp + 010h]
mov byte ptr [esp + 054h], bl
call near ptr CTaskSimpleCarCloseDoorFromOutside__dtor
loc_63a827:
lea ecx, [esp + 02Ch]
mov dword ptr [esp + 054h], 0FFFFFFFFh
call near ptr ??1CTaskSimpleStandStill@@UAE@XZ
pop ebp
pop edi
pop esi
mov al, 1
pop ebx
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr fs:[0], ecx
add esp, 048h
ret 0Ch
loc_63a84f:
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 0320h
jne short loc_63a870
mov edx, dword ptr [esp + 060h]
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push edx
mov edx, dword ptr [esp + 05Ch]
push edi
push edx
call dword ptr [eax + 018h]
mov bl, al
loc_63a870:
mov ecx, dword ptr [esp + 048h]
pop edi
pop esi
mov al, bl
pop ebx
mov dword ptr fs:[0], ecx
add esp, 048h
ret 0Ch
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
