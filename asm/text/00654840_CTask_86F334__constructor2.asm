.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN11CPointRoutenwEj:near
extern _ZN12CTaskComplexC2Ev:near
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _ZN7CVector9NormaliseEv:near
extern __vt__CTask_86F334:byte
extern _eh_handler_654840:near
public CTask_86F334__constructor2
public loc_654903
public loc_654905
public loc_65491e
public loc_654920
.text segment byte public use32 'CODE'
CTask_86F334__constructor2:
push -1
push offset _eh_handler_654840
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push ebp
push esi
mov esi, ecx
push edi
mov dword ptr [esp + 0Ch], esi
call near ptr _ZN12CTaskComplexC2Ev
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [esi], offset __vt__CTask_86F334
mov edx, dword ptr [ecx]
lea eax, [esi + 020h]
mov dword ptr [eax], edx
mov edx, dword ptr [ecx + 4]
mov dword ptr [eax + 4], edx
mov ecx, dword ptr [ecx + 8]
mov edx, dword ptr [esp + 030h]
mov dword ptr [eax + 8], ecx
mov edi, dword ptr [edx]
lea ecx, [esi + 02Ch]
mov eax, ecx
mov dword ptr [eax], edi
mov edi, dword ptr [edx + 4]
mov dword ptr [eax + 4], edi
mov edx, dword ptr [edx + 8]
mov dword ptr [eax + 8], edx
mov eax, dword ptr [esp + 024h]
mov dword ptr [esi + 038h], eax
mov eax, dword ptr [esp + 028h]
mov ebp, dword ptr [eax]
lea edi, [esi + 038h]
lea edx, [esi + 03Ch]
mov dword ptr [edx], ebp
mov ebp, dword ptr [eax + 4]
mov dword ptr [edx + 4], ebp
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 8], eax
mov dl, byte ptr [esp + 020h]
mov al, byte ptr [esi + 049h]
mov byte ptr [esi + 048h], dl
mov dl, byte ptr [esp + 034h]
and al, 0C4h
and dl, 1
or al, dl
or al, 4
mov dword ptr [esp + 018h], 0
mov byte ptr [esi + 049h], al
mov byte ptr [esi + 04Ah], 0
mov dword ptr [esi + 034h], 0
call near ptr _ZN7CVector9NormaliseEv
push 064h
call near ptr _ZN11CPointRoutenwEj
add esp, 4
test eax, eax
je short loc_654903
mov dword ptr [eax], 0
jmp short loc_654905
loc_654903:
xor eax, eax
loc_654905:
push 064h
mov dword ptr [esi + 0Ch], eax
call near ptr _ZN11CPointRoutenwEj
add esp, 4
test eax, eax
je short loc_65491e
mov dword ptr [eax], 0
jmp short loc_654920
loc_65491e:
xor eax, eax
loc_654920:
mov ecx, dword ptr [edi]
push edi
mov dword ptr [esi + 010h], eax
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
mov ecx, dword ptr [esp + 010h]
pop edi
mov eax, esi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
add esp, 010h
ret 018h
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
