.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??_7CTaskSimplePause@@6B@:byte
extern _ZN11CTaskSimpleC2Ev:near
extern _ZN5CTasknwEj:near
extern _ZNK4CPed8IsPlayerEv:near
extern _eh_handler_690f30:near
public CTask_870ADC__m24
public ?CreateFirstSubTask@CTaskComplexFacial@@UAEPAVCTask@@PAVCPed@@@Z
public loc_690f5b
public loc_690fa8
.text segment byte public use32 'CODE'
CTask_870ADC__m24:
?CreateFirstSubTask@CTaskComplexFacial@@UAEPAVCTask@@PAVCPed@@@Z:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_690f30
push eax
mov dword ptr fs:[0], esp
push ebx
push esi
mov esi, ecx
mov ecx, dword ptr [esp + 018h]
call near ptr _ZNK4CPed8IsPlayerEv
xor ebx, ebx
test al, al
je short loc_690f5b
mov byte ptr [esi + 0Ch], bl
loc_690f5b:
push 018h
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 018h], esi
cmp esi, ebx
mov dword ptr [esp + 010h], ebx
je short loc_690fa8
mov ecx, esi
call near ptr _ZN11CTaskSimpleC2Ev
mov dword ptr [esi], offset ??_7CTaskSimplePause@@6B@
mov dword ptr [esi + 8], ebx
mov dword ptr [esi + 0Ch], ebx
mov byte ptr [esi + 010h], bl
mov byte ptr [esi + 011h], bl
mov dword ptr [esi + 014h], 01388h
mov eax, esi
mov ecx, dword ptr [esp + 8]
mov dword ptr fs:[0], ecx
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_690fa8:
mov ecx, dword ptr [esp + 8]
pop esi
xor eax, eax
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0Ch
ret 4
db 090h,090h,090h
.text ends
end
