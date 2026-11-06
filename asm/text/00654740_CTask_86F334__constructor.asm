.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN11CPointRoutenwEj:near
extern _ZN12CTaskComplexC2Ev:near
extern _ZN7CVector9NormaliseEv:near
extern __vt__CTask_86F334:byte
extern _eh_handler_654740:near
public CTask_86F334__constructor
public loc_6547ef
public loc_6547f1
public loc_654809
public loc_65480c
.text segment byte public use32 'CODE'
CTask_86F334__constructor:
push -1
push offset _eh_handler_654740
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push ebx
push esi
mov esi, ecx
push edi
mov dword ptr [esp + 0Ch], esi
call near ptr _ZN12CTaskComplexC2Ev
mov ecx, dword ptr [esp + 024h]
mov dword ptr [esi], offset __vt__CTask_86F334
mov edx, dword ptr [ecx]
lea eax, [esi + 014h]
mov dword ptr [eax], edx
mov edx, dword ptr [ecx + 4]
mov dword ptr [eax + 4], edx
mov ecx, dword ptr [ecx + 8]
mov dword ptr [eax + 8], ecx
mov eax, dword ptr [esp + 028h]
mov ecx, dword ptr [eax]
lea edx, [esi + 020h]
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 8], eax
mov edx, dword ptr [esp + 02Ch]
mov edi, dword ptr [edx]
lea ecx, [esi + 02Ch]
mov eax, ecx
mov dword ptr [eax], edi
mov edi, dword ptr [edx + 4]
mov dword ptr [eax + 4], edi
mov edx, dword ptr [edx + 8]
mov dword ptr [eax + 8], edx
mov al, byte ptr [esp + 020h]
mov dl, byte ptr [esi + 049h]
mov byte ptr [esi + 048h], al
mov al, byte ptr [esp + 030h]
xor ebx, ebx
and dl, 0C0h
and al, 1
or dl, al
mov dword ptr [esp + 018h], ebx
mov dword ptr [esi + 038h], ebx
mov byte ptr [esi + 049h], dl
mov byte ptr [esi + 04Ah], bl
mov dword ptr [esi + 034h], ebx
call near ptr _ZN7CVector9NormaliseEv
push 064h
call near ptr _ZN11CPointRoutenwEj
add esp, 4
cmp eax, ebx
je short loc_6547ef
mov dword ptr [eax], ebx
jmp short loc_6547f1
loc_6547ef:
xor eax, eax
loc_6547f1:
push 064h
mov dword ptr [esi + 0Ch], eax
call near ptr _ZN11CPointRoutenwEj
add esp, 4
cmp eax, ebx
je short loc_654809
mov dword ptr [eax], ebx
mov dword ptr [esi + 010h], eax
jmp short loc_65480c
loc_654809:
mov dword ptr [esi + 010h], ebx
loc_65480c:
mov ecx, dword ptr [esp + 010h]
pop edi
mov eax, esi
pop esi
pop ebx
mov dword ptr fs:[0], ecx
add esp, 010h
ret 014h
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
