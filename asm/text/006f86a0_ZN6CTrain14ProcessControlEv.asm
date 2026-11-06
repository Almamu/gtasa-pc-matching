.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ?trainGetCarriageCount@CTrain@@QAEI@Z:near
extern CPlaceable__getTopVector:near
extern CVector__Sub:near
extern TheCamera:byte
extern _Pi:byte
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z13FindPlayerPedi:near
extern _Z44MarkSurroundingEntitiesForCollisionWithTrain7CVectorfP7CEntityb:near
extern _ZN10CGameLogic36CalcDistanceToForbiddenTrainCrossingE7CVectorS0_bPS0_:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CPlayerPed16GetPadFromPlayerEv:near
extern _ZN21CAEVehicleAudioEntity13AddAudioEventEif:near
extern _ZN21CAEVehicleAudioEntity7ServiceEv:near
extern _ZN4CPad10StartShakeEshj:near
extern _ZN4CPad13GetAccelerateEv:near
extern _ZN4CPad6GetPadEi:near
extern _ZN4CPad8GetBrakeEv:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CCamera8CamShakeEffff:near
extern _ZN7CEntity13UpdateRwFrameEv:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN9CPhysical11SkipPhysicsEv:near
extern _ZN9CPhysical12RemoveAndAddEv:near
extern _ZN9CPhysical14ApplyMoveForceE7CVector:near
extern _ZN9CPhysical14ApplyTurnForceE7CVectorS0_:near
extern _ZN9CPhysical14ProcessControlEv:near
extern _ZN9cBuoyancy15ProcessBuoyancyEP9CPhysicalfP7CVectorS3_:near
extern _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag:near
extern _ZNK4CPed8IsPlayerEv:near
extern _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag:near
extern __CIpow:near
extern _max:near
extern _max_0:near
extern _minusPi:byte
extern _rand:near
extern _tracksDatLineCount_iNumberOfTrackNodes:byte
extern _twoPi:byte
extern dummy_424100:near
extern fMinusOne:byte
extern fOne:byte
extern fRailTrackOneLength:byte
extern fZero:byte
extern g_blendDistInv_:byte
extern gravity:byte
extern mod_Buoyancy:byte
extern pTrackNodes:byte
extern sniperZoomValue:byte
extern sub_42ce40:near
extern sub_542dd0:near
extern sub_59f0c0:near
extern sub_6f5440:near
extern sub_6f5ba0:near
extern sub_6f5f80:near
extern sub_6f6320:near
extern sub_6f6850:near
extern sub_6f8170:near
extern unk_858b18:byte
extern unk_858b1c:byte
extern unk_858b38:byte
extern unk_858b8c:byte
extern unk_858c48:byte
extern unk_858c58:byte
extern unk_858ca0:byte
extern unk_858ca4:byte
extern unk_858cdc:byte
extern unk_858ef0:byte
extern unk_858ef4:byte
extern unk_858f44:byte
extern unk_858f80:byte
extern unk_859040:byte
extern unk_859aa0:byte
extern unk_859cd8:byte
extern unk_859cdc:byte
extern unk_859ce4:byte
extern unk_872500:byte
extern unk_872508:byte
extern unk_8d4940:byte
extern unk_8d4944:byte
extern unk_ba6728:byte
public _ZN6CTrain14ProcessControlEv
public loc_6f86d7
public loc_6f86ff
public loc_6f8706
public loc_6f8777
public loc_6f879b
public loc_6f87c0
public loc_6f87fc
public loc_6f8842
public loc_6f8871
public loc_6f88d0
public loc_6f88ec
public loc_6f8910
public loc_6f8928
public loc_6f8940
public loc_6f8958
public loc_6f897c
public loc_6f8991
public loc_6f89c5
public loc_6f89db
public loc_6f89fe
public loc_6f8a04
public loc_6f8a0a
public loc_6f8a23
public loc_6f8a26
public loc_6f8ab5
public loc_6f8ac2
public loc_6f8ad7
public loc_6f8ada
public loc_6f8b29
public loc_6f8b90
public loc_6f8bc3
public loc_6f8be4
public loc_6f8bf0
public loc_6f8bf2
public loc_6f8c22
public loc_6f8c24
public loc_6f8c62
public loc_6f8ca1
public loc_6f8caa
public loc_6f8caf
public loc_6f8cb2
public loc_6f8ccc
public loc_6f8ce7
public loc_6f8d0b
public loc_6f8d17
public loc_6f8dc4
public loc_6f8df0
public loc_6f8e25
public loc_6f8e49
public loc_6f8e72
public loc_6f8ec8
public loc_6f8ee3
public loc_6f8eea
public loc_6f8f0a
public loc_6f8f31
public loc_6f8f4a
public loc_6f8f56
public loc_6f8f89
public loc_6f8fa2
public loc_6f8fb9
public loc_6f8fd0
public loc_6f8fe5
public loc_6f901e
public loc_6f902e
public loc_6f9034
public loc_6f90ab
public loc_6f9171
public loc_6f91a7
public loc_6f91a9
public loc_6f91c0
public loc_6f920a
public loc_6f921f
public loc_6f922f
public loc_6f9235
public loc_6f92a1
public loc_6f9426
public loc_6f9561
public loc_6f95d4
public loc_6f95d6
public loc_6f960e
public loc_6f9623
public loc_6f9626
public loc_6f963f
public loc_6f9652
public loc_6f9795
public loc_6f97aa
public loc_6f97c2
public loc_6f97dd
public loc_6f97f5
public loc_6f9810
public loc_6f9828
public loc_6f9842
public loc_6f9859
public loc_6f9873
public loc_6f988b
public loc_6f98a6
public loc_6f98be
public loc_6f98c1
public loc_6f98dd
public loc_6f98e5
public loc_6f990c
public loc_6f9980
public loc_6f9983
public loc_6f9a13
public loc_6f9a31
public loc_6f9a5e
public loc_6f9a74
public loc_6f9bd1
public loc_6f9bfc
public loc_6f9c21
public loc_6f9c8a
public loc_6f9c92
public loc_6f9c99
public loc_6f9cec
public loc_6f9cf5
public loc_6f9da7
.text segment byte public use32 'CODE'
_ZN6CTrain14ProcessControlEv:
sub esp, 07Ch
push ebx
push ebp
push esi
mov esi, ecx
and byte ptr [esi + 0429h], 0DFh
push edi
lea ecx, [esi + 0138h]
call near ptr _ZN21CAEVehicleAudioEntity7ServiceEv
mov al, byte ptr ds:[unk_ba6728]
xor ebp, ebp
test al, al
jne near ptr loc_6f9da7
mov edx, dword ptr [esi + 014h]
cmp edx, ebp
lea eax, [edx + 030h]
jne short loc_6f86d7
lea eax, [esi + 4]
loc_6f86d7:
cmp edx, ebp
mov ecx, dword ptr [eax]
mov dword ptr [esp + 044h], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 048h], ecx
mov dword ptr [esp + 04Ch], eax
je short loc_6f86ff
fld dword ptr [edx + 010h]
fchs
fld dword ptr [edx + 014h]
fpatan
fstp dword ptr [esp + 024h]
jmp short loc_6f8706
loc_6f86ff:
mov ecx, dword ptr [esi + 010h]
mov dword ptr [esp + 024h], ecx
loc_6f8706:
movzx eax, byte ptr [esi + 05C0h]
shl eax, 2
mov ecx, dword ptr [eax + fRailTrackOneLength]
mov dword ptr [esp + 010h], ecx
mov ecx, dword ptr [eax + pTrackNodes]
mov ax, word ptr [eax + _tracksDatLineCount_iNumberOfTrackNodes]
mov word ptr [esp + 020h], ax
test byte ptr [esi + 05B9h], 1
mov dword ptr [esp + 01Ch], ecx
jne near ptr loc_6f9a31
mov bl, byte ptr [esi + 05B8h]
test bl, 8
je near ptr loc_6f8e25
push ebp
call near ptr _ZN4CPad6GetPadEi
mov ecx, dword ptr [esi + 0460h]
add esp, 4
cmp ecx, ebp
mov edi, eax
je short loc_6f8777
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_6f8777
mov ecx, dword ptr [esi + 0460h]
call near ptr _ZN10CPlayerPed16GetPadFromPlayerEv
mov edi, eax
loc_6f8777:
mov ecx, esi
call near ptr ?trainGetCarriageCount@CTrain@@QAEI@Z
mov dl, byte ptr [esi + 05B8h]
test dl, 040h
mov dword ptr [esp + 028h], eax
jne short loc_6f879b
fld dword ptr [esi + 05A4h]
fchs
fstp dword ptr [esi + 05A4h]
loc_6f879b:
test byte ptr [esi + 036h], 0F8h
jne near ptr loc_6f8871
fld dword ptr [esi + 05A4h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esi + 05A4h]
fnstsw ax
test ah, 5
jp short loc_6f87c0
fchs
loc_6f87c0:
fcomp dword ptr ds:[unk_858cdc]
mov ecx, edi
fnstsw ax
test ah, 5
jp short loc_6f87fc
mov dword ptr [esi + 05B4h], ebp
call near ptr _ZN4CPad13GetAccelerateEv
mov ecx, edi
movsx ebx, ax
call near ptr _ZN4CPad8GetBrakeEv
movsx ecx, ax
sub ebx, ecx
mov dword ptr [esp + 018h], ebx
fild dword ptr [esp + 018h]
fstp dword ptr [esi + 05B0h]
jmp near ptr loc_6f8a0a
loc_6f87fc:
fld dword ptr [esi + 05A4h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6f8842
call near ptr _ZN4CPad8GetBrakeEv
movsx edx, ax
mov dword ptr [esp + 018h], edx
mov ecx, edi
fild dword ptr [esp + 018h]
fstp dword ptr [esi + 05B4h]
call near ptr _ZN4CPad13GetAccelerateEv
movsx eax, ax
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
fstp dword ptr [esi + 05B0h]
jmp near ptr loc_6f8a0a
loc_6f8842:
call near ptr _ZN4CPad8GetBrakeEv
movsx ecx, ax
neg ecx
mov dword ptr [esp + 018h], ecx
mov ecx, edi
fild dword ptr [esp + 018h]
fstp dword ptr [esi + 05B0h]
call near ptr _ZN4CPad13GetAccelerateEv
movsx edx, ax
mov dword ptr [esp + 018h], edx
fild dword ptr [esp + 018h]
jmp near ptr loc_6f8a04
loc_6f8871:
mov cl, byte ptr [esi + 05B9h]
movzx eax, byte ptr [esi + 03D0h]
mov edi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov bl, 4
and cl, bl
neg cl
mov dword ptr [esp + 018h], eax
mov eax, edi
fild dword ptr [esp + 018h]
fst dword ptr [esp + 014h]
sbb ecx, ecx
sub eax, dword ptr [esi + 05BCh]
and ecx, 02710h
add ecx, 02710h
cmp eax, ecx
jae short loc_6f88ec
test dl, 2
fstp st(0)
fld dword ptr ds:[fZero]
jne near ptr loc_6f8991
mov eax, esi
mov cl, 6
jmp short loc_6f88d0
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
mov edi, edi
loc_6f88d0:
or byte ptr [eax + 05B8h], cl
mov byte ptr [eax + 05CAh], 0
mov eax, dword ptr [eax + 05D4h]
cmp eax, ebp
jne short loc_6f88d0
jmp near ptr loc_6f8991
loc_6f88ec:
lea ebp, [ecx + 01F40h]
cmp eax, ebp
jae short loc_6f8928
test dl, 2
fstp st(0)
fld dword ptr ds:[fZero]
je near ptr loc_6f8991
mov eax, esi
mov cl, 0FBh
jmp short loc_6f8910
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_6f8910:
and byte ptr [eax + 05B8h], cl
mov byte ptr [eax + 05CAh], bl
mov eax, dword ptr [eax + 05D4h]
test eax, eax
jne short loc_6f8910
jmp short loc_6f8991
loc_6f8928:
add ecx, 02EE0h
cmp eax, ecx
jae short loc_6f8958
test dl, 2
je short loc_6f8991
mov eax, esi
mov cl, 0FDh
jmp short loc_6f8940
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_6f8940:
and byte ptr [eax + 05B8h], cl
mov byte ptr [eax + 05CAh], bl
mov eax, dword ptr [eax + 05D4h]
test eax, eax
jne short loc_6f8940
jmp short loc_6f8991
loc_6f8958:
test dl, dl
jns short loc_6f8991
lea ecx, [esp + 018h]
fstp st(0)
push ecx
mov ecx, esi
call near ptr sub_6f5ba0
test al, al
je short loc_6f897c
fld dword ptr ds:[fZero]
mov dword ptr [esi + 05BCh], edi
jmp short loc_6f8991
loc_6f897c:
fld dword ptr [esp + 014h]
fcom dword ptr [esp + 018h]
fnstsw ax
test ah, 5
jnp short loc_6f8991
fstp st(0)
fld dword ptr [esp + 018h]
loc_6f8991:
fmul dword ptr ds:[unk_858b38]
fsub dword ptr [esi + 05A4h]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6f89db
fmul dword ptr ds:[unk_858ca4]
fcom dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jnp short loc_6f89c5
fstp st(0)
fld dword ptr ds:[fOne]
loc_6f89c5:
fmul dword ptr ds:[sniperZoomValue]
xor ebp, ebp
mov dword ptr [esi + 05B4h], ebp
fstp dword ptr [esi + 05B0h]
jmp short loc_6f8a0a
loc_6f89db:
fmul dword ptr ds:[unk_859ce4]
xor ebp, ebp
mov dword ptr [esi + 05B0h], ebp
fcom dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jnp short loc_6f89fe
fstp st(0)
fld dword ptr ds:[fOne]
loc_6f89fe:
fmul dword ptr ds:[sniperZoomValue]
loc_6f8a04:
fstp dword ptr [esi + 05B4h]
loc_6f8a0a:
test byte ptr [esi + 05B9h], 2
je near ptr loc_6f8b29
mov eax, dword ptr [esi + 014h]
cmp eax, ebp
je short loc_6f8a23
add eax, 030h
jmp short loc_6f8a26
loc_6f8a23:
lea eax, [esi + 4]
loc_6f8a26:
lea edx, [esp + 05Ch]
push edx
push 1
lea edi, [esi + 044h]
sub esp, 0Ch
mov ecx, edi
mov ebx, dword ptr [ecx]
mov edx, esp
mov dword ptr [edx], ebx
mov ebx, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [edx + 4], ebx
mov dword ptr [edx + 8], ecx
mov ecx, dword ptr [eax]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
call near ptr _ZN10CGameLogic36CalcDistanceToForbiddenTrainCrossingE7CVectorS0_bPS0_
fcomp dword ptr ds:[unk_858f80]
add esp, 020h
fnstsw ax
test ah, 5
jp near ptr loc_6f8b29
lea ecx, [esp + 068h]
push ecx
mov ecx, esi
call near ptr CPlaceable__getTopVector
fld dword ptr [esp + 064h]
fmul dword ptr [eax + 8]
fld dword ptr [esp + 060h]
fmul dword ptr [eax + 4]
faddp st(1), st(0)
fld dword ptr [esp + 05Ch]
fmul dword ptr [eax]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6f8ab5
mov edx, dword ptr [esi + 05B0h]
push edx
push ebp
call near ptr _max
jmp short loc_6f8ac2
loc_6f8ab5:
mov eax, dword ptr [esi + 05B0h]
push eax
push ebp
call near ptr _max_0
loc_6f8ac2:
mov eax, dword ptr [esi + 014h]
fstp dword ptr [esi + 05B0h]
add esp, 8
cmp eax, ebp
je short loc_6f8ad7
add eax, 030h
jmp short loc_6f8ada
loc_6f8ad7:
lea eax, [esi + 4]
loc_6f8ada:
lea ecx, [esp + 05Ch]
push ecx
mov ecx, dword ptr [edi]
push ebp
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [edi + 4]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [edi + 8]
mov dword ptr [edx + 8], ecx
mov ecx, dword ptr [eax]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
call near ptr _ZN10CGameLogic36CalcDistanceToForbiddenTrainCrossingE7CVectorS0_bPS0_
fcomp dword ptr ds:[unk_858f80]
add esp, 020h
fnstsw ax
test ah, 5
jp short loc_6f8b29
mov dword ptr [esi + 05B4h], 044000000h
loc_6f8b29:
mov ecx, dword ptr [esp + 028h]
add ecx, 3
mov dword ptr [esp + 028h], ecx
fild dword ptr [esp + 028h]
fld dword ptr [esi + 05B0h]
fmul dword ptr ds:[unk_859aa0]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_858f44]
fdiv st(0), st(1)
fadd dword ptr [esi + 05A4h]
fstp dword ptr [esp + 014h]
fld dword ptr [esi + 05B4h]
mov edx, dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
mov dword ptr [esi + 05A4h], edx
fnstsw ax
test ah, 044h
jnp short loc_6f8bf0
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 014h]
fnstsw ax
test ah, 5
jp short loc_6f8b90
fchs
loc_6f8b90:
fld dword ptr [esi + 05B4h]
fmul dword ptr ds:[unk_859aa0]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_859cdc]
fdiv st(0), st(2)
fstp dword ptr [esp + 018h]
fcomp dword ptr [esp + 018h]
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_6f8bc3
mov dword ptr [esi + 05A4h], ebp
jmp short loc_6f8bf2
loc_6f8bc3:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 014h]
fnstsw ax
test ah, 5
jp short loc_6f8be4
fadd dword ptr [esp + 018h]
fstp dword ptr [esi + 05A4h]
jmp short loc_6f8bf2
loc_6f8be4:
fsub dword ptr [esp + 018h]
fstp dword ptr [esi + 05A4h]
jmp short loc_6f8bf2
loc_6f8bf0:
fstp st(0)
loc_6f8bf2:
fld qword ptr ds:[unk_872508]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
test byte ptr [esi + 05B8h], 040h
fmul dword ptr [esi + 05A4h]
fst dword ptr [esi + 05A4h]
jne short loc_6f8c22
fchs
fstp dword ptr [esi + 05A4h]
jmp short loc_6f8c24
loc_6f8c22:
fstp st(0)
loc_6f8c24:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
mov al, byte ptr [esi + 036h]
test al, 0F8h
fmul dword ptr [esi + 05A4h]
fadd dword ptr [esi + 05A8h]
fstp dword ptr [esi + 05A8h]
jne near ptr loc_6f8f89
fld dword ptr [esi + 05A4h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esi + 05A4h]
fnstsw ax
test ah, 5
jp short loc_6f8c62
fchs
loc_6f8c62:
fld dword ptr ds:[unk_8d4944]
fmul dword ptr ds:[unk_858ef0]
fxch st(1)
fcompp
fnstsw ax
test ah, 041h
jne short loc_6f8ccc
push ebp
push 046h
push 012Ch
push ebp
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad10StartShakeEshj
mov eax, dword ptr [esi + 014h]
cmp eax, ebp
lea edx, [eax + 030h]
jne short loc_6f8caa
lea edx, [esi + 4]
lea ecx, [esi + 4]
loc_6f8ca1:
cmp eax, ebp
je short loc_6f8caf
add eax, 030h
jmp short loc_6f8cb2
loc_6f8caa:
lea ecx, [eax + 030h]
jmp short loc_6f8ca1
loc_6f8caf:
lea eax, [esi + 4]
loc_6f8cb2:
mov edx, dword ptr [edx + 8]
mov ecx, dword ptr [ecx + 4]
push edx
mov edx, dword ptr [eax]
push ecx
push edx
push 03DCCCCCDh
mov ecx, offset TheCamera
call near ptr _ZN7CCamera8CamShakeEffff
loc_6f8ccc:
fld dword ptr [esi + 05A4h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esi + 05A4h]
fnstsw ax
test ah, 5
jp short loc_6f8ce7
fchs
loc_6f8ce7:
fcomp dword ptr ds:[unk_8d4944]
fnstsw ax
test ah, 041h
jne near ptr loc_6f8f89
movzx ebx, word ptr [esi + 05A0h]
lea eax, [ebx - 1]
cmp eax, ebp
jge short loc_6f8d0b
movsx eax, word ptr [esp + 020h]
loc_6f8d0b:
lea edi, [eax - 1]
cmp edi, ebp
jge short loc_6f8d17
movsx edi, word ptr [esp + 020h]
loc_6f8d17:
mov ecx, dword ptr [esp + 01Ch]
lea eax, [eax + eax*4]
lea ebp, [ecx + eax*2]
lea edx, [esp + 074h]
push edx
mov ecx, ebp
call near ptr sub_6f5440
push eax
lea ecx, [ebx + ebx*4]
mov ebx, dword ptr [esp + 020h]
lea eax, [esp + 084h]
push eax
lea ecx, [ebx + ecx*2]
call near ptr sub_6f5440
push eax
lea edx, [esp + 070h]
push edx
call near ptr CVector__Sub
add esp, 0Ch
lea eax, [esp + 080h]
lea ecx, [edi + edi*4]
push eax
lea ecx, [ebx + ecx*2]
call near ptr sub_6f5440
push eax
lea edx, [esp + 078h]
push edx
mov ecx, ebp
call near ptr sub_6f5440
push eax
lea eax, [esp + 064h]
push eax
call near ptr CVector__Sub
add esp, 0Ch
lea ecx, [esp + 068h]
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 05Ch]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 064h]
fmul dword ptr [esp + 070h]
fld dword ptr [esp + 05Ch]
fmul dword ptr [esp + 068h]
faddp st(1), st(0)
fld dword ptr [esp + 060h]
fmul dword ptr [esp + 06Ch]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_8d4940]
fnstsw ax
test ah, 5
jp near ptr loc_6f8f89
mov edi, esi
xor al, al
loc_6f8dc4:
test al, al
jne near ptr loc_6f8f89
mov ecx, edi
call near ptr sub_6f6320
mov edi, dword ptr [edi + 05D4h]
test edi, edi
jne short loc_6f8dc4
test al, al
jne near ptr loc_6f8f89
mov edi, esi
mov ebx, 0FFFDFFFBh
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_6f8df0:
mov edx, dword ptr [edi + 040h]
mov al, byte ptr [edi + 05B9h]
and edx, ebx
or al, 1
mov dword ptr [edi + 040h], edx
mov edx, dword ptr [edi]
push 0
mov ecx, edi
mov byte ptr [edi + 05B9h], al
call dword ptr [edx + 010h]
mov edi, dword ptr [edi + 05D4h]
test edi, edi
jne short loc_6f8df0
mov ecx, esi
call near ptr _ZN9CPhysical14ProcessControlEv
jmp near ptr loc_6f8f89
loc_6f8e25:
mov eax, dword ptr [esi + 05D0h]
cmp eax, ebp
je short loc_6f8e49
mov ecx, dword ptr [eax + 05A4h]
mov dword ptr [esi + 05A4h], ecx
fld dword ptr [eax + 05A8h]
fadd dword ptr [esi + 05ACh]
jmp short loc_6f8e72
loc_6f8e49:
fld qword ptr ds:[unk_872500]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
fmul dword ptr [esi + 05A4h]
fst dword ptr [esi + 05A4h]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fadd dword ptr [esi + 05A8h]
loc_6f8e72:
test bl, 1
fstp dword ptr [esi + 05A8h]
je near ptr loc_6f8f89
test bl, 2
je near ptr loc_6f8f89
cmp word ptr [esi + 022h], 023Ah
jne near ptr loc_6f8f89
test bl, 020h
jne near ptr loc_6f8f89
mov al, byte ptr [esi + 05CAh]
test al, al
mov bl, 3
jne short loc_6f8eea
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 058Ch]
add esp, 4
cmp ecx, esi
jne short loc_6f8ec8
and byte ptr [esi + 05CBh], 0F0h
jmp short loc_6f8ee3
loc_6f8ec8:
call near ptr _rand
mov cl, byte ptr [esi + 05CBh]
and al, bl
inc al
xor al, cl
and al, 0Fh
xor cl, al
mov byte ptr [esi + 05CBh], cl
loc_6f8ee3:
mov byte ptr [esi + 05CAh], 1
loc_6f8eea:
cmp byte ptr [esi + 05CAh], 1
jne short loc_6f8f0a
mov ecx, esi
call near ptr sub_6f6850
test byte ptr [esi + 05CBh], 0Fh
jne short loc_6f8f0a
mov byte ptr [esi + 05CAh], 2
loc_6f8f0a:
cmp byte ptr [esi + 05CAh], 2
jne short loc_6f8f56
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 058Ch]
add esp, 4
cmp ecx, esi
jne short loc_6f8f31
mov al, byte ptr [esi + 05CBh]
and al, 0Fh
jmp short loc_6f8f4a
loc_6f8f31:
call near ptr _rand
mov dl, byte ptr [esi + 05CBh]
and al, bl
inc al
shl al, 4
and al, 0F0h
and dl, 0Fh
or al, dl
loc_6f8f4a:
mov byte ptr [esi + 05CBh], al
mov byte ptr [esi + 05CAh], bl
loc_6f8f56:
cmp byte ptr [esi + 05CAh], bl
jne short loc_6f8f89
mov al, byte ptr [esi + 05B8h]
mov bl, 4
db 084h,0C3h ; test bl, al
je short loc_6f8f89
mov ecx, esi
call near ptr sub_6f8170
mov al, byte ptr [esi + 05CBh]
mov cl, al
and cl, 0Fh
shr al, 4
db 03Ah,0C8h ; cmp cl, al
jne short loc_6f8f89
mov byte ptr [esi + 05CAh], bl
loc_6f8f89:
fld dword ptr [esi + 05A8h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_6f8fb9
fld dword ptr [esi + 05A8h]
loc_6f8fa2:
fadd dword ptr [esp + 010h]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jnp short loc_6f8fa2
fstp dword ptr [esi + 05A8h]
loc_6f8fb9:
fld dword ptr [esi + 05A8h]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 1
jne short loc_6f8fe5
fld dword ptr [esi + 05A8h]
loc_6f8fd0:
fsub dword ptr [esp + 010h]
fcom dword ptr [esp + 010h]
fnstsw ax
test ah, 1
je short loc_6f8fd0
fstp dword ptr [esi + 05A8h]
loc_6f8fe5:
mov dx, word ptr [esi + 05A0h]
mov ebx, dword ptr [esp + 01Ch]
movsx edi, word ptr [esp + 020h]
movzx ecx, dx
lea eax, [ecx + ecx*4]
movzx eax, word ptr [ebx + eax*2 + 6]
mov dword ptr [esp + 028h], eax
inc edx
movzx eax, dx
fild dword ptr [esp + 028h]
cmp eax, edi
fmul dword ptr ds:[unk_859040]
jl short loc_6f901e
fld dword ptr [esp + 010h]
xor edx, edx
jmp short loc_6f9034
loc_6f901e:
lea eax, [eax + eax*4]
movzx eax, word ptr [ebx + eax*2 + 6]
mov dword ptr [esp + 028h], eax
fild dword ptr [esp + 028h]
loc_6f902e:
fmul dword ptr ds:[unk_859040]
loc_6f9034:
fld dword ptr [esi + 05A8h]
fcomp st(2)
fnstsw ax
test ah, 5
jnp near ptr loc_6f91a7
fcomp dword ptr [esi + 05A8h]
fnstsw ax
test ah, 5
jnp near ptr loc_6f91a9
movzx eax, dx
fstp st(0)
mov dx, word ptr [esi + 05A0h]
lea ecx, [eax + eax*4]
movzx eax, dx
lea eax, [eax + eax*4]
lea ebp, [ebx + eax*2]
movzx eax, word ptr [ebp + 6]
mov dword ptr [esp + 028h], eax
movzx eax, word ptr [ebx + ecx*2 + 6]
fild dword ptr [esp + 028h]
lea ecx, [ebx + ecx*2]
mov dword ptr [esp + 028h], eax
fmul dword ptr ds:[unk_859040]
fild dword ptr [esp + 028h]
fmul dword ptr ds:[unk_859040]
fsub st(0), st(1)
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_6f90ab
fadd dword ptr [esp + 010h]
loc_6f90ab:
fld dword ptr [esi + 05A8h]
movsx eax, word ptr [ebp]
fsubrp st(2), st(0)
mov dword ptr [esp + 028h], eax
fxch st(1)
movsx eax, word ptr [ecx]
fdivrp st(1), st(0)
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fild dword ptr [esp + 028h]
mov dword ptr [esp + 028h], eax
movsx eax, word ptr [ebp + 2]
fmul dword ptr ds:[unk_858c48]
fmul st(0), st(1)
fild dword ptr [esp + 028h]
mov dword ptr [esp + 028h], eax
movsx eax, word ptr [ecx + 2]
movsx ecx, word ptr [ecx + 4]
fmul dword ptr ds:[unk_858c48]
fmul st(0), st(3)
faddp st(1), st(0)
fstp dword ptr [esp + 01Ch]
fild dword ptr [esp + 028h]
mov dword ptr [esp + 028h], eax
movsx eax, word ptr [ebp + 4]
fmul dword ptr ds:[unk_858c48]
fmul st(0), st(1)
fild dword ptr [esp + 028h]
mov dword ptr [esp + 028h], eax
movsx eax, word ptr [esi + 022h]
fmul dword ptr ds:[unk_858c48]
fmul st(0), st(3)
faddp st(1), st(0)
fstp dword ptr [esp + 018h]
fild dword ptr [esp + 028h]
mov dword ptr [esp + 028h], ecx
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [ecx + 014h]
fmul dword ptr ds:[unk_858c48]
fmul st(0), st(1)
fild dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858c48]
fmul st(0), st(3)
faddp st(1), st(0)
fstp st(2)
fstp st(0)
fld dword ptr [eax + 010h]
fsub dword ptr [eax + 4]
fadd dword ptr [esi + 05A8h]
fcom dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne short loc_6f9171
fsub dword ptr [esp + 010h]
loc_6f9171:
movzx ecx, dx
lea eax, [ecx + ecx*4]
movzx eax, word ptr [ebx + eax*2 + 6]
mov dword ptr [esp + 028h], eax
lea ebp, [edx + 1]
movzx eax, bp
fild dword ptr [esp + 028h]
cmp eax, edi
fmul dword ptr ds:[unk_859040]
fstp dword ptr [esp + 020h]
jl near ptr loc_6f921f
fld dword ptr [esp + 010h]
xor ebp, ebp
jmp near ptr loc_6f9235
loc_6f91a7:
fstp st(0)
loc_6f91a9:
fcomp dword ptr [esi + 05A8h]
push 0
push 064h
fnstsw ax
test ah, 041h
lea eax, [ecx - 1]
je short loc_6f91c0
lea eax, [ecx + 1]
loc_6f91c0:
cdq
idiv edi
lea ecx, [esi + 0138h]
mov word ptr [esi + 05A0h], dx
call near ptr _ZN21CAEVehicleAudioEntity13AddAudioEventEif
xor edx, edx
mov dx, word ptr [esi + 05A0h]
movzx ecx, dx
lea eax, [ecx + ecx*4]
movzx eax, word ptr [ebx + eax*2 + 6]
mov dword ptr [esp + 028h], eax
inc edx
movzx eax, dx
fild dword ptr [esp + 028h]
cmp eax, edi
fmul dword ptr ds:[unk_859040]
jl short loc_6f920a
fld dword ptr [esp + 010h]
xor edx, edx
jmp near ptr loc_6f9034
loc_6f920a:
lea eax, [eax + eax*4]
movzx eax, word ptr [ebx + eax*2 + 6]
mov dword ptr [esp + 028h], eax
fild dword ptr [esp + 028h]
jmp near ptr loc_6f902e
loc_6f921f:
lea eax, [eax + eax*4]
movzx eax, word ptr [ebx + eax*2 + 6]
mov dword ptr [esp + 028h], eax
fild dword ptr [esp + 028h]
loc_6f922f:
fmul dword ptr ds:[unk_859040]
loc_6f9235:
fld st(1)
fcomp dword ptr [esp + 020h]
fnstsw ax
test ah, 5
jnp near ptr loc_6f95d4
fld st(1)
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
je near ptr loc_6f95d6
movzx eax, bp
lea ecx, [eax + eax*4]
movzx eax, dx
lea edx, [eax + eax*4]
movzx eax, word ptr [ebx + edx*2 + 6]
lea ebp, [ebx + edx*2]
lea edi, [ebx + ecx*2]
movzx ecx, word ptr [edi + 6]
mov dword ptr [esp + 028h], eax
fild dword ptr [esp + 028h]
mov dword ptr [esp + 028h], ecx
fmul dword ptr ds:[unk_859040]
fild dword ptr [esp + 028h]
fmul dword ptr ds:[unk_859040]
fsub st(0), st(1)
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_6f92a1
fadd dword ptr [esp + 010h]
loc_6f92a1:
fxch st(2)
movsx edx, word ptr [ebp]
fsub st(0), st(1)
movsx eax, word ptr [edi]
movsx ecx, word ptr [edi + 2]
fdiv st(0), st(2)
mov dword ptr [esp + 028h], edx
movsx edx, word ptr [ebp + 2]
fstp dword ptr [esp + 014h]
fstp st(1)
fstp st(0)
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 014h]
fild dword ptr [esp + 028h]
mov dword ptr [esp + 028h], eax
movsx eax, word ptr [edi + 4]
fmul dword ptr ds:[unk_858c48]
fmul st(0), st(1)
fild dword ptr [esp + 028h]
mov dword ptr [esp + 028h], ecx
movsx ecx, word ptr [ebp + 4]
fmul dword ptr ds:[unk_858c48]
fmul dword ptr [esp + 014h]
faddp st(1), st(0)
fild dword ptr [esp + 028h]
mov dword ptr [esp + 028h], edx
mov edx, dword ptr [esi + 014h]
fmul dword ptr ds:[unk_858c48]
fmul dword ptr [esp + 014h]
fild dword ptr [esp + 028h]
mov dword ptr [esp + 028h], eax
fmul dword ptr ds:[unk_858c48]
fmul st(0), st(3)
faddp st(1), st(0)
fstp dword ptr [esp + 020h]
fild dword ptr [esp + 028h]
mov dword ptr [esp + 028h], ecx
fmul dword ptr ds:[unk_858c48]
fmul dword ptr [esp + 014h]
fild dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858c48]
fmul st(0), st(3)
faddp st(1), st(0)
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 01Ch]
fadd st(0), st(1)
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [edx + 030h]
mov eax, dword ptr [esi + 014h]
fld dword ptr [esp + 020h]
fadd dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [eax + 034h]
mov ecx, dword ptr [esi + 014h]
fld dword ptr [esp + 010h]
fadd st(0), st(3)
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [ecx + 038h]
movsx edx, word ptr [esi + 022h]
mov ecx, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [ecx + 014h]
mov ecx, dword ptr [esi + 0384h]
mov eax, dword ptr [esi + 014h]
fld dword ptr [edx + 8]
fchs
fadd dword ptr [ecx + 0BCh]
fadd dword ptr [eax + 038h]
fstp dword ptr [eax + 038h]
fsub dword ptr [esp + 01Ch]
fstp dword ptr [esp + 05Ch]
mov edx, dword ptr [esp + 05Ch]
mov dword ptr [esp + 02Ch], edx
fstp st(0)
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 018h]
fstp dword ptr [esp + 060h]
mov eax, dword ptr [esp + 060h]
fld dword ptr [esp + 010h]
mov dword ptr [esp + 030h], eax
fsub st(0), st(1)
fstp dword ptr [esp + 064h]
mov ecx, dword ptr [esp + 064h]
mov dword ptr [esp + 034h], ecx
lea ecx, [esp + 02Ch]
fstp st(0)
call near ptr _ZN7CVector9NormaliseEv
test byte ptr [esi + 05B8h], 040h
jne short loc_6f9426
fld dword ptr [esp + 02Ch]
fchs
fstp dword ptr [esp + 05Ch]
mov edx, dword ptr [esp + 05Ch]
fld dword ptr [esp + 030h]
mov dword ptr [esp + 02Ch], edx
fchs
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 034h]
mov eax, dword ptr [esp + 060h]
fchs
mov dword ptr [esp + 030h], eax
fstp dword ptr [esp + 064h]
mov ecx, dword ptr [esp + 064h]
mov dword ptr [esp + 034h], ecx
loc_6f9426:
mov dword ptr [esp + 05Ch], 0
mov edx, dword ptr [esp + 05Ch]
mov dword ptr [esp + 060h], 0
mov eax, dword ptr [esp + 060h]
mov dword ptr [esp + 038h], edx
lea edx, [esp + 038h]
mov dword ptr [esp + 064h], 03F800000h
mov ecx, dword ptr [esp + 064h]
mov dword ptr [esp + 03Ch], eax
push edx
lea eax, [esp + 030h]
mov dword ptr [esp + 044h], ecx
push eax
lea ecx, [esp + 088h]
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov dword ptr [esp + 05Ch], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 060h], ecx
mov edx, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 050h]
mov dword ptr [esp + 058h], edx
call near ptr _ZN7CVector9NormaliseEv
lea eax, [esp + 02Ch]
push eax
lea ecx, [esp + 054h]
push ecx
lea edx, [esp + 088h]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 044h], ecx
mov edx, dword ptr [eax + 4]
mov ecx, dword ptr [esi + 014h]
mov dword ptr [esp + 048h], edx
mov eax, dword ptr [eax + 8]
mov edx, dword ptr [esp + 05Ch]
mov dword ptr [esp + 04Ch], eax
mov dword ptr [ecx], edx
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [esp + 060h]
mov dword ptr [eax + 4], ecx
mov edx, dword ptr [esi + 014h]
mov eax, dword ptr [esp + 064h]
mov dword ptr [edx + 8], eax
mov ecx, dword ptr [esi + 014h]
mov edx, dword ptr [esp + 044h]
mov dword ptr [ecx + 020h], edx
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [esp + 048h]
mov dword ptr [eax + 024h], ecx
mov edx, dword ptr [esi + 014h]
mov eax, dword ptr [esp + 04Ch]
mov dword ptr [edx + 028h], eax
mov ecx, dword ptr [esi + 014h]
mov edx, dword ptr [esp + 038h]
mov dword ptr [ecx + 010h], edx
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [eax + 014h], ecx
mov edx, dword ptr [esi + 014h]
mov eax, dword ptr [esp + 040h]
add esp, 0Ch
push 03F000000h
mov ecx, ebp
mov dword ptr [edx + 018h], eax
call near ptr sub_6f5f80
push eax
call near ptr sub_59f0c0
fstp dword ptr [esp + 028h]
add esp, 8
push 03F000000h
mov ecx, edi
call near ptr sub_6f5f80
push eax
call near ptr sub_59f0c0
fsub dword ptr [esp + 028h]
add esp, 8
mov eax, dword ptr [esi + 014h]
test eax, eax
fmul dword ptr [esp + 014h]
lea ecx, [eax + 030h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esi + 012Ch]
jne short loc_6f9561
lea ecx, [esi + 4]
loc_6f9561:
test eax, eax
fld dword ptr [ecx]
fsub dword ptr [esp + 044h]
lea ebp, [esi + 044h]
fld dword ptr [ecx + 4]
fsub dword ptr [esp + 048h]
fld dword ptr [ecx + 8]
mov ecx, ebp
fsub dword ptr [esp + 04Ch]
fstp dword ptr [esp + 070h]
fld dword ptr ds:[fOne]
fdiv dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fstp dword ptr [esp + 020h]
fxch st(1)
fmul dword ptr [esp + 020h]
fstp dword ptr [esp + 05Ch]
mov edx, dword ptr [esp + 05Ch]
fld dword ptr [esp + 020h]
mov dword ptr [ecx], edx
fmul st(0), st(1)
fstp dword ptr [esp + 060h]
mov edx, dword ptr [esp + 060h]
fstp st(0)
mov dword ptr [ecx + 4], edx
fld dword ptr [esp + 020h]
fmul dword ptr [esp + 070h]
fstp dword ptr [esp + 064h]
mov edx, dword ptr [esp + 064h]
mov dword ptr [ecx + 8], edx
je short loc_6f9623
fld dword ptr [eax + 010h]
fchs
fld dword ptr [eax + 014h]
fpatan
jmp short loc_6f9626
loc_6f95d4:
fstp st(0)
loc_6f95d6:
lea eax, [ecx + 1]
cdq
idiv edi
movzx ecx, dx
lea eax, [ecx + ecx*4]
movzx eax, word ptr [ebx + eax*2 + 6]
mov dword ptr [esp + 028h], eax
lea ebp, [edx + 1]
movzx eax, bp
fild dword ptr [esp + 028h]
cmp eax, edi
fmul dword ptr ds:[unk_859040]
fstp dword ptr [esp + 020h]
jl short loc_6f960e
fld dword ptr [esp + 010h]
xor ebp, ebp
jmp near ptr loc_6f9235
loc_6f960e:
lea eax, [eax + eax*4]
movzx eax, word ptr [ebx + eax*2 + 6]
mov dword ptr [esp + 028h], eax
fild dword ptr [esp + 028h]
jmp near ptr loc_6f922f
loc_6f9623:
fld dword ptr [esi + 010h]
loc_6f9626:
fsub dword ptr [esp + 024h]
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
jne short loc_6f963f
fsub dword ptr ds:[_twoPi]
jmp short loc_6f9652
loc_6f963f:
fcom dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jp short loc_6f9652
fadd dword ptr ds:[_twoPi]
loc_6f9652:
fdiv dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
lea edi, [esi + 050h]
mov dword ptr [esp + 05Ch], 0
mov ecx, dword ptr [esp + 05Ch]
mov eax, edi
mov dword ptr [eax], ecx
mov dword ptr [esp + 060h], 0
mov edx, dword ptr [esp + 060h]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 064h]
mov ecx, dword ptr [esp + 064h]
mov dword ptr [eax + 8], ecx
fld dword ptr [ebp]
test byte ptr [esi + 05B9h], 1
je near ptr loc_6f9795
fmul dword ptr ds:[fMinusOne]
mov edx, ebp
fstp dword ptr [esp + 05Ch]
mov eax, dword ptr [esp + 05Ch]
fld dword ptr [ebp + 4]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 060h]
fld dword ptr [ebp + 8]
mov ecx, dword ptr [esp + 060h]
fmul dword ptr ds:[fMinusOne]
mov dword ptr [edx], eax
mov dword ptr [edx + 4], ecx
mov ecx, edi
fstp dword ptr [esp + 064h]
mov eax, dword ptr [esp + 064h]
mov dword ptr [edx + 8], eax
fld dword ptr [edi]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 05Ch]
mov edx, dword ptr [esp + 05Ch]
fld dword ptr [edi + 4]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 060h]
fld dword ptr [edi + 8]
mov eax, dword ptr [esp + 060h]
fmul dword ptr ds:[fMinusOne]
mov dword ptr [ecx], edx
mov dword ptr [ecx + 4], eax
fstp dword ptr [esp + 064h]
mov edx, dword ptr [esp + 064h]
mov dword ptr [ecx + 8], edx
mov ecx, esi
call near ptr sub_542dd0
fld dword ptr [ebp]
fmul dword ptr ds:[fMinusOne]
mov eax, ebp
fstp dword ptr [esp + 05Ch]
mov ecx, dword ptr [esp + 05Ch]
fld dword ptr [ebp + 4]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 060h]
fld dword ptr [ebp + 8]
mov edx, dword ptr [esp + 060h]
fmul dword ptr ds:[fMinusOne]
mov dword ptr [eax], ecx
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 064h]
mov ecx, dword ptr [esp + 064h]
mov dword ptr [eax + 8], ecx
fld dword ptr [edi]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 05Ch]
mov edx, dword ptr [esp + 05Ch]
fld dword ptr [edi + 4]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 060h]
fld dword ptr [edi + 8]
mov eax, dword ptr [esp + 060h]
fmul dword ptr ds:[fMinusOne]
mov dword ptr [edi], edx
mov dword ptr [edi + 4], eax
fstp dword ptr [esp + 064h]
mov ecx, dword ptr [esp + 064h]
mov dword ptr [edi + 8], ecx
mov ecx, esi
call near ptr _ZN9CPhysical14ProcessControlEv
jmp near ptr loc_6f98c1
loc_6f9795:
fcom dword ptr ds:[unk_858b18]
fnstsw ax
test ah, 041h
je short loc_6f97aa
fstp st(0)
fld dword ptr ds:[unk_858b18]
loc_6f97aa:
fcom dword ptr ds:[unk_858ca0]
fst dword ptr [ebp]
fnstsw ax
test ah, 5
jnp short loc_6f97c2
fstp st(0)
fld dword ptr ds:[unk_858ca0]
loc_6f97c2:
fstp dword ptr [ebp]
fld dword ptr [esi + 048h]
fcom dword ptr ds:[unk_858b18]
fnstsw ax
test ah, 041h
je short loc_6f97dd
fstp st(0)
fld dword ptr ds:[unk_858b18]
loc_6f97dd:
fcom dword ptr ds:[unk_858ca0]
fst dword ptr [esi + 048h]
fnstsw ax
test ah, 5
jnp short loc_6f97f5
fstp st(0)
fld dword ptr ds:[unk_858ca0]
loc_6f97f5:
fstp dword ptr [esi + 048h]
fld dword ptr [esi + 04Ch]
fcom dword ptr ds:[unk_858b18]
fnstsw ax
test ah, 041h
je short loc_6f9810
fstp st(0)
fld dword ptr ds:[unk_858b18]
loc_6f9810:
fcom dword ptr ds:[unk_858ca0]
fst dword ptr [esi + 04Ch]
fnstsw ax
test ah, 5
jnp short loc_6f9828
fstp st(0)
fld dword ptr ds:[unk_858ca0]
loc_6f9828:
fstp dword ptr [esi + 04Ch]
fld dword ptr [edi]
fcom dword ptr ds:[unk_858ef4]
fnstsw ax
test ah, 041h
je short loc_6f9842
fstp st(0)
fld dword ptr ds:[unk_858ef4]
loc_6f9842:
fcom dword ptr ds:[unk_858b1c]
fst dword ptr [edi]
fnstsw ax
test ah, 5
jnp short loc_6f9859
fstp st(0)
fld dword ptr ds:[unk_858b1c]
loc_6f9859:
fstp dword ptr [edi]
fld dword ptr [esi + 054h]
fcom dword ptr ds:[unk_858ef4]
fnstsw ax
test ah, 041h
je short loc_6f9873
fstp st(0)
fld dword ptr ds:[unk_858ef4]
loc_6f9873:
fcom dword ptr ds:[unk_858b1c]
fst dword ptr [esi + 054h]
fnstsw ax
test ah, 5
jnp short loc_6f988b
fstp st(0)
fld dword ptr ds:[unk_858b1c]
loc_6f988b:
fstp dword ptr [esi + 054h]
fld dword ptr [esi + 058h]
fcom dword ptr ds:[unk_858ef4]
fnstsw ax
test ah, 041h
je short loc_6f98a6
fstp st(0)
fld dword ptr ds:[unk_858ef4]
loc_6f98a6:
fcom dword ptr ds:[unk_858b1c]
fst dword ptr [esi + 058h]
fnstsw ax
test ah, 5
jnp short loc_6f98be
fstp st(0)
fld dword ptr ds:[unk_858b1c]
loc_6f98be:
fstp dword ptr [esi + 058h]
loc_6f98c1:
mov eax, dword ptr [esi + 018h]
test eax, eax
je short loc_6f98e5
mov eax, dword ptr [eax + 4]
mov ecx, dword ptr [esi + 014h]
add eax, 010h
test ecx, ecx
push eax
je short loc_6f98dd
call near ptr _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag
jmp short loc_6f98e5
loc_6f98dd:
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag
loc_6f98e5:
mov ecx, esi
call near ptr _ZN7CEntity13UpdateRwFrameEv
mov ecx, esi
call near ptr _ZN9CPhysical12RemoveAndAddEv
mov edx, dword ptr [esi + 01Ch]
mov eax, dword ptr [esi + 014h]
and edx, 0FFFFFFAFh
or edx, 020h
test eax, eax
mov dword ptr [esi + 01Ch], edx
lea ecx, [eax + 030h]
jne short loc_6f990c
lea ecx, [esi + 4]
loc_6f990c:
fld dword ptr [esp + 044h]
fsub dword ptr [ecx]
fld dword ptr [esp + 048h]
fsub dword ptr [ecx + 4]
fld dword ptr [esp + 04Ch]
fsub dword ptr [ecx + 8]
mov cl, byte ptr [esi + 05B8h]
test cl, 018h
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
fstp dword ptr [esi + 0D4h]
je near ptr loc_6f9a13
test eax, eax
movsx ecx, word ptr [esi + 022h]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov ecx, dword ptr [edx + 014h]
fld dword ptr [ecx + 010h]
fld st(0)
fmul dword ptr [eax + 010h]
fstp dword ptr [esp + 05Ch]
fld st(0)
fmul dword ptr [eax + 014h]
fstp dword ptr [esp + 060h]
fmul dword ptr [eax + 018h]
fstp dword ptr [esp + 064h]
je short loc_6f9980
add eax, 030h
jmp short loc_6f9983
loc_6f9980:
lea eax, [esi + 4]
loc_6f9983:
fld dword ptr [esp + 05Ch]
push 0
fadd dword ptr [eax]
push esi
fld dword ptr [esp + 068h]
push 040400000h
fadd dword ptr [eax + 4]
sub esp, 0Ch
fld dword ptr [esp + 07Ch]
mov edx, esp
fadd dword ptr [eax + 8]
fstp dword ptr [esp + 064h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr [ebp]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr [ebp + 4]
fstp dword ptr [esp + 084h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr [ebp + 8]
fstp dword ptr [esp + 088h]
fadd st(0), st(2)
fstp dword ptr [esp + 05Ch]
mov eax, dword ptr [esp + 05Ch]
fld dword ptr [esp + 084h]
mov dword ptr [edx], eax
fadd st(0), st(1)
fstp dword ptr [esp + 060h]
mov ecx, dword ptr [esp + 060h]
mov dword ptr [edx + 4], ecx
fstp st(0)
fstp st(0)
fld dword ptr [esp + 088h]
fadd dword ptr [esp + 064h]
fstp dword ptr [esp + 064h]
mov eax, dword ptr [esp + 064h]
mov dword ptr [edx + 8], eax
call near ptr _Z44MarkSurroundingEntitiesForCollisionWithTrain7CVectorfP7CEntityb
add esp, 018h
loc_6f9a13:
test byte ptr [esi + 0429h], 020h
jne near ptr loc_6f9da7
push esi
call near ptr sub_42ce40
add esp, 4
pop edi
pop esi
pop ebp
pop ebx
add esp, 07Ch
ret
loc_6f9a31:
mov ecx, dword ptr [esi + 01Ch]
shr ecx, 4
test cl, 1
jne near ptr loc_6f9c99
test byte ptr [esi + 036h], 0F8h
je short loc_6f9a5e
fld dword ptr ds:[unk_859cdc]
mov dword ptr [esp + 024h], 03AC49BA6h
mov dword ptr [esp + 020h], 03C75C28Fh
jmp short loc_6f9a74
loc_6f9a5e:
fld dword ptr ds:[unk_859cd8]
mov dword ptr [esp + 024h], 03A6BEDFBh
mov dword ptr [esp + 020h], 03BA3D70Ah
loc_6f9a74:
fld dword ptr [esi + 074h]
lea eax, [esi + 074h]
fadd dword ptr [esi + 044h]
mov ecx, eax
fld dword ptr [eax + 4]
fadd dword ptr [esi + 048h]
fld dword ptr [eax + 8]
fadd dword ptr [esi + 04Ch]
fstp dword ptr [esp + 070h]
fxch st(1)
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 05Ch]
mov edi, dword ptr [esp + 05Ch]
mov dword ptr [ecx], edi
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 070h]
mov edi, dword ptr [esp + 060h]
fmul dword ptr ds:[unk_858b8c]
mov dword ptr [ecx + 4], edi
fstp dword ptr [esp + 064h]
mov edi, dword ptr [esp + 064h]
mov dword ptr [ecx + 8], edi
fld dword ptr [esi + 050h]
fadd dword ptr [esi + 080h]
lea ecx, [esi + 080h]
fld dword ptr [esi + 054h]
mov edi, ecx
fadd dword ptr [ecx + 4]
fld dword ptr [esi + 058h]
fadd dword ptr [ecx + 8]
fstp dword ptr [esp + 070h]
fxch st(1)
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 05Ch]
mov ebx, dword ptr [esp + 05Ch]
mov dword ptr [edi], ebx
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 070h]
mov ebx, dword ptr [esp + 060h]
fmul dword ptr ds:[unk_858b8c]
mov dword ptr [edi + 4], ebx
fstp dword ptr [esp + 064h]
mov ebx, dword ptr [esp + 064h]
mov dword ptr [edi + 8], ebx
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fld dword ptr [eax + 8]
fld dword ptr [eax + 4]
fld dword ptr [eax]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fld st(4)
fmul st(0), st(5)
fcompp
fstp st(0)
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 1
fstp st(0)
jne near ptr loc_6f9c92
fld dword ptr [esp + 024h]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fld dword ptr [ecx + 8]
fld dword ptr [ecx + 4]
fld dword ptr [ecx]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fld st(4)
fmul st(0), st(5)
fcompp
fstp st(0)
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 1
fstp st(0)
jne near ptr loc_6f9c92
fld dword ptr [esi + 0D4h]
fcomp dword ptr [esp + 020h]
fnstsw ax
test ah, 5
jp near ptr loc_6f9c92
fld dword ptr [esi + 0D8h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6f9bd1
mov eax, dword ptr [esi + 0DCh]
cmp eax, ebp
je short loc_6f9bd1
mov al, byte ptr [eax + 036h]
and al, 7
cmp al, 3
je near ptr loc_6f9c92
loc_6f9bd1:
mov bl, byte ptr [esi + 0B8h]
inc bl
mov al, bl
mov byte ptr [esi + 0B8h], bl
mov bl, 0Ah
db 03Ah,0C3h ; cmp al, bl
jbe near ptr loc_6f9c99
cmp edx, ebp
lea ecx, [edx + 030h]
jne near ptr loc_6f9c8a
lea ecx, [esi + 4]
lea eax, [esi + 4]
loc_6f9bfc:
mov ecx, dword ptr [ecx + 4]
mov edx, dword ptr [eax]
push ecx
push edx
call near ptr dummy_424100
add esp, 8
test al, al
jne near ptr loc_6f9c99
cmp byte ptr [esi + 0B8h], bl
jbe short loc_6f9c21
mov byte ptr [esi + 0B8h], bl
loc_6f9c21:
mov dword ptr [esp + 05Ch], 0
mov eax, dword ptr [esp + 05Ch]
mov dword ptr [esp + 060h], 0
mov ecx, dword ptr [esp + 060h]
mov dword ptr [esi + 044h], eax
mov dword ptr [esi + 048h], ecx
mov dword ptr [esp + 064h], 0
mov edx, dword ptr [esp + 064h]
mov dword ptr [esp + 05Ch], 0
mov eax, dword ptr [esp + 05Ch]
mov dword ptr [esp + 060h], 0
mov ecx, dword ptr [esp + 060h]
mov dword ptr [esi + 050h], eax
mov dword ptr [esi + 04Ch], edx
mov dword ptr [esi + 054h], ecx
mov dword ptr [esp + 064h], 0
mov edx, dword ptr [esp + 064h]
mov ecx, esi
mov dword ptr [esi + 058h], edx
call near ptr _ZN9CPhysical11SkipPhysicsEv
pop edi
pop esi
pop ebp
pop ebx
add esp, 07Ch
ret
loc_6f9c8a:
lea eax, [edx + 030h]
jmp near ptr loc_6f9bfc
loc_6f9c92:
mov byte ptr [esi + 0B8h], 0
loc_6f9c99:
mov ecx, esi
call near ptr _ZN9CPhysical14ProcessControlEv
mov edx, dword ptr [esi + 0A0h]
lea eax, [esp + 044h]
push eax
lea ecx, [esp + 06Ch]
push ecx
push edx
push esi
mov ecx, offset mod_Buoyancy
call near ptr _ZN9cBuoyancy15ProcessBuoyancyEP9CPhysicalfP7CVectorS3_
test al, al
je near ptr loc_6f9da7
mov eax, dword ptr [esi + 040h]
fld dword ptr ds:[unk_858c58]
or eax, 08000000h
mov dword ptr [esi + 040h], eax
fcomp dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fnstsw ax
test ah, 041h
jne short loc_6f9cec
mov dword ptr [esp + 024h], 03C23D70Ah
jmp short loc_6f9cf5
loc_6f9cec:
mov eax, dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
mov dword ptr [esp + 024h], eax
loc_6f9cf5:
fld dword ptr [esp + 024h]
fmul dword ptr [esi + 08Ch]
fmul dword ptr ds:[gravity]
fdivr dword ptr [esp + 04Ch]
fmul dword ptr ds:[g_blendDistInv_]
fsubr dword ptr ds:[fOne]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
fld st(0)
fmul dword ptr [esi + 044h]
mov edx, dword ptr [esp + 044h]
mov eax, dword ptr [esp + 048h]
sub esp, 0Ch
fstp dword ptr [esi + 044h]
mov ecx, esp
mov dword ptr [ecx], edx
fld st(0)
mov edx, dword ptr [esp + 058h]
fmul dword ptr [esi + 048h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov ecx, esi
fstp dword ptr [esi + 048h]
fld st(0)
fmul dword ptr [esi + 04Ch]
fstp dword ptr [esi + 04Ch]
fld st(0)
fmul dword ptr [esi + 050h]
fstp dword ptr [esi + 050h]
fld st(0)
fmul dword ptr [esi + 054h]
fstp dword ptr [esi + 054h]
fmul dword ptr [esi + 058h]
fstp dword ptr [esi + 058h]
call near ptr _ZN9CPhysical14ApplyMoveForceE7CVector
mov ecx, dword ptr [esp + 068h]
mov edx, dword ptr [esp + 06Ch]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 07Ch]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov eax, dword ptr [esp + 050h]
mov ecx, dword ptr [esp + 054h]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 064h]
mov dword ptr [edx + 4], ecx
mov ecx, esi
mov dword ptr [edx + 8], eax
call near ptr _ZN9CPhysical14ApplyTurnForceE7CVectorS0_
loc_6f9da7:
pop edi
pop esi
pop ebp
pop ebx
add esp, 07Ch
ret
db 090h
.text ends
end
