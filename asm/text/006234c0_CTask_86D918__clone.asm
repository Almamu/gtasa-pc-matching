.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN30CTaskComplexKillPedOnFootArmedC2EP4CPedjjji:near
extern _ZN5CTasknwEj:near
extern _eh_handler_6234c0:near
public CTask_86D918__clone
public loc_623511
public loc_623513
.text segment byte public use32 'CODE'
CTask_86D918__clone:
push -1
push offset _eh_handler_6234c0
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push esi
push 05Ch
mov esi, ecx
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 4], eax
test eax, eax
mov dword ptr [esp + 010h], 0
je short loc_623511
movsx ecx, byte ptr [esi + 030h]
mov edx, dword ptr [esi + 024h]
push ecx
mov ecx, dword ptr [esi + 020h]
push edx
mov edx, dword ptr [esi + 01Ch]
push ecx
mov ecx, dword ptr [esi + 0Ch]
push edx
push ecx
mov ecx, eax
call near ptr _ZN30CTaskComplexKillPedOnFootArmedC2EP4CPedjjji
jmp short loc_623513
loc_623511:
xor eax, eax
loc_623513:
mov dl, byte ptr [esi + 035h]
mov ecx, dword ptr [esp + 8]
mov byte ptr [eax + 035h], dl
pop esi
mov dword ptr fs:[0], ecx
add esp, 010h
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
