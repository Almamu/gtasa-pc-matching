.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AudioEngine:byte
extern CCamera__IsSphereVisible:near
extern CEventVehicleDamageWeapon__ctor:near
extern CEventVehicleDamage__dtor:near
extern CVector__Magnitude:near
extern CVector__Scale:near
extern CVector__Sub:near
extern TheCamera:byte
extern _Z13FindPlayerPedi:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN13CLocalisation5BloodEv:near
extern _ZN4CPad19StartShake_DistanceEshfff:near
extern _ZN4CPad6GetPadEi:near
extern _ZN4CPed14GetWeaponSkillEv:near
extern _ZN4CPed17GetLocalDirectionERK9CVector2D:near
extern _ZN4Fx_c12AddTyreBurstER7CVectorS1_:near
extern _ZN4Fx_c15AddBulletImpactER7CVectorS1_iif:near
extern _ZN4Fx_c8AddBloodER7CVectorS1_if:near
extern _ZN6CCrime11ReportCrimeE10eCrimeTypeP7CEntityP4CPed:near
extern _ZN6CStats12GetStatValueEt:near
extern _ZN6CStats13IncrementStatEtf:near
extern _ZN6CStats24UpdateStatsWhenWeaponHitEi:near
extern _ZN7CObject12ObjectDamageEfP7CVectorS1_P7CEntity11eWeaponType:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN7CWeapon19GenerateDamageEventEP4CPedP7CEntity11eWeaponTypei14ePedPieceTypesi:near
extern _ZN8CVehicle13InflictDamageEP7CEntity11eWeaponTypef7CVector:near
extern _ZN9CPhysical10ApplyForceE7CVectorS0_b:near
extern _ZN9CPhysical15AddToMovingListEv:near
extern _ZNK4CPed8IsPlayerEv:near
extern __CIasin:near
extern __vt__CEventVehicleDamageWeapon:byte
extern _eh_handler_73b550:near
extern _max:near
extern _radToDeg:byte
extern dummy_4633E0:near
extern fOne:byte
extern fZero:byte
extern g_fx:byte
extern sub_506ec0:near
extern sub_59f0c0:near
extern sub_5f7f40:near
extern sub_71c0d0:near
extern sub_726af0:near
extern unk_858b8c:byte
extern unk_858cc4:byte
extern unk_858cdc:byte
extern unk_858ee8:byte
extern unk_86d6b0:byte
extern unk_872b58:byte
extern unk_b6f081:byte
extern unk_b6f1a8:byte
extern unk_b7298c:byte
public _ZN7CWeapon14DoBulletImpactEP7CEntityS1_P7CVectorS3_P9CColPointi
public loc_73b5b0
public loc_73b5e7
public loc_73b68a
public loc_73b6a5
public loc_73b6c3
public loc_73b6cd
public loc_73b6de
public loc_73b719
public loc_73b752
public loc_73b772
public loc_73b792
public loc_73b7ca
public loc_73b7d2
public loc_73b7e9
public loc_73b7f1
public loc_73b828
public loc_73b841
public loc_73b85b
public loc_73b89f
public loc_73b949
public loc_73b955
public loc_73b958
public loc_73b9c2
public loc_73b9e4
public loc_73b9e7
public loc_73ba30
public loc_73ba5f
public loc_73ba81
public loc_73baac
public loc_73bac9
public loc_73bae8
public loc_73bb25
public loc_73bb8b
public loc_73bbc0
public loc_73bbeb
public loc_73bc09
public loc_73bc58
public loc_73bc83
public loc_73bca2
public loc_73bcae
public loc_73bcb1
public loc_73bd0c
public loc_73bd2a
public loc_73bdd5
public loc_73bdf0
public loc_73be47
public loc_73be69
public loc_73beb3
public loc_73bf29
public loc_73bf4d
public loc_73bf5a
public def_73BF46
public loc_73bfa9
public loc_73bfac
public loc_73c009
public loc_73c050
public loc_73c06c
public loc_73c107
public loc_73c123
public loc_73c149
public loc_73c160
public loc_73c177
public loc_73c18d
public loc_73c190
public loc_73c1bb
public jpt_73BF46
public loc_73c1dc
.text segment byte public use32 'CODE'
_ZN7CWeapon14DoBulletImpactEP7CEntityS1_P7CVectorS3_P9CColPointi:
push -1
push offset _eh_handler_73b550
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 06Ch
push ebx
push ebp
push esi
push edi
mov edi, ecx
mov eax, dword ptr [edi]
push 1
push eax
mov dword ptr [esp + 018h], edi
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov ebx, dword ptr [esp + 094h]
add esp, 8
test ebx, ebx
mov dword ptr [esp + 014h], eax
je short loc_73b5b0
mov cl, byte ptr [ebx + 036h]
and cl, 7
cmp cl, 3
jne short loc_73b5b0
mov ecx, ebx
call near ptr _ZN4CPed14GetWeaponSkillEv
mov edx, dword ptr [edi]
push eax
push edx
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
add esp, 8
mov dword ptr [esp + 014h], eax
loc_73b5b0:
mov esi, dword ptr [esp + 090h]
xor ebp, ebp
test ebx, ebx
mov dword ptr [esp + 018h], ebp
je short loc_73b5e7
mov al, byte ptr [ebx + 036h]
and al, 7
cmp al, 3
jne short loc_73b5e7
mov ecx, ebx
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_73b5e7
push ebx
push esi
mov ebp, ebx
push 1
mov dword ptr [esp + 024h], ebp
call near ptr _ZN6CCrime11ReportCrimeE10eCrimeTypeP7CEntityP4CPed
add esp, 0Ch
loc_73b5e7:
test esi, esi
db 0Fh,084h,018h,0Bh,00h,00h ; je 0x73c107
mov eax, dword ptr [esp + 0A0h]
test eax, eax
mov edi, dword ptr [esp + 09Ch]
je near ptr loc_73b68a
mov eax, dword ptr [esp + 094h]
fld dword ptr [edi + 8]
fsub dword ptr [eax + 8]
fld dword ptr [edi + 4]
fsub dword ptr [eax + 4]
fld dword ptr [edi]
fsub dword ptr [eax]
fstp dword ptr [esp + 038h]
fxch st(1)
fmul dword ptr ds:[unk_858ee8]
fstp dword ptr [esp + 08Ch]
fmul dword ptr ds:[unk_858ee8]
fstp dword ptr [esp + 090h]
fld dword ptr [esp + 038h]
fmul dword ptr ds:[unk_858ee8]
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 08Ch]
fadd dword ptr [eax + 8]
fld dword ptr [esp + 090h]
fadd dword ptr [eax + 4]
fld dword ptr [esp + 038h]
fadd dword ptr [eax]
fstp dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [esp + 020h], ecx
fstp dword ptr [esp + 030h]
mov edx, dword ptr [esp + 030h]
mov dword ptr [esp + 024h], edx
fstp dword ptr [esp + 034h]
mov eax, dword ptr [esp + 034h]
mov dword ptr [esp + 028h], eax
jmp short loc_73b6a5
loc_73b68a:
mov ecx, dword ptr [esp + 094h]
mov edx, dword ptr [ecx]
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 020h], edx
mov dword ptr [esp + 024h], eax
mov dword ptr [esp + 028h], ecx
loc_73b6a5:
mov edx, dword ptr [esp + 010h]
mov eax, dword ptr [edx]
push ebx
push eax
lea ecx, [esp + 028h]
push edi
push ecx
call near ptr sub_726af0
add esp, 010h
test ebp, ebp
je short loc_73b6c3
cmp esi, ebx
jne short loc_73b6cd
loc_73b6c3:
test byte ptr [ebx + 036h], 0F8h
jne near ptr loc_73b85b
loc_73b6cd:
mov al, byte ptr [esi + 036h]
and al, 7
cmp al, 3
je short loc_73b6de
cmp al, 2
je short loc_73b6de
cmp al, 4
jne short loc_73b719
loc_73b6de:
push 080h
call near ptr _ZN6CStats12GetStatValueEt
fstp dword ptr [esp + 090h]
push 07Eh
call near ptr _ZN6CStats12GetStatValueEt
fcomp dword ptr [esp + 094h]
add esp, 8
fnstsw ax
test ah, 1
jne short loc_73b719
push 03F800000h
push 080h
call near ptr _ZN6CStats13IncrementStatEtf
add esp, 8
loc_73b719:
mov edx, dword ptr [esp + 010h]
mov eax, dword ptr [edx]
cmp eax, 016h
jl near ptr loc_73b85b
cmp eax, 020h
jg near ptr loc_73b85b
mov al, byte ptr [ebx + 036h]
and al, 7
cmp al, 3
mov byte ptr [esp + 08Ch], 0
jne near ptr loc_73b85b
mov ebp, dword ptr [ebx + 071Ch]
test ebp, ebp
jne short loc_73b752
mov ebp, esi
loc_73b752:
mov cl, byte ptr [ebp + 036h]
mov dl, cl
and dl, 7
cmp dl, 3
jne short loc_73b772
fld dword ptr [ebp + 0540h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_73b7ca
loc_73b772:
cmp dl, 2
jne short loc_73b792
fld dword ptr [ebp + 04C0h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_73b792
and cl, 0F8h
cmp cl, 028h
jne short loc_73b7ca
loc_73b792:
cmp dl, 4
jne short loc_73b7d2
fld dword ptr [ebp + 0154h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_73b7d2
mov al, byte ptr [ebp + 0144h]
test al, al
je short loc_73b7d2
mov ecx, dword ptr [ebp + 0160h]
fld dword ptr [ecx + 018h]
fcomp dword ptr ds:[unk_858b8c]
fnstsw ax
test ah, 1
jne short loc_73b7d2
loc_73b7ca:
mov byte ptr [esp + 08Ch], 1
loc_73b7d2:
cmp dl, 2
jne short loc_73b828
test byte ptr [ebp + 042Ah], 020h
je short loc_73b7e9
test dword ptr [ebp + 040h], 040000h
je short loc_73b7f1
loc_73b7e9:
mov byte ptr [esp + 08Ch], 0
loc_73b7f1:
cmp dl, 2
jne short loc_73b828
mov al, byte ptr [edi + 024h]
cmp al, 0Dh
jb short loc_73b828
cmp al, 010h
ja short loc_73b828
mov edx, dword ptr [ebp]
mov byte ptr [esp + 090h], al
mov eax, dword ptr [esp + 090h]
push 1
push eax
mov ecx, ebp
call dword ptr [edx + 0B0h]
test al, al
jne short loc_73b828
mov byte ptr [esp + 08Ch], al
loc_73b828:
mov cl, byte ptr [ebp + 036h]
and cl, 7
cmp cl, 3
jne short loc_73b841
push ebx
push ebp
call near ptr sub_5f7f40
add esp, 8
test al, al
jne short loc_73b85b
loc_73b841:
mov al, byte ptr [esp + 08Ch]
test al, al
je short loc_73b85b
mov edx, dword ptr [esp + 010h]
mov eax, dword ptr [edx]
push eax
call near ptr _ZN6CStats24UpdateStatsWhenWeaponHitEi
add esp, 4
loc_73b85b:
mov cl, byte ptr [esi + 036h]
and cl, 7
cmp cl, 3
jne near ptr loc_73bae8
mov dl, byte ptr [ebx + 036h]
and dl, 7
xor ebp, ebp
db 03Ah,0D1h ; cmp dl, cl
jne short loc_73b89f
mov eax, dword ptr [ebx + 0598h]
cmp eax, dword ptr [esi + 0598h]
mov ebp, ebx
jne short loc_73b89f
cmp eax, 4
je short loc_73b89f
cmp eax, 5
je short loc_73b89f
mov ecx, ebx
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
db 0Fh,084h,01Ch,09h,00h,00h ; je 0x73c1bb
loc_73b89f:
cmp esi, ebp
db 0Fh,084h,014h,09h,00h,00h ; je 0x73c1bb
mov eax, dword ptr [esp + 0A0h]
test eax, eax
mov byte ptr [esp + 08Ch], 1
jg near ptr loc_73ba5f
mov eax, dword ptr [esp + 098h]
mov ebp, dword ptr [esp + 094h]
fld dword ptr [eax]
fsub dword ptr [ebp]
lea ecx, [esp + 02Ch]
fstp dword ptr [esp + 02Ch]
fld dword ptr [eax + 4]
fsub dword ptr [ebp + 4]
fstp dword ptr [esp + 030h]
fld dword ptr [eax + 8]
fsub dword ptr [ebp + 8]
fstp dword ptr [esp + 034h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 034h]
fmul dword ptr [edi + 018h]
fld dword ptr [esp + 030h]
fmul dword ptr [edi + 014h]
faddp st(1), st(0)
fld dword ptr [esp + 02Ch]
fmul dword ptr [edi + 010h]
faddp st(1), st(0)
fst dword ptr [esp + 094h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_73b949
fld dword ptr [esp + 094h]
fchs
call near ptr __CIasin
xor eax, eax
mov al, byte ptr [edi + 023h]
fmul dword ptr ds:[_radToDeg]
push ecx
mov ecx, offset AudioEngine
fstp dword ptr [esp]
push edi
push eax
push esi
call near ptr sub_506ec0
loc_73b949:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_73b955
add eax, 030h
jmp short loc_73b958
loc_73b955:
lea eax, [esi + 4]
loc_73b958:
mov ecx, dword ptr [eax]
fld dword ptr [ebp]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 038h], ecx
fsub dword ptr [esp + 038h]
mov dword ptr [esp + 03Ch], edx
lea ecx, [esp + 018h]
fstp dword ptr [esp + 018h]
push ecx
fld dword ptr [ebp + 4]
mov ecx, esi
fsub dword ptr [esp + 040h]
mov dword ptr [esp + 044h], eax
fstp dword ptr [esp + 020h]
call near ptr _ZN4CPed17GetLocalDirectionERK9CVector2D
mov edx, dword ptr [esp + 014h]
mov dword ptr [esp + 098h], eax
movsx eax, word ptr [edx + 022h]
mov dword ptr [esp + 094h], eax
mov eax, dword ptr [esp + 0A0h]
test eax, eax
jge short loc_73b9c2
mov ecx, dword ptr [esp + 094h]
imul ecx, eax
neg ecx
mov dword ptr [esp + 094h], ecx
loc_73b9c2:
mov dl, byte ptr [ebx + 036h]
and dl, 7
cmp dl, 3
jne short loc_73ba30
mov ecx, ebx
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_73ba30
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_73b9e4
add eax, 030h
jmp short loc_73b9e7
loc_73b9e4:
lea eax, [esi + 4]
loc_73b9e7:
push ebp
push eax
lea eax, [esp + 040h]
push eax
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp short loc_73ba30
mov eax, dword ptr [esi + 0470h]
test ah, 010h
jne short loc_73ba30
mov ecx, dword ptr [esp + 010h]
mov eax, dword ptr [ecx]
cmp eax, 019h
je short loc_73ba30
cmp eax, 01Bh
je short loc_73ba30
mov dword ptr [esp + 094h], 096h
loc_73ba30:
mov al, byte ptr [edi + 024h]
mov edx, dword ptr [esp + 098h]
mov ecx, dword ptr [esp + 094h]
push edx
mov edx, dword ptr [esp + 014h]
movzx eax, al
push eax
mov eax, dword ptr [edx]
push ecx
push eax
push ebx
push esi
call near ptr _ZN7CWeapon19GenerateDamageEventEP4CPedP7CEntity11eWeaponTypei14ePedPieceTypesi
add esp, 018h
mov byte ptr [esp + 08Ch], al
loc_73ba5f:
mov cl, byte ptr [ebx + 036h]
and cl, 7
cmp cl, 3
jne short loc_73ba81
mov ecx, ebx
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_73ba81
push ebx
push esi
push 4
call near ptr _ZN6CCrime11ReportCrimeE10eCrimeTypeP7CEntityP4CPed
add esp, 0Ch
loc_73ba81:
call near ptr _ZN13CLocalisation5BloodEv
test al, al
db 0Fh,084h,095h,06h,00h,00h ; je 0x73c123
mov al, byte ptr [esp + 08Ch]
test al, al
db 0Fh,084h,086h,06h,00h,00h ; je 0x73c123
mov eax, dword ptr [esp + 0A0h]
test eax, eax
mov cl, 8
je short loc_73baac
mov cl, 4
loc_73baac:
cmp byte ptr [edi + 024h], 9
jne short loc_73bac9
fld dword ptr [esi + 0540h]
mov cl, 010h
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_73bac9
mov cl, 020h
loc_73bac9:
mov edx, dword ptr [esi + 012Ch]
movzx eax, cl
push edx
push eax
lea ecx, [edi + 010h]
push ecx
push edi
mov ecx, offset g_fx
call near ptr _ZN4Fx_c8AddBloodER7CVectorS1_if
db 0E9h,03Bh,06h,00h,00h ; jmp 0x73c123
loc_73bae8:
sub esp, 0Ch
mov edx, edi
mov ecx, dword ptr [edx]
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [eax + 4], ecx
push esi
mov dword ptr [eax + 8], edx
call near ptr sub_71c0d0
mov eax, dword ptr [esp + 0B0h]
xor ebp, ebp
add esp, 010h
cmp eax, ebp
mov byte ptr [esp + 08Ch], 8
je short loc_73bb25
mov byte ptr [esp + 08Ch], 2
loc_73bb25:
xor eax, eax
mov al, byte ptr [esi + 036h]
and eax, 7
dec eax
db 0Fh,084h,0D5h,04h,00h,00h ; je 0x73c009
dec eax
je near ptr loc_73bd2a
sub eax, 2
db 0Fh,085h,028h,05h,00h,00h ; jne 0x73c06c
push 03F800000h
push edi
mov ecx, offset TheCamera
call near ptr CCamera__IsSphereVisible
test al, al
je short loc_73bb8b
xor eax, eax
mov al, byte ptr [edi + 025h]
push 03F000000h
push eax
call near ptr sub_59f0c0
movzx ecx, byte ptr [esp + 094h]
movzx edx, byte ptr [edi + 023h]
add esp, 4
lea eax, [edi + 010h]
fstp dword ptr [esp]
push ecx
push edx
push eax
push edi
mov ecx, offset g_fx
call near ptr _ZN4Fx_c15AddBulletImpactER7CVectorS1_iif
loc_73bb8b:
cmp byte ptr [esi + 0144h], 0C8h
jb short loc_73bc09
mov eax, dword ptr [esi + 0160h]
mov ecx, dword ptr [eax + 048h]
cmp ecx, 1
jne short loc_73bbc0
mov ecx, dword ptr [esp + 010h]
mov edx, dword ptr [ecx]
push edx
push ebx
lea eax, [edi + 010h]
push eax
push edi
push 043170000h
mov ecx, esi
call near ptr _ZN7CObject12ObjectDamageEfP7CVectorS1_P7CEntity11eWeaponType
db 0E9h,0ACh,04h,00h,00h ; jmp 0x73c06c
loc_73bbc0:
cmp ecx, 2
jne short loc_73bbeb
mov ecx, dword ptr [esp + 010h]
fld dword ptr [eax + 034h]
mov edx, dword ptr [ecx]
fmul dword ptr ds:[unk_872b58]
push edx
push ebx
lea ecx, [edi + 010h]
push ecx
push edi
push ecx
mov ecx, esi
fstp dword ptr [esp]
call near ptr _ZN7CObject12ObjectDamageEfP7CVectorS1_P7CEntity11eWeaponType
db 0E9h,081h,04h,00h,00h ; jmp 0x73c06c
loc_73bbeb:
mov edx, dword ptr [esp + 010h]
mov eax, dword ptr [edx]
push eax
push ebx
lea ecx, [edi + 010h]
push ecx
push edi
push 042480000h
mov ecx, esi
call near ptr _ZN7CObject12ObjectDamageEfP7CVectorS1_P7CEntity11eWeaponType
db 0E9h,063h,04h,00h,00h ; jmp 0x73c06c
loc_73bc09:
test byte ptr [esi + 040h], 4
jne near ptr loc_73bd0c
mov ebp, dword ptr [esi + 0160h]
fld dword ptr [ebp + 018h]
fcomp dword ptr ds:[unk_86d6b0]
fnstsw ax
test ah, 5
jp near ptr loc_73bd0c
mov ecx, esi
call near ptr dummy_4633E0
test al, al
je short loc_73bc58
fld dword ptr [ebp + 014h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp short loc_73bc58
mov edx, dword ptr [esi]
push 0
mov ecx, esi
call dword ptr [edx + 010h]
mov ecx, esi
call near ptr _ZN9CPhysical15AddToMovingListEv
loc_73bc58:
mov ecx, esi
call near ptr dummy_4633E0
test al, al
jne near ptr loc_73bd0c
test byte ptr [esi + 040h], 0A0h
mov dword ptr [esp + 08Ch], 0C0000000h
je short loc_73bc83
mov dword ptr [esp + 08Ch], 0BE4CCCCDh
loc_73bc83:
mov eax, dword ptr [esp + 0A0h]
test eax, eax
je short loc_73bca2
fld dword ptr [esp + 08Ch]
fmul dword ptr ds:[unk_858cc4]
fstp dword ptr [esp + 08Ch]
loc_73bca2:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_73bcae
add eax, 030h
jmp short loc_73bcb1
loc_73bcae:
lea eax, [esi + 4]
loc_73bcb1:
push eax
lea eax, [esp + 03Ch]
push edi
push eax
call near ptr CVector__Sub
mov edx, dword ptr [esp + 098h]
lea ecx, [edi + 010h]
push ecx
mov ebp, eax
push edx
lea eax, [esp + 040h]
push eax
call near ptr CVector__Scale
mov edx, dword ptr [ebp]
add esp, 018h
push 1
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [ebp + 4]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [ebp + 8]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [eax]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
mov ecx, esi
call near ptr _ZN9CPhysical10ApplyForceE7CVectorS0_b
loc_73bd0c:
mov ecx, dword ptr [esp + 010h]
mov edx, dword ptr [ecx]
push edx
push ebx
lea eax, [edi + 010h]
push eax
push edi
push 042480000h
mov ecx, esi
call near ptr _ZN7CObject12ObjectDamageEfP7CVectorS1_P7CEntity11eWeaponType
db 0E9h,042h,03h,00h,00h ; jmp 0x73c06c
loc_73bd2a:
mov al, byte ptr [edi + 024h]
cmp al, 0Dh
jb near ptr loc_73be69
cmp al, 010h
ja near ptr loc_73be69
mov edx, dword ptr [esi]
mov byte ptr [esp + 08Ch], al
mov eax, dword ptr [esp + 08Ch]
push 1
push eax
mov ecx, esi
call dword ptr [edx + 0B0h]
lea ecx, [edi + 010h]
push ecx
push edi
mov ecx, offset g_fx
call near ptr _ZN4Fx_c12AddTyreBurstER7CVectorS1_
cmp ebx, ebp
db 0Fh,084h,0FDh,02h,00h,00h ; je 0x73c06c
mov dl, byte ptr [ebx + 036h]
and dl, 7
cmp dl, 3
db 0Fh,085h,0EEh,02h,00h,00h ; jne 0x73c06c
cmp dword ptr [esi + 0460h], ebp
je short loc_73bdd5
mov eax, dword ptr [esp + 010h]
mov ecx, dword ptr [eax]
push ecx
push ebx
push esi
lea ecx, [esp + 068h]
call near ptr CEventVehicleDamageWeapon__ctor
mov edx, dword ptr [esi + 0460h]
mov eax, dword ptr [edx + 047Ch]
push ebp
lea ecx, [esp + 060h]
push ecx
lea ecx, [eax + 068h]
mov dword ptr [esp + 08Ch], ebp
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 05Ch]
mov dword ptr [esp + 084h], 0FFFFFFFFh
mov dword ptr [esp + 05Ch], offset __vt__CEventVehicleDamageWeapon
call near ptr CEventVehicleDamage__dtor
loc_73bdd5:
mov al, byte ptr [esi + 0488h]
test al, al
mov dword ptr [esp + 08Ch], ebp
db 0Fh,086h,082h,02h,00h,00h ; jbe 0x73c06c
lea ebp, [esi + 0464h]
loc_73bdf0:
cmp dword ptr [ebp], 0
je short loc_73be47
mov edx, dword ptr [esp + 010h]
mov eax, dword ptr [edx]
push eax
push ebx
push esi
lea ecx, [esp + 068h]
call near ptr CEventVehicleDamageWeapon__ctor
mov ecx, dword ptr [ebp]
mov eax, dword ptr [ecx + 047Ch]
push 0
lea edx, [esp + 060h]
push edx
lea ecx, [eax + 068h]
mov dword ptr [esp + 08Ch], 1
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 05Ch]
mov dword ptr [esp + 084h], 0FFFFFFFFh
mov dword ptr [esp + 05Ch], offset __vt__CEventVehicleDamageWeapon
call near ptr CEventVehicleDamage__dtor
loc_73be47:
mov eax, dword ptr [esp + 08Ch]
movzx ecx, byte ptr [esi + 0488h]
inc eax
add ebp, 4
cmp eax, ecx
mov dword ptr [esp + 08Ch], eax
jl short loc_73bdf0
db 0E9h,03h,02h,00h,00h ; jmp 0x73c06c
loc_73be69:
mov edx, dword ptr [esp + 014h]
movsx eax, word ptr [edx + 022h]
mov dword ptr [esp + 090h], eax
cmp dword ptr [esp + 018h], ebp
fild dword ptr [esp + 090h]
fstp dword ptr [esp + 090h]
je short loc_73beb3
movzx ecx, byte ptr ds:[unk_b6f081]
imul ecx, ecx, 0238h
cmp word ptr [ecx + unk_b6f1a8], 031h
jne short loc_73beb3
fld dword ptr [esp + 090h]
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 090h]
loc_73beb3:
mov ebp, dword ptr [esp + 010h]
sub esp, 0Ch
mov eax, esp
mov edx, edi
mov ecx, dword ptr [edx]
mov dword ptr [eax], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [eax + 4], ecx
mov ecx, dword ptr [ebp]
mov dword ptr [eax + 8], edx
mov eax, dword ptr [esp + 09Ch]
push eax
push ecx
push ebx
mov ecx, esi
call near ptr _ZN8CVehicle13InflictDamageEP7CEntity11eWeaponTypef7CVector
push 03F800000h
push edi
mov ecx, offset TheCamera
call near ptr CCamera__IsSphereVisible
test al, al
je short loc_73bf29
xor edx, edx
mov dl, byte ptr [edi + 025h]
push 03F000000h
push edx
call near ptr sub_59f0c0
movzx eax, byte ptr [esp + 094h]
movzx ecx, byte ptr [edi + 023h]
add esp, 4
lea edx, [edi + 010h]
fstp dword ptr [esp]
push eax
push ecx
push edx
push edi
mov ecx, offset g_fx
call near ptr _ZN4Fx_c15AddBulletImpactER7CVectorS1_iif
loc_73bf29:
mov ebp, dword ptr [ebp]
lea eax, [ebp - 018h]
cmp eax, 0Eh
mov dword ptr [esp + 08Ch], 0C1200000h
db 077h,026h ; ja 0x73bf65
db 0Fh,0B6h,080h ; movzx eax, byte ptr [eax + 0x73c1dc]
dd offset loc_73c1dc
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x73c1d0]
dd offset jpt_73BF46
loc_73bf4d:
mov dword ptr [esp + 08Ch], 0C0800000h
jmp short def_73BF46
loc_73bf5a:
mov dword ptr [esp + 08Ch], 0C1A00000h
def_73BF46:
cmp dword ptr ds:[unk_b7298c], 2
jge near ptr loc_73c06c
fld dword ptr [esi + 08Ch]
push ecx
fmul dword ptr ds:[unk_858cdc]
fstp dword ptr [esp]
push 03F800000h
call near ptr _max
fmul dword ptr [esp + 094h]
mov eax, dword ptr [esi + 014h]
add esp, 8
test eax, eax
fstp dword ptr [esp + 08Ch]
je short loc_73bfa9
add eax, 030h
jmp short loc_73bfac
loc_73bfa9:
lea eax, [esi + 4]
loc_73bfac:
push eax
lea ecx, [esp + 048h]
push edi
push ecx
call near ptr CVector__Sub
lea edx, [edi + 010h]
mov ebp, eax
mov eax, dword ptr [esp + 098h]
push edx
push eax
lea ecx, [esp + 064h]
push ecx
call near ptr CVector__Scale
mov ecx, dword ptr [ebp]
add esp, 018h
push 1
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [ebp + 4]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [ebp + 8]
mov dword ptr [edx + 8], ecx
mov ecx, dword ptr [eax]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 4], ecx
mov ecx, esi
mov dword ptr [edx + 8], eax
call near ptr _ZN9CPhysical10ApplyForceE7CVectorS0_b
jmp short loc_73c06c
loc_73c009:
push 03F800000h
push edi
mov ecx, offset TheCamera
call near ptr CCamera__IsSphereVisible
test al, al
je short loc_73c050
xor ecx, ecx
mov cl, byte ptr [edi + 025h]
push 03F000000h
push ecx
call near ptr sub_59f0c0
movzx edx, byte ptr [esp + 094h]
movzx eax, byte ptr [edi + 023h]
add esp, 4
lea ecx, [edi + 010h]
fstp dword ptr [esp]
push edx
push eax
push ecx
push edi
mov ecx, offset g_fx
call near ptr _ZN4Fx_c15AddBulletImpactER7CVectorS1_iif
loc_73c050:
mov eax, dword ptr [esp + 018h]
cmp eax, ebp
je short loc_73c06c
mov eax, dword ptr [eax + 0480h]
cmp eax, ebp
je short loc_73c06c
movsx edx, word ptr [esi + 022h]
mov dword ptr [eax + 09Ch], edx
loc_73c06c:
mov eax, dword ptr [esp + 0A0h]
test eax, eax
jg near ptr loc_73c123
mov eax, dword ptr [esp + 098h]
mov ecx, dword ptr [esp + 094h]
fld dword ptr [eax]
fsub dword ptr [ecx]
fstp dword ptr [esp + 02Ch]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fstp dword ptr [esp + 030h]
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
lea ecx, [esp + 02Ch]
fstp dword ptr [esp + 034h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 034h]
fmul dword ptr [edi + 018h]
fld dword ptr [esp + 030h]
fmul dword ptr [edi + 014h]
faddp st(1), st(0)
fld dword ptr [esp + 02Ch]
fmul dword ptr [edi + 010h]
faddp st(1), st(0)
fst dword ptr [esp + 0A0h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_73c123
fld dword ptr [esp + 0A0h]
fchs
call near ptr __CIasin
xor eax, eax
mov al, byte ptr [edi + 023h]
fmul dword ptr ds:[_radToDeg]
push ecx
mov ecx, offset AudioEngine
fstp dword ptr [esp]
push edi
push eax
push esi
call near ptr sub_506ec0
jmp short loc_73c123
loc_73c107:
mov ecx, dword ptr [edi]
mov edx, dword ptr [esp + 098h]
mov eax, dword ptr [esp + 094h]
push ebx
push ecx
push edx
push eax
call near ptr sub_726af0
add esp, 010h
loc_73c123:
test ebx, ebx
je near ptr loc_73c1bb
mov cl, byte ptr [ebx + 036h]
and cl, 7
cmp cl, 3
jne near ptr loc_73c1bb
mov eax, dword ptr [ebx + 0598h]
test eax, eax
je short loc_73c149
cmp eax, 1
jne short loc_73c1bb
loc_73c149:
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 014h]
add esp, 4
test ecx, ecx
lea edi, [ecx + 030h]
jne short loc_73c160
lea edi, [eax + 4]
loc_73c160:
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 014h]
add esp, 4
test ecx, ecx
lea esi, [ecx + 030h]
jne short loc_73c177
lea esi, [eax + 4]
loc_73c177:
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 014h]
add esp, 4
test ecx, ecx
je short loc_73c18d
lea eax, [ecx + 030h]
jmp short loc_73c190
loc_73c18d:
add eax, 4
loc_73c190:
mov edx, dword ptr [edi + 8]
mov ecx, dword ptr [esi + 4]
mov ebx, dword ptr [ebx + 0598h]
push edx
mov edx, dword ptr [eax]
push ecx
push edx
push 080h
push 0F0h
push ebx
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad19StartShake_DistanceEshfff
loc_73c1bb:
mov ecx, dword ptr [esp + 07Ch]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 078h
ret 018h
jpt_73BF46:
dd offset loc_73bf5a
dd offset loc_73bf4d
dd offset def_73BF46
loc_73c1dc:
db 00h,01h,02h,01h,02h,02h,02h,02h,02h,02h,02h,02h,02h,02h,00h,090h
db 090h,090h,090h,090h
.text ends
end
