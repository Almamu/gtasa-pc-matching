.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??_7CTaskComplexLeaveAnyCar@@6B@:byte
extern _ZN12CTaskComplexC2Ev:near
extern _ZN5CTasknwEj:near
extern _eh_handler_4211c0:near
public _ZNK23CTaskComplexLeaveAnyCar5CloneEv
public loc_421221
.text segment byte public use32 'CODE'
_ZNK23CTaskComplexLeaveAnyCar5CloneEv:
push -1
push offset _eh_handler_4211c0
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 8
push esi
push edi
push 014h
mov edi, ecx
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 0Ch], esi
xor eax, eax
cmp esi, eax
mov dword ptr [esp + 018h], eax
je short loc_421221
mov al, byte ptr [edi + 010h]
push ebx
mov bl, byte ptr [edi + 011h]
mov edi, dword ptr [edi + 0Ch]
mov ecx, esi
mov byte ptr [esp + 0Ch], al
call near ptr _ZN12CTaskComplexC2Ev
mov cl, byte ptr [esp + 0Ch]
mov byte ptr [esi + 011h], bl
mov dword ptr [esi], offset ??_7CTaskComplexLeaveAnyCar@@6B@
mov dword ptr [esi + 0Ch], edi
mov byte ptr [esi + 010h], cl
mov eax, esi
pop ebx
loc_421221:
mov ecx, dword ptr [esp + 010h]
pop edi
pop esi
mov dword ptr fs:[0], ecx
add esp, 014h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
