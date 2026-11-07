.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CheckTaskGoToPOINT:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern _ZNK12CTaskManager21GetSimplestActiveTaskEv:near
extern _ZNK4CPed7IsAliveEv:near
extern _ZNK4CPed8IsPlayerEv:near
extern sub_5f3ac0:near
extern sub_5f3b70:near
extern sub_63a300:near
extern sub_654290:near
public CEventPotentialWalkIntoVehicle__m14
public _ZNK30CEventPotentialWalkIntoVehicle10AffectsPedEv
public loc_4ae472
public loc_4ae4bd
public loc_4ae4cb
public loc_4ae4e0
public loc_4ae4ec
public loc_4ae53d
public loc_4ae556
public loc_4ae576
public loc_4ae57a
public loc_4ae5b2
.text segment byte public use32 'CODE'
CEventPotentialWalkIntoVehicle__m14:
_ZNK30CEventPotentialWalkIntoVehicle10AffectsPedEv:
sub esp, 018h
push ebx
push ebp
push esi
mov esi, dword ptr [esp + 028h]
mov eax, dword ptr [esi + 047Ch]
push edi
mov edi, ecx
push 02BDh
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
mov ebx, eax
mov eax, dword ptr [esi + 047Ch]
lea ecx, [eax + 4]
mov dword ptr [esp + 02Ch], ebx
call near ptr _ZNK12CTaskManager21GetSimplestActiveTaskEv
mov ecx, esi
mov ebp, eax
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_4ae472
test ebx, ebx
jne short loc_4ae472
push ebp
call near ptr CheckTaskGoToPOINT
add esp, 4
test al, al
je short loc_4ae4e0
loc_4ae472:
mov ecx, esi
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je short loc_4ae4e0
mov eax, dword ptr [esi + 046Ch]
test ah, 1
jne short loc_4ae4e0
cmp dword ptr [edi + 018h], 1
je short loc_4ae4e0
mov eax, dword ptr [esi + 047Ch]
push 01FCh
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
je short loc_4ae4ec
mov ecx, dword ptr [eax + 01Ch]
mov edx, dword ptr [edi + 014h]
cmp ecx, edx
je short loc_4ae4e0
mov esi, dword ptr [edx + 04C8h]
test esi, esi
je short loc_4ae4bd
cmp esi, ecx
je short loc_4ae4cb
loc_4ae4bd:
mov esi, dword ptr [edx + 04C4h]
test esi, esi
je short loc_4ae4e0
cmp esi, ecx
jne short loc_4ae4e0
loc_4ae4cb:
mov cl, byte ptr [eax + 0Dh]
shl cl, 2
movsx ecx, cl
sar ecx, 4
push ecx
push edx
mov ecx, eax
call near ptr sub_654290
loc_4ae4e0:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 018h
ret 4
loc_4ae4ec:
mov eax, dword ptr [esi + 0FCh]
test eax, eax
jne short loc_4ae4e0
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_4ae4e0
mov eax, dword ptr [eax + 0594h]
cmp eax, -1
je short loc_4ae4e0
cmp eax, 7
je short loc_4ae4e0
cmp eax, 8
je short loc_4ae4e0
mov edx, dword ptr [ebp]
mov ecx, ebp
xor bl, bl
call dword ptr [edx + 010h]
cmp eax, 0384h
jne short loc_4ae53d
add ebp, 0Ch
mov eax, dword ptr [ebp]
mov dword ptr [esp + 010h], eax
mov ecx, dword ptr [ebp + 4]
mov dword ptr [esp + 014h], ecx
mov edx, dword ptr [ebp + 8]
mov dword ptr [esp + 018h], edx
mov bl, 1
loc_4ae53d:
mov ecx, dword ptr [esp + 02Ch]
test ecx, ecx
je short loc_4ae576
mov eax, dword ptr [edi + 014h]
cmp eax, dword ptr [ecx + 0Ch]
jne short loc_4ae556
cmp dword ptr [eax + 0594h], 4
je short loc_4ae4e0
loc_4ae556:
lea eax, [esp + 01Ch]
push eax
call near ptr sub_63a300
mov ecx, dword ptr [eax]
mov dword ptr [esp + 010h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 014h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 018h], eax
jmp short loc_4ae57a
loc_4ae576:
test bl, bl
je short loc_4ae5b2
loc_4ae57a:
mov edx, dword ptr [edi + 014h]
lea ecx, [esp + 01Ch]
push ecx
push edx
push esi
call near ptr sub_5f3b70
mov eax, dword ptr [edi + 014h]
push eax
lea ecx, [esp + 02Ch]
push ecx
call near ptr sub_5f3ac0
mov edx, dword ptr [edi + 014h]
mov esi, eax
push edx
lea eax, [esp + 028h]
push eax
call near ptr sub_5f3ac0
add esp, 01Ch
cmp esi, eax
je near ptr loc_4ae4e0
loc_4ae5b2:
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 018h
ret 4
db 090h,090h
.text ends
end
