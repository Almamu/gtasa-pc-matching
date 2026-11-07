.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPedGroups12GetPedsGroupEPK4CPed:near
extern _ZNK12CTaskManager13GetActiveTaskEv:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern _ZNK19CPedGroupMembership8IsLeaderEPK4CPed:near
extern _ZNK4CPed7IsAliveEv:near
extern dotProduct:near
extern sub_601c30:near
extern unk_858f40:byte
extern unk_86c938:byte
public CEventPedCollisionWithPed__m14
public _ZNK25CEventPedCollisionWithPed10AffectsPedEv
public loc_4acbbb
public loc_4acc11
public loc_4acc45
public loc_4acc5f
public loc_4acca3
public loc_4accd9
public loc_4acce1
.text segment byte public use32 'CODE'
CEventPedCollisionWithPed__m14:
_ZNK25CEventPedCollisionWithPed10AffectsPedEv:
push ebx
push esi
mov esi, dword ptr [esp + 0Ch]
mov ebx, ecx
push edi
mov ecx, esi
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je near ptr loc_4acce1
mov eax, dword ptr [esi + 0FCh]
test eax, eax
jne near ptr loc_4acce1
mov eax, dword ptr [ebx + 014h]
test eax, eax
je near ptr loc_4acce1
mov edx, dword ptr [esi + 046Ch]
mov ecx, 0100h
db 085h,0D1h ; test ecx, edx
jne near ptr loc_4acce1
test dword ptr [eax + 046Ch], ecx
jne near ptr loc_4acce1
mov ecx, dword ptr [eax + 047Ch]
mov edx, dword ptr [ecx + 0274h]
cmp edx, dword ptr ds:[unk_86c938]
jg near ptr loc_4acce1
mov ecx, dword ptr [esi + 047Ch]
push eax
call near ptr sub_601c30
test al, al
jne near ptr loc_4acce1
cmp word ptr [ebx + 030h], 4
jge short loc_4acbbb
mov eax, dword ptr [ebx + 014h]
push eax
call near ptr _ZN10CPedGroups12GetPedsGroupEPK4CPed
add esp, 4
test eax, eax
je near ptr loc_4acce1
mov ecx, dword ptr [ebx + 014h]
push ecx
lea ecx, [eax + 8]
call near ptr _ZNK19CPedGroupMembership8IsLeaderEPK4CPed
test al, al
je near ptr loc_4acce1
loc_4acbbb:
mov edx, dword ptr [esi + 014h]
add edx, 010h
push edx
lea eax, [ebx + 018h]
push eax
call near ptr dotProduct
fcomp dword ptr ds:[unk_858f40]
add esp, 8
fnstsw ax
test ah, 041h
je near ptr loc_4acce1
mov eax, dword ptr [esi + 047Ch]
push 04B2h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
mov edi, eax
test edi, edi
jne short loc_4acc11
mov eax, dword ptr [esi + 047Ch]
push 04B3h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
mov edi, eax
test edi, edi
je short loc_4acc5f
loc_4acc11:
mov ecx, dword ptr [ebx + 014h]
mov eax, dword ptr [ecx + 047Ch]
push 04B2h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
jne short loc_4acc45
mov edx, dword ptr [ebx + 014h]
mov eax, dword ptr [edx + 047Ch]
push 04B3h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
je short loc_4acc5f
loc_4acc45:
mov edx, dword ptr [eax]
push ebp
mov ecx, eax
call dword ptr [edx + 010h]
mov ebp, eax
mov eax, dword ptr [edi]
mov ecx, edi
call dword ptr [eax + 010h]
cmp eax, ebp
pop ebp
je near ptr loc_4acce1
loc_4acc5f:
mov eax, dword ptr [esi + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager13GetActiveTaskEv
test eax, eax
je short loc_4acca3
mov eax, dword ptr [esi + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager13GetActiveTaskEv
mov edx, dword ptr [eax]
mov ecx, eax
call dword ptr [edx + 010h]
cmp eax, 0395h
jne short loc_4acca3
mov eax, dword ptr [esi + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager13GetActiveTaskEv
mov eax, dword ptr [eax + 0Ch]
cmp eax, dword ptr [ebx + 014h]
je short loc_4acce1
loc_4acca3:
mov eax, dword ptr [esi + 047Ch]
push 03E8h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
je short loc_4accd9
mov ecx, dword ptr [eax + 010h]
cmp ecx, dword ptr [ebx + 014h]
jne short loc_4accd9
mov esi, dword ptr [esi + 047Ch]
push 03FBh
lea ecx, [esi + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
jne short loc_4acce1
loc_4accd9:
pop edi
pop esi
mov al, 1
pop ebx
ret 4
loc_4acce1:
pop edi
pop esi
xor al, al
pop ebx
ret 4
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
