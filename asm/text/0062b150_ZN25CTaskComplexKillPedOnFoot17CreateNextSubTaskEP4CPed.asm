.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z16FindPlayerWantedi:near
extern _ZN10CCullZones8NoPoliceEv:near
extern _ZN25CTaskComplexKillPedOnFoot13CreateSubTaskEiP4CPed:near
extern _ZN4CPed10GiveWeaponE11eWeaponTypejb:near
extern _ZN4CPed12SetMoveStateE10eMoveState:near
extern _ZN4CPed16SetCurrentWeaponE11eWeaponType:near
extern _ZNK4CPed8IsPlayerEv:near
extern _ZNK7CWeapon11IsTypeMeleeEv:near
extern dummy_5FE9C0:near
extern unk_858c80:byte
public _ZN25CTaskComplexKillPedOnFoot17CreateNextSubTaskEP4CPed
public loc_62b17b
public loc_62b1fd
public loc_62b236
public loc_62b24e
public loc_62b287
public loc_62b29c
public loc_62b2b8
public loc_62b2c9
public loc_62b2f0
public loc_62b2fd
public loc_62b30c
public loc_62b30f
public loc_62b380
public loc_62b3a8
public loc_62b3d3
public loc_62b3f4
public loc_62b409
public loc_62b443
public loc_62b45f
public loc_62b47b
public loc_62b484
.text segment byte public use32 'CODE'
_ZN25CTaskComplexKillPedOnFoot17CreateNextSubTaskEP4CPed:
sub esp, 0Ch
push ebx
push esi
mov esi, ecx
mov eax, dword ptr [esi + 010h]
push edi
xor edi, edi
test eax, eax
jne short loc_62b17b
mov eax, dword ptr [esp + 01Ch]
push eax
push 0516h
call near ptr _ZN25CTaskComplexKillPedOnFoot13CreateSubTaskEiP4CPed
mov edi, eax
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_62b17b:
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 02C0h
jg near ptr loc_62b409
je near ptr loc_62b2b8
cmp eax, 0CBh
jg near ptr loc_62b24e
je near ptr loc_62b45f
sub eax, 0C8h
je near ptr loc_62b45f
sub eax, 2
jne near ptr loc_62b484
mov edi, dword ptr [esp + 01Ch]
cmp dword ptr [edi + 0598h], 6
jne short loc_62b1fd
mov al, byte ptr [edi + 079Ch]
test al, al
je short loc_62b1fd
push -1
call near ptr _Z16FindPlayerWantedi
add esp, 4
cmp word ptr [eax + 01Ch], 0
mov ecx, esi
push edi
ja near ptr loc_62b287
push 0CAh
call near ptr _ZN25CTaskComplexKillPedOnFoot13CreateSubTaskEiP4CPed
mov edi, eax
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_62b1fd:
mov al, byte ptr [esi + 0Ch]
test al, 020h
je short loc_62b236
test al, 040h
je short loc_62b236
push -1
call near ptr _Z16FindPlayerWantedi
mov cl, byte ptr [eax + 01Eh]
add esp, 4
test cl, 4
jne short loc_62b236
mov dl, byte ptr [esi + 0Ch]
mov eax, dword ptr [esi]
and dl, 0BFh
push edi
mov ecx, esi
mov byte ptr [esi + 0Ch], dl
call dword ptr [eax + 024h]
mov edi, eax
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_62b236:
push edi
push 0516h
mov ecx, esi
call near ptr _ZN25CTaskComplexKillPedOnFoot13CreateSubTaskEiP4CPed
mov edi, eax
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_62b24e:
cmp eax, 02BFh
jne near ptr loc_62b484
mov edx, dword ptr [esi + 8]
test byte ptr [edx + 010h], 4
jne short loc_62b29c
mov edi, dword ptr [esp + 01Ch]
movsx eax, byte ptr [edi + 0718h]
imul eax, eax, 01Ch
lea ecx, [eax + edi*1 + 05A0h]
call near ptr _ZNK7CWeapon11IsTypeMeleeEv
test al, al
mov ecx, esi
push edi
jne near ptr loc_62b3f4
loc_62b287:
push 03EAh
call near ptr _ZN25CTaskComplexKillPedOnFoot13CreateSubTaskEiP4CPed
mov edi, eax
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_62b29c:
mov ecx, dword ptr [esp + 01Ch]
push ecx
push 03EBh
mov ecx, esi
call near ptr _ZN25CTaskComplexKillPedOnFoot13CreateSubTaskEiP4CPed
mov edi, eax
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_62b2b8:
mov ecx, dword ptr [esi + 010h]
xor ebx, ebx
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_62b2c9
mov ebx, dword ptr [esi + 010h]
loc_62b2c9:
mov edi, dword ptr [esp + 01Ch]
mov eax, dword ptr [edi + 046Ch]
test ah, 1
je short loc_62b2f0
push edi
push 02CFh
mov ecx, esi
call near ptr _ZN25CTaskComplexKillPedOnFoot13CreateSubTaskEiP4CPed
mov edi, eax
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_62b2f0:
mov eax, dword ptr [edi + 014h]
test eax, eax
lea edx, [eax + 030h]
jne short loc_62b2fd
lea edx, [edi + 4]
loc_62b2fd:
mov ecx, dword ptr [esi + 010h]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_62b30c
add eax, 030h
jmp short loc_62b30f
loc_62b30c:
lea eax, [ecx + 4]
loc_62b30f:
test ecx, ecx
fld dword ptr [eax]
fsub dword ptr [edx]
fstp dword ptr [esp + 0Ch]
fld dword ptr [eax + 4]
fsub dword ptr [edx + 4]
fstp dword ptr [esp + 010h]
fld dword ptr [eax + 8]
fsub dword ptr [edx + 8]
fstp dword ptr [esp + 014h]
je near ptr loc_62b3d3
call near ptr _ZN10CCullZones8NoPoliceEv
test al, al
jne short loc_62b380
mov edx, dword ptr [esi + 010h]
mov eax, dword ptr [edx + 0568h]
test eax, eax
je near ptr loc_62b3d3
cmp eax, dword ptr [edi + 0568h]
je short loc_62b3d3
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 010h]
faddp st(1), st(0)
fld dword ptr [esp + 0Ch]
fmul dword ptr [esp + 0Ch]
faddp st(1), st(0)
fsqrt
fcomp dword ptr ds:[unk_858c80]
fnstsw ax
test ah, 5
jp short loc_62b3d3
loc_62b380:
test ebx, ebx
je short loc_62b3d3
mov eax, dword ptr [ebx + 0480h]
test byte ptr [eax + 034h], 1
je short loc_62b3d3
mov ebx, dword ptr [edi + 0598h]
push ebx
call near ptr dummy_5FE9C0
add esp, 4
test al, al
jne short loc_62b3a8
cmp ebx, 6
jne short loc_62b3d3
loc_62b3a8:
cmp byte ptr [edi + 0484h], 2
je short loc_62b3d3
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
loc_62b3d3:
movsx ecx, byte ptr [edi + 0718h]
imul ecx, ecx, 01Ch
lea ecx, [ecx + edi*1 + 05A0h]
call near ptr _ZNK7CWeapon11IsTypeMeleeEv
test al, al
mov ecx, esi
push edi
je near ptr loc_62b287
loc_62b3f4:
push 03E9h
call near ptr _ZN25CTaskComplexKillPedOnFoot13CreateSubTaskEiP4CPed
mov edi, eax
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_62b409:
cmp eax, 03EBh
jg short loc_62b47b
je short loc_62b45f
cmp eax, 02CFh
je short loc_62b443
cmp eax, 03E8h
jle short loc_62b484
cmp eax, 03EAh
jg short loc_62b484
mov edx, dword ptr [esp + 01Ch]
push edx
push 0516h
mov ecx, esi
call near ptr _ZN25CTaskComplexKillPedOnFoot13CreateSubTaskEiP4CPed
mov edi, eax
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_62b443:
mov eax, dword ptr [esp + 01Ch]
push eax
push 02C0h
mov ecx, esi
call near ptr _ZN25CTaskComplexKillPedOnFoot13CreateSubTaskEiP4CPed
mov edi, eax
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_62b45f:
mov ecx, dword ptr [esp + 01Ch]
push ecx
push 0516h
mov ecx, esi
call near ptr _ZN25CTaskComplexKillPedOnFoot13CreateSubTaskEiP4CPed
mov edi, eax
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
loc_62b47b:
cmp eax, 04BAh
jne short loc_62b484
xor edi, edi
loc_62b484:
mov eax, edi
pop edi
pop esi
pop ebx
add esp, 0Ch
ret 4
db 090h
.text ends
end
