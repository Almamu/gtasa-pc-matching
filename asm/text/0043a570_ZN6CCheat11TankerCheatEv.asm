.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPlaceable14SetOrientationEfff:near
extern CPlaceable__SetPositionVector:near
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN10CStreaming22LoadAllRequestedModelsEb:near
extern _ZN6CCheat12VehicleCheatEi:near
extern _ZN6CWorld3AddEP7CEntity:near
extern _ZN8CTrailerC2Eih:near
extern _ZN8CVehiclenwEj:near
extern _eh_handler_43a570:near
extern unk_8e7a70:byte
public _ZN6CCheat11TankerCheatEv
public loc_43a5f1
public loc_43a5f3
public loc_43a60b
public loc_43a60e
public loc_43a646
public loc_43a647
.text segment byte public use32 'CODE'
_ZN6CCheat11TankerCheatEv:
push -1
push offset _eh_handler_43a570
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push edi
push 0202h
call near ptr _ZN6CCheat12VehicleCheatEi
mov edi, eax
add esp, 4
test edi, edi
je near ptr loc_43a647
push 0
push 0248h
call near ptr _ZN10CStreaming12RequestModelEii
push 0
call near ptr _ZN10CStreaming22LoadAllRequestedModelsEb
mov al, byte ptr ds:[unk_8e7a70]
add esp, 0Ch
cmp al, 1
jne near ptr loc_43a647
push esi
push 09F4h
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 8], eax
test eax, eax
mov dword ptr [esp + 014h], 0
je short loc_43a5f1
push 1
push 0248h
mov ecx, eax
call near ptr _ZN8CTrailerC2Eih
mov esi, eax
jmp short loc_43a5f3
loc_43a5f1:
xor esi, esi
loc_43a5f3:
test esi, esi
mov dword ptr [esp + 014h], 0FFFFFFFFh
je short loc_43a646
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_43a60b
add eax, 030h
jmp short loc_43a60e
loc_43a60b:
lea eax, [edi + 4]
loc_43a60e:
push eax
mov ecx, esi
call near ptr CPlaceable__SetPositionVector
push 0405F66F3h
push 0
push 0
mov ecx, esi
call near ptr _ZN10CPlaceable14SetOrientationEfff
mov al, byte ptr [esi + 036h]
and al, 7
or al, 020h
push esi
mov byte ptr [esi + 036h], al
call near ptr _ZN6CWorld3AddEP7CEntity
mov edx, dword ptr [esi]
add esp, 4
push 1
push edi
mov ecx, esi
call dword ptr [edx + 0F4h]
loc_43a646:
pop esi
loc_43a647:
mov ecx, dword ptr [esp + 8]
pop edi
mov dword ptr fs:[0], ecx
add esp, 010h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
