.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CheckTaskGoToPOINT:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern _ZNK12CTaskManager21GetSimplestActiveTaskEv:near
extern _ZNK16CPedIntelligence14FindTaskByTypeEi:near
extern _ZNK4CPed7IsAliveEv:near
public CEventPotentialWalkIntoPed__m14
public _ZNK26CEventPotentialWalkIntoPed10AffectsPedEv
public loc_4ae820
public loc_4ae827
public loc_4ae873
public loc_4ae8c1
public loc_4ae8d7
public loc_4ae8f6
public loc_4ae912
public loc_4ae939
.text segment byte public use32 'CODE'
CEventPotentialWalkIntoPed__m14:
_ZNK26CEventPotentialWalkIntoPed10AffectsPedEv:
push ebx
push edi
mov edi, dword ptr [esp + 0Ch]
mov ebx, ecx
mov ecx, edi
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je short loc_4ae820
mov eax, dword ptr [ebx + 020h]
test eax, eax
je short loc_4ae820
cmp dword ptr [ebx + 024h], 1
jne short loc_4ae827
loc_4ae820:
pop edi
xor al, al
pop ebx
ret 4
loc_4ae827:
mov eax, dword ptr [edi + 047Ch]
push esi
push 04B2h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
mov esi, eax
test esi, esi
jne short loc_4ae873
mov eax, dword ptr [edi + 047Ch]
push 04BFh
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
mov esi, eax
test esi, esi
jne short loc_4ae873
mov eax, dword ptr [edi + 047Ch]
push 04B3h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
mov esi, eax
test esi, esi
je short loc_4ae8d7
loc_4ae873:
mov eax, dword ptr [ebx + 020h]
mov eax, dword ptr [eax + 047Ch]
push 04B2h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
jne short loc_4ae8c1
mov ecx, dword ptr [ebx + 020h]
mov eax, dword ptr [ecx + 047Ch]
push 04BFh
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
jne short loc_4ae8c1
mov edx, dword ptr [ebx + 020h]
mov eax, dword ptr [edx + 047Ch]
push 04B3h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
je short loc_4ae8d7
loc_4ae8c1:
mov edx, dword ptr [eax]
push ebp
mov ecx, eax
call dword ptr [edx + 010h]
mov ebp, eax
mov eax, dword ptr [esi]
mov ecx, esi
call dword ptr [eax + 010h]
cmp eax, ebp
pop ebp
je short loc_4ae939
loc_4ae8d7:
mov eax, dword ptr [edi + 047Ch]
push 03A8h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
je short loc_4ae8f6
mov ecx, dword ptr [eax + 0Ch]
cmp ecx, dword ptr [ebx + 020h]
je short loc_4ae939
loc_4ae8f6:
mov ecx, dword ptr [edi + 047Ch]
push 03E8h
call near ptr _ZNK16CPedIntelligence14FindTaskByTypeEi
test eax, eax
je short loc_4ae912
mov edx, dword ptr [eax + 010h]
cmp edx, dword ptr [ebx + 020h]
je short loc_4ae939
loc_4ae912:
mov edi, dword ptr [edi + 047Ch]
lea ecx, [edi + 4]
call near ptr _ZNK12CTaskManager21GetSimplestActiveTaskEv
test eax, eax
je short loc_4ae939
push eax
call near ptr CheckTaskGoToPOINT
add esp, 4
test al, al
je short loc_4ae939
pop esi
pop edi
mov al, 1
pop ebx
ret 4
loc_4ae939:
pop esi
pop edi
xor al, al
pop ebx
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
