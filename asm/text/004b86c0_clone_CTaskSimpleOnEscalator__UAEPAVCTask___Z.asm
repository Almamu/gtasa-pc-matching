.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0_7CTaskSimpleOnEscalator@@6B@:byte
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _ZN5CTasknwEj:near
extern _eh_handler_4b86c0:near
public _ZNK22CTaskSimpleOnEscalator5CloneEv
public loc_4b8709
.text segment byte public use32 'CODE'
_ZNK22CTaskSimpleOnEscalator5CloneEv:
push -1
push offset _eh_handler_4b86c0
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push esi
push 020h
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 4], esi
xor eax, eax
cmp esi, eax
mov dword ptr [esp + 010h], eax
je short loc_4b8709
push 041000000h
push eax
push 1
push eax
mov ecx, esi
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
mov dword ptr [esi], offset ??0_7CTaskSimpleOnEscalator@@6B@
mov eax, esi
loc_4b8709:
mov ecx, dword ptr [esp + 8]
pop esi
mov dword ptr fs:[0], ecx
add esp, 010h
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
