.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CEventC2Ev:near
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _eh_handler_5f6190:near
extern _ZTV23CEventCreatePartnerTask:byte
public _ZN23CEventCreatePartnerTaskC2EiP4CPedhf
public loc_5f61e8
.text segment byte public use32 'CODE'
_ZN23CEventCreatePartnerTaskC2EiP4CPedhf:
push -1
push offset _eh_handler_5f6190
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push esi
mov esi, ecx
mov dword ptr [esp + 4], esi
call near ptr _ZN6CEventC2Ev
mov eax, dword ptr [esp + 018h]
mov dl, byte ptr [esp + 020h]
mov ecx, dword ptr [esp + 01Ch]
test ecx, ecx
mov dword ptr [esi + 0Ch], eax
mov byte ptr [esi + 014h], dl
mov edx, dword ptr [esp + 024h]
lea eax, [esi + 010h]
mov dword ptr [esp + 010h], 0
mov dword ptr [esi], offset _ZTV23CEventCreatePartnerTask
mov dword ptr [eax], ecx
mov dword ptr [esi + 018h], edx
je short loc_5f61e8
push eax
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
loc_5f61e8:
mov ecx, dword ptr [esp + 8]
mov eax, esi
pop esi
mov dword ptr fs:[0], ecx
add esp, 010h
ret 010h
db 090h,090h,090h,090h
.text ends
end
