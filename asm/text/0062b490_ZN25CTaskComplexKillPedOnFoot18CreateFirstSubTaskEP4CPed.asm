.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CCarEnterExit__ComputeTargetDoorToExit:near
extern CCarEnterExit__IsRoomForPedToLeaveCar:near
extern _ZN10CCullZones8NoPoliceEv:near
extern _ZN25CTaskComplexKillPedOnFoot13CreateSubTaskEiP4CPed:near
extern _ZN4CPed10GiveWeaponE11eWeaponTypejb:near
extern _ZN4CPed12SetMoveStateE10eMoveState:near
extern _ZN4CPed16SetCurrentWeaponE11eWeaponType:near
extern _ZNK4CPed8IsPlayerEv:near
extern _ZNK7CWeapon11IsTypeMeleeEv:near
extern _ZNK8CVehicle8IsDriverEPK4CPed:near
extern dummy_5FE9C0:near
extern fZero:byte
extern sub_5e0360:near
extern sub_6d1bd0:near
extern sub_6d1e20:near
extern unk_858b1c:byte
extern unk_858c80:byte
public _ZN25CTaskComplexKillPedOnFoot18CreateFirstSubTaskEP4CPed
public loc_62b4cc
public loc_62b4e5
public loc_62b4f7
public loc_62b503
public loc_62b506
public loc_62b53e
public loc_62b55e
public loc_62b591
public loc_62b5b5
public loc_62b5e0
public loc_62b621
public loc_62b6d1
public loc_62b732
public loc_62b739
public loc_62b741
public loc_62b763
public loc_62b768
public loc_62b76a
.text segment byte public use32 'CODE'
_ZN25CTaskComplexKillPedOnFoot18CreateFirstSubTaskEP4CPed:
sub esp, 8
push ebx
push esi
mov esi, ecx
mov dl, byte ptr [esi + 0Ch]
mov ecx, dword ptr [esi + 010h]
and dl, 0FDh
or dl, 4
xor ebx, ebx
test ecx, ecx
mov byte ptr [esi + 0Ch], dl
jne short loc_62b4cc
mov eax, dword ptr [esp + 014h]
mov ecx, dword ptr [eax + 0474h]
and ecx, 0FFBFFFFFh
pop esi
mov dword ptr [eax + 0474h], ecx
xor eax, eax
pop ebx
add esp, 8
ret 4
loc_62b4cc:
fld dword ptr [ecx + 0540h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp short loc_62b4e5
or dl, 8
mov byte ptr [esi + 0Ch], dl
loc_62b4e5:
push edi
mov edi, dword ptr [esp + 018h]
mov eax, dword ptr [edi + 014h]
test eax, eax
lea edx, [eax + 030h]
jne short loc_62b4f7
lea edx, [edi + 4]
loc_62b4f7:
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_62b503
add eax, 030h
jmp short loc_62b506
loc_62b503:
lea eax, [ecx + 4]
loc_62b506:
fld dword ptr [eax]
fsub dword ptr [edx]
fld dword ptr [eax + 4]
fsub dword ptr [edx + 4]
fld dword ptr [eax + 8]
fsub dword ptr [edx + 8]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fsqrt
fstp st(3)
fstp st(0)
fstp st(0)
fstp dword ptr [esp + 018h]
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_62b53e
mov ebx, dword ptr [esi + 010h]
loc_62b53e:
mov eax, dword ptr [edi + 058Ch]
test eax, eax
je short loc_62b55e
mov eax, dword ptr [edi + 046Ch]
test ah, 1
je short loc_62b55e
push edi
push 02C0h
jmp near ptr loc_62b768
loc_62b55e:
test ebx, ebx
je short loc_62b5e0
call near ptr _ZN10CCullZones8NoPoliceEv
test al, al
jne short loc_62b591
mov eax, dword ptr [esi + 010h]
mov eax, dword ptr [eax + 0568h]
test eax, eax
je short loc_62b5e0
cmp eax, dword ptr [edi + 0568h]
je short loc_62b5e0
fld dword ptr [esp + 018h]
fcomp dword ptr ds:[unk_858c80]
fnstsw ax
test ah, 5
jp short loc_62b5e0
loc_62b591:
mov ecx, dword ptr [ebx + 0480h]
test byte ptr [ecx + 034h], 1
je short loc_62b5e0
mov ebx, dword ptr [edi + 0598h]
push ebx
call near ptr dummy_5FE9C0
add esp, 4
test al, al
jne short loc_62b5b5
cmp ebx, 6
jne short loc_62b5e0
loc_62b5b5:
cmp byte ptr [edi + 0484h], 2
je short loc_62b5e0
push 1
push 03E8h
push 016h
mov ecx, edi
call near ptr _ZN4CPed10GiveWeaponE11eWeaponTypejb
push 016h
mov ecx, edi
call near ptr _ZN4CPed16SetCurrentWeaponE11eWeaponType
push 1
mov ecx, edi
call near ptr _ZN4CPed12SetMoveStateE10eMoveState
loc_62b5e0:
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [eax + 046Ch]
test ch, 1
je near ptr loc_62b741
mov ecx, dword ptr [eax + 058Ch]
test ecx, ecx
je near ptr loc_62b741
push eax
call near ptr _ZNK8CVehicle8IsDriverEPK4CPed
test al, al
jne short loc_62b621
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [eax + 058Ch]
push eax
call near ptr sub_6d1bd0
test al, al
je near ptr loc_62b741
loc_62b621:
mov ecx, dword ptr [esi + 010h]
mov eax, dword ptr [ecx + 058Ch]
mov bl, byte ptr [esi + 0Ch]
fld dword ptr [eax + 048h]
mov edx, dword ptr [eax + 044h]
add eax, 044h
or bl, 4
mov byte ptr [esi + 0Ch], bl
mov ecx, dword ptr [ecx + 058Ch]
mov eax, dword ptr [ecx + 0594h]
cmp eax, 3
fstp dword ptr [esp + 010h]
mov dword ptr [esp + 0Ch], edx
je near ptr loc_62b739
cmp eax, 4
je near ptr loc_62b739
test dword ptr [edi + 046Ch], 0200000h
jne near ptr loc_62b739
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 010h]
fld dword ptr [esp + 0Ch]
fmul dword ptr [esp + 0Ch]
faddp st(1), st(0)
fsqrt
fcomp dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 041h
je near ptr loc_62b739
push edi
call near ptr sub_6d1e20
test al, al
je near ptr loc_62b739
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [eax + 058Ch]
cmp dword ptr [ecx + 0590h], 9
jne short loc_62b6d1
movsx edx, byte ptr [edi + 0718h]
imul edx, edx, 01Ch
lea ecx, [edx + edi*1 + 05A0h]
call near ptr _ZNK7CWeapon11IsTypeMeleeEv
test al, al
je short loc_62b739
loc_62b6d1:
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [eax + 058Ch]
cmp dword ptr [ecx + 0590h], 5
je short loc_62b739
push 0
push eax
push ecx
call near ptr CCarEnterExit__ComputeTargetDoorToExit
add esp, 8
push eax
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [eax + 058Ch]
push ecx
call near ptr CCarEnterExit__IsRoomForPedToLeaveCar
mov bl, byte ptr [esi + 0Ch]
shl al, 2
xor al, bl
and al, 4
mov cl, bl
xor cl, al
mov al, cl
add esp, 0Ch
test al, 4
mov byte ptr [esi + 0Ch], cl
je short loc_62b739
mov edx, dword ptr [esi + 010h]
test dword ptr [edx + 046Ch], 020000000h
mov ecx, esi
push edi
jne short loc_62b732
push 02BFh
jmp short loc_62b76a
loc_62b732:
push 03EBh
jmp short loc_62b76a
loc_62b739:
push edi
push 03EBh
jmp short loc_62b768
loc_62b741:
movsx eax, byte ptr [edi + 0718h]
imul eax, eax, 01Ch
lea ecx, [eax + edi*1 + 05A0h]
call near ptr _ZNK7CWeapon11IsTypeMeleeEv
test al, al
push edi
je short loc_62b763
push 03E9h
jmp short loc_62b768
loc_62b763:
push 03EAh
loc_62b768:
mov ecx, esi
loc_62b76a:
call near ptr _ZN25CTaskComplexKillPedOnFoot13CreateSubTaskEiP4CPed
push 1
mov ecx, edi
mov esi, eax
call near ptr sub_5e0360
pop edi
mov eax, esi
pop esi
pop ebx
add esp, 8
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
