.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskComplexUseClosestFreeScriptedAttractor@@QAE@XZ:near
extern ??_7CTaskComplexUseClosestFreeScriptedAttractorSprint@@6B@:byte
extern _ZN5CTasknwEj:near
extern _eh_handler_4b8870:near
public _ZNK49CTaskComplexUseClosestFreeScriptedAttractorSprint5CloneEv
public loc_4b88b8
.text segment byte public use32 'CODE'
_ZNK49CTaskComplexUseClosestFreeScriptedAttractorSprint5CloneEv:
push -1
push offset _eh_handler_4b8870
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push esi
push 010h
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 4], esi
xor eax, eax
cmp esi, eax
mov dword ptr [esp + 010h], eax
je short loc_4b88b8
push eax
mov ecx, esi
call near ptr ??0CTaskComplexUseClosestFreeScriptedAttractor@@QAE@XZ
mov dword ptr [esi], offset ??_7CTaskComplexUseClosestFreeScriptedAttractorSprint@@6B@
mov dword ptr [esi + 0Ch], 7
mov eax, esi
loc_4b88b8:
mov ecx, dword ptr [esp + 8]
pop esi
mov dword ptr fs:[0], ecx
add esp, 010h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
