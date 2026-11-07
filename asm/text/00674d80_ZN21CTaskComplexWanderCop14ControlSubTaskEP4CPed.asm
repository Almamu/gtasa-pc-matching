.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CTaskTimer11IsOutOfTimeEv:near
extern _ZN18CTaskComplexWander14ControlSubTaskEP4CPed:near
extern _ZN25CTaskComplexPolicePursuitC2Ev:near
extern _ZN5CTasknwEj:near
extern _eh_handler_674d80:near
extern sub_66b160:near
public _ZN21CTaskComplexWanderCop14ControlSubTaskEP4CPed
public loc_674dcf
public loc_674e19
public loc_674e2f
public loc_674e55
public loc_674e5f
public loc_674e78
.text segment byte public use32 'CODE'
_ZN21CTaskComplexWanderCop14ControlSubTaskEP4CPed:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_674d80
push eax
mov dword ptr fs:[0], esp
push ebx
push esi
push edi
mov edi, dword ptr [esp + 01Ch]
cmp dword ptr [edi + 0598h], 6
mov esi, ecx
mov ebx, dword ptr [esi + 8]
push edi
jne near ptr loc_674e5f
call near ptr sub_66b160
test al, al
je short loc_674e2f
mov al, byte ptr [esi + 04Ch]
test al, al
je short loc_674dcf
lea ecx, [esi + 044h]
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
je near ptr loc_674e78
loc_674dcf:
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push 0
push 1
push edi
call dword ptr [eax + 018h]
test al, al
je near ptr loc_674e78
push 018h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 01Ch], eax
test eax, eax
mov dword ptr [esp + 014h], 0
je short loc_674e19
mov ecx, eax
call near ptr _ZN25CTaskComplexPolicePursuitC2Ev
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_674e19:
xor eax, eax
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_674e2f:
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 044Fh
jne short loc_674e55
mov eax, dword ptr [esi + 8]
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_674e55:
mov eax, dword ptr [esi + 028h]
test eax, eax
jne short loc_674e78
push edi
mov ecx, esi
loc_674e5f:
call near ptr _ZN18CTaskComplexWander14ControlSubTaskEP4CPed
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_674e78:
mov ecx, dword ptr [esp + 0Ch]
pop edi
pop esi
mov eax, ebx
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0Ch
ret 4
db 090h,090h
.text ends
end
