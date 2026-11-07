.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??_7CTaskSimpleLookAbout@@6B@:byte
extern _ZN23CTaskSimpleRunTimedAnimC2E12AssocGroupId11AnimationIdffiiPKcb:near
extern _ZN5CTasknwEj:near
extern _eh_handler_48e0f0:near
extern aLookabout:byte
public ?clone@CTaskSimpleLookAbout@@UAEPAVCTask@@@Z
public ?Clone@CTaskSimpleLookAbout@@UBEPAVCTask@@XZ
public loc_48e14f
.text segment byte public use32 'CODE'
?clone@CTaskSimpleLookAbout@@UAEPAVCTask@@@Z:
?Clone@CTaskSimpleLookAbout@@UBEPAVCTask@@XZ:
push -1
push offset _eh_handler_48e0f0
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push esi
push edi
push 034h
mov edi, ecx
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 8], esi
xor eax, eax
cmp esi, eax
mov dword ptr [esp + 014h], eax
je short loc_48e14f
mov ecx, dword ptr [edi + 020h]
push eax
push offset aLookabout
push 01A6h
push ecx
push 0C0800000h
push 040800000h
push 9
push eax
mov ecx, esi
call near ptr _ZN23CTaskSimpleRunTimedAnimC2E12AssocGroupId11AnimationIdffiiPKcb
mov dword ptr [esi], offset ??_7CTaskSimpleLookAbout@@6B@
mov eax, esi
loc_48e14f:
mov ecx, dword ptr [esp + 0Ch]
pop edi
pop esi
mov dword ptr fs:[0], ecx
add esp, 010h
ret
.text ends
end
