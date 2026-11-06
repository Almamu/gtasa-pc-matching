.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AudioEngine:byte
extern CCamera__IsSphereVisible:near
extern CVector__Scale:near
extern CVector__Sub:near
extern PlayerSniperBulletEnd:byte
extern PlayerSniperBulletStart:byte
extern TheCamera:byte
extern _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf:near
extern _ZN12CFireManager9StartFireEP7CEntityS1_fhja:near
extern _ZN13CLocalisation5BloodEv:near
extern _ZN21CAnimBlendAssociation14SetCurrentTimeEf:near
extern _ZN4CPed14IsPointerValidEv:near
extern _ZN4CPed17GetLocalDirectionERK9CVector2D:near
extern _ZN4Fx_c12AddTyreBurstER7CVectorS1_:near
extern _ZN4Fx_c15AddBulletImpactER7CVectorS1_iif:near
extern _ZN4Fx_c8AddBloodER7CVectorS1_if:near
extern _ZN5CHeli19TestSniperCollisionEP7CVectorS1_:near
extern _ZN6CCrime11ReportCrimeE10eCrimeTypeP7CEntityP4CPed:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld13pIgnoreEntityE:byte
extern _ZN6CWorld14bIncludeBikersE:byte
extern _ZN6CWorld16bIncludeCarTyresE:byte
extern _ZN6CWorld16bIncludeDeadPedsE:byte
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN7CObject12ObjectDamageEfP7CVectorS1_P7CEntity11eWeaponType:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN7CWeapon19GenerateDamageEventEP4CPedP7CEntity11eWeaponTypei14ePedPieceTypesi:near
extern _ZN7CWeapon31CheckForShootingVehicleOccupantEPP7CEntityP9CColPoint11eWeaponTypeRK7CVectorS8_:near
extern _ZN8CVehicle13InflictDamageEP7CEntity11eWeaponTypef7CVector:near
extern _ZN9CPhysical14ApplyMoveForceE7CVector:near
extern _ZN9CPhysical15AddToMovingListEv:near
extern __CIasin:near
extern _radToDeg:byte
extern dummy_4633E0:near
extern fZero:byte
extern gFireManager:byte
extern g_fx:byte
extern sub_4d6a70:near
extern sub_506ec0:near
extern sub_59f0c0:near
extern sub_71c0d0:near
extern unk_858b8c:byte
extern unk_858c54:byte
extern unk_859a90:byte
extern unk_859a94:byte
extern unk_86d6b0:byte
extern unk_872b58:byte
extern unk_c88744:byte
extern unk_c888a4:byte
extern unk_c888a8:byte
extern unk_c888b0:byte
extern unk_c888b4:byte
public _ZN11CBulletInfo6UpdateEv
public loc_7360e7
public loc_736105
public loc_736126
public loc_736134
public loc_7362ba
public loc_7362bd
public loc_736325
public loc_73632f
public loc_73634f
public loc_7363a3
public loc_7363ab
public loc_7363d5
public loc_7363f2
public loc_736417
public loc_73644f
public loc_7364af
public loc_736501
public loc_73654a
public loc_736569
public loc_7365a3
public loc_7365c4
public loc_7365cb
public loc_7365ed
public loc_736638
public loc_736673
public loc_73667c
public loc_736681
public loc_736699
public loc_7366c0
public loc_7366c4
public loc_736756
public loc_73675a
public loc_73677c
public loc_7367eb
public loc_736807
public loc_73680b
.text segment byte public use32 'CODE'
_ZN11CBulletInfo6UpdateEv:
sub esp, 090h
push ebx
push ebp
push esi
push edi
mov dword ptr [esp + 010h], 0
mov edi, offset unk_c88744
loc_7360e7:
mov ecx, dword ptr [edi]
test ecx, ecx
je short loc_736105
mov al, byte ptr [ecx + 036h]
and al, 7
cmp al, 3
jne short loc_736105
call near ptr _ZN4CPed14IsPointerValidEv
test al, al
jne short loc_736105
mov dword ptr [edi], 0
loc_736105:
mov al, byte ptr [edi + 8]
test al, al
je near ptr loc_73680b
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
fild dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
test ecx, ecx
jge short loc_736126
fadd dword ptr ds:[unk_858c54]
loc_736126:
fcomp dword ptr [edi + 4]
fnstsw ax
test ah, 041h
jne short loc_736134
mov byte ptr [edi + 8], 0
loc_736134:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
lea ebx, [edi + 0Ch]
fmul dword ptr ds:[unk_858b8c]
mov edx, ebx
mov eax, dword ptr [edx]
mov ecx, dword ptr [edx + 4]
fld st(0)
fmul dword ptr [edi + 018h]
mov edx, dword ptr [edx + 8]
fld st(1)
mov dword ptr [esp + 05Ch], eax
fmul dword ptr [edi + 01Ch]
mov dword ptr [esp + 060h], ecx
mov dword ptr [esp + 064h], edx
fstp dword ptr [esp + 080h]
fxch st(1)
fmul dword ptr [edi + 020h]
fstp dword ptr [esp + 084h]
fadd dword ptr [ebx]
fstp dword ptr [esp + 050h]
mov eax, dword ptr [esp + 050h]
fld dword ptr [esp + 080h]
mov dword ptr [esp + 014h], eax
fadd dword ptr [edi + 010h]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 084h]
mov ecx, dword ptr [esp + 054h]
fadd dword ptr [edi + 014h]
mov dword ptr [esp + 018h], ecx
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 050h]
mov edx, dword ptr [esp + 058h]
fcomp dword ptr ds:[unk_859a90]
mov dword ptr [esp + 01Ch], edx
fnstsw ax
test ah, 041h
jnp near ptr loc_736807
fld dword ptr [esp + 050h]
fcomp dword ptr ds:[unk_859a94]
fnstsw ax
test ah, 1
je near ptr loc_736807
fld dword ptr [esp + 054h]
fcomp dword ptr ds:[unk_859a90]
fnstsw ax
test ah, 041h
jnp near ptr loc_736807
fld dword ptr [esp + 054h]
fcomp dword ptr ds:[unk_859a94]
fnstsw ax
test ah, 1
je near ptr loc_736807
mov eax, dword ptr [edi]
push 1
push 0
push 0
push 1
push 1
push 1
push 1
push 1
lea ecx, [esp + 030h]
push ecx
lea edx, [esp + 048h]
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], eax
push edx
lea eax, [esp + 03Ch]
push eax
lea ecx, [esp + 088h]
push ecx
mov byte ptr ds:[_ZN6CWorld16bIncludeDeadPedsE], 1
mov byte ptr ds:[_ZN6CWorld16bIncludeCarTyresE], 1
mov byte ptr ds:[_ZN6CWorld14bIncludeBikersE], 1
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
je near ptr loc_73677c
mov ecx, dword ptr [edi - 4]
lea edx, [esp + 014h]
push edx
lea eax, [esp + 060h]
push eax
push ecx
lea edx, [esp + 030h]
push edx
lea eax, [esp + 020h]
push eax
call near ptr _ZN7CWeapon31CheckForShootingVehicleOccupantEPP7CEntityP9CColPoint11eWeaponTypeRK7CVectorS8_
mov esi, dword ptr [esp + 024h]
mov al, byte ptr [esi + 036h]
and al, 7
add esp, 014h
cmp al, 3
jne near ptr loc_7363f2
mov eax, dword ptr [esi + 0530h]
cmp eax, 036h
lea ebp, [esi + 0530h]
je near ptr loc_73634f
cmp eax, 037h
je near ptr loc_73634f
cmp esi, dword ptr [edi]
je near ptr loc_73634f
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_7362ba
add eax, 030h
jmp short loc_7362bd
loc_7362ba:
lea eax, [esi + 4]
loc_7362bd:
lea ecx, [esp + 024h]
push ecx
push eax
lea edx, [esp + 090h]
push edx
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov dword ptr [esp + 080h], ecx
mov edx, dword ptr [eax + 4]
add esp, 0Ch
lea eax, [esp + 074h]
push eax
mov ecx, esi
mov dword ptr [esp + 07Ch], edx
call near ptr _ZN4CPed17GetLocalDirectionERK9CVector2D
movzx edx, byte ptr [esp + 048h]
movzx ecx, al
movsx eax, word ptr [edi + 024h]
push ecx
mov ecx, dword ptr [edi - 4]
push edx
mov edx, dword ptr [edi]
push eax
push ecx
push edx
push esi
call near ptr _ZN7CWeapon19GenerateDamageEventEP4CPedP7CEntity11eWeaponTypei14ePedPieceTypesi
mov eax, dword ptr [esi + 0598h]
add esp, 018h
cmp eax, 6
jne short loc_736325
mov eax, dword ptr [edi]
mov ecx, dword ptr [esp + 010h]
push eax
push ecx
push 5
jmp short loc_73632f
loc_736325:
mov edx, dword ptr [edi]
mov eax, dword ptr [esp + 010h]
push edx
push eax
push 4
loc_73632f:
call near ptr _ZN6CCrime11ReportCrimeE10eCrimeTypeP7CEntityP4CPed
mov ecx, dword ptr [esp + 030h]
mov edx, dword ptr [esp + 034h]
mov eax, dword ptr [esp + 038h]
add esp, 0Ch
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 018h], edx
mov dword ptr [esp + 01Ch], eax
loc_73634f:
call near ptr _ZN13CLocalisation5BloodEv
test al, al
je near ptr loc_7366c0
mov ecx, dword ptr [esi + 012Ch]
push ecx
push 8
lea edx, [esp + 03Ch]
push edx
lea eax, [esp + 030h]
push eax
mov ecx, offset g_fx
call near ptr _ZN4Fx_c8AddBloodER7CVectorS1_if
cmp dword ptr [ebp], 037h
jne short loc_7363d5
mov ecx, dword ptr [esi + 018h]
push 0800h
push ecx
call near ptr sub_4d6a70
add esp, 8
test eax, eax
push 041000000h
je short loc_7363a3
mov edx, dword ptr [esi + 018h]
push 027h
push 0
push edx
jmp short loc_7363ab
loc_7363a3:
mov eax, dword ptr [esi + 018h]
push 024h
push 0
push eax
loc_7363ab:
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
mov esi, eax
add esp, 010h
test esi, esi
je short loc_7363d5
push 0
mov ecx, esi
call near ptr _ZN21CAnimBlendAssociation14SetCurrentTimeEf
xor ecx, ecx
mov cx, word ptr [esi + 02Eh]
and ecx, 0FFF7h
or ecx, 1
mov word ptr [esi + 02Eh], cx
loc_7363d5:
mov edx, dword ptr [esp + 024h]
mov eax, dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 018h], eax
mov dword ptr [esp + 01Ch], ecx
jmp near ptr loc_7366c0
loc_7363f2:
cmp al, 2
jne near ptr loc_736501
mov eax, dword ptr [edi]
test eax, eax
je short loc_736417
mov dl, byte ptr [eax + 036h]
and dl, 7
cmp dl, 3
jne short loc_736417
cmp dword ptr [eax + 0FCh], esi
je near ptr loc_7366c4
loc_736417:
mov ecx, dword ptr [esp + 047h]
cmp ch, 0Dh
jb short loc_73644f
cmp ch, 010h
ja short loc_73644f
mov ecx, dword ptr [esp + 048h]
mov eax, dword ptr [esi]
push 1
push ecx
mov ecx, esi
call dword ptr [eax + 0B0h]
lea edx, [esp + 034h]
push edx
lea eax, [esp + 028h]
push eax
mov ecx, offset g_fx
call near ptr _ZN4Fx_c12AddTyreBurstER7CVectorS1_
jmp near ptr loc_7366c0
loc_73644f:
mov edx, dword ptr [esp + 024h]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 034h]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 038h]
mov dword ptr [ecx + 8], edx
movsx ecx, word ptr [edi + 024h]
mov edx, dword ptr [edi - 4]
mov dword ptr [esp + 02Ch], ecx
push ecx
mov ecx, esi
fild dword ptr [esp + 030h]
fstp dword ptr [esp]
push edx
push eax
call near ptr _ZN8CVehicle13InflictDamageEP7CEntity11eWeaponTypef7CVector
cmp dword ptr [edi - 4], 025h
jne short loc_7364af
mov eax, dword ptr [edi]
mov ecx, dword ptr [esp + 010h]
push 064h
push 01B58h
push 1
push 03F4CCCCDh
push eax
push ecx
mov ecx, offset gFireManager
call near ptr _ZN12CFireManager9StartFireEP7CEntityS1_fhja
jmp near ptr loc_7366c0
loc_7364af:
push 03F800000h
lea edx, [esp + 028h]
push edx
mov ecx, offset TheCamera
call near ptr CCamera__IsSphereVisible
test al, al
je near ptr loc_7366c0
mov eax, dword ptr [esp + 049h]
push 03F000000h
push eax
call near ptr sub_59f0c0
movzx ecx, byte ptr [esp + 04Fh]
add esp, 4
lea edx, [esp + 038h]
fstp dword ptr [esp]
push 8
push ecx
push edx
lea eax, [esp + 034h]
push eax
mov ecx, offset g_fx
call near ptr _ZN4Fx_c15AddBulletImpactER7CVectorS1_iif
jmp near ptr loc_7366c0
loc_736501:
push 03F800000h
lea ecx, [esp + 028h]
push ecx
mov ecx, offset TheCamera
call near ptr CCamera__IsSphereVisible
test al, al
je short loc_73654a
mov edx, dword ptr [esp + 049h]
push 03F000000h
push edx
call near ptr sub_59f0c0
movzx eax, byte ptr [esp + 04Fh]
add esp, 4
lea ecx, [esp + 038h]
fstp dword ptr [esp]
push 8
push eax
push ecx
lea edx, [esp + 034h]
push edx
mov ecx, offset g_fx
call near ptr _ZN4Fx_c15AddBulletImpactER7CVectorS1_iif
loc_73654a:
mov ecx, dword ptr [edi]
test ecx, ecx
mov esi, dword ptr [esp + 010h]
je short loc_736569
mov al, byte ptr [ecx + 036h]
and al, 7
cmp al, 3
jne short loc_736569
cmp dword ptr [ecx + 0FCh], esi
je near ptr loc_7366c4
loc_736569:
mov al, byte ptr [esi + 036h]
and al, 7
cmp al, 4
jne near ptr loc_736699
cmp byte ptr [esi + 0144h], 0C8h
jb short loc_7365ed
mov eax, dword ptr [esi + 0160h]
mov edx, dword ptr [eax + 048h]
cmp edx, 1
jne short loc_7365a3
mov edx, dword ptr [edi - 4]
push edx
push ecx
lea eax, [esp + 03Ch]
push eax
lea ecx, [esp + 030h]
push ecx
push 043170000h
jmp short loc_7365c4
loc_7365a3:
cmp edx, 2
jne short loc_7365cb
mov edx, dword ptr [edi - 4]
fld dword ptr [eax + 034h]
fmul dword ptr ds:[unk_872b58]
push edx
push ecx
lea ecx, [esp + 03Ch]
push ecx
lea edx, [esp + 030h]
push edx
push ecx
fstp dword ptr [esp]
loc_7365c4:
mov ecx, esi
call near ptr _ZN7CObject12ObjectDamageEfP7CVectorS1_P7CEntity11eWeaponType
loc_7365cb:
mov eax, dword ptr [edi - 4]
mov ecx, dword ptr [edi]
push eax
push ecx
lea edx, [esp + 03Ch]
push edx
lea eax, [esp + 030h]
push eax
push 042480000h
mov ecx, esi
call near ptr _ZN7CObject12ObjectDamageEfP7CVectorS1_P7CEntity11eWeaponType
jmp near ptr loc_7366c0
loc_7365ed:
test byte ptr [esi + 040h], 4
jne near ptr loc_73667c
mov ebp, dword ptr [esi + 0160h]
fld dword ptr [ebp + 018h]
fcomp dword ptr ds:[unk_86d6b0]
fnstsw ax
test ah, 5
jp short loc_73667c
mov ecx, esi
call near ptr dummy_4633E0
test al, al
je short loc_736638
fld dword ptr [ebp + 014h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp short loc_736638
mov edx, dword ptr [esi]
push 0
mov ecx, esi
call dword ptr [edx + 010h]
mov ecx, esi
call near ptr _ZN9CPhysical15AddToMovingListEv
loc_736638:
mov ecx, esi
call near ptr dummy_4633E0
test al, al
jne short loc_736673
lea eax, [esp + 034h]
push eax
lea ecx, [esp + 098h]
push 0C0F00000h
push ecx
call near ptr CVector__Scale
mov ecx, dword ptr [eax]
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 4], ecx
mov ecx, esi
mov dword ptr [edx + 8], eax
call near ptr _ZN9CPhysical14ApplyMoveForceE7CVector
loc_736673:
mov ecx, dword ptr [edi - 4]
mov edx, dword ptr [edi]
push ecx
push edx
jmp short loc_736681
loc_73667c:
mov edx, dword ptr [edi - 4]
push edx
push ecx
loc_736681:
lea eax, [esp + 03Ch]
push eax
lea ecx, [esp + 030h]
push ecx
push 042480000h
mov ecx, esi
call near ptr _ZN7CObject12ObjectDamageEfP7CVectorS1_P7CEntity11eWeaponType
jmp short loc_7366c0
loc_736699:
cmp al, 1
jne short loc_7366c4
test ecx, ecx
je short loc_7366c4
mov dl, byte ptr [ecx + 036h]
and dl, 7
cmp dl, 3
jne short loc_7366c4
mov ecx, dword ptr [ecx + 0480h]
test ecx, ecx
je short loc_7366c4
movsx eax, word ptr [esi + 022h]
mov dword ptr [ecx + 09Ch], eax
loc_7366c0:
mov esi, dword ptr [esp + 010h]
loc_7366c4:
cmp dword ptr [edi - 4], 022h
jne near ptr loc_73675a
fld dword ptr [esp + 014h]
lea ecx, [esp + 068h]
fsub dword ptr [esp + 05Ch]
fstp dword ptr [esp + 068h]
fld dword ptr [esp + 018h]
fsub dword ptr [esp + 060h]
fstp dword ptr [esp + 06Ch]
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 064h]
fstp dword ptr [esp + 070h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 068h]
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 070h]
faddp st(1), st(0)
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 06Ch]
faddp st(1), st(0)
fst dword ptr [esp + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_736756
fld dword ptr [esp + 020h]
fchs
call near ptr __CIasin
mov edx, dword ptr [esp + 047h]
mov eax, dword ptr [esp + 010h]
push ecx
fmul dword ptr ds:[_radToDeg]
lea ecx, [esp + 028h]
fstp dword ptr [esp]
push ecx
push edx
push eax
mov ecx, offset AudioEngine
call near ptr sub_506ec0
loc_736756:
mov esi, dword ptr [esp + 010h]
loc_73675a:
mov edx, dword ptr [esp + 024h]
mov eax, dword ptr [esp + 028h]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 038h]
mov dword ptr [ecx + 4], eax
push esi
mov dword ptr [ecx + 8], edx
call near ptr sub_71c0d0
add esp, 010h
loc_73677c:
cmp dword ptr [edi - 4], 022h
mov byte ptr ds:[_ZN6CWorld16bIncludeDeadPedsE], 0
mov byte ptr ds:[_ZN6CWorld16bIncludeCarTyresE], 0
mov byte ptr ds:[_ZN6CWorld14bIncludeBikersE], 0
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], 0
jne short loc_7367eb
mov eax, ebx
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr ds:[PlayerSniperBulletStart], ecx
mov ecx, dword ptr [esp + 014h]
mov dword ptr ds:[unk_c888a4], edx
mov edx, dword ptr [esp + 018h]
mov dword ptr ds:[unk_c888a8], eax
mov eax, dword ptr [esp + 01Ch]
push offset PlayerSniperBulletEnd
push offset PlayerSniperBulletStart
mov dword ptr ds:[PlayerSniperBulletEnd], ecx
mov dword ptr ds:[unk_c888b0], edx
mov dword ptr ds:[unk_c888b4], eax
call near ptr _ZN5CHeli19TestSniperCollisionEP7CVectorS1_
add esp, 8
loc_7367eb:
mov ecx, dword ptr [esp + 014h]
mov edx, dword ptr [esp + 018h]
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [ebx], ecx
mov dword ptr [ebx + 4], edx
mov dword ptr [ebx + 8], eax
mov eax, dword ptr [esp + 010h]
test eax, eax
je short loc_73680b
loc_736807:
mov byte ptr [edi + 8], 0
loc_73680b:
add edi, 02Ch
cmp edi, offset unk_c888a4
jl near ptr loc_7360e7
pop edi
pop esi
pop ebp
pop ebx
add esp, 090h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
