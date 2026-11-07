.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__Sub:near
extern _Z13FindPlayerPedi:near
extern _Z16FindPlayerWantedi:near
extern _ZN13CEventGunShot29ms_fGunShotSenseRangeForRiot2E:byte
extern _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb:near
extern _ZN7CWanted11IsInPursuitEP7CCopPed:near
extern _ZNK4CPed7IsAliveEv:near
extern _ZNK4CPed8IsPlayerEv:near
extern _ZNK7CWanted17CanCopJoinPursuitEP7CCopPed:near
extern fZero:byte
extern sub_4abea0:near
extern sub_5f7f40:near
extern sub_6d1bd0:near
extern unk_858cb4:byte
public CEventGunShot__m14
public _ZNK13CEventGunShot10AffectsPedEv
public loc_4b2ce8
public loc_4b2d0a
public loc_4b2d3d
public loc_4b2d83
public loc_4b2d98
public loc_4b2dce
public loc_4b2dd1
public loc_4b2dde
public loc_4b2e2f
public loc_4b2e40
public loc_4b2e46
public loc_4b2e6a
public loc_4b2eab
public loc_4b2eae
public loc_4b2eca
public loc_4b2ed5
.text segment byte public use32 'CODE'
CEventGunShot__m14:
_ZNK13CEventGunShot10AffectsPedEv:
sub esp, 0Ch
push ebx
mov ebx, ecx
mov eax, dword ptr [ebx + 014h]
test eax, eax
push esi
jne short loc_4b2ce8
pop esi
xor al, al
pop ebx
add esp, 0Ch
ret 4
loc_4b2ce8:
mov cl, byte ptr [eax + 036h]
and cl, 7
cmp cl, 3
push edi
mov edi, dword ptr [esp + 01Ch]
jne short loc_4b2d0a
push eax
push edi
call near ptr sub_5f7f40
add esp, 8
test al, al
jne near ptr loc_4b2ed5
loc_4b2d0a:
mov eax, dword ptr [edi + 046Ch]
test ah, 1
je short loc_4b2d3d
mov ecx, dword ptr [edi + 058Ch]
test ecx, ecx
je short loc_4b2d3d
push edi
call near ptr sub_6d1bd0
test al, al
je short loc_4b2d3d
mov edx, dword ptr [edi + 058Ch]
mov eax, dword ptr [edx + 0460h]
test eax, eax
jne near ptr loc_4b2ed5
loc_4b2d3d:
cmp dword ptr [edi + 0598h], 6
jne short loc_4b2d98
push -1
call near ptr _Z16FindPlayerWantedi
mov ecx, dword ptr [eax + 02Ch]
add esp, 4
test ecx, ecx
jle short loc_4b2d98
push edi
push -1
call near ptr _Z16FindPlayerWantedi
add esp, 4
mov ecx, eax
call near ptr _ZN7CWanted11IsInPursuitEP7CCopPed
test al, al
jne short loc_4b2d83
push edi
push -1
call near ptr _Z16FindPlayerWantedi
add esp, 4
mov ecx, eax
call near ptr _ZNK7CWanted17CanCopJoinPursuitEP7CCopPed
test al, al
je short loc_4b2d98
loc_4b2d83:
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [ebx + 014h]
add esp, 4
cmp ecx, eax
jne near ptr loc_4b2ed5
loc_4b2d98:
mov ecx, edi
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je near ptr loc_4b2ed5
cmp edi, dword ptr [ebx + 014h]
je near ptr loc_4b2ed5
mov ecx, edi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne near ptr loc_4b2ed5
mov eax, dword ptr [ebx + 014h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_4b2dce
add ecx, 030h
jmp short loc_4b2dd1
loc_4b2dce:
lea ecx, [eax + 4]
loc_4b2dd1:
mov esi, dword ptr [edi + 014h]
test esi, esi
lea eax, [esi + 030h]
jne short loc_4b2dde
lea eax, [edi + 4]
loc_4b2dde:
fld dword ptr [eax]
fsub dword ptr [ecx]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
mov cl, 2
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fstp dword ptr [esp + 01Ch]
fstp st(0)
fstp st(0)
fstp st(0)
fld dword ptr ds:[_ZN13CEventGunShot29ms_fGunShotSenseRangeForRiot2E]
fcomp dword ptr ds:[fZero]
fnstsw ax
mov al, byte ptr [edi + 0484h]
test ah, 041h
jne short loc_4b2e2f
db 03Ah,0C1h ; cmp al, cl
jne short loc_4b2e40
fld dword ptr ds:[_ZN13CEventGunShot29ms_fGunShotSenseRangeForRiot2E]
jmp short loc_4b2e46
loc_4b2e2f:
db 03Ah,0C1h ; cmp al, cl
jne short loc_4b2e40
mov ecx, dword ptr [edi + 047Ch]
call near ptr sub_4abea0
jmp short loc_4b2e46
loc_4b2e40:
fld dword ptr ds:[unk_858cb4]
loc_4b2e46:
fld st(0)
fmul st(0), st(1)
fld dword ptr [esp + 01Ch]
fcompp
fnstsw ax
fstp st(0)
test ah, 041h
je short loc_4b2ed5
mov al, byte ptr [ebx + 030h]
test al, al
je short loc_4b2eca
test esi, esi
lea eax, [esi + 030h]
jne short loc_4b2e6a
lea eax, [edi + 4]
loc_4b2e6a:
push eax
add ebx, 018h
lea eax, [esp + 010h]
push ebx
push eax
call near ptr CVector__Sub
fld dword ptr [esp + 01Ch]
fmul dword ptr [esi + 014h]
add esp, 0Ch
fld dword ptr [esp + 014h]
fmul dword ptr [esi + 018h]
faddp st(1), st(0)
fld dword ptr [esp + 0Ch]
fmul dword ptr [esi + 010h]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jnp short loc_4b2ed5
test esi, esi
je short loc_4b2eab
add esi, 030h
jmp short loc_4b2eae
loc_4b2eab:
lea esi, [edi + 4]
loc_4b2eae:
push 0
push 0
push 1
push 1
push 1
push 1
push 1
push esi
push ebx
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je short loc_4b2ed5
loc_4b2eca:
pop edi
pop esi
mov al, 1
pop ebx
add esp, 0Ch
ret 4
loc_4b2ed5:
pop edi
pop esi
xor al, al
pop ebx
add esp, 0Ch
ret 4
.text ends
end
