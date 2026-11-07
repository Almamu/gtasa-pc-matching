.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CTaskTimer11IsOutOfTimeEv:near
extern CCarEnterExit__ComputeTargetDoorToExit:near
extern CCarEnterExit__IsRoomForPedToLeaveCar:near
extern _Z16FindPlayerWantedi:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN15CEventAreaCodesC2EP4CPed:near
extern _ZN15CEventAreaCodesD2Ev:near
extern _ZN15CTaskSimpleNoneC2Ev:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _ZN27CTaskComplexDestroyCarArmed32CalculateSearchPositionAndRangesEP4CPed:near
extern _ZN4CPed16SetCurrentWeaponE11eWeaponType:near
extern _ZN4CPed16SetCurrentWeaponEi:near
extern _ZN4CPed3SayEtjfhhh:near
extern _ZN5CTasknwEj:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZNK4CPed8IsPlayerEv:near
extern _ZNK7CWeapon11IsTypeMeleeEv:near
extern _ZNK8CVehicle8IsDriverEPK4CPed:near
extern _eh_handler_626260:near
extern dummy_64EEC0:near
extern fZero:byte
extern sub_65e9a0:near
extern sub_6d1bd0:near
extern sub_6d1e20:near
extern unk_858b1c:byte
public _ZN25CTaskComplexKillPedOnFoot14ControlSubTaskEP4CPed
public loc_6262a2
public loc_6262ec
public loc_62634a
public loc_626373
public loc_6263f1
public loc_62640e
public loc_626434
public loc_62643b
public loc_626459
public loc_62645b
public loc_626485
public loc_6264b6
public loc_6264b8
public loc_6264cd
public loc_62652b
public loc_626552
public loc_62655c
public loc_6265c2
public loc_626603
public loc_626631
public loc_62663b
public loc_62667f
public loc_6266c1
public loc_6266d9
public loc_626709
public loc_626731
public loc_626741
public loc_626749
public loc_626757
public loc_62675c
public loc_62679d
public loc_626847
public loc_626879
public loc_6268b8
public loc_6268d9
public loc_6269ca
public loc_6269cf
public loc_6269d3
public loc_626a2e
public loc_626a52
public loc_626a63
public loc_626a66
.text segment byte public use32 'CODE'
_ZN25CTaskComplexKillPedOnFoot14ControlSubTaskEP4CPed:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_626260
push eax
mov dword ptr fs:[0], esp
sub esp, 010h
push ebx
push ebp
mov ebp, dword ptr [esp + 028h]
push esi
mov esi, ecx
or dword ptr [ebp + 0474h], 0400000h
mov eax, dword ptr [esi + 010h]
test eax, eax
push edi
mov ebx, 0C8h
jne short loc_6262a2
mov ebx, 0516h
jmp near ptr loc_6269d3
loc_6262a2:
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
call dword ptr [eax + 010h]
cmp eax, 0CAh
jne short loc_6262ec
mov al, byte ptr [esi + 0Ch]
test al, 020h
je near ptr loc_626a63
test al, 040h
je near ptr loc_626a63
push -1
call near ptr _Z16FindPlayerWantedi
mov cl, byte ptr [eax + 01Eh]
add esp, 4
test cl, 4
jne near ptr loc_626a63
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
push 0
push 1
push ebp
call dword ptr [edx + 018h]
jmp near ptr loc_626a63
loc_6262ec:
mov eax, dword ptr [esi + 028h]
test eax, eax
jle short loc_62634a
mov ecx, dword ptr [esi + 024h]
add ecx, eax
cmp dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE], ecx
jbe short loc_62634a
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
push 0
push 1
push ebp
call dword ptr [edx + 018h]
test al, al
je near ptr loc_6269d3
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
test eax, eax
mov dword ptr [esp + 028h], 4
je near ptr loc_626434
push 041000000h
push 0
push 0
push 0
mov ecx, eax
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
jmp near ptr loc_626a66
loc_62634a:
mov al, byte ptr [esi + 0Ch]
test al, 2
je short loc_626373
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push 0
push 1
push ebp
call dword ptr [eax + 018h]
test al, al
je near ptr loc_6269d3
mov edx, dword ptr [esi]
push ebp
mov ecx, esi
call dword ptr [edx + 024h]
jmp near ptr loc_626a66
loc_626373:
test al, 8
jne near ptr loc_6264cd
mov ecx, dword ptr [esi + 010h]
fld dword ptr [ecx + 0540h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp near ptr loc_62643b
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push 0
push 1
push ebp
call dword ptr [eax + 018h]
test al, al
je near ptr loc_6264cd
mov dl, byte ptr [esi + 0Ch]
mov ecx, dword ptr [esi + 8]
or dl, 8
mov byte ptr [esi + 0Ch], dl
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 04BAh
je near ptr loc_626a63
cmp dword ptr [ebp + 0598h], 6
jne short loc_6263f1
mov ecx, dword ptr [esi + 010h]
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne short loc_6263f1
push 0
push 0
push 0
push 03F800000h
push 0
push 0Eh
mov ecx, ebp
call near ptr _ZN4CPed3SayEtjfhhh
loc_6263f1:
mov eax, dword ptr [ebp + 0478h]
test ah, 010h
je short loc_62640e
push ebp
push 04BAh
mov ecx, esi
call near ptr _ZN27CTaskComplexDestroyCarArmed32CalculateSearchPositionAndRangesEP4CPed
jmp near ptr loc_626a66
loc_62640e:
push 8
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 030h], eax
test eax, eax
mov dword ptr [esp + 028h], 017h
je short loc_626434
mov ecx, eax
call near ptr _ZN15CTaskSimpleNoneC2Ev
jmp near ptr loc_626a66
loc_626434:
xor eax, eax
jmp near ptr loc_626a66
loc_62643b:
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je near ptr loc_6264cd
mov eax, dword ptr [esi + 010h]
mov eax, dword ptr [eax + 0480h]
test eax, eax
je short loc_626459
mov eax, dword ptr [eax]
jmp short loc_62645b
loc_626459:
xor eax, eax
loc_62645b:
test byte ptr [eax + 01Eh], 4
jne short loc_626485
cmp dword ptr [ebp + 0598h], 6
jne short loc_6264cd
mov al, byte ptr [ebp + 079Ch]
test al, al
je short loc_6264cd
push -1
call near ptr _Z16FindPlayerWantedi
add esp, 4
cmp word ptr [eax + 01Ch], 0
jne short loc_6264cd
loc_626485:
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
call dword ptr [eax + 010h]
cmp eax, 0CAh
je short loc_6264cd
mov cl, byte ptr [esi + 0Ch]
test cl, 020h
mov ebx, 0CAh
je near ptr loc_6269cf
mov eax, dword ptr [esi + 010h]
mov eax, dword ptr [eax + 0480h]
test eax, eax
je short loc_6264b6
mov eax, dword ptr [eax]
jmp short loc_6264b8
loc_6264b6:
xor eax, eax
loc_6264b8:
test byte ptr [eax + 01Eh], 4
je near ptr loc_6269cf
or cl, 040h
mov byte ptr [esi + 0Ch], cl
jmp near ptr loc_6269cf
loc_6264cd:
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 03EAh
jg near ptr loc_626879
je near ptr loc_6266d9
cmp eax, 02BFh
je near ptr loc_6265c2
cmp eax, 03E9h
jne near ptr loc_6269cf
mov al, byte ptr [esi + 0Ch]
mov ecx, dword ptr [esi + 8]
and al, 1
mov byte ptr [ecx + 030h], al
movsx eax, byte ptr [ebp + 0718h]
imul eax, eax, 01Ch
lea ecx, [eax + ebp*1 + 05A0h]
call near ptr _ZNK7CWeapon11IsTypeMeleeEv
test al, al
jne short loc_62652b
mov ebx, 03EAh
jmp near ptr loc_6269cf
loc_62652b:
mov ecx, dword ptr [esi + 010h]
mov eax, dword ptr [ecx + 046Ch]
shr eax, 8
and eax, 1
je short loc_62655c
mov edx, dword ptr [ecx + 058Ch]
mov edx, dword ptr [edx + 0594h]
cmp edx, 4
je short loc_626552
cmp edx, 3
jne short loc_62655c
loc_626552:
mov ebx, 03EBh
jmp near ptr loc_6269cf
loc_62655c:
test eax, eax
je near ptr loc_6269cf
mov ecx, dword ptr [ecx + 058Ch]
test ecx, ecx
je near ptr loc_6269cf
cmp dword ptr [ecx + 0590h], 5
je near ptr loc_6269cf
test dword ptr [ebp + 046Ch], 0200000h
jne near ptr loc_6269cf
push ebp
call near ptr sub_6d1e20
test al, al
je near ptr loc_6269cf
mov eax, dword ptr [esi + 010h]
push 0
push eax
mov eax, dword ptr [eax + 058Ch]
push eax
call near ptr CCarEnterExit__ComputeTargetDoorToExit
mov ecx, dword ptr [esi + 010h]
mov edx, dword ptr [ecx + 058Ch]
add esp, 8
push eax
push edx
jmp near ptr loc_626847
loc_6265c2:
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [eax + 046Ch]
test ch, 1
je near ptr loc_6269cf
mov ecx, dword ptr [eax + 058Ch]
test ecx, ecx
je near ptr loc_6269cf
push eax
call near ptr _ZNK8CVehicle8IsDriverEPK4CPed
test al, al
jne short loc_626603
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [eax + 058Ch]
push eax
call near ptr sub_6d1bd0
test al, al
je near ptr loc_6269cf
loc_626603:
mov eax, dword ptr [esi + 010h]
mov eax, dword ptr [eax + 058Ch]
fld dword ptr [eax + 048h]
add eax, 044h
fld dword ptr [eax]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fstp st(2)
fstp st(0)
fsqrt
fcomp dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 041h
jne short loc_62663b
loc_626631:
mov ebx, 03EBh
jmp near ptr loc_6269cf
loc_62663b:
lea edi, [esi + 02Ch]
mov ecx, edi
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
je near ptr loc_6269cf
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [eax + 058Ch]
test ecx, ecx
je near ptr loc_6269cf
push eax
call near ptr sub_6d1bd0
test al, al
jne short loc_62667f
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [eax + 058Ch]
push eax
call near ptr _ZNK8CVehicle8IsDriverEPK4CPed
test al, al
je near ptr loc_6269cf
loc_62667f:
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [eax + 058Ch]
push 0
push eax
push ecx
call near ptr CCarEnterExit__ComputeTargetDoorToExit
mov edx, dword ptr [esi + 010h]
add esp, 8
push eax
mov eax, dword ptr [edx + 058Ch]
push eax
call near ptr CCarEnterExit__IsRoomForPedToLeaveCar
mov cl, byte ptr [esi + 0Ch]
shl al, 2
xor al, cl
and al, 4
xor cl, al
mov al, cl
add esp, 0Ch
test al, 4
mov byte ptr [esi + 0Ch], cl
jne short loc_6266c1
mov ebx, 03EBh
loc_6266c1:
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [edi], ecx
mov dword ptr [edi + 4], 07D0h
mov byte ptr [edi + 8], 1
jmp near ptr loc_6269cf
loc_6266d9:
mov al, byte ptr [esi + 0Ch]
mov ecx, dword ptr [esi + 8]
and al, 1
mov byte ptr [ecx + 033h], al
movsx edx, byte ptr [ebp + 0718h]
imul edx, edx, 01Ch
lea ecx, [edx + ebp*1 + 05A0h]
call near ptr _ZNK7CWeapon11IsTypeMeleeEv
test al, al
je short loc_626709
mov ecx, ebp
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_626757
loc_626709:
movsx eax, byte ptr [ebp + 0718h]
imul eax, eax, 01Ch
mov ecx, dword ptr [eax + ebp*1 + 05ACh]
test ecx, ecx
jne short loc_62675c
mov ecx, ebp
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne short loc_62675c
xor edi, edi
lea eax, [ebp + 05ACh]
loc_626731:
cmp dword ptr [eax], 0
jg short loc_626741
inc edi
add eax, 01Ch
cmp edi, 0Dh
jl short loc_626731
jmp short loc_626749
loc_626741:
push edi
mov ecx, ebp
call near ptr _ZN4CPed16SetCurrentWeaponEi
loc_626749:
cmp edi, 0Dh
jne short loc_62675c
push 0
mov ecx, ebp
call near ptr _ZN4CPed16SetCurrentWeaponE11eWeaponType
loc_626757:
mov ebx, 03E9h
loc_62675c:
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [eax + 046Ch]
test ch, 1
je near ptr loc_6269cf
mov ecx, dword ptr [eax + 058Ch]
test ecx, ecx
je near ptr loc_6269cf
push eax
call near ptr _ZNK8CVehicle8IsDriverEPK4CPed
test al, al
jne short loc_62679d
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [eax + 058Ch]
push eax
call near ptr sub_6d1bd0
test al, al
je near ptr loc_6269cf
loc_62679d:
mov ecx, dword ptr [esi + 010h]
mov ecx, dword ptr [ecx + 058Ch]
mov eax, dword ptr [ecx + 044h]
mov edx, dword ptr [ecx + 048h]
mov dword ptr [esp + 010h], eax
mov eax, dword ptr [ecx + 0594h]
cmp eax, 4
mov dword ptr [esp + 030h], edx
je near ptr loc_626631
cmp eax, 3
je near ptr loc_626631
mov eax, dword ptr [ecx + 0590h]
cmp eax, 9
je near ptr loc_6269cf
cmp eax, 5
je near ptr loc_6269cf
test dword ptr [ebp + 046Ch], 0200000h
jne near ptr loc_6269cf
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 010h]
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 030h]
faddp st(1), st(0)
fsqrt
fcomp dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 041h
jp near ptr loc_6269cf
push ebp
call near ptr sub_6d1e20
test al, al
je near ptr loc_6269cf
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [eax + 058Ch]
push 0
push eax
push ecx
call near ptr CCarEnterExit__ComputeTargetDoorToExit
mov edx, dword ptr [esi + 010h]
add esp, 8
push eax
mov eax, dword ptr [edx + 058Ch]
push eax
loc_626847:
call near ptr CCarEnterExit__IsRoomForPedToLeaveCar
mov bl, byte ptr [esi + 0Ch]
shl al, 2
xor al, bl
and al, 4
mov cl, bl
xor cl, al
mov al, cl
and al, 4
add esp, 0Ch
neg al
mov byte ptr [esi + 0Ch], cl
sbb eax, eax
and eax, 0FFFFFED4h
add eax, 03EBh
mov ebx, eax
jmp near ptr loc_6269cf
loc_626879:
cmp eax, 03EBh
jne near ptr loc_6269cf
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [eax + 046Ch]
test ch, 1
jne short loc_6268b8
movsx ecx, byte ptr [ebp + 0718h]
imul ecx, ecx, 01Ch
lea ecx, [ecx + ebp*1 + 05A0h]
call near ptr _ZNK7CWeapon11IsTypeMeleeEv
neg al
sbb eax, eax
add eax, 03EAh
mov ebx, eax
jmp near ptr loc_6269cf
loc_6268b8:
mov eax, dword ptr [eax + 058Ch]
test eax, eax
je short loc_6268d9
push eax
call near ptr dummy_64EEC0
add esp, 4
test al, al
jne short loc_6268d9
mov ebx, 04BAh
jmp near ptr loc_6269cf
loc_6268d9:
mov eax, dword ptr [esi + 010h]
test dword ptr [eax + 046Ch], 020000000h
jne near ptr loc_6269cf
mov ecx, dword ptr [eax + 058Ch]
mov eax, dword ptr [ecx + 044h]
mov edx, dword ptr [ecx + 048h]
mov dword ptr [esp + 010h], eax
mov eax, dword ptr [ecx + 0594h]
cmp eax, 4
mov dword ptr [esp + 030h], edx
je near ptr loc_6269cf
cmp eax, 3
je near ptr loc_6269cf
mov eax, dword ptr [ecx + 0590h]
cmp eax, 9
je near ptr loc_6269cf
cmp eax, 5
je near ptr loc_6269cf
test dword ptr [ebp + 046Ch], 0200000h
jne near ptr loc_6269cf
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 010h]
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 030h]
faddp st(1), st(0)
fsqrt
fcomp dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 041h
jp short loc_6269cf
push ebp
call near ptr sub_6d1e20
test al, al
je short loc_6269cf
test byte ptr [esi + 0Ch], 4
jne short loc_6269ca
lea edi, [esi + 02Ch]
mov ecx, edi
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
je short loc_6269cf
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [eax + 058Ch]
push 0
push eax
push ecx
call near ptr CCarEnterExit__ComputeTargetDoorToExit
mov edx, dword ptr [esi + 010h]
add esp, 8
push eax
mov eax, dword ptr [edx + 058Ch]
push eax
call near ptr CCarEnterExit__IsRoomForPedToLeaveCar
mov cl, byte ptr [esi + 0Ch]
shl al, 2
xor al, cl
and al, 4
xor cl, al
mov al, cl
add esp, 0Ch
test al, 4
mov byte ptr [esi + 0Ch], cl
je near ptr loc_6266c1
mov ebx, 02BFh
jmp near ptr loc_6266c1
loc_6269ca:
mov ebx, 02BFh
loc_6269cf:
and byte ptr [esi + 0Ch], 0FEh
loc_6269d3:
mov eax, dword ptr [esi + 010h]
test eax, eax
je short loc_626a2e
mov edi, dword ptr [eax + 0584h]
test edi, edi
je short loc_626a2e
mov ecx, dword ptr [ebp + 0584h]
test ecx, ecx
je short loc_626a2e
mov dl, byte ptr [edi + 02Fh]
cmp dl, byte ptr [ecx + 02Fh]
je short loc_626a2e
push eax
lea ecx, [esp + 014h]
call near ptr _ZN15CEventAreaCodesC2EP4CPed
mov eax, dword ptr [ebp + 047Ch]
push 0
lea edx, [esp + 014h]
push edx
lea ecx, [eax + 068h]
mov dword ptr [esp + 030h], 018h
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 010h]
mov dword ptr [esp + 028h], 0FFFFFFFFh
call near ptr _ZN15CEventAreaCodesD2Ev
loc_626a2e:
cmp ebx, 0C8h
je short loc_626a52
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push 0
push 1
push ebp
call dword ptr [eax + 018h]
test al, al
je short loc_626a52
push ebp
push ebx
mov ecx, esi
call near ptr _ZN27CTaskComplexDestroyCarArmed32CalculateSearchPositionAndRangesEP4CPed
jmp short loc_626a66
loc_626a52:
mov eax, dword ptr [esi + 010h]
test eax, eax
je short loc_626a63
push eax
push ebp
call near ptr sub_65e9a0
add esp, 8
loc_626a63:
mov eax, dword ptr [esi + 8]
loc_626a66:
mov ecx, dword ptr [esp + 020h]
pop edi
pop esi
pop ebp
pop ebx
mov dword ptr fs:[0], ecx
add esp, 01Ch
ret 4
db 090h,090h,090h,090h,090h
.text ends
end
