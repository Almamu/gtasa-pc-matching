.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN16IKChainManager_c9IsLookingEP4CPed:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern _ZNK4CPed7IsAliveEv:near
extern g_ikChainMan:byte
extern sub_6181d0:near
public CEventSexyPed__m14
public _ZNK13CEventSexyPed10AffectsPedEv
public loc_4aef53
public loc_4aef9e
public loc_4aefec
public loc_4af000
public loc_4af008
.text segment byte public use32 'CODE'
CEventSexyPed__m14:
_ZNK13CEventSexyPed10AffectsPedEv:
push ebx
push esi
push edi
mov edi, dword ptr [esp + 010h]
mov ebx, ecx
mov ecx, edi
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je near ptr loc_4af008
mov ecx, dword ptr [ebx + 014h]
test ecx, ecx
je near ptr loc_4af008
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je near ptr loc_4af008
push edi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
je short loc_4aef53
push edi
mov ecx, offset g_ikChainMan
call near ptr sub_6181d0
cmp eax, dword ptr [ebx + 014h]
je near ptr loc_4af008
loc_4aef53:
mov eax, dword ptr [edi + 047Ch]
push 04B2h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
mov esi, eax
test esi, esi
jne short loc_4aef9e
mov eax, dword ptr [edi + 047Ch]
push 04BFh
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
mov esi, eax
test esi, esi
jne short loc_4aef9e
mov edi, dword ptr [edi + 047Ch]
push 04B3h
lea ecx, [edi + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
mov esi, eax
test esi, esi
je short loc_4af000
loc_4aef9e:
mov eax, dword ptr [ebx + 014h]
mov eax, dword ptr [eax + 047Ch]
push 04B2h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
jne short loc_4aefec
mov ecx, dword ptr [ebx + 014h]
mov eax, dword ptr [ecx + 047Ch]
push 04BFh
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
jne short loc_4aefec
mov edx, dword ptr [ebx + 014h]
mov eax, dword ptr [edx + 047Ch]
push 04B3h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
je short loc_4af000
loc_4aefec:
mov edx, dword ptr [eax]
mov ecx, eax
call dword ptr [edx + 010h]
mov edi, eax
mov eax, dword ptr [esi]
mov ecx, esi
call dword ptr [eax + 010h]
cmp eax, edi
je short loc_4af008
loc_4af000:
pop edi
pop esi
mov al, 1
pop ebx
ret 4
loc_4af008:
pop edi
pop esi
xor al, al
pop ebx
ret 4
.text ends
end
