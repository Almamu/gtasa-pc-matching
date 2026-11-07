.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPlaceable14SetOrientationEfff:near
extern _ZN10CPlayerPedC2Eib:near
extern _ZN4CPednwEj:near
extern _ZN6CWorld3AddEP7CEntity:near
extern _ZN6CWorld7PlayersE:byte
extern _eh_handler_60d790:near
extern unk_b7ce74:byte
public _ZN10CPlayerPed14SetupPlayerPedEi
public loc_60d7d5
public loc_60d7d7
public loc_60d7fc
.text segment byte public use32 'CODE'
_ZN10CPlayerPed14SetupPlayerPedEi:
push -1
push offset _eh_handler_60d790
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push esi
push edi
push 07A4h
call near ptr _ZN4CPednwEj
add esp, 4
mov dword ptr [esp + 8], eax
test eax, eax
mov edi, dword ptr [esp + 01Ch]
mov dword ptr [esp + 014h], 0
je short loc_60d7d5
push 0
push edi
mov ecx, eax
call near ptr _ZN10CPlayerPedC2Eib
jmp short loc_60d7d7
loc_60d7d5:
xor eax, eax
loc_60d7d7:
mov esi, edi
imul esi, esi, 0190h
mov ecx, edi
dec ecx
mov dword ptr [esp + 014h], 0FFFFFFFFh
mov dword ptr [esi + _ZN6CWorld7PlayersE], eax
jne short loc_60d7fc
mov dword ptr [eax + 0598h], 1
loc_60d7fc:
mov ecx, dword ptr [esi + _ZN6CWorld7PlayersE]
push 0
push 0
push 0
call near ptr _ZN10CPlaceable14SetOrientationEfff
mov eax, dword ptr [esi + _ZN6CWorld7PlayersE]
push eax
call near ptr _ZN6CWorld3AddEP7CEntity
mov ecx, dword ptr [esi + _ZN6CWorld7PlayersE]
add esp, 4
mov byte ptr [ecx + 071Ah], 064h
mov ecx, dword ptr [esp + 0Ch]
pop edi
mov byte ptr [esi + unk_b7ce74], 0
pop esi
mov dword ptr fs:[0], ecx
add esp, 010h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
