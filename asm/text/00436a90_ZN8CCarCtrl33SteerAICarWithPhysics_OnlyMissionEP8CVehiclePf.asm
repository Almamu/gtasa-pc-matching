.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__Magnitude:near
extern CVector__Sub:near
extern CVehicle__GetRandomPassenger:near
extern _Z15FindPlayerCoorsi:near
extern _Z15FindPlayerSpeedi:near
extern _Z16FindPlayerEntityi:near
extern _Z17FindPlayerVehicleib:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN4CPed3SayEtjfhhh:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CCarCtrl31SteerAICarWithPhysicsFollowPathEP8CVehiclePfS2_S2_Pb:near
extern _ZN8CCarCtrl37SteerAIBoatWithPhysicsAttackingPlayerEP8CVehiclePfS2_S2_Pb:near
extern _ZN8CCarCtrl42SteerAICarWithPhysicsFollowPreRecordedPathEP8CVehiclePfS2_S2_Pb:near
extern _ZmlRK7CMatrixRK7CVector:near
extern dotProduct:near
extern fOne:byte
extern fZero:byte
extern g_blendDistInv_:byte
extern sub_422b20:near
extern sub_423000:near
extern sub_423790:near
extern sub_4237f0:near
extern sub_423880:near
extern sub_4238e0:near
extern sub_428990:near
extern sub_428be0:near
extern sub_429090:near
extern sub_429780:near
extern sub_429890:near
extern sub_42a630:near
extern sub_42a730:near
extern sub_42a750:near
extern sub_42aad0:near
extern sub_42acb0:near
extern sub_42ad30:near
extern sub_42aeb0:near
extern sub_42f370:near
extern sub_42f3c0:near
extern sub_433280:near
extern sub_4335e0:near
extern sub_4336d0:near
extern sub_433ba0:near
extern sub_433ea0:near
extern sub_435830:near
extern unk_85862c:byte
extern unk_858b34:byte
extern unk_858b8c:byte
extern unk_858c80:byte
extern unk_858ca0:byte
extern unk_858cc4:byte
extern unk_858ccc:byte
extern unk_858ee8:byte
extern unk_858ef4:byte
extern unk_858f48:byte
extern unk_85904c:byte
extern unk_859050:byte
public _ZN8CCarCtrl33SteerAICarWithPhysics_OnlyMissionEP8CVehiclePfS2_S2_Pb
public loc_436abf
public loc_436ba6
public loc_436be5
public loc_436c30
public loc_436c3d
public loc_436ca2
public loc_436ca7
public loc_436cac
public loc_436d1a
public loc_436d63
public loc_436dca
public loc_436e15
public loc_436e28
public loc_436e34
public loc_436e37
public loc_436e73
public loc_436e86
public loc_436e92
public loc_436e95
public loc_436ed9
public loc_436ee5
public loc_436ee8
public loc_436f86
public loc_436f88
public loc_436fbe
public loc_436fcc
public loc_436fe9
public loc_436ffd
public loc_437009
public loc_43700c
public loc_43707d
public loc_4370aa
public loc_437176
public loc_4371ca
public loc_4371cf
public loc_4371db
public loc_4371e7
public loc_437232
public loc_4372b5
public loc_4372c8
public loc_4372d4
public loc_4372d7
public loc_43731b
public loc_437396
public loc_4373a9
public loc_4373b5
public loc_4373b8
public loc_4373fb
public loc_43743f
public loc_43747b
public loc_4374b7
public loc_4374eb
public loc_43751f
public loc_437553
public loc_437567
public loc_43757b
public loc_4375bf
public loc_4375f3
public loc_437627
public loc_43766b
public loc_4376ce
public loc_437702
public loc_437752
public loc_437758
public loc_43776d
public loc_4377bd
public loc_437818
public loc_437871
public loc_437885
public loc_437899
public loc_4378ad
public loc_4378c1
public loc_4378d5
public loc_4378e9
public loc_4378fd
public loc_437911
public loc_437925
public loc_437939
public loc_43796d
public loc_4379a1
public loc_4379b5
public loc_4379c9
public loc_4379e3
public loc_4379e6
public loc_437a0e
public loc_437a9b
public loc_437af3
public loc_437afb
public loc_437b0f
public loc_437b18
public loc_437b1a
public loc_437b24
public loc_437bd4
.text segment byte public use32 'CODE'
_ZN8CCarCtrl33SteerAICarWithPhysics_OnlyMissionEP8CVehiclePfS2_S2_Pb:
sub esp, 0E4h
push ebp
push esi
mov esi, dword ptr [esp + 0F0h]
movsx eax, byte ptr [esi + 03BAh]
cmp eax, 044h
db 0Fh,087h,06Bh,010h,00h,00h ; ja 0x437b1a
db 0Fh,0B6h,080h ; movzx eax, byte ptr [eax + 0x437bd4]
dd offset loc_437bd4
push ebx
push edi
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x437b24]
dd offset loc_437b24
loc_436abf:
lea ecx, [esp + 014h]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 010h
test eax, eax
je near ptr loc_436dca
mov edi, dword ptr [esi + 014h]
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov edx, dword ptr [eax + 014h]
add edi, 010h
add edx, 010h
push edi
push edx
call near ptr dotProduct
fstp dword ptr [esp + 040h]
mov al, byte ptr [esi + 020h]
mov bl, 1
add esp, 010h
db 084h,0C3h ; test bl, al
je near ptr loc_436cac
fld dword ptr [esp + 030h]
fcomp dword ptr ds:[unk_858b8c]
fnstsw ax
test ah, 041h
jne near ptr loc_436cac
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
movsx eax, word ptr [eax + 022h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [ecx + 014h]
movsx ecx, word ptr [esi + 022h]
mov eax, dword ptr [edx + 0Ch]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov dword ptr [esp + 018h], eax
mov eax, dword ptr [edx + 014h]
mov ecx, dword ptr [eax + 0Ch]
mov al, byte ptr [esi + 020h]
add esp, 8
test al, 2
push 0
mov dword ptr [esp + 024h], ecx
push -1
je short loc_436ba6
call near ptr _Z17FindPlayerVehicleib
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 018h]
mov edx, dword ptr [eax + 014h]
push 0
push -1
fsub dword ptr ds:[unk_858cc4]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 030h]
fmul dword ptr [edx]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
call near ptr _Z17FindPlayerVehicleib
mov eax, dword ptr [eax + 014h]
fld dword ptr [esp + 030h]
fmul dword ptr [eax + 4]
fadd dword ptr [esp + 028h]
jmp short loc_436be5
loc_436ba6:
call near ptr _Z17FindPlayerVehicleib
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 018h]
mov ecx, dword ptr [eax + 014h]
push 0
push -1
fsub dword ptr ds:[unk_858cc4]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 030h]
fmul dword ptr [ecx]
fsubr dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
call near ptr _Z17FindPlayerVehicleib
mov edx, dword ptr [eax + 014h]
fld dword ptr [esp + 030h]
fmul dword ptr [edx + 4]
fsubr dword ptr [esp + 028h]
loc_436be5:
add esp, 010h
fstp dword ptr [esp + 018h]
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
lea ecx, [esi + 044h]
push ecx
add eax, 044h
push eax
lea edx, [esp + 08Ch]
push edx
call near ptr CVector__Sub
add esp, 014h
mov ecx, eax
call near ptr CVector__Magnitude
fmul dword ptr ds:[unk_858ccc]
mov eax, dword ptr [esi + 014h]
test eax, eax
fadd dword ptr ds:[unk_858ca0]
lea edi, [eax + 030h]
jne short loc_436ca2
lea edi, [esi + 4]
lea edx, [esi + 4]
loc_436c30:
test eax, eax
lea ecx, [eax + 030h]
jne short loc_436ca7
lea ecx, [esi + 4]
lea eax, [esi + 4]
loc_436c3d:
fld dword ptr [eax + 4]
fsub dword ptr [esp + 018h]
fld dword ptr [ecx + 4]
fsub dword ptr [esp + 018h]
fmulp st(1), st(0)
fld dword ptr [edx]
fsub dword ptr [esp + 014h]
fld dword ptr [edi]
fsub dword ptr [esp + 014h]
fmulp st(1), st(0)
faddp st(1), st(0)
fsqrt
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 5
jp near ptr loc_436d1a
mov al, byte ptr [esi + 03BBh]
test al, al
jne near ptr loc_436d1a
mov al, byte ptr [esi + 020h]
and al, 2
neg al
sbb al, al
add eax, 8
mov byte ptr [esi + 03BBh], al
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, 0FAh
mov dword ptr [esi + 03BCh], ecx
jmp short loc_436d1a
loc_436ca2:
lea edx, [eax + 030h]
jmp short loc_436c30
loc_436ca7:
add eax, 030h
jmp short loc_436c3d
loc_436cac:
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov eax, dword ptr [eax + 014h]
xor edx, edx
mov dl, byte ptr [esi + 020h]
push 0
push -1
and edx, 0FFh
sub edx, 080h
mov dword ptr [esp + 020h], edx
fild dword ptr [esp + 020h]
fmul dword ptr [eax]
fmul dword ptr ds:[unk_859050]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
call near ptr _Z17FindPlayerVehicleib
mov edx, dword ptr [eax + 014h]
xor ecx, ecx
mov cl, byte ptr [esi + 020h]
add esp, 010h
and ecx, 0FFh
sub ecx, 080h
mov dword ptr [esp + 010h], ecx
fild dword ptr [esp + 010h]
fmul dword ptr [edx + 4]
fmul dword ptr ds:[unk_859050]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
loc_436d1a:
fld dword ptr [esp + 030h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_436d63
push -1
call near ptr _Z15FindPlayerSpeedi
fld dword ptr [esp + 034h]
fmul dword ptr ds:[unk_85904c]
push -1
fst dword ptr [esp + 018h]
fmul dword ptr [eax]
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 01Ch]
call near ptr _Z15FindPlayerSpeedi
fld dword ptr [esp + 018h]
add esp, 8
fmul dword ptr [eax + 4]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
loc_436d63:
test byte ptr [esi + 0428h], bl
je short loc_436dca
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
fld dword ptr [eax + 048h]
fld dword ptr [eax + 044h]
add eax, 044h
fld st(0)
add esp, 8
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr ds:[unk_858ee8]
fnstsw ax
test ah, 041h
jne short loc_436dca
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
mov ecx, eax
call near ptr CVehicle__GetRandomPassenger
test eax, eax
je short loc_436dca
push 0
push 0
push 0
push 03F800000h
push 0
push 026h
mov ecx, eax
call near ptr _ZN4CPed3SayEtjfhhh
loc_436dca:
mov eax, dword ptr [esp + 0108h]
mov ecx, dword ptr [esp + 0104h]
mov edx, dword ptr [esp + 0100h]
push eax
mov eax, dword ptr [esp + 0100h]
push ecx
mov ecx, dword ptr [esp + 020h]
push edx
mov edx, dword ptr [esp + 020h]
push eax
push ecx
push edx
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
push eax
push esi
call near ptr sub_433280
add esp, 020h
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_436e15:
mov eax, dword ptr [esi + 041Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
lea edx, [ecx + 030h]
jne short loc_436e28
lea edx, [eax + 4]
loc_436e28:
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_436e34
add ecx, 030h
jmp short loc_436e37
loc_436e34:
lea ecx, [eax + 4]
loc_436e37:
mov edi, dword ptr [esp + 0108h]
mov edx, dword ptr [edx + 4]
mov ecx, dword ptr [ecx]
push edi
mov edi, dword ptr [esp + 0108h]
push edi
mov edi, dword ptr [esp + 0108h]
push edi
mov edi, dword ptr [esp + 0108h]
push edi
push edx
push ecx
push eax
push esi
call near ptr sub_433280
add esp, 020h
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_436e73:
mov eax, dword ptr [esi + 041Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
lea edx, [ecx + 030h]
jne short loc_436e86
lea edx, [eax + 4]
loc_436e86:
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_436e92
add ecx, 030h
jmp short loc_436e95
loc_436e92:
lea ecx, [eax + 4]
loc_436e95:
mov edi, dword ptr [esp + 0108h]
mov ebp, dword ptr [esp + 0104h]
mov ebx, dword ptr [esp + 0100h]
mov edx, dword ptr [edx + 4]
mov ecx, dword ptr [ecx]
push edi
mov edi, dword ptr [esp + 0100h]
push ebp
push ebx
push edi
push edx
push ecx
push eax
push esi
call near ptr sub_433280
mov edi, dword ptr [esi + 041Ch]
mov eax, dword ptr [edi + 014h]
add esp, 020h
test eax, eax
lea ecx, [eax + 030h]
jne short loc_436ed9
lea ecx, [edi + 4]
loc_436ed9:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_436ee5
add eax, 030h
jmp short loc_436ee8
loc_436ee5:
lea eax, [esi + 4]
loc_436ee8:
push ecx
push eax
lea edx, [esp + 0B4h]
push edx
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
fst dword ptr [esp + 030h]
movzx eax, byte ptr [esi + 03DEh]
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fst dword ptr [esp + 010h]
fadd dword ptr ds:[unk_85862c]
fxch st(1)
fcompp
fnstsw ax
test ah, 5
jp near ptr loc_437b18
fld dword ptr [edi + 048h]
fld dword ptr [edi + 044h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fmul dword ptr ds:[unk_858b34]
fld dword ptr [esi + 048h]
fld dword ptr [esi + 044h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fmul dword ptr ds:[unk_858b34]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 010h]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_436f86
fmul dword ptr ds:[unk_858c80]
jmp short loc_436f88
loc_436f86:
db 0DCh,0C0h ; fadd st(0), st(0)
loc_436f88:
faddp st(1), st(0)
fsub dword ptr [esp + 020h]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_436fcc
fmul dword ptr ds:[unk_858ef4]
mov dword ptr [ebx], 0
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_436fbe
fstp st(0)
fld dword ptr ds:[fOne]
loc_436fbe:
pop edi
fstp dword ptr [ebp]
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_436fcc:
fmul dword ptr ds:[g_blendDistInv_]
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_436fe9
fstp st(0)
fld dword ptr ds:[fOne]
loc_436fe9:
pop edi
fstp dword ptr [ebx]
pop ebx
pop esi
mov dword ptr [ebp], 0
pop ebp
add esp, 0E4h
ret
loc_436ffd:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_437009
add eax, 030h
jmp short loc_43700c
loc_437009:
lea eax, [esi + 4]
loc_43700c:
push eax
lea ecx, [esp + 05Ch]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
lea edx, [esp + 0E4h]
push edx
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_85862c]
fnstsw ax
test ah, 5
jp short loc_43707d
mov eax, dword ptr [esp + 0FCh]
mov ecx, dword ptr [esp + 0100h]
mov edx, dword ptr [esp + 0104h]
pop edi
mov dword ptr [eax], 0
mov eax, dword ptr [esp + 0104h]
pop ebx
mov dword ptr [ecx], 0
pop esi
mov dword ptr [edx], 03F800000h
mov byte ptr [eax], 0
pop ebp
add esp, 0E4h
ret
loc_43707d:
lea ecx, [esp + 024h]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 010h
test eax, eax
je near ptr loc_4371e7
mov eax, dword ptr [esi + 014h]
test eax, eax
lea edi, [eax + 030h]
jne short loc_4370aa
lea edi, [esi + 4]
loc_4370aa:
lea edx, [esp + 094h]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
push eax
lea eax, [esp + 040h]
push edi
push eax
call near ptr CVector__Sub
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov edi, dword ptr [eax + 014h]
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 014h]
fld dword ptr [ecx + 014h]
add esp, 024h
fadd dword ptr [edi + 010h]
fmul dword ptr [esp + 034h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_4371e7
push 0
push -1
mov dword ptr [esp + 048h], 040800000h
mov dword ptr [esp + 04Ch], 0
mov dword ptr [esp + 050h], 0
call near ptr _Z17FindPlayerVehicleib
mov eax, dword ptr [eax + 014h]
lea edx, [esp + 048h]
push edx
push eax
lea ecx, [esp + 044h]
push ecx
call near ptr _ZmlRK7CMatrixRK7CVector
push 0
push -1
mov dword ptr [esp + 068h], 0C0800000h
mov dword ptr [esp + 06Ch], 0
mov dword ptr [esp + 070h], 0
call near ptr _Z17FindPlayerVehicleib
mov eax, dword ptr [eax + 014h]
lea edx, [esp + 068h]
push edx
push eax
lea ecx, [esp + 038h]
push ecx
call near ptr _ZmlRK7CMatrixRK7CVector
mov eax, dword ptr [esi + 014h]
add esp, 028h
test eax, eax
lea ecx, [eax + 030h]
jne short loc_4371ca
lea ecx, [esi + 4]
lea edi, [esi + 4]
loc_437176:
lea edx, [esp + 034h]
push edx
push ecx
lea eax, [esp + 0CCh]
push eax
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
fstp dword ptr [esp + 010h]
lea ecx, [esp + 014h]
push ecx
lea edx, [esp + 068h]
push edi
push edx
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne short loc_4371cf
mov eax, dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 038h]
mov edx, dword ptr [esp + 03Ch]
jmp short loc_4371db
loc_4371ca:
lea edi, [eax + 030h]
jmp short loc_437176
loc_4371cf:
mov eax, dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 018h]
mov edx, dword ptr [esp + 01Ch]
loc_4371db:
mov dword ptr [esp + 024h], eax
mov dword ptr [esp + 028h], ecx
mov dword ptr [esp + 02Ch], edx
loc_4371e7:
mov eax, dword ptr [esp + 0108h]
mov ecx, dword ptr [esp + 0104h]
mov edx, dword ptr [esp + 0100h]
push eax
mov eax, dword ptr [esp + 0100h]
push ecx
mov ecx, dword ptr [esp + 030h]
push edx
mov edx, dword ptr [esp + 030h]
push eax
push ecx
push edx
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
push eax
push esi
call near ptr sub_433280
add esp, 020h
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_437232:
push -1
call near ptr _Z15FindPlayerSpeedi
mov edi, eax
lea eax, [esp + 074h]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
mov ecx, dword ptr [esp + 0114h]
mov edx, dword ptr [esp + 0110h]
add esp, 0Ch
push ecx
mov ecx, dword ptr [esp + 0100h]
push edx
mov ebx, eax
mov eax, dword ptr [esp + 0108h]
push eax
push ecx
push -1
call near ptr _Z15FindPlayerSpeedi
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [edi]
add esp, 4
push edx
push eax
lea ecx, [esp + 0A0h]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [ebx]
add esp, 8
push edx
push eax
push -1
call near ptr _Z16FindPlayerEntityi
add esp, 4
push eax
push esi
call near ptr sub_4335e0
add esp, 028h
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_4372b5:
mov eax, dword ptr [esi + 041Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
lea edx, [ecx + 030h]
jne short loc_4372c8
lea edx, [eax + 4]
loc_4372c8:
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_4372d4
add ecx, 030h
jmp short loc_4372d7
loc_4372d4:
lea ecx, [eax + 4]
loc_4372d7:
mov edi, dword ptr [esp + 0108h]
mov edx, dword ptr [edx + 4]
mov ecx, dword ptr [ecx]
push edi
mov edi, dword ptr [esp + 0108h]
push edi
mov edi, dword ptr [esp + 0108h]
push edi
mov edi, dword ptr [esp + 0108h]
push edi
mov edi, dword ptr [eax + 048h]
push edi
mov edi, dword ptr [eax + 044h]
push edi
push edx
push ecx
push eax
push esi
call near ptr sub_4335e0
add esp, 028h
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_43731b:
push -1
call near ptr _Z15FindPlayerSpeedi
lea edx, [esp + 0A4h]
push -1
push edx
mov edi, eax
call near ptr _Z15FindPlayerCoorsi
mov ecx, dword ptr [esp + 0110h]
mov edx, dword ptr [esp + 010Ch]
add esp, 0Ch
mov ebx, eax
mov eax, dword ptr [esp + 0108h]
push eax
mov eax, dword ptr [esp + 0100h]
push ecx
push edx
push eax
push -1
call near ptr _Z15FindPlayerSpeedi
mov ecx, dword ptr [eax + 4]
mov edx, dword ptr [edi]
add esp, 4
push ecx
push edx
lea eax, [esp + 0D0h]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
mov ecx, dword ptr [eax + 4]
mov edx, dword ptr [ebx]
add esp, 8
push ecx
push edx
push esi
call near ptr sub_428990
add esp, 024h
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_437396:
mov eax, dword ptr [esi + 041Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
lea edx, [ecx + 030h]
jne short loc_4373a9
lea edx, [eax + 4]
loc_4373a9:
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_4373b5
add ecx, 030h
jmp short loc_4373b8
loc_4373b5:
lea ecx, [eax + 4]
loc_4373b8:
mov edi, dword ptr [esp + 0108h]
mov edx, dword ptr [edx + 4]
push edi
mov edi, dword ptr [esp + 0108h]
push edi
mov edi, dword ptr [esp + 0108h]
push edi
mov edi, dword ptr [esp + 0108h]
push edi
mov edi, dword ptr [eax + 048h]
mov eax, dword ptr [eax + 044h]
push edi
push eax
mov eax, dword ptr [ecx]
push edx
push eax
push esi
call near ptr sub_428990
add esp, 024h
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_4373fb:
mov ecx, dword ptr [esp + 0108h]
mov edx, dword ptr [esp + 0104h]
mov eax, dword ptr [esp + 0100h]
push ecx
mov ecx, dword ptr [esp + 0100h]
push edx
mov edx, dword ptr [esi + 03F0h]
push eax
mov eax, dword ptr [esi + 03ECh]
push ecx
push edx
push eax
push 0
push esi
call near ptr sub_433280
add esp, 020h
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_43743f:
mov ecx, dword ptr [esp + 0FCh]
mov edx, dword ptr [esp + 0100h]
mov eax, dword ptr [esp + 0108h]
pop edi
mov dword ptr [ecx], 0
mov ecx, dword ptr [esp + 0100h]
pop ebx
mov dword ptr [edx], 0
pop esi
mov byte ptr [eax], 1
mov dword ptr [ecx], 03F000000h
pop ebp
add esp, 0E4h
ret
loc_43747b:
mov edx, dword ptr [esp + 0FCh]
mov eax, dword ptr [esp + 0100h]
mov ecx, dword ptr [esp + 0108h]
pop edi
mov dword ptr [edx], 0
mov edx, dword ptr [esp + 0100h]
pop ebx
mov dword ptr [eax], 0
pop esi
mov byte ptr [ecx], 1
mov dword ptr [edx], 03F000000h
pop ebp
add esp, 0E4h
ret
loc_4374b7:
mov eax, dword ptr [esp + 0108h]
mov ecx, dword ptr [esp + 0104h]
mov edx, dword ptr [esp + 0100h]
push eax
mov eax, dword ptr [esp + 0100h]
push ecx
push edx
push eax
push esi
call near ptr _ZN8CCarCtrl31SteerAICarWithPhysicsFollowPathEP8CVehiclePfS2_S2_Pb
add esp, 014h
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_4374eb:
mov ecx, dword ptr [esp + 0108h]
mov edx, dword ptr [esp + 0104h]
mov eax, dword ptr [esp + 0100h]
push ecx
mov ecx, dword ptr [esp + 0100h]
push edx
push eax
push ecx
push esi
call near ptr sub_435830
add esp, 014h
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_43751f:
mov edx, dword ptr [esp + 0108h]
mov eax, dword ptr [esp + 0104h]
mov ecx, dword ptr [esp + 0100h]
push edx
mov edx, dword ptr [esp + 0100h]
push eax
push ecx
push edx
push esi
call near ptr _ZN8CCarCtrl42SteerAICarWithPhysicsFollowPreRecordedPathEP8CVehiclePfS2_S2_Pb
add esp, 014h
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_437553:
push esi
call near ptr sub_42a630
add esp, 4
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_437567:
push esi
call near ptr sub_423790
add esp, 4
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_43757b:
mov eax, dword ptr [esp + 0104h]
mov ecx, dword ptr [esp + 0100h]
mov edx, dword ptr [esp + 0FCh]
push eax
mov eax, dword ptr [esi + 03F0h]
push ecx
mov ecx, dword ptr [esi + 03ECh]
push edx
push eax
push ecx
push esi
call near ptr sub_428be0
mov edx, dword ptr [esp + 0120h]
add esp, 018h
pop edi
pop ebx
pop esi
mov byte ptr [edx], 0
pop ebp
add esp, 0E4h
ret
loc_4375bf:
mov eax, dword ptr [esp + 0108h]
mov ecx, dword ptr [esp + 0104h]
mov edx, dword ptr [esp + 0100h]
push eax
mov eax, dword ptr [esp + 0100h]
push ecx
push edx
push eax
push esi
call near ptr _ZN8CCarCtrl37SteerAIBoatWithPhysicsAttackingPlayerEP8CVehiclePfS2_S2_Pb
add esp, 014h
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_4375f3:
mov ecx, dword ptr [esp + 0108h]
mov edx, dword ptr [esp + 0104h]
mov eax, dword ptr [esp + 0100h]
push ecx
mov ecx, dword ptr [esp + 0100h]
push edx
push eax
push ecx
push esi
call near ptr sub_429090
add esp, 014h
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_437627:
mov edx, dword ptr [esp + 0108h]
mov eax, dword ptr [esp + 0104h]
mov ecx, dword ptr [esp + 0100h]
push edx
mov edx, dword ptr [esp + 0100h]
push eax
mov eax, dword ptr [esi + 03F0h]
push ecx
mov ecx, dword ptr [esi + 03ECh]
push edx
push eax
push ecx
push 0
push esi
call near ptr sub_433280
add esp, 020h
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_43766b:
lea edx, [esp + 0D0h]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
mov ecx, dword ptr [esp + 010Ch]
mov edx, dword ptr [esp + 0108h]
add esp, 8
mov edi, eax
mov eax, dword ptr [esp + 0108h]
push eax
mov eax, dword ptr [esp + 0100h]
push ecx
push edx
push eax
lea ecx, [esp + 0F8h]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [edi]
add esp, 8
push edx
push eax
push 0
push esi
call near ptr sub_433280
add esp, 020h
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_4376ce:
mov ecx, dword ptr [esp + 0108h]
mov edx, dword ptr [esp + 0104h]
mov eax, dword ptr [esp + 0100h]
push ecx
mov ecx, dword ptr [esp + 0100h]
push edx
push eax
push ecx
push esi
call near ptr sub_422b20
add esp, 014h
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_437702:
mov edx, dword ptr [esp + 0108h]
mov ecx, dword ptr [esp + 0104h]
mov eax, dword ptr [esi + 041Ch]
push edx
mov edx, dword ptr [esp + 0104h]
push ecx
mov ecx, dword ptr [esp + 0104h]
push edx
movsx edx, word ptr [eax + 022h]
push ecx
mov ecx, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [ecx + 014h]
movsx ecx, word ptr [esi + 022h]
fld dword ptr [edx + 010h]
mov ecx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov ecx, dword ptr [ecx + 014h]
fadd dword ptr [ecx + 010h]
fadd dword ptr ds:[unk_858f48]
fchs
loc_437752:
push ecx
fstp dword ptr [esp]
push 0
loc_437758:
push eax
push esi
call near ptr sub_4336d0
add esp, 020h
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_43776d:
mov edx, dword ptr [esp + 0108h]
mov ecx, dword ptr [esp + 0104h]
mov eax, dword ptr [esi + 041Ch]
push edx
mov edx, dword ptr [esp + 0104h]
push ecx
mov ecx, dword ptr [esp + 0104h]
push edx
movsx edx, word ptr [eax + 022h]
push ecx
mov ecx, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [ecx + 014h]
movsx ecx, word ptr [esi + 022h]
fld dword ptr [edx + 010h]
mov ecx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov ecx, dword ptr [ecx + 014h]
fadd dword ptr [ecx + 010h]
fadd dword ptr ds:[unk_858f48]
jmp short loc_437752
loc_4377bd:
mov edx, dword ptr [esp + 0108h]
mov ecx, dword ptr [esp + 0104h]
mov eax, dword ptr [esi + 041Ch]
push edx
mov edx, dword ptr [esp + 0104h]
push ecx
mov ecx, dword ptr [esp + 0104h]
push edx
movsx edx, word ptr [eax + 022h]
push ecx
mov ecx, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [ecx + 014h]
movsx ecx, word ptr [esi + 022h]
fld dword ptr [edx + 0Ch]
mov ecx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov ecx, dword ptr [ecx + 014h]
push 0
push ecx
fadd dword ptr [ecx + 0Ch]
fadd dword ptr ds:[unk_858ca0]
fchs
fstp dword ptr [esp]
jmp near ptr loc_437758
loc_437818:
mov edx, dword ptr [esp + 0108h]
mov ecx, dword ptr [esp + 0104h]
mov eax, dword ptr [esi + 041Ch]
push edx
mov edx, dword ptr [esp + 0104h]
push ecx
mov ecx, dword ptr [esp + 0104h]
push edx
movsx edx, word ptr [eax + 022h]
push ecx
mov ecx, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [ecx + 014h]
movsx ecx, word ptr [esi + 022h]
fld dword ptr [edx + 0Ch]
mov ecx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov ecx, dword ptr [ecx + 014h]
push 0
push ecx
fadd dword ptr [ecx + 0Ch]
fadd dword ptr ds:[unk_858ca0]
fstp dword ptr [esp]
jmp near ptr loc_437758
loc_437871:
push esi
call near ptr sub_429780
add esp, 4
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_437885:
push esi
call near ptr sub_423000
add esp, 4
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_437899:
push esi
call near ptr sub_4237f0
add esp, 4
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_4378ad:
push esi
call near ptr sub_423880
add esp, 4
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_4378c1:
push esi
call near ptr sub_4238e0
add esp, 4
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_4378d5:
push esi
call near ptr sub_42f3c0
add esp, 4
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_4378e9:
push esi
call near ptr sub_42a730
add esp, 4
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_4378fd:
push esi
call near ptr sub_42a750
add esp, 4
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_437911:
push esi
call near ptr sub_42aad0
add esp, 4
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_437925:
push esi
call near ptr sub_42acb0
add esp, 4
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_437939:
mov edx, dword ptr [esp + 0108h]
mov eax, dword ptr [esp + 0104h]
mov ecx, dword ptr [esp + 0100h]
push edx
mov edx, dword ptr [esp + 0100h]
push eax
push ecx
push edx
push esi
call near ptr sub_433ea0
add esp, 014h
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_43796d:
mov eax, dword ptr [esp + 0108h]
mov ecx, dword ptr [esp + 0104h]
mov edx, dword ptr [esp + 0100h]
push eax
mov eax, dword ptr [esp + 0100h]
push ecx
push edx
push eax
push esi
call near ptr sub_433ba0
add esp, 014h
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_4379a1:
push esi
call near ptr sub_42ad30
add esp, 4
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_4379b5:
push esi
call near ptr sub_42aeb0
add esp, 4
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_4379c9:
mov eax, dword ptr [esi + 041Ch]
test eax, eax
je near ptr loc_437b18
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_4379e3
lea eax, [ecx + 030h]
jmp short loc_4379e6
loc_4379e3:
add eax, 4
loc_4379e6:
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 02Ch], eax
mov eax, dword ptr [esi + 014h]
test eax, eax
mov dword ptr [esp + 024h], ecx
mov dword ptr [esp + 028h], edx
lea ecx, [eax + 030h]
jne near ptr loc_437af3
lea ecx, [esi + 4]
lea eax, [esi + 4]
loc_437a0e:
fld dword ptr [ecx]
lea ecx, [esp + 014h]
fsub dword ptr [esp + 024h]
fld dword ptr [esp + 028h]
fsub dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], 0
fstp dword ptr [esp + 014h]
fstp dword ptr [esp + 018h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 014h]
mov al, byte ptr [esi + 020h]
test al, 1
fmul dword ptr ds:[unk_85862c]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 018h]
fmul dword ptr ds:[unk_85862c]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_85862c]
fstp dword ptr [esp + 01Ch]
je short loc_437a9b
fld dword ptr [esp + 014h]
fchs
fstp dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 034h]
fld dword ptr [esp + 018h]
mov dword ptr [esp + 014h], ecx
fchs
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 038h]
fchs
mov dword ptr [esp + 018h], edx
fstp dword ptr [esp + 03Ch]
mov eax, dword ptr [esp + 03Ch]
mov dword ptr [esp + 01Ch], eax
loc_437a9b:
fld dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 0108h]
fadd dword ptr [esp + 024h]
mov edx, dword ptr [esp + 0104h]
mov eax, dword ptr [esp + 0100h]
push ecx
mov ecx, dword ptr [esp + 0100h]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 01Ch]
push edx
fadd dword ptr [esp + 030h]
push eax
mov eax, dword ptr [esp + 030h]
push ecx
fstp dword ptr [esp + 038h]
mov edx, dword ptr [esp + 038h]
push edx
push eax
push 0
push esi
call near ptr sub_433280
add esp, 020h
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_437af3:
add eax, 030h
jmp near ptr loc_437a0e
loc_437afb:
push esi
call near ptr sub_429890
add esp, 4
pop edi
pop ebx
pop esi
pop ebp
add esp, 0E4h
ret
loc_437b0f:
push esi
call near ptr sub_42f370
add esp, 4
loc_437b18:
pop edi
pop ebx
loc_437b1a:
pop esi
pop ebp
add esp, 0E4h
ret
nop
loc_437b24:
dd offset loc_43743f
dd offset loc_4374b7
dd offset loc_436abf
dd offset loc_437232
dd offset loc_43731b
dd offset loc_4373fb
dd offset loc_43747b
dd offset loc_43757b
dd offset loc_436e15
dd offset loc_4372b5
dd offset loc_437396
dd offset loc_437553
dd offset loc_4375bf
dd offset loc_437567
dd offset loc_4378d5
dd offset loc_437627
dd offset loc_43766b
dd offset loc_4376ce
dd offset loc_4377bd
dd offset loc_437818
dd offset loc_437702
dd offset loc_43776d
dd offset loc_4374eb
dd offset loc_43751f
dd offset loc_437871
dd offset loc_437885
dd offset loc_437899
dd offset loc_4378e9
dd offset loc_4378fd
dd offset loc_437911
dd offset loc_437925
dd offset loc_436ffd
dd offset loc_437939
dd offset loc_43796d
dd offset loc_4379a1
dd offset loc_4379b5
dd offset loc_436e73
dd offset loc_4378ad
dd offset loc_4378c1
dd offset loc_4379c9
dd offset loc_437afb
dd offset loc_437b0f
dd offset loc_4375f3
dd offset loc_437b18
loc_437bd4:
db 00h,01h,01h,02h,01h,03h,04h,02Bh,01h,05h,06h,06h,01h,05h,07h,01h
db 08h,01h,09h,0Ah,0Bh,0Ch,0Dh,0Eh,0Fh,010h,011h,02Bh,02Bh,012h,013h,014h
db 015h,016h,017h,018h,019h,01Ah,01Bh,01Ch,01Dh,01Ch,01Eh,01h,01Fh,020h,021h,022h
db 022h,020h,021h,023h,01h,024h,01h,08h,0Eh,025h,026h,018h,027h,01h,028h,029h
db 02Ah,01h,01h,01h,01h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
