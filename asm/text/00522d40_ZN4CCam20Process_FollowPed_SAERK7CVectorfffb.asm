.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CCamera__GetFadingDirection:near
extern CPlaceable__getTopVector:near
extern CVector__Add:near
extern CVector__Magnitude:near
extern CVector__MagnitudeSqr:near
extern CVector__Scale:near
extern CVector__Scale_0:near
extern CVector__Sub:near
extern TheCamera:byte
extern _Pi:byte
extern _Z13FindPlayerPedi:near
extern _ZN10CGameLogic17IsCoopGameGoingOnEv:near
extern _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih:near
extern _ZN20CTaskComplexEnterCar22GetCameraStickModifierEP4CPedfRfS2_S2_S2_:near
extern _ZN4CPad15AimWeaponUpDownEP4CPed:near
extern _ZN4CPad16GetPedWalkUpDownEv:near
extern _ZN4CPad17ClearMouseHistoryEv:near
extern _ZN4CPad18AimWeaponLeftRightEP4CPed:near
extern _ZN4CPad19GetPedWalkLeftRightEv:near
extern _ZN4CPad23ForceCameraBehindPlayerEv:near
extern _ZN4CPad6GetPadEi:near
extern _ZN5CGame8currAreaE:byte
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CCamera18ResetDuckingSystemEP4CPed:near
extern _ZN7CCamera20m_bUseMouse3rdPersonE:byte
extern _ZN7CCamera20m_fMouseAccelHorzntlE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CIdleCam7ProcessEv:near
extern _ZNK12CTaskManager13GetActiveTaskEv:near
extern _ZNK16CPedIntelligence11GetTaskSwimEv:near
extern _ZNK16CPedIntelligence13GetTaskUseGunEv:near
extern _ZNK16CPedIntelligence14GetTaskJetPackEv:near
extern _ZNK4CPed8IsPlayerEv:near
extern __CIasin:near
extern __CIpow:near
extern _max_0:near
extern _minusPi:byte
extern _twoPi:byte
extern _vectorOpPlus:near
extern aFollowpedsa:byte
extern dotProduct:near
extern fMinusOne:byte
extern fOne:byte
extern fVehicleLODDistance:byte
extern fZero:byte
extern gIdleCam:byte
extern g_blendDistInv_:byte
extern g_ikChainMan:byte
extern inVec:byte
extern sub_509c50:near
extern sub_509ce0:near
extern sub_50a0a0:near
extern sub_50a120:near
extern sub_50cc50:near
extern sub_50cd30:near
extern sub_50cfa0:near
extern sub_516b20:near
extern sub_520190:near
extern sub_601180:near
extern sub_6011b0:near
extern sub_67a5d0:near
extern unk_858b1c:byte
extern unk_858c24:byte
extern unk_858c58:byte
extern unk_858c80:byte
extern unk_858cdc:byte
extern unk_858f08:byte
extern unk_858f44:byte
extern unk_858fa0:byte
extern unk_858fc4:byte
extern unk_858fe4:byte
extern unk_859b50:byte
extern unk_85a5c4:byte
extern unk_862f1c:byte
extern unk_862f34:byte
extern unk_862f38:byte
extern unk_862f3c:byte
extern unk_862f40:byte
extern unk_8631ac:byte
extern unk_8631b0:byte
extern unk_8a5b14:byte
extern unk_8a5b15:byte
extern unk_8a5b17:byte
extern unk_8cc384:byte
extern unk_8cc4a0:byte
extern unk_8cc548:byte
extern unk_8cc54c:byte
extern unk_8cc550:byte
extern unk_8cc554:byte
extern unk_8cc558:byte
extern unk_8cc55c:byte
extern unk_8cc560:byte
extern unk_8cc568:byte
extern unk_8cc56c:byte
extern unk_8cc570:byte
extern unk_8cc574:byte
extern unk_8cc57c:byte
extern unk_8cc580:byte
extern unk_8ccc3c:byte
extern unk_8ccc40:byte
extern unk_8ccc44:byte
extern unk_8cce68:byte
extern unk_8cce6c:byte
extern unk_8cce70:byte
extern unk_8cce74:byte
extern unk_8cce78:byte
extern unk_8cce7c:byte
extern unk_8cce80:byte
extern unk_8cce84:byte
extern unk_8cce88:byte
extern unk_8cce8c:byte
extern unk_8cce90:byte
extern unk_8cce94:byte
extern unk_8cce98:byte
extern unk_8cce9c:byte
extern unk_8ccea0:byte
extern unk_b6ec50:byte
extern unk_b6ec54:byte
extern unk_b6ec80:byte
extern unk_b6ec84:byte
extern unk_b6f042:byte
extern unk_b6f043:byte
extern unk_b6f050:byte
extern unk_b6f079:byte
extern unk_b6f080:byte
extern unk_b6f0d8:byte
extern unk_b6f0f0:byte
extern unk_b6f0f4:byte
extern unk_b6f0f8:byte
extern unk_b6f0fc:byte
extern unk_b6fcb4:byte
extern unk_b6fcdd:byte
extern unk_b6fd14:byte
extern unk_b6fe34:byte
extern unk_b73424:byte
extern unk_b73428:byte
extern unk_c3efab:byte
public _ZN4CCam20Process_FollowPed_SAERK7CVectorfffb
public loc_522d94
public loc_522dc9
public loc_522e0a
public loc_522e10
public loc_522e57
public loc_522e78
public loc_522e8e
public loc_522e96
public loc_522ea5
public loc_522ea9
public loc_522eee
public loc_522f12
public loc_522f4f
public loc_522f72
public loc_522f74
public loc_522f7e
public loc_522fa5
public loc_522fad
public loc_523007
public loc_523030
public loc_5230e4
public loc_5230f3
public loc_5230ff
public loc_523102
public loc_52315c
public loc_52315f
public loc_523185
public loc_5231c1
public loc_5231c4
public loc_5231e7
public loc_5231eb
public loc_5231ed
public loc_523226
public loc_523282
public loc_52328e
public loc_523292
public loc_5232a3
public loc_5233cc
public loc_5233f5
public loc_52340a
public loc_523416
public loc_523426
public loc_5234e4
public loc_5234ec
public loc_523535
public loc_523548
public loc_52354b
public loc_523574
public loc_52358b
public loc_52358f
public loc_5235a7
public loc_52360d
public loc_523614
public loc_52364d
public loc_5236d6
public loc_5236f9
public loc_52371e
public loc_52372f
public loc_523754
public loc_523758
public loc_52378f
public loc_5237aa
public loc_5237c7
public loc_5237cb
public loc_5237fc
public loc_523819
public loc_52381d
public loc_523838
public loc_52383e
public loc_523880
public loc_52389d
public loc_5238a7
public loc_523938
public loc_52398c
public loc_5239b5
public loc_5239b7
public loc_5239e8
public loc_523a0c
public loc_523a26
public loc_523a7a
public loc_523a91
public loc_523aa2
public loc_523aa6
public loc_523ac7
public loc_523af6
public loc_523b11
public loc_523b2c
public loc_523b55
public loc_523b6e
public loc_523b70
public loc_523bc2
public loc_523bdb
public loc_523bdd
public loc_523c3a
public loc_523ca6
public loc_523ccc
public loc_523d91
public loc_523d94
public loc_523dd9
public loc_523e5d
public loc_523ea0
public loc_523ee2
public loc_523efd
public loc_523f3e
public loc_523f85
public loc_523f91
public loc_523fd1
public loc_523fec
public loc_523fee
public loc_52400d
public loc_524087
public loc_524090
public loc_5240c2
public loc_5240e7
public loc_52410c
public loc_524131
public loc_524139
public loc_524147
public loc_52414d
public loc_52416c
public loc_524185
public loc_524187
public loc_5241a5
public loc_5241cc
public loc_5243f3
public loc_524406
public loc_52442b
public loc_5244ec
public loc_524593
public loc_5245a2
.text segment byte public use32 'CODE'
_ZN4CCam20Process_FollowPed_SAERK7CVectorfffb:
sub esp, 07Ch
push edi
mov edi, ecx
mov ecx, dword ptr [edi + 021Ch]
mov al, byte ptr [ecx + 036h]
and al, 7
cmp al, 3
jne near ptr loc_5245a2
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je near ptr loc_5245a2
push ebp
mov ebp, dword ptr [edi + 021Ch]
push 0
call near ptr _ZN4CPad6GetPadEi
mov dword ptr [esp + 028h], eax
mov eax, dword ptr [ebp + 0598h]
add esp, 4
cmp eax, 1
jne short loc_522d94
push 1
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov dword ptr [esp + 024h], eax
loc_522d94:
mov ecx, dword ptr [esp + 088h]
mov edx, dword ptr [ecx]
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
push ebx
mov dword ptr [esp + 05Ch], eax
mov eax, dword ptr ds:[_ZN5CGame8currAreaE]
push esi
xor esi, esi
test eax, eax
mov dword ptr [esp + 05Ch], edx
mov dword ptr [esp + 064h], ecx
mov dword ptr [esp + 054h], esi
je short loc_522dc9
mov esi, 1
mov dword ptr [esp + 054h], esi
loc_522dc9:
mov al, byte ptr [ebp + 046Ch]
mov ebx, esi
imul ebx, ebx, 03Ch
test al, 1
mov edx, dword ptr [ebx + unk_8cc54c]
mov dword ptr [esp + 048h], ebx
mov dword ptr [esp + 04Ch], edx
jne short loc_522e0a
mov ecx, dword ptr ds:[unk_b6f0f0]
cmp ecx, 3
jne short loc_522e10
mov ecx, dword ptr [ebp + 047Ch]
call near ptr sub_6011b0
test al, al
je short loc_522e0a
fld dword ptr [esp + 04Ch]
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 04Ch]
loc_522e0a:
mov ecx, dword ptr ds:[unk_b6f0f0]
loc_522e10:
fld dword ptr ds:[unk_b6f0fc]
mov eax, dword ptr [ebx + unk_8cc554]
fadd dword ptr [esp + 04Ch]
mov edx, dword ptr [ebx + unk_8cc558]
mov dword ptr [esp + 034h], eax
mov eax, dword ptr [ebx + unk_8cc57c]
fcom dword ptr ds:[unk_b6ec50]
mov dword ptr [esp + 04Ch], eax
mov dword ptr [esp + 03Ch], edx
fst dword ptr [esp + 01Ch]
mov edx, dword ptr [ebx + unk_8cc580]
mov dword ptr [esp + 050h], edx
fnstsw ax
test ah, 041h
jne short loc_522e57
fst dword ptr [esp + 034h]
loc_522e57:
cmp ecx, 1
fstp dword ptr ds:[unk_b6ec50]
mov eax, dword ptr [ebx + unk_8cc550]
mov dword ptr [esp + 028h], eax
jne short loc_522e78
fld dword ptr [esp + 028h]
fadd dword ptr [edi + 0E8h]
jmp short loc_522ea5
loc_522e78:
cmp ecx, 2
jne short loc_522e96
cmp esi, 1
fld dword ptr [esp + 028h]
jne short loc_522e8e
fadd dword ptr [edi + 0F0h]
jmp short loc_522ea5
loc_522e8e:
fadd dword ptr [edi + 0ECh]
jmp short loc_522ea5
loc_522e96:
cmp ecx, 3
jne short loc_522ea9
fld dword ptr [esp + 028h]
fadd dword ptr [edi + 0F4h]
loc_522ea5:
fstp dword ptr [esp + 028h]
loc_522ea9:
mov ecx, dword ptr [ebp + 047Ch]
mov dword ptr [esp + 044h], 0
mov dword ptr [esp + 038h], 0
call near ptr _ZNK16CPedIntelligence11GetTaskSwimEv
test eax, eax
mov ecx, dword ptr [ebp + 047Ch]
je short loc_522eee
mov dword ptr [esp + 038h], 03F800000h
call near ptr _ZNK16CPedIntelligence11GetTaskSwimEv
cmp word ptr [eax + 0Ah], 4
je short loc_522f12
mov ecx, dword ptr ds:[unk_862f34]
mov dword ptr [esp + 044h], ecx
jmp short loc_522f12
loc_522eee:
call near ptr _ZNK16CPedIntelligence14GetTaskJetPackEv
test eax, eax
je short loc_522f12
test byte ptr [ebp + 046Ch], 1
mov dword ptr [esp + 038h], 03F000000h
jne short loc_522f12
mov edx, dword ptr ds:[unk_862f3c]
mov dword ptr [esp + 044h], edx
loc_522f12:
mov al, byte ptr ds:[unk_b6f080]
test al, al
jne short loc_522f7e
mov al, byte ptr [edi + 0Ah]
test al, al
jne short loc_522f74
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_862f1c]
fst dword ptr [esp + 040h]
fadd dword ptr [edi + 0B4h]
fld dword ptr ds:[fVehicleLODDistance]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_522f4f
fstp dword ptr [edi + 0B4h]
jmp short loc_522f7e
loc_522f4f:
fstp st(0)
fld dword ptr [edi + 0B4h]
fsub dword ptr [esp + 040h]
fld dword ptr ds:[fVehicleLODDistance]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_522f72
fstp dword ptr [edi + 0B4h]
jmp short loc_522f7e
loc_522f72:
fstp st(0)
loc_522f74:
mov dword ptr [edi + 0B4h], 0428C0000h
loc_522f7e:
fld dword ptr [esp + 064h]
fadd dword ptr [ebx + unk_8cc548]
fstp dword ptr [esp + 064h]
fld dword ptr [esp + 01Ch]
fcomp dword ptr [esp + 03Ch]
fnstsw ax
test ah, 041h
jne short loc_522fa5
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [esp + 040h], eax
jmp short loc_522fad
loc_522fa5:
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [esp + 040h], ecx
loc_522fad:
mov al, byte ptr [edi + 0Ah]
test al, al
jne near ptr loc_5230e4
mov al, byte ptr ds:[unk_b6f042]
test al, al
jne near ptr loc_5230e4
mov al, byte ptr ds:[unk_b6f043]
test al, al
jne near ptr loc_5230e4
mov bl, byte ptr [esp + 0A0h]
test bl, bl
jne near ptr loc_5230f3
mov eax, dword ptr [ebp + 0568h]
test eax, eax
je near ptr loc_523426
mov dl, byte ptr [eax + 036h]
and dl, 7
cmp dl, 2
mov esi, 6
jne short loc_523007
cmp dword ptr [eax + 0594h], esi
je short loc_523030
loc_523007:
mov ecx, dword ptr [eax + 0FCh]
test ecx, ecx
je near ptr loc_523426
mov dl, byte ptr [ecx + 036h]
and dl, 7
cmp dl, 2
jne near ptr loc_523426
cmp dword ptr [ecx + 0594h], esi
jne near ptr loc_523426
loc_523030:
lea esi, [eax + 044h]
mov ecx, esi
call near ptr CVector__Magnitude
fst dword ptr [esp + 03Ch]
fsub dword ptr ds:[unk_8ccea0]
push ecx
fstp dword ptr [esp]
push 0
call near ptr _max_0
fstp dword ptr [esp + 028h]
mov eax, dword ptr [esp + 044h]
mov ecx, dword ptr ds:[unk_8ccea0]
push eax
push ecx
call near ptr _max_0
fdivr dword ptr [esp + 030h]
mov edx, dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
add esp, 010h
push edx
push esi
lea eax, [esp + 07Ch]
fstp dword ptr [esp + 044h]
mov esi, dword ptr [esp + 044h]
push esi
push eax
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea ecx, [esp + 070h]
push ecx
call near ptr CVector__Scale_0
add esp, 0Ch
push eax
lea ecx, [edi + 01D8h]
call near ptr _vectorOpPlus
mov edx, dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
mov eax, dword ptr [ebp + 0568h]
push edx
add eax, 044h
push eax
lea ecx, [esp + 07Ch]
push esi
push ecx
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea edx, [esp + 088h]
push edx
call near ptr CVector__Scale_0
add esp, 0Ch
push eax
lea ecx, [edi + 01E4h]
call near ptr _vectorOpPlus
jmp near ptr loc_523426
loc_5230e4:
mov bl, byte ptr [esp + 0A0h]
test bl, bl
je near ptr loc_523185
loc_5230f3:
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_5230ff
add eax, 030h
jmp short loc_523102
loc_5230ff:
lea eax, [ebp + 4]
loc_523102:
mov ecx, dword ptr [eax]
mov dword ptr ds:[unk_8ccc3c], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr ds:[unk_8ccc40], edx
mov eax, dword ptr [eax + 8]
mov dword ptr ds:[unk_8ccc44], eax
mov dword ptr [esp + 068h], 0
mov ecx, dword ptr [esp + 068h]
mov dword ptr [esp + 06Ch], 0
mov edx, dword ptr [esp + 06Ch]
mov dword ptr [esp + 070h], 0
mov eax, dword ptr [esp + 070h]
mov dword ptr ds:[inVec], ecx
mov dword ptr ds:[unk_b6ec80], edx
mov dword ptr ds:[unk_b6ec84], eax
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_52315c
add eax, 030h
jmp short loc_52315f
loc_52315c:
lea eax, [ebp + 4]
loc_52315f:
mov ecx, dword ptr [eax]
mov dword ptr [esp + 05Ch], ecx
mov edx, dword ptr [eax + 4]
mov ecx, dword ptr [esp + 048h]
mov dword ptr [esp + 060h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 064h], eax
fld dword ptr [esp + 064h]
fadd dword ptr [ecx + unk_8cc548]
fstp dword ptr [esp + 064h]
loc_523185:
push ebp
mov ecx, offset TheCamera
call near ptr _ZN7CCamera18ResetDuckingSystemEP4CPed
mov byte ptr [edi + 0Bh], 0
mov byte ptr ds:[unk_b6ec54], 0
mov byte ptr [edi + 3], 1
mov al, byte ptr ds:[unk_b6f050]
test al, al
jne short loc_5231eb
test bl, bl
jne short loc_5231eb
mov eax, dword ptr [ebp + 014h]
xor esi, esi
cmp eax, esi
je short loc_5231c1
fld dword ptr [eax + 010h]
fchs
fld dword ptr [eax + 014h]
fpatan
jmp short loc_5231c4
loc_5231c1:
fld dword ptr [ebp + 010h]
loc_5231c4:
fsub dword ptr ds:[unk_858fe4]
fst dword ptr [edi + 0BCh]
mov al, byte ptr ds:[unk_b6f043]
test al, al
je short loc_5231e7
fadd dword ptr ds:[_Pi]
fstp dword ptr [edi + 0BCh]
jmp short loc_5231ed
loc_5231e7:
fstp st(0)
jmp short loc_5231ed
loc_5231eb:
xor esi, esi
loc_5231ed:
fld dword ptr [esp + 01Ch]
mov dword ptr [edi + 0C0h], esi
mov dword ptr [edi + 0B0h], esi
mov dword ptr [edi + 0C4h], 0447A0000h
fcomp dword ptr ds:[unk_b6f0f4]
fnstsw ax
test ah, 044h
jp short loc_523226
mov edx, dword ptr ds:[unk_b6f0f8]
mov eax, edx
mov dword ptr ds:[unk_b6f0fc], edx
mov dword ptr [esp + 01Ch], eax
loc_523226:
mov al, byte ptr ds:[unk_b6f050]
test al, al
jne short loc_5232a3
test bl, bl
jne short loc_5232a3
mov dword ptr [edi + 0ACh], esi
test byte ptr [ebp + 046Ch], 1
je short loc_5232a3
mov ecx, dword ptr [ebp + 014h]
add ecx, 010h
push ecx
lea edx, [ebp + 0578h]
push edx
call near ptr dotProduct
fld dword ptr ds:[fMinusOne]
fcomp st(1)
add esp, 8
fnstsw ax
test ah, 041h
je short loc_523282
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_52328e
fstp st(0)
mov dword ptr [esp + 03Ch], 03F800000h
jmp short loc_523292
loc_523282:
fstp st(0)
mov dword ptr [esp + 03Ch], 0BF800000h
jmp short loc_523292
loc_52328e:
fstp dword ptr [esp + 03Ch]
loc_523292:
fld dword ptr [esp + 03Ch]
call near ptr __CIasin
fchs
fstp dword ptr [edi + 0ACh]
loc_5232a3:
fld dword ptr [edi + 0ACh]
lea eax, [edi + 0190h]
fcos
mov ecx, eax
fld dword ptr [edi + 0BCh]
fcos
fmul st(0), st(1)
fchs
fstp dword ptr [esp + 068h]
mov edx, dword ptr [esp + 068h]
fld dword ptr [edi + 0BCh]
mov dword ptr [ecx], edx
fsin
fmul st(0), st(1)
fchs
fstp dword ptr [esp + 06Ch]
mov edx, dword ptr [esp + 06Ch]
mov dword ptr [ecx + 4], edx
fstp st(0)
fld dword ptr [edi + 0ACh]
fsin
fstp dword ptr [esp + 070h]
mov edx, dword ptr [esp + 070h]
fld dword ptr [esp + 040h]
mov dword ptr [ecx + 8], edx
fmul dword ptr [eax]
fld dword ptr [esp + 040h]
lea ecx, [edi + 01D8h]
fmul dword ptr [eax + 4]
fld dword ptr [esp + 040h]
fmul dword ptr [eax + 8]
fstp dword ptr [esp + 07Ch]
fld dword ptr [esp + 05Ch]
fsub st(0), st(2)
fstp dword ptr [esp + 068h]
mov edx, dword ptr [esp + 068h]
fld dword ptr [esp + 060h]
mov dword ptr [ecx], edx
fsub st(0), st(1)
fstp dword ptr [esp + 06Ch]
mov edx, dword ptr [esp + 06Ch]
fstp st(0)
mov dword ptr [ecx + 4], edx
fstp st(0)
fld dword ptr [esp + 064h]
fsub dword ptr [esp + 07Ch]
fstp dword ptr [esp + 070h]
mov edx, dword ptr [esp + 070h]
fld dword ptr [esp + 01Ch]
mov dword ptr [ecx + 8], edx
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [edi + 0208h], ecx
fmul dword ptr [eax]
fld dword ptr [esp + 01Ch]
fmul dword ptr [eax + 4]
fld dword ptr [esp + 01Ch]
fmul dword ptr [eax + 8]
fstp dword ptr [esp + 07Ch]
fld dword ptr [esp + 05Ch]
fsub st(0), st(2)
fstp dword ptr [esp + 068h]
fld dword ptr [esp + 060h]
fsub st(0), st(1)
fstp dword ptr [esp + 06Ch]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 064h]
fsub dword ptr [esp + 07Ch]
mov eax, dword ptr [esp + 068h]
mov ecx, dword ptr [esp + 06Ch]
lea edx, [edi + 01E4h]
mov dword ptr [edx], eax
fstp dword ptr [esp + 070h]
mov eax, dword ptr [esp + 070h]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
mov dword ptr [edi + 0218h], esi
mov al, byte ptr ds:[unk_b6f050]
test al, al
jne short loc_5233cc
test bl, bl
jne short loc_5233cc
fld dword ptr [esp + 028h]
fchs
fstp dword ptr [edi + 0ACh]
loc_5233cc:
mov ecx, dword ptr [ebp + 047Ch]
call near ptr _ZNK16CPedIntelligence11GetTaskSwimEv
test eax, eax
je short loc_5233f5
mov ecx, dword ptr [ebp + 047Ch]
call near ptr _ZNK16CPedIntelligence11GetTaskSwimEv
cmp word ptr [eax + 0Ah], 4
je short loc_5233f5
fld dword ptr ds:[unk_862f38]
jmp short loc_52340a
loc_5233f5:
mov ecx, dword ptr [ebp + 047Ch]
call near ptr _ZNK16CPedIntelligence14GetTaskJetPackEv
test eax, eax
je short loc_523416
fld dword ptr ds:[unk_862f40]
loc_52340a:
fadd dword ptr [edi + 0ACh]
fstp dword ptr [edi + 0ACh]
loc_523416:
push esi
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad17ClearMouseHistoryEv
loc_523426:
fld dword ptr [esp + 05Ch]
lea esi, [edi + 0190h]
fsub dword ptr [edi + 01D8h]
mov ecx, esi
fstp dword ptr [esp + 068h]
mov edx, dword ptr [esp + 068h]
fld dword ptr [esp + 060h]
fsub dword ptr [edi + 01DCh]
fstp dword ptr [esp + 06Ch]
fld dword ptr [esp + 064h]
mov eax, dword ptr [esp + 06Ch]
fsub dword ptr [edi + 01E0h]
mov dword ptr [ecx], edx
mov dword ptr [ecx + 4], eax
fstp dword ptr [esp + 070h]
mov edx, dword ptr [esp + 070h]
mov dword ptr [ecx + 8], edx
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 05Ch]
fsub dword ptr [edi + 01E4h]
mov ebx, dword ptr [esp + 048h]
fld dword ptr [esp + 060h]
fsub dword ptr [edi + 01E8h]
fld dword ptr [esp + 064h]
fsub dword ptr [edi + 01ECh]
fld st(2)
fmulp st(3), st(0)
fld st(0)
fmul st(0), st(1)
faddp st(3), st(0)
fld st(1)
fmul st(0), st(2)
faddp st(3), st(0)
fxch st(2)
fsqrt
fstp st(2)
fstp st(0)
fst dword ptr [esp + 03Ch]
fcomp dword ptr [esp + 01Ch]
fnstsw ax
test ah, 5
jp short loc_5234ec
fld dword ptr [esp + 01Ch]
fcomp dword ptr [ebx + unk_8cc554]
fnstsw ax
test ah, 041h
jne short loc_5234ec
fld dword ptr [esp + 034h]
fcomp dword ptr [esp + 03Ch]
fnstsw ax
test ah, 041h
jne short loc_5234e4
mov eax, dword ptr [esp + 034h]
mov dword ptr [esp + 01Ch], eax
jmp short loc_5234ec
loc_5234e4:
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [esp + 01Ch], ecx
loc_5234ec:
fld dword ptr [esi]
mov dword ptr [esp + 03Ch], 0
fchs
mov dword ptr [esp + 014h], 0
fld dword ptr [edi + 0194h]
fpatan
mov dword ptr [esp + 010h], 0
fsub dword ptr ds:[unk_858fe4]
fst dword ptr [esp + 020h]
fcomp dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jp short loc_523535
fld dword ptr [esp + 020h]
fadd dword ptr ds:[_twoPi]
fstp dword ptr [esp + 020h]
loc_523535:
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_523548
fld dword ptr [eax + 010h]
fchs
fld dword ptr [eax + 014h]
fpatan
jmp short loc_52354b
loc_523548:
fld dword ptr [ebp + 010h]
loc_52354b:
fsub dword ptr ds:[unk_858fe4]
fst dword ptr [esp + 034h]
fsub dword ptr [esp + 020h]
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
jne short loc_523574
fstp st(0)
fld dword ptr [esp + 034h]
fsub dword ptr ds:[_twoPi]
jmp short loc_52358b
loc_523574:
fcomp dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jp short loc_52358f
fld dword ptr [esp + 034h]
fadd dword ptr ds:[_twoPi]
loc_52358b:
fstp dword ptr [esp + 034h]
loc_52358f:
mov esi, dword ptr [esp + 02Ch]
mov ecx, esi
call near ptr _ZN4CPad23ForceCameraBehindPlayerEv
test al, al
je short loc_5235a7
mov byte ptr ds:[unk_b6ec54], 1
jmp short loc_523614
loc_5235a7:
mov al, byte ptr ds:[unk_b6ec54]
test al, al
je short loc_523614
fld dword ptr [ebp + 04Ch]
fld dword ptr [ebp + 048h]
fld dword ptr [ebp + 044h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fcomp dword ptr ds:[unk_858cdc]
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 041h
fstp st(0)
je short loc_52360d
fld dword ptr [esp + 034h]
fsub dword ptr [esp + 020h]
fabs
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 5
jnp short loc_52360d
push ebp
mov ecx, esi
call near ptr _ZN4CPad18AimWeaponLeftRightEP4CPed
test ax, ax
jne short loc_52360d
push ebp
mov ecx, esi
call near ptr _ZN4CPad15AimWeaponUpDownEP4CPed
test ax, ax
je short loc_523614
loc_52360d:
mov byte ptr ds:[unk_b6ec54], 0
loc_523614:
fld dword ptr [esp + 034h]
fsub dword ptr [esp + 020h]
fst dword ptr [esp + 018h]
fabs
fcomp dword ptr ds:[unk_8cce9c]
fnstsw ax
test ah, 5
jnp short loc_52364d
mov al, byte ptr ds:[unk_b6ec54]
test al, al
jne short loc_52364d
fld dword ptr [esp + 038h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_5237c7
loc_52364d:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
mov al, byte ptr ds:[unk_b6ec54]
test al, al
fmul dword ptr [ebx + unk_8cc570]
fstp dword ptr [esp + 014h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr [ebx + unk_8cc574]
fstp dword ptr [esp + 010h]
jne near ptr loc_52372f
fld dword ptr [esp + 038h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp near ptr loc_52372f
mov eax, dword ptr [ebp + 0568h]
test eax, eax
je short loc_5236f9
lea esi, [eax + 044h]
push esi
lea ebx, [ebp + 044h]
lea edx, [esp + 084h]
push ebx
push edx
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
fmul dword ptr [esp + 014h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_5236d6
mov dword ptr [esp + 014h], 03F800000h
jmp near ptr loc_52378f
loc_5236d6:
push esi
lea eax, [esp + 078h]
push ebx
push eax
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
jmp near ptr loc_52378f
loc_5236f9:
lea esi, [ebp + 044h]
mov ecx, esi
call near ptr CVector__Magnitude
fmul dword ptr [esp + 014h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_52371e
mov dword ptr [esp + 014h], 03F800000h
jmp short loc_52378f
loc_52371e:
mov ecx, esi
call near ptr CVector__Magnitude
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
jmp short loc_52378f
loc_52372f:
fld dword ptr [esp + 014h]
fmul dword ptr ds:[unk_8cce98]
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_523754
fstp st(0)
mov dword ptr [esp + 014h], 03F800000h
jmp short loc_523758
loc_523754:
fstp dword ptr [esp + 014h]
loc_523758:
fld dword ptr ds:[unk_8cce94]
fmul dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 038h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp short loc_52378f
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 038h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 038h]
fstp dword ptr [esp + 010h]
loc_52378f:
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 014h]
fcom dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne short loc_5237aa
fstp st(0)
fld dword ptr [esp + 010h]
jmp short loc_5237cb
loc_5237aa:
fld dword ptr [esp + 010h]
fchs
fstp dword ptr [esp + 038h]
fcom dword ptr [esp + 038h]
fnstsw ax
test ah, 5
jp short loc_5237cb
fstp st(0)
fld dword ptr [esp + 038h]
jmp short loc_5237cb
loc_5237c7:
fld dword ptr [esp + 03Ch]
loc_5237cb:
fld dword ptr [esp + 020h]
lea ebx, [edi + 0BCh]
fadd st(0), st(1)
fstp dword ptr [esp + 020h]
fstp st(0)
fld dword ptr [ebx]
fadd dword ptr ds:[_Pi]
fcomp dword ptr [esp + 020h]
fnstsw ax
test ah, 5
jp short loc_5237fc
fld dword ptr [esp + 020h]
fsub dword ptr ds:[_twoPi]
jmp short loc_523819
loc_5237fc:
fld dword ptr [ebx]
fsub dword ptr ds:[_Pi]
fcomp dword ptr [esp + 020h]
fnstsw ax
test ah, 041h
jne short loc_52381d
fld dword ptr [esp + 020h]
fadd dword ptr ds:[_twoPi]
loc_523819:
fstp dword ptr [esp + 020h]
loc_52381d:
fld dword ptr ds:[fOne]
fcomp dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fnstsw ax
test ah, 041h
jne short loc_523838
fld dword ptr ds:[fOne]
jmp short loc_52383e
loc_523838:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
loc_52383e:
fld dword ptr [esp + 020h]
fsub dword ptr [ebx]
fdiv st(0), st(1)
fstp dword ptr [esp + 058h]
fstp st(0)
fld dword ptr ds:[fOne]
fcomp dword ptr [edi + 0198h]
fnstsw ax
test ah, 5
jnp short loc_523880
fld dword ptr [edi + 0198h]
fld dword ptr ds:[fMinusOne]
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_523880
mov dword ptr [esp + 03Ch], 0BF800000h
jmp short loc_5238a7
loc_523880:
fld dword ptr ds:[fOne]
fcomp dword ptr [edi + 0198h]
fnstsw ax
test ah, 5
jp short loc_52389d
mov dword ptr [esp + 03Ch], 03F800000h
jmp short loc_5238a7
loc_52389d:
mov ecx, dword ptr [edi + 0198h]
mov dword ptr [esp + 03Ch], ecx
loc_5238a7:
fld dword ptr [esp + 03Ch]
call near ptr __CIasin
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 034h]
fsub dword ptr [esp + 020h]
fabs
fst dword ptr [esp + 03Ch]
fcomp dword ptr ds:[unk_8cce90]
fnstsw ax
test ah, 041h
jne near ptr loc_5239b7
fld dword ptr [ebp + 04Ch]
fld dword ptr [ebp + 048h]
fld dword ptr [ebp + 044h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fcomp dword ptr ds:[unk_858f44]
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 041h
fstp st(0)
jne near ptr loc_5239b7
fld dword ptr [esp + 03Ch]
fsub dword ptr ds:[unk_8cce90]
fmul dword ptr ds:[unk_858f08]
fld dword ptr ds:[_Pi]
fsub dword ptr ds:[unk_8cce90]
fdivp st(1), st(0)
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_523938
fstp st(0)
fld dword ptr ds:[fOne]
loc_523938:
fld dword ptr ds:[unk_858fe4]
fsub dword ptr ds:[unk_8cce8c]
fmul st(0), st(1)
fsubr dword ptr ds:[unk_858fe4]
fstp dword ptr [esp + 03Ch]
fstp st(0)
fld dword ptr ds:[unk_8cce88]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
fld dword ptr [esp + 018h]
fcomp dword ptr [esp + 03Ch]
fnstsw ax
test ah, 041h
jne short loc_52398c
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fmul dword ptr [esp + 03Ch]
fxch st(1)
fmul dword ptr [esp + 018h]
faddp st(1), st(0)
fstp dword ptr [esp + 018h]
jmp short loc_5239b7
loc_52398c:
fld dword ptr [esp + 03Ch]
fchs
fcomp dword ptr [esp + 018h]
fnstsw ax
test ah, 041h
jne short loc_5239b5
fld dword ptr [esp + 018h]
fmul st(0), st(1)
fld dword ptr ds:[fOne]
fsub st(0), st(2)
fmul dword ptr [esp + 03Ch]
fsubp st(1), st(0)
fstp dword ptr [esp + 018h]
loc_5239b5:
fstp st(0)
loc_5239b7:
fld dword ptr ds:[fZero]
fld dword ptr [esp + 044h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_5239e8
mov al, byte ptr ds:[unk_b6ec54]
test al, al
je near ptr loc_523b2c
test byte ptr [ebp + 046Ch], 1
je near ptr loc_523b2c
loc_5239e8:
mov ecx, dword ptr [ebp + 047Ch]
fstp st(0)
mov dword ptr [esp + 03Ch], 0
call near ptr _ZNK16CPedIntelligence14GetTaskJetPackEv
test eax, eax
je short loc_523a0c
fld dword ptr ds:[unk_862f40]
jmp near ptr loc_523aa6
loc_523a0c:
mov ecx, dword ptr [ebp + 047Ch]
call near ptr _ZNK16CPedIntelligence11GetTaskSwimEv
test eax, eax
je short loc_523a26
fld dword ptr ds:[unk_862f38]
jmp near ptr loc_523aa6
loc_523a26:
test byte ptr [ebp + 046Ch], 1
je short loc_523aa2
mov edx, dword ptr [ebp + 014h]
add edx, 010h
push edx
lea eax, [ebp + 0578h]
push eax
call near ptr dotProduct
fld dword ptr ds:[fMinusOne]
fcomp st(1)
add esp, 8
fnstsw ax
test ah, 041h
je short loc_523a7a
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_523a91
fstp st(0)
mov dword ptr [esp + 03Ch], 03F800000h
fld dword ptr [esp + 03Ch]
call near ptr __CIasin
fchs
jmp short loc_523aa6
loc_523a7a:
fstp st(0)
mov dword ptr [esp + 03Ch], 0BF800000h
fld dword ptr [esp + 03Ch]
call near ptr __CIasin
fchs
jmp short loc_523aa6
loc_523a91:
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 03Ch]
call near ptr __CIasin
fchs
jmp short loc_523aa6
loc_523aa2:
fld dword ptr [esp + 03Ch]
loc_523aa6:
fld dword ptr ds:[unk_8cce84]
fmul dword ptr [esp + 014h]
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_523ac7
fstp st(0)
fld dword ptr ds:[fOne]
loc_523ac7:
fld dword ptr ds:[unk_8cce80]
fmul dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 044h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp short loc_523af6
fmul dword ptr [esp + 044h]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 044h]
fstp dword ptr [esp + 010h]
loc_523af6:
fxch st(1)
fsub dword ptr [esp + 018h]
fmulp st(1), st(0)
fcom dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne short loc_523b11
fstp st(0)
fld dword ptr [esp + 010h]
jmp short loc_523b2c
loc_523b11:
fld dword ptr [esp + 010h]
fchs
fstp dword ptr [esp + 038h]
fcom dword ptr [esp + 038h]
fnstsw ax
test ah, 5
jp short loc_523b2c
fstp st(0)
fld dword ptr [esp + 038h]
loc_523b2c:
fld dword ptr [esp + 018h]
fadd st(0), st(1)
fsub dword ptr [esp + 028h]
fstp dword ptr [esp + 018h]
fstp st(0)
fld dword ptr [esp + 018h]
fcomp dword ptr [esp + 04Ch]
fnstsw ax
test ah, 041h
jne short loc_523b55
mov ecx, dword ptr [esp + 04Ch]
mov dword ptr [esp + 018h], ecx
jmp short loc_523b70
loc_523b55:
fld dword ptr [esp + 050h]
fchs
fld dword ptr [esp + 018h]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_523b6e
fstp dword ptr [esp + 018h]
jmp short loc_523b70
loc_523b6e:
fstp st(0)
loc_523b70:
mov eax, dword ptr [esp + 048h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr [eax + unk_8cc560]
lea esi, [edi + 0ACh]
fstp dword ptr [esp + 010h]
fld dword ptr [eax + unk_8cc55c]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
fsubr dword ptr ds:[fOne]
fld dword ptr [esp + 018h]
fsub dword ptr [esi]
fmulp st(1), st(0)
fst dword ptr [esp + 03Ch]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne short loc_523bc2
mov edx, dword ptr [esp + 010h]
mov dword ptr [esp + 03Ch], edx
jmp short loc_523bdd
loc_523bc2:
fld dword ptr [esp + 010h]
fchs
fld dword ptr [esp + 03Ch]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_523bdb
fstp dword ptr [esp + 03Ch]
jmp short loc_523bdd
loc_523bdb:
fstp st(0)
loc_523bdd:
mov ecx, dword ptr [esp + 02Ch]
push ebp
call near ptr _ZN4CPad18AimWeaponLeftRightEP4CPed
mov ecx, dword ptr [esp + 02Ch]
movsx eax, ax
neg eax
mov dword ptr [esp + 044h], eax
push ebp
fild dword ptr [esp + 048h]
fstp dword ptr [esp + 034h]
call near ptr _ZN4CPad15AimWeaponUpDownEP4CPed
movsx ecx, ax
mov dword ptr [esp + 044h], ecx
fild dword ptr [esp + 044h]
fstp dword ptr [esp + 024h]
mov ecx, dword ptr [ebp + 047Ch]
call near ptr _ZNK16CPedIntelligence13GetTaskUseGunEv
test eax, eax
je near ptr loc_523ca6
mov ecx, dword ptr [ebp + 047Ch]
call near ptr _ZNK16CPedIntelligence13GetTaskUseGunEv
mov al, byte ptr [eax + 010h]
cmp al, 2
je short loc_523c3a
cmp al, 3
jne short loc_523ca6
loc_523c3a:
mov ecx, dword ptr [ebp + 047Ch]
call near ptr _ZNK16CPedIntelligence13GetTaskUseGunEv
mov ecx, dword ptr [eax + 030h]
test ecx, ecx
je short loc_523ca6
mov ecx, dword ptr [ebp + 047Ch]
call near ptr _ZNK16CPedIntelligence13GetTaskUseGunEv
mov edx, dword ptr [eax + 030h]
mov eax, dword ptr [edx + 018h]
shr eax, 1
test al, 1
jne short loc_523ca6
mov ecx, dword ptr [esp + 02Ch]
call near ptr _ZN4CPad19GetPedWalkLeftRightEv
movsx ecx, ax
mov dword ptr [esp + 044h], ecx
fild dword ptr [esp + 044h]
fabs
fld dword ptr [esp + 030h]
fabs
fxch st(1)
fxch st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_523ca6
mov ecx, dword ptr [esp + 02Ch]
call near ptr _ZN4CPad19GetPedWalkLeftRightEv
movsx edx, ax
neg edx
mov dword ptr [esp + 044h], edx
fild dword ptr [esp + 044h]
fstp dword ptr [esp + 030h]
loc_523ca6:
fld dword ptr [esp + 024h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_523ccc
fld dword ptr [esp + 030h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_523dd9
loc_523ccc:
mov ecx, dword ptr [esp + 02Ch]
call near ptr _ZN4CPad19GetPedWalkLeftRightEv
test ax, ax
jne near ptr loc_523dd9
mov ecx, dword ptr [esp + 02Ch]
call near ptr _ZN4CPad16GetPedWalkUpDownEv
test ax, ax
jne near ptr loc_523dd9
push 0
call near ptr _Z13FindPlayerPedi
mov dword ptr [esp + 048h], eax
mov eax, dword ptr [eax + 014h]
add eax, 010h
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 078h], ecx
add esp, 4
lea ecx, [esp + 068h]
push ecx
mov ecx, offset TheCamera
mov dword ptr [esp + 07Ch], edx
mov dword ptr [esp + 080h], eax
call near ptr CPlaceable__getTopVector
fld dword ptr [esp + 068h]
fmul dword ptr [esp + 074h]
fld dword ptr [esp + 070h]
fmul dword ptr [esp + 07Ch]
faddp st(1), st(0)
fld dword ptr [esp + 06Ch]
fmul dword ptr [esp + 078h]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_858c24]
fnstsw ax
test ah, 041h
jne near ptr loc_523dd9
fld dword ptr [esp + 068h]
mov ecx, dword ptr [esp + 044h]
fmul dword ptr ds:[unk_858c80]
mov eax, dword ptr [ecx + 014h]
test eax, eax
fstp dword ptr [esp + 074h]
fld dword ptr [esp + 06Ch]
fmul dword ptr ds:[unk_858c80]
fstp dword ptr [esp + 078h]
fld dword ptr [esp + 070h]
fmul dword ptr ds:[unk_858c80]
fstp dword ptr [esp + 07Ch]
je short loc_523d91
add eax, 030h
jmp short loc_523d94
loc_523d91:
lea eax, [ecx + 4]
loc_523d94:
lea edx, [esp + 074h]
push edx
push eax
lea eax, [esp + 070h]
push eax
call near ptr CVector__Add
mov edx, dword ptr [esp + 050h]
add esp, 0Ch
push 0
push 3
push 01F4h
push 03E800000h
push 0
lea ecx, [esp + 07Ch]
push ecx
push -1
push 05DCh
push 0
push edx
push offset aFollowpedsa
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
loc_523dd9:
fld dword ptr [edi + 0B4h]
fmul dword ptr ds:[unk_85a5c4]
fld dword ptr [esp + 030h]
fabs
fld st(1)
fmul dword ptr ds:[unk_859b50]
fmulp st(1), st(0)
fmul dword ptr ds:[unk_8cc4a0]
fmul dword ptr ds:[unk_8cc4a0]
fmul dword ptr [esp + 030h]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 024h]
fabs
fxch st(1)
fmul dword ptr ds:[unk_8631ac]
fmulp st(1), st(0)
fmul dword ptr ds:[unk_8cc4a0]
fmul dword ptr ds:[unk_8cc4a0]
fmul dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
mov ecx, dword ptr [ebp + 047Ch]
call near ptr sub_601180
test eax, eax
je short loc_523e5d
mov ecx, dword ptr [ebp + 047Ch]
lea eax, [esp + 030h]
push eax
lea edx, [esp + 028h]
push edx
push ebx
push esi
push ebp
call near ptr sub_601180
mov ecx, eax
call near ptr sub_67a5d0
jmp short loc_523ea0
loc_523e5d:
mov eax, dword ptr [ebp + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager13GetActiveTaskEv
mov edx, dword ptr [eax]
mov ecx, eax
call dword ptr [edx + 010h]
cmp eax, 02BDh
jne short loc_523ea0
mov eax, dword ptr [ebp + 047Ch]
lea ecx, [esp + 030h]
push ecx
mov ecx, dword ptr [esp + 020h]
lea edx, [esp + 028h]
push edx
push ebx
push esi
push ecx
push ebp
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager13GetActiveTaskEv
mov ecx, eax
call near ptr _ZN20CTaskComplexEnterCar22GetCameraStickModifierEP4CPedfRfS2_S2_S2_
loc_523ea0:
mov edx, dword ptr [esp + 048h]
fld dword ptr [edx + unk_8cc568]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
mov eax, dword ptr [esp + 048h]
mov ecx, dword ptr [eax + unk_8cc56c]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 030h]
mov dword ptr [esp + 010h], ecx
fadd dword ptr [esp + 058h]
fcom dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne short loc_523ee2
fstp st(0)
fld dword ptr [esp + 010h]
jmp short loc_523efd
loc_523ee2:
fld dword ptr [esp + 010h]
fchs
fstp dword ptr [esp + 038h]
fcom dword ptr [esp + 038h]
fnstsw ax
test ah, 5
jp short loc_523efd
fstp st(0)
fld dword ptr [esp + 038h]
loc_523efd:
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 014h]
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 014h]
fmul dword ptr [edi + 0C0h]
fld dword ptr [esp + 048h]
fmul st(0), st(2)
faddp st(1), st(0)
fstp st(1)
fst dword ptr [edi + 0C0h]
fabs
fcomp dword ptr ds:[unk_8cce7c]
fnstsw ax
test ah, 5
jp short loc_523f3e
mov dword ptr [edi + 0C0h], 0
loc_523f3e:
mov al, byte ptr ds:[_ZN7CCamera20m_bUseMouse3rdPersonE]
test al, al
je short loc_523f85
mov edx, dword ptr [esp + 02Ch]
cmp word ptr [edx + 010Eh], 0
jne short loc_523f85
fld dword ptr ds:[unk_b73424]
fmul dword ptr ds:[unk_8631b0]
fld dword ptr [edi + 0B4h]
fmul dword ptr ds:[unk_85a5c4]
fmulp st(1), st(0)
fmul dword ptr ds:[_ZN7CCamera20m_fMouseAccelHorzntlE]
mov dword ptr [edi + 0C0h], 0
fst dword ptr [esp + 030h]
jmp short loc_523f91
loc_523f85:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr [edi + 0C0h]
loc_523f91:
fadd dword ptr [ebx]
mov ecx, edi
fstp dword ptr [ebx]
call near ptr sub_509c50
fld dword ptr [esp + 048h]
fmul dword ptr [edi + 0B0h]
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 014h]
faddp st(1), st(0)
fst dword ptr [esp + 058h]
fst dword ptr [edi + 0B0h]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne short loc_523fd1
mov eax, dword ptr [esp + 010h]
mov dword ptr [edi + 0B0h], eax
jmp short loc_523fee
loc_523fd1:
fld dword ptr [esp + 010h]
fchs
fld dword ptr [esp + 058h]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_523fec
fstp dword ptr [edi + 0B0h]
jmp short loc_523fee
loc_523fec:
fstp st(0)
loc_523fee:
fld dword ptr [edi + 0B0h]
fabs
fcomp dword ptr ds:[unk_8cce78]
fnstsw ax
test ah, 5
jp short loc_52400d
mov dword ptr [edi + 0B0h], 0
loc_52400d:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
mov al, byte ptr ds:[_ZN7CCamera20m_bUseMouse3rdPersonE]
test al, al
fmul dword ptr [edi + 0B0h]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
je near ptr loc_524147
mov ecx, dword ptr [esp + 02Ch]
cmp word ptr [ecx + 010Eh], 0
jne near ptr loc_524147
fld dword ptr ds:[unk_b73428]
mov al, byte ptr ds:[unk_b6f079]
test al, al
fmul dword ptr ds:[unk_858fa0]
fld dword ptr [edi + 0B4h]
mov dl, byte ptr ds:[unk_c3efab]
fmul dword ptr ds:[unk_85a5c4]
fmulp st(1), st(0)
fmul dword ptr ds:[_ZN7CCamera20m_fMouseAccelHorzntlE]
fstp dword ptr [esp + 024h]
je short loc_524087
mov ecx, offset TheCamera
call near ptr CCamera__GetFadingDirection
cmp eax, 1
jne short loc_524087
cmp dl, 02Dh
ja short loc_524090
loc_524087:
cmp dl, 0C8h
jbe near ptr loc_524139
loc_524090:
fld dword ptr [esp + 028h]
fchs
fst dword ptr [esp + 048h]
fsub dword ptr ds:[g_blendDistInv_]
fcomp dword ptr [esi]
fnstsw ax
test ah, 041h
jne short loc_5240c2
xor ecx, ecx
mov dword ptr [esp + 024h], 03D4CCCCDh
fld dword ptr [esp + 024h]
mov dword ptr [edi + 0B0h], ecx
jmp near ptr loc_52414d
loc_5240c2:
fld dword ptr [esi]
fcomp dword ptr [esp + 048h]
fld dword ptr [esp + 048h]
fnstsw ax
test ah, 5
jp short loc_5240e7
fsub dword ptr [esi]
xor ecx, ecx
mov dword ptr [edi + 0B0h], ecx
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 024h]
jmp short loc_52414d
loc_5240e7:
fadd dword ptr ds:[g_blendDistInv_]
fcomp dword ptr [esi]
fnstsw ax
test ah, 5
jp short loc_52410c
xor ecx, ecx
mov dword ptr [esp + 024h], 0BD4CCCCDh
fld dword ptr [esp + 024h]
mov dword ptr [edi + 0B0h], ecx
jmp short loc_52414d
loc_52410c:
fld dword ptr [esi]
fcomp dword ptr [esp + 048h]
fnstsw ax
test ah, 041h
jne short loc_524131
fld dword ptr [esp + 048h]
xor ecx, ecx
fsub dword ptr [esi]
mov dword ptr [edi + 0B0h], ecx
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 024h]
jmp short loc_52414d
loc_524131:
mov dword ptr [esp + 024h], 0
loc_524139:
fld dword ptr [esp + 024h]
xor ecx, ecx
mov dword ptr [edi + 0B0h], ecx
jmp short loc_52414d
loc_524147:
fld dword ptr [esp + 03Ch]
xor ecx, ecx
loc_52414d:
fadd dword ptr [esi]
fstp dword ptr [esi]
fld dword ptr [esi]
fcomp dword ptr [esp + 04Ch]
fnstsw ax
test ah, 041h
jne short loc_52416c
mov edx, dword ptr [esp + 04Ch]
mov dword ptr [esi], edx
mov dword ptr [edi + 0B0h], ecx
jmp short loc_524187
loc_52416c:
fld dword ptr [esp + 050h]
fchs
fcom dword ptr [esi]
fnstsw ax
test ah, 041h
jne short loc_524185
fstp dword ptr [esi]
mov dword ptr [edi + 0B0h], ecx
jmp short loc_524187
loc_524185:
fstp st(0)
loc_524187:
fld dword ptr ds:[unk_8cce74]
fsub dword ptr [esi]
fabs
fcomp dword ptr ds:[unk_8cce70]
fnstsw ax
test ah, 5
jp short loc_5241a5
mov eax, dword ptr ds:[unk_8cce74]
mov dword ptr [esi], eax
loc_5241a5:
fld dword ptr ds:[unk_8cce6c]
mov ecx, dword ptr [esi]
fsub dword ptr [ebx]
mov dword ptr ds:[unk_8cce74], ecx
fabs
fcomp dword ptr ds:[unk_8cce68]
fnstsw ax
test ah, 5
jp short loc_5241cc
mov edx, dword ptr ds:[unk_8cce6c]
mov dword ptr [ebx], edx
loc_5241cc:
fld dword ptr [esi]
mov eax, dword ptr [ebx]
fcos
mov dword ptr ds:[unk_8cce6c], eax
lea eax, [edi + 0190h]
fld dword ptr [ebx]
fcos
fmul st(0), st(1)
fchs
fstp dword ptr [esp + 074h]
mov ecx, dword ptr [esp + 074h]
fld dword ptr [ebx]
mov dword ptr [eax], ecx
fsin
fmul st(0), st(1)
fchs
fstp dword ptr [esp + 078h]
mov edx, dword ptr [esp + 078h]
mov dword ptr [eax + 4], edx
fstp st(0)
fld dword ptr [esi]
fsin
fstp dword ptr [esp + 07Ch]
mov ecx, dword ptr [esp + 07Ch]
mov dword ptr [eax + 8], ecx
mov ecx, edi
call near ptr sub_509ce0
fld dword ptr [esp + 01Ch]
mov byte ptr ds:[unk_b6f042], 0
mov byte ptr ds:[unk_b6f043], 0
fmul dword ptr [edi + 0190h]
fld dword ptr [esp + 01Ch]
lea esi, [edi + 019Ch]
fmul dword ptr [edi + 0194h]
mov edx, esi
fld dword ptr [esp + 01Ch]
push 4
fmul dword ptr [edi + 0198h]
fstp dword ptr [esp + 074h]
fld dword ptr [esp + 060h]
fsub st(0), st(2)
fstp dword ptr [esp + 078h]
mov eax, dword ptr [esp + 078h]
fld dword ptr [esp + 064h]
mov dword ptr [edx], eax
fsub st(0), st(1)
fstp dword ptr [esp + 07Ch]
mov ecx, dword ptr [esp + 07Ch]
fstp st(0)
mov dword ptr [edx + 4], ecx
fstp st(0)
fld dword ptr [esp + 068h]
fsub dword ptr [esp + 074h]
fstp dword ptr [esp + 080h]
mov eax, dword ptr [esp + 080h]
mov dword ptr [edx + 8], eax
mov ecx, dword ptr [esi]
push ecx
call near ptr sub_50a0a0
fstp dword ptr [esi]
mov edx, dword ptr [esi + 4]
push 4
push edx
call near ptr sub_50a0a0
fstp dword ptr [esi + 4]
mov eax, dword ptr [esi + 8]
push 4
push eax
call near ptr sub_50a0a0
fstp dword ptr [esi + 8]
add esp, 018h
fld dword ptr [esp + 018h]
fadd dword ptr [esp + 028h]
fst dword ptr [esp + 018h]
fcos
fstp dword ptr [esp + 050h]
fld dword ptr [ebx]
fcos
fmul dword ptr [esp + 050h]
fchs
fst dword ptr [esp + 074h]
fld dword ptr [ebx]
fsin
fmul dword ptr [esp + 050h]
fchs
fld st(0)
fld dword ptr [esp + 018h]
fsin
fst dword ptr [esp + 058h]
fld dword ptr [esp + 074h]
fmul dword ptr [esp + 040h]
fstp dword ptr [esp + 068h]
fxch st(1)
fmul dword ptr [esp + 040h]
fstp dword ptr [esp + 06Ch]
fmul dword ptr [esp + 040h]
fld dword ptr [esp + 05Ch]
fsub dword ptr [esp + 068h]
fstp dword ptr [esp + 074h]
mov ecx, dword ptr [esp + 074h]
fld dword ptr [esp + 060h]
mov dword ptr [edi + 01D8h], ecx
fsub dword ptr [esp + 06Ch]
fstp dword ptr [esp + 078h]
fld dword ptr [esp + 064h]
mov edx, dword ptr [esp + 078h]
fsub st(0), st(1)
mov dword ptr [edi + 01DCh], edx
fstp dword ptr [esp + 07Ch]
mov eax, dword ptr [esp + 07Ch]
fstp st(0)
mov dword ptr [edi + 01E0h], eax
fxch st(1)
fstp dword ptr [esp + 074h]
fld dword ptr [esp + 058h]
fld dword ptr [esp + 074h]
fmul dword ptr [esp + 01Ch]
fstp dword ptr [esp + 068h]
fxch st(1)
fmul dword ptr [esp + 01Ch]
fstp dword ptr [esp + 06Ch]
fmul dword ptr [esp + 01Ch]
fld dword ptr [esp + 05Ch]
fsub dword ptr [esp + 068h]
fstp dword ptr [esp + 074h]
mov ecx, dword ptr [esp + 074h]
fld dword ptr [esp + 060h]
mov dword ptr [edi + 01E4h], ecx
fsub dword ptr [esp + 06Ch]
mov ecx, dword ptr [esp + 02Ch]
fstp dword ptr [esp + 078h]
fld dword ptr [esp + 064h]
mov edx, dword ptr [esp + 078h]
fsub st(0), st(1)
mov dword ptr [edi + 01E8h], edx
fstp dword ptr [esp + 07Ch]
mov eax, dword ptr [esp + 07Ch]
fstp st(0)
mov dword ptr [edi + 01ECh], eax
call near ptr _ZN4CPad23ForceCameraBehindPlayerEv
test al, al
je short loc_52442b
mov ecx, dword ptr [esp + 02Ch]
push 0
call near ptr _ZN4CPad18AimWeaponLeftRightEP4CPed
test ax, ax
je short loc_52442b
fld dword ptr [ebp + 0558h]
fsub dword ptr ds:[unk_858fe4]
fsubr dword ptr [ebx]
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
jne short loc_5243f3
fsub dword ptr ds:[_twoPi]
jmp short loc_524406
loc_5243f3:
fcom dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jp short loc_524406
fadd dword ptr ds:[_twoPi]
loc_524406:
fabs
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_858b1c]
fcompp
fnstsw ax
test ah, 041h
jne short loc_52442b
fld dword ptr [ebx]
fadd dword ptr ds:[unk_858fe4]
fstp dword ptr [ebp + 055Ch]
loc_52442b:
push 0
lea ecx, [esp + 060h]
push ecx
push esi
push ebp
mov ecx, offset TheCamera
call near ptr sub_50cfa0
mov eax, dword ptr [esp + 05Ch]
mov ecx, dword ptr [esp + 060h]
lea edx, [edi + 0148h]
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 064h]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
mov ecx, dword ptr [esi]
push 4
push ecx
call near ptr sub_50a0a0
fstp dword ptr [esi]
mov edx, dword ptr [esi + 4]
push 4
push edx
call near ptr sub_50a0a0
fstp dword ptr [esi + 4]
mov eax, dword ptr [esi + 8]
push 4
push eax
call near ptr sub_50a0a0
fstp dword ptr [esi + 8]
mov ecx, dword ptr ds:[unk_b6f0f0]
mov ebx, dword ptr [esp + 06Ch]
push ecx
push ebx
call near ptr sub_50cc50
mov eax, dword ptr ds:[unk_8cc384]
add esp, 020h
cmp eax, 3
jne short loc_5244ec
push ebp
mov ecx, offset TheCamera
call near ptr sub_50cd30
lea edx, [esp + 05Ch]
push edx
push esi
mov ecx, offset TheCamera
mov byte ptr ds:[unk_8a5b14], 1
mov byte ptr ds:[unk_8a5b15], 1
mov byte ptr ds:[unk_8a5b17], 1
call near ptr sub_520190
lea eax, [esp + 05Ch]
push eax
push esi
push ebp
push 0
mov ecx, offset TheCamera
call near ptr sub_516b20
push 4
push esi
call near ptr sub_50a120
add esp, 8
loc_5244ec:
mov byte ptr ds:[unk_b6f042], 0
mov byte ptr ds:[unk_b6f043], 0
mov ecx, dword ptr [esi]
push 4
push ecx
call near ptr sub_50a0a0
fstp dword ptr [esi]
mov edx, dword ptr [esi + 4]
push 4
push edx
call near ptr sub_50a0a0
fstp dword ptr [esi + 4]
mov eax, dword ptr [esi + 8]
push 4
push eax
call near ptr sub_50a0a0
fstp dword ptr [esi + 8]
add esp, 018h
mov ecx, edi
call near ptr sub_509ce0
pop esi
test ebx, ebx
pop ebx
jne short loc_524593
cmp dword ptr ds:[unk_b6f0d8], 1
je short loc_524593
test byte ptr [ebp + 046Ch], 1
je short loc_524593
call near ptr _ZN10CGameLogic17IsCoopGameGoingOnEv
test al, al
jne short loc_524593
mov al, byte ptr ds:[unk_b6fcdd]
test al, al
jne short loc_524593
mov al, byte ptr ds:[unk_b6fd14]
test al, al
jne short loc_524593
mov al, byte ptr ds:[unk_b6fcb4]
test al, al
jne short loc_524593
lea ecx, [ebp + 044h]
call near ptr CVector__MagnitudeSqr
fcomp dword ptr ds:[unk_858fc4]
fnstsw ax
test ah, 041h
jp short loc_524593
mov ecx, offset gIdleCam
call near ptr _ZN8CIdleCam7ProcessEv
pop ebp
mov byte ptr [edi + 0Ah], 0
pop edi
add esp, 07Ch
ret 014h
loc_524593:
mov dword ptr ds:[unk_b6fe34], 0
mov byte ptr [edi + 0Ah], 0
pop ebp
loc_5245a2:
pop edi
add esp, 07Ch
ret 014h
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
