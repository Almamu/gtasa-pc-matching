.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CEventD2Ev:near
extern _ZN7CEntity19CleanUpOldReferenceEPPS_:near
extern _eh_handler_5f6200:near
extern _ZTV23CEventCreatePartnerTask:byte
public _ZN23CEventCreatePartnerTaskD2Ev
public loc_5f623b
.text segment byte public use32 'CODE'
_ZN23CEventCreatePartnerTaskD2Ev:
push -1
push offset _eh_handler_5f6200
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push esi
mov esi, ecx
mov dword ptr [esp + 4], esi
mov dword ptr [esi], offset _ZTV23CEventCreatePartnerTask
mov ecx, dword ptr [esi + 010h]
test ecx, ecx
lea eax, [esi + 010h]
mov dword ptr [esp + 010h], 0
je short loc_5f623b
push eax
call near ptr _ZN7CEntity19CleanUpOldReferenceEPPS_
loc_5f623b:
mov ecx, esi
mov dword ptr [esp + 010h], 0FFFFFFFFh
call near ptr _ZN6CEventD2Ev
mov ecx, dword ptr [esp + 8]
pop esi
mov dword ptr fs:[0], ecx
add esp, 010h
ret
db 090h,090h,090h,090h,090h,090h
.text ends
end
