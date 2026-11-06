.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__MagnitudeSqr:near
extern CVector__OperatorMinus:near
extern CVector__Scale_1:near
extern _ZN10CPedGroups12GetPedsGroupEPK4CPed:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK19CPedGroupMembership9GetLeaderEv:near
extern _ZNK4CPed8IsPlayerEv:near
extern _ZNK7CWeapon11IsTypeMeleeEv:near
extern _vectorOpPlus:near
extern fZero:byte
extern unk_858628:byte
extern unk_858b90:byte
public sub_621300
public loc_621322
public loc_62137d
public loc_62138f
public loc_621392
public loc_6213bb
public loc_62141b
public loc_621464
public loc_621467
public loc_62147c
public loc_6214bd
public loc_6214c7
public loc_6214f4
.text segment byte public use32 'CODE'
sub_621300:
sub esp, 024h
push ebx
push ebp
mov ebp, dword ptr [esp + 030h]
push esi
push ebp
call near ptr _ZN10CPedGroups12GetPedsGroupEPK4CPed
add esp, 4
test eax, eax
jne short loc_621322
pop esi
pop ebp
xor al, al
pop ebx
add esp, 024h
ret 4
loc_621322:
push edi
lea ecx, [eax + 8]
call near ptr _ZNK19CPedGroupMembership9GetLeaderEv
mov edi, eax
test edi, edi
je near ptr loc_6214f4
mov ecx, edi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je near ptr loc_6214f4
mov eax, dword ptr [edi + 071Ch]
test eax, eax
je near ptr loc_6214f4
movsx eax, byte ptr [edi + 0718h]
imul eax, eax, 01Ch
lea ecx, [eax + edi*1 + 05A0h]
call near ptr _ZNK7CWeapon11IsTypeMeleeEv
test al, al
jne near ptr loc_6214f4
mov eax, dword ptr [edi + 014h]
test eax, eax
lea ebx, [eax + 030h]
jne short loc_62137d
lea ebx, [edi + 4]
loc_62137d:
mov eax, dword ptr [edi + 071Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_62138f
lea eax, [ecx + 030h]
jmp short loc_621392
loc_62138f:
add eax, 4
loc_621392:
push ebx
push eax
lea ecx, [esp + 018h]
call near ptr CVector__OperatorMinus
lea ecx, [esp + 010h]
mov dword ptr [esp + 018h], 0
call near ptr _ZN7CVector9NormaliseEv
mov esi, dword ptr [ebp + 014h]
test esi, esi
lea eax, [esi + 030h]
jne short loc_6213bb
lea eax, [ebp + 4]
loc_6213bb:
push ebx
push eax
lea ecx, [esp + 030h]
call near ptr CVector__OperatorMinus
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 010h]
fld dword ptr [esp + 030h]
mov edx, dword ptr [esp + 014h]
fmul dword ptr [esp + 018h]
mov eax, dword ptr [esp + 018h]
push ecx
mov dword ptr [esp + 020h], ecx
faddp st(1), st(0)
lea ecx, [esp + 020h]
fld dword ptr [esp + 014h]
mov dword ptr [esp + 024h], edx
fmul dword ptr [esp + 02Ch]
mov dword ptr [esp + 028h], eax
faddp st(1), st(0)
fstp dword ptr [esp]
call near ptr CVector__Scale_1
push ebx
lea ecx, [esp + 020h]
call near ptr _vectorOpPlus
test esi, esi
lea eax, [esi + 030h]
jne short loc_62141b
lea eax, [ebp + 4]
loc_62141b:
fld dword ptr [esp + 01Ch]
lea ecx, [esp + 010h]
fsub dword ptr [eax]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 020h]
fsub dword ptr [eax + 4]
mov dword ptr [esp + 018h], 0
fstp dword ptr [esp + 014h]
call near ptr CVector__MagnitudeSqr
fcomp dword ptr ds:[unk_858b90]
fnstsw ax
test ah, 5
jp near ptr loc_6214f4
mov eax, dword ptr [edi + 071Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_621464
lea eax, [ecx + 030h]
jmp short loc_621467
loc_621464:
add eax, 4
loc_621467:
push ebx
push eax
lea ecx, [esp + 024h]
call near ptr CVector__OperatorMinus
test esi, esi
lea eax, [esi + 030h]
jne short loc_62147c
lea eax, [ebp + 4]
loc_62147c:
push ebx
push eax
lea ecx, [esp + 030h]
call near ptr CVector__OperatorMinus
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 020h]
faddp st(1), st(0)
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 01Ch]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6214f4
mov eax, dword ptr [edi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_6214bd
lea ecx, [edi + 4]
loc_6214bd:
test esi, esi
lea eax, [esi + 030h]
jne short loc_6214c7
lea eax, [ebp + 4]
loc_6214c7:
push ecx
push eax
lea ecx, [esp + 030h]
call near ptr CVector__OperatorMinus
lea ecx, [esp + 028h]
call near ptr CVector__MagnitudeSqr
fcomp dword ptr ds:[unk_858628]
fnstsw ax
test ah, 5
jp short loc_6214f4
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 024h
ret 4
loc_6214f4:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 024h
ret 4
.text ends
end
