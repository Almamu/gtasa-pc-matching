.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??_7CTaskSimpleTogglePedThreatScanner@@6B@:byte
extern _ZN11CTaskSimpleC2Ev:near
extern _ZN5CTasknwEj:near
extern _eh_handler_492d50:near
public _ZNK33CTaskSimpleTogglePedThreatScanner5CloneEv
public loc_492db9
.text segment byte public use32 'CODE'
_ZNK33CTaskSimpleTogglePedThreatScanner5CloneEv:
push -1
push offset _eh_handler_492d50
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 0Ch
push esi
push edi
push 0Ch
mov edi, ecx
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 010h], esi
xor eax, eax
cmp esi, eax
mov dword ptr [esp + 01Ch], eax
je short loc_492db9
mov cl, byte ptr [edi + 8]
mov al, byte ptr [edi + 9]
mov byte ptr [esp + 8], cl
push ebx
mov bl, byte ptr [edi + 0Ah]
mov ecx, esi
mov byte ptr [esp + 010h], al
call near ptr _ZN11CTaskSimpleC2Ev
mov al, byte ptr [esp + 010h]
mov dl, byte ptr [esp + 0Ch]
mov byte ptr [esi + 9], al
mov byte ptr [esi + 0Ah], bl
mov dword ptr [esi], offset ??_7CTaskSimpleTogglePedThreatScanner@@6B@
mov byte ptr [esi + 8], dl
mov eax, esi
pop ebx
loc_492db9:
mov ecx, dword ptr [esp + 014h]
pop edi
pop esi
mov dword ptr fs:[0], ecx
add esp, 018h
ret
db 090h,090h,090h,090h,090h,090h
.text ends
end
