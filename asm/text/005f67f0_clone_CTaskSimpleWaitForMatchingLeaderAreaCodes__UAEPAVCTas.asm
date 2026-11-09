.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskSimpleWaitUntilAreaCodesMatch@@QAE@PAVCEntity@@@Z:near
extern ??_7CTaskSimpleWaitForMatchingLeaderAreaCodes@@6B@:byte
extern _ZN5CTasknwEj:near
extern _eh_handler_5f67f0:near
public _ZNK40CTaskSimpleWaitUntilLeaderAreaCodesMatch5CloneEv
public loc_5f6852
.text segment byte public use32 'CODE'
_ZNK40CTaskSimpleWaitUntilLeaderAreaCodesMatch5CloneEv:
push -1
push offset _eh_handler_5f67f0
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push esi
push edi
push 038h
mov edi, ecx
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 8], esi
test esi, esi
mov dword ptr [esp + 014h], 0
je short loc_5f6852
mov eax, dword ptr [edi + 020h]
push eax
mov ecx, esi
call near ptr ??0CTaskSimpleWaitUntilAreaCodesMatch@@QAE@PAVCEntity@@@Z
pop edi
mov dword ptr [esi], offset ??_7CTaskSimpleWaitForMatchingLeaderAreaCodes@@6B@
mov byte ptr [esi + 024h], 0
mov byte ptr [esi + 034h], 0
mov eax, esi
pop esi
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
add esp, 010h
ret
loc_5f6852:
mov ecx, dword ptr [esp + 0Ch]
pop edi
xor eax, eax
pop esi
mov dword ptr fs:[0], ecx
add esp, 010h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
