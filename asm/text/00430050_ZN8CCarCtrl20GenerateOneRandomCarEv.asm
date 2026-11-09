.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CPathNode__GetCoors:near
extern CPed__GetWantedLevel:near
extern CPlaceable__SetPositionVector:near
extern CPlaceable__getTopVector:near
extern CVector__Add:near
extern CVector__Magnitude:near
extern CVector__Scale_0:near
extern CVector__Sub:near
extern MI_HYDRAULICS:byte
extern _ZN8CCarCtrl20MaxNumberOfCarsInUseE:byte
extern _Z13FindPlayerPedi:near
extern _Z15FindPlayerSpeedi:near
extern _Z16FindPlayerWantedi:near
extern _Z17FindPlayerVehicleib:near
extern _Z23FindPlayerCentreOfWorldi:near
extern _ZN10CCullZones9FewerCarsEv:near
extern _ZN10CGameLogic17LaRiotsActiveHereEv:near
extern _ZN10CModelInfo11IsBoatModelEi:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN10CStreaming33PossiblyStreamCarOutAfterCreationEi:near
extern _ZN11CAutomobile15SetRandomDamageEb:near
extern _ZN11CPopulation13m_LoadedBoatsE:byte
extern _ZN11CWaterLevel13GetWaterLevelEfffPfbP7CVector:near
extern _ZN17CVehicleModelInfo19ChooseVehicleColourERhS0_S0_S0_i:near
extern _ZN18CVisibilityPlugins13SetClumpAlphaEP7RpClumpi:near
extern _ZN5CGame8currAreaE:byte
extern _ZN6CCarAI21AddPoliceCarOccupantsEP8CVehicleb:near
extern _ZN6CTimer14m_FrameCounterE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld13PlayerInFocusE:byte
extern _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly:near
extern _ZN6CWorld25FindObjectsKindaCollidingERK7CVectorfbPssPP7CEntitybbbbb:near
extern _ZN6CWorld3AddEP7CEntity:near
extern _ZN7CEntity13GetIsOnScreenEv:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CCarCtrl11ChooseModelEPi:near
extern _ZN8CCarCtrl12CreateConvoyEP8CVehiclei:near
extern _ZN8CCarCtrl13NumRandomCarsE:byte
extern _ZN8CCarCtrl14NumMissionCarsE:byte
extern _ZN8CCarCtrl17CreatePoliceChaseEP8CVehiclei12CNodeAddress:near
extern _ZN8CCarCtrl18NumLawEnforcerCarsE:byte
extern _ZN8CCarCtrl19NumAmbulancesOnDutyE:byte
extern _ZN8CCarCtrl19NumFireTrucksOnDutyE:byte
extern _ZN8CCarCtrl20CarDensityMultiplierE:byte
extern _ZN8CCarCtrl20ChoosePoliceCarModelEj:near
extern _ZN8CCarCtrl20PickNextNodeRandomlyEP8CVehicle:near
extern _ZN8CCarCtrl25GenerateCarCreationCoors2E7CVectorfffbffPS0_P12CNodeAddressS3_Pfbb:near
extern _ZN8CCarCtrl26LastTimeLawEnforcerCreatedE:byte
extern _ZN8CCarCtrl29TimeNextMadDriverChaseCreatedE:byte
extern _ZN8CCarCtrl32GetNewVehicleDependingOnCarModelEih:near
extern _ZN8CCarCtrl34SetUpDriverAndPassengersForVehicleEP8CVehicleiibbi:near
extern _ZN8CVehicle17AddVehicleUpgradeEi:near
extern _ZN8CVehicle22ChangeLawEnforcerStateEh:near
extern _ZN9CGangWars22GangWarFightingGoingOnEv:near
extern _ZN9CTheZones11GetZoneInfoEPK7CVectorPP5CZone:near
extern _ZNK8CVehicle20GetVehicleAppearanceEv:near
extern __ftol2:near
extern _max_0:near
extern _rand:near
extern _scaleVector:near
extern _ZN9CPopCycle18m_nCurrentZoneTypeE:byte
extern dummy_41CA40:near
extern dummy_421120:near
extern dummy_611B60:near
extern fOne:byte
extern fTrainPlaneLODDistance:byte
extern fZero:byte
extern gbLARiots:byte
extern gbLARiots_NoPoliceCars:byte
extern random:near
extern randomf:near
extern sub_41c9d0:near
extern sub_41ca50:near
extern sub_41caa0:near
extern sub_420920:near
extern sub_420950:near
extern sub_420980:near
extern sub_420a60:near
extern sub_424130:near
extern sub_43c710:near
extern sub_43c900:near
extern sub_44db00:near
extern sub_611e90:near
extern unk_85862c:byte
extern unk_858970:byte
extern unk_858b1c:byte
extern unk_858b8c:byte
extern unk_858bb0:byte
extern unk_858c48:byte
extern unk_858c4c:byte
extern unk_858c50:byte
extern unk_858c54:byte
extern unk_858c58:byte
extern unk_858ca0:byte
extern unk_858cac:byte
extern unk_858cb4:byte
extern unk_858cc8:byte
extern unk_858ee8:byte
extern unk_858f48:byte
extern unk_858f94:byte
extern unk_858fec:byte
extern unk_859010:byte
extern unk_8e4cd0:byte
extern unk_8e6e68:byte
extern unk_9690cc:byte
extern unk_96914f:byte
extern unk_969176:byte
extern unk_96f854:byte
extern unk_96f974:byte
extern unk_96fa94:byte
extern unk_96fdf4:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b6f104:byte
extern unk_b6f108:byte
extern unk_b6f11c:byte
extern unk_b6f9b4:byte
extern unk_c0bc30:byte
extern unk_c0bc34:byte
extern unk_c0bc38:byte
extern unk_c0bc3c:byte
extern unk_c0bc64:byte
public _ZN8CCarCtrl20GenerateOneRandomCarEv
public loc_430112
public loc_430203
public loc_43020c
public loc_430225
public loc_43024d
public loc_430263
public loc_430298
public loc_4302cd
public loc_430338
public loc_43034a
public loc_430383
public loc_43038d
public loc_4303a6
public loc_4303ba
public loc_4303d9
public loc_4303e1
public loc_4303e6
public loc_430401
public loc_430405
public loc_4304b9
public loc_430519
public loc_430543
public loc_43054d
public loc_430555
public loc_4305a3
public loc_4305c9
public loc_430618
public loc_430625
public loc_430640
public loc_430652
public loc_43069e
public loc_43070c
public loc_43071b
public loc_43072e
public loc_430757
public loc_430770
public loc_430799
public loc_4307a3
public loc_4307b6
public loc_4307d0
public loc_43080b
public loc_430850
public loc_430872
public loc_430877
public loc_430884
public loc_43089a
public loc_4308a1
public loc_4308b0
public loc_4308e5
public loc_4308fd
public loc_430904
public loc_430909
public loc_430936
public loc_430943
public loc_430a60
public loc_430a62
public loc_430a7d
public loc_430a92
public loc_430aab
public loc_430ab2
public loc_430ad0
public loc_430b56
public loc_430b5d
public loc_430c02
public loc_430c1a
public loc_430e62
public loc_430fd3
public loc_431005
public loc_43100d
public loc_43118d
public loc_431432
public loc_4315a6
public loc_431719
public loc_431759
public loc_4317ad
public loc_4317c7
public loc_4317df
public loc_43180e
public loc_431846
public loc_43185b
public loc_43192b
public loc_43193e
public loc_43194c
public loc_431961
public loc_43196d
public loc_43199d
public loc_4319b9
public loc_431a3d
public loc_431a4b
public loc_431a50
public loc_431aa5
public loc_431aad
public loc_431ab8
public loc_431abf
public loc_431b2d
public loc_431b40
public loc_431b5f
public loc_431c07
public loc_431c22
public loc_431c46
public loc_431c57
public loc_431c70
public loc_431c8d
public loc_431ca0
public loc_431cb2
public loc_431cb9
public loc_431cdf
public loc_431d25
public loc_431d63
public loc_431d7d
public loc_431db1
public loc_431def
public loc_431e99
public loc_431ead
public loc_431eb6
public loc_431ee2
public loc_431eea
public loc_431eed
public loc_431ef7
public loc_431f00
public loc_431f28
public loc_431f3c
public loc_431f4c
public loc_431f5c
public loc_431f68
.text segment byte public use32 'CODE'
_ZN8CCarCtrl20GenerateOneRandomCarEv:
sub esp, 012Ch
push ebx
mov eax, 0FFFFh
push ebp
mov word ptr [esp + 044h], ax
mov word ptr [esp + 040h], ax
movzx eax, byte ptr ds:[_ZN6CWorld13PlayerInFocusE]
push esi
push edi
push eax
mov byte ptr [esp + 03Bh], 0
mov byte ptr [esp + 04Bh], 0
mov byte ptr [esp + 03Ah], 0
call near ptr _Z23FindPlayerCentreOfWorldi
mov esi, dword ptr [eax]
mov ebx, dword ptr [eax + 4]
mov ebp, dword ptr [eax + 8]
push -1
mov dword ptr [esp + 0CCh], esi
mov dword ptr [esp + 0D0h], ebx
mov dword ptr [esp + 0D4h], ebp
call near ptr _Z15FindPlayerSpeedi
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov edi, dword ptr ds:[_ZN8CCarCtrl13NumRandomCarsE]
mov dword ptr [esp + 0B8h], edx
mov edx, dword ptr ds:[_ZN8CCarCtrl19NumFireTrucksOnDutyE]
mov dword ptr [esp + 0B4h], ecx
mov ecx, dword ptr ds:[_ZN8CCarCtrl19NumAmbulancesOnDutyE]
add edx, ecx
mov ecx, dword ptr ds:[_ZN8CCarCtrl14NumMissionCarsE]
mov dword ptr [esp + 0BCh], eax
mov eax, dword ptr ds:[_ZN8CCarCtrl18NumLawEnforcerCarsE]
add edx, ecx
add edx, eax
mov eax, dword ptr ds:[_ZN8CCarCtrl20CarDensityMultiplierE]
add edx, edi
add esp, 8
mov dword ptr [esp + 010h], edx
mov dword ptr [esp + 014h], eax
call near ptr _ZN10CCullZones9FewerCarsEv
test al, al
je short loc_430112
fld dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858cc8]
fstp dword ptr [esp + 014h]
loc_430112:
fild dword ptr [esp + 010h]
fstp dword ptr [esp + 054h]
call near ptr dummy_611B60
fimul dword ptr ds:[_ZN8CCarCtrl20MaxNumberOfCarsInUseE]
fmul dword ptr [esp + 014h]
fcomp dword ptr [esp + 054h]
fnstsw ax
test ah, 041h
db 0Fh,08Bh,075h,019h,00h,00h ; jnp 0x431aad
call near ptr dummy_611B60
fld dword ptr ds:[unk_c0bc30]
fadd dword ptr ds:[unk_c0bc34]
fadd dword ptr ds:[unk_c0bc38]
fadd dword ptr ds:[unk_c0bc3c]
fmulp st(1), st(0)
fmul dword ptr [esp + 014h]
fcomp dword ptr [esp + 054h]
fnstsw ax
test ah, 041h
db 0Fh,08Bh,043h,019h,00h,00h ; jnp 0x431aad
push -1
call near ptr _Z16FindPlayerWantedi
mov ecx, dword ptr [eax + 02Ch]
add esp, 4
cmp ecx, 1
jle near ptr loc_430225
push -1
call near ptr _Z16FindPlayerWantedi
movzx ecx, byte ptr [eax + 01Ah]
mov eax, dword ptr ds:[_ZN8CCarCtrl18NumLawEnforcerCarsE]
add esp, 4
cmp eax, ecx
jge near ptr loc_430225
push -1
call near ptr _Z16FindPlayerWantedi
push -1
mov edi, eax
call near ptr _Z16FindPlayerWantedi
mov dl, byte ptr [eax + 018h]
mov al, byte ptr [edi + 019h]
add esp, 8
db 03Ah,0D0h ; cmp dl, al
jae short loc_430225
mov eax, dword ptr ds:[_ZN5CGame8currAreaE]
test eax, eax
jne short loc_430225
call near ptr _ZN9CGangWars22GangWarFightingGoingOnEv
test al, al
jne short loc_430225
push -1
call near ptr _Z16FindPlayerWantedi
mov ecx, dword ptr [eax + 02Ch]
add esp, 4
cmp ecx, 3
jg short loc_43020c
push -1
call near ptr _Z16FindPlayerWantedi
mov ecx, dword ptr [eax + 02Ch]
mov eax, dword ptr ds:[_ZN8CCarCtrl26LastTimeLawEnforcerCreatedE]
add esp, 4
cmp ecx, 2
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
jle short loc_430203
lea edx, [eax + 01388h]
cmp ecx, edx
ja short loc_43020c
loc_430203:
add eax, 01F40h
cmp ecx, eax
jbe short loc_430225
loc_43020c:
push 0
call near ptr _ZN8CCarCtrl20ChoosePoliceCarModelEj
mov edi, 0Dh
add esp, 4
mov dword ptr [esp + 028h], eax
mov dword ptr [esp + 058h], edi
jmp short loc_430263
loc_430225:
lea eax, [esp + 058h]
push eax
call near ptr _ZN8CCarCtrl11ChooseModelEPi
add esp, 4
cmp eax, -1
mov dword ptr [esp + 028h], eax
db 0Fh,084h,06Eh,018h,00h,00h ; je 0x431aad
mov edi, dword ptr [esp + 058h]
cmp edi, 0Dh
je short loc_43024d
cmp edi, 018h
jne short loc_430263
loc_43024d:
push -1
call near ptr _Z16FindPlayerWantedi
mov ecx, dword ptr [eax + 02Ch]
add esp, 4
cmp ecx, 1
db 0Fh,08Dh,04Ah,018h,00h,00h ; jge 0x431aad
loc_430263:
call near ptr _ZN10CGameLogic17LaRiotsActiveHereEv
test al, al
je short loc_430298
mov al, byte ptr ds:[gbLARiots_NoPoliceCars]
test al, al
jne short loc_430298
call near ptr _rand
and eax, 07Fh
cmp al, 037h
jge short loc_430298
push 0
call near ptr _ZN8CCarCtrl20ChoosePoliceCarModelEj
mov edi, 0Dh
add esp, 4
mov dword ptr [esp + 028h], eax
mov dword ptr [esp + 058h], edi
loc_430298:
fld dword ptr ds:[unk_b6f9b4]
fcomp dword ptr ds:[unk_858cac]
fnstsw ax
test ah, 5
jp short loc_4302cd
mov byte ptr [esp + 037h], 1
mov dword ptr [esp + 024h], 03F34FDF4h
mov dword ptr [esp + 014h], 03F34FDF4h
mov dword ptr [esp + 020h], 0BF800000h
db 0E9h,014h,01h,00h,00h ; jmp 0x4303e1
loc_4302cd:
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
db 0Fh,084h,0C5h,00h,00h,00h ; je 0x4303a6
fld dword ptr [eax + 048h]
mov ecx, dword ptr [eax + 044h]
fld st(0)
mov dword ptr [esp + 014h], ecx
fmul st(0), st(1)
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
faddp st(1), st(0)
fsqrt
fcom dword ptr ds:[unk_858ee8]
fnstsw ax
test ah, 041h
db 075h,042h ; jne 0x43034a
fdivr dword ptr ds:[fOne]
mov eax, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
and eax, 3
cmp eax, 3
fld dword ptr [esp + 014h]
fmul st(0), st(1)
fstp dword ptr [esp + 014h]
fmul st(0), st(1)
fstp dword ptr [esp + 024h]
fstp st(0)
db 0Fh,087h,0B5h,00h,00h,00h ; ja 0x4303e6
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x431f3c]
dd offset loc_431f3c
loc_430338:
mov dword ptr [esp + 020h], 03F34FDF4h
mov byte ptr [esp + 02Ch], 0
db 0E9h,09Ch,00h,00h,00h ; jmp 0x4303e6
loc_43034a:
fcom dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 041h
db 075h,036h ; jne 0x43038d
fdivr dword ptr ds:[fOne]
mov eax, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
and eax, 3
cmp eax, 3
fld dword ptr [esp + 014h]
fmul st(0), st(1)
fstp dword ptr [esp + 014h]
fmul st(0), st(1)
fstp dword ptr [esp + 024h]
fstp st(0)
db 077h,06Ah ; ja 0x4303e6
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x431f4c]
dd offset loc_431f4c
loc_430383:
mov dword ptr [esp + 020h], 03F59999Ah
jmp short loc_4303e1
loc_43038d:
mov edx, dword ptr ds:[unk_b6f104]
fstp st(0)
mov eax, dword ptr ds:[unk_b6f108]
fstp st(0)
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 024h], eax
jmp short loc_4303ba
loc_4303a6:
mov ecx, dword ptr ds:[unk_b6f104]
mov edx, dword ptr ds:[unk_b6f108]
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 024h], edx
loc_4303ba:
mov eax, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
and eax, 1
sub eax, 0
je short loc_4303d9
dec eax
jne short loc_4303e6
mov dword ptr [esp + 020h], 03F34FDF4h
mov byte ptr [esp + 02Ch], 0
jmp short loc_4303e6
loc_4303d9:
mov dword ptr [esp + 020h], 03F34FDF4h
loc_4303e1:
mov byte ptr [esp + 02Ch], 1
loc_4303e6:
cmp edi, 0Dh
jne short loc_430401
push -1
call near ptr _Z16FindPlayerWantedi
mov ecx, dword ptr [eax + 02Ch]
add esp, 4
cmp ecx, 1
jl short loc_430401
xor al, al
jmp short loc_430405
loc_430401:
xor eax, eax
mov al, 1
loc_430405:
fld dword ptr ds:[unk_b6f11c]
push 0
fmul dword ptr ds:[unk_858970]
push eax
lea eax, [esp + 02Ch]
push eax
lea ecx, [esp + 054h]
push ecx
lea edx, [esp + 05Ch]
push edx
mov edx, dword ptr [esp + 034h]
lea eax, [esp + 0A4h]
push eax
mov eax, dword ptr [esp + 03Ch]
push 042180000h
push ecx
mov ecx, dword ptr [esp + 04Ch]
fstp dword ptr [esp]
push ecx
mov ecx, dword ptr [esp + 038h]
push edx
push eax
push ecx
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], esi
mov dword ptr [edx + 4], ebx
mov dword ptr [edx + 8], ebp
call near ptr _ZN8CCarCtrl25GenerateCarCreationCoors2E7CVectorfffbffPS0_P12CNodeAddressS3_Pfbb
add esp, 03Ch
test al, al
je near ptr loc_431aad
movzx eax, word ptr [esp + 04Ah]
movzx esi, word ptr [esp + 04Eh]
imul eax, eax, 01Ch
movzx ebx, word ptr [esp + 04Ch]
imul esi, esi, 01Ch
movzx ecx, word ptr [esp + 048h]
mov ecx, dword ptr [ecx*4 + unk_96f854]
shl ebx, 2
mov edx, dword ptr [ebx + unk_96f854]
mov dword ptr [esp + 054h], eax
mov al, byte ptr [ecx + eax*1 + 01Ah]
mov cl, byte ptr [esi + edx*1 + 01Ah]
and cl, 0Fh
and al, 0Fh
db 03Ah,0C8h ; cmp cl, al
mov byte ptr [esp + 01Fh], 0
mov dword ptr [esp + 030h], ebx
mov dword ptr [esp + 074h], esi
mov byte ptr [esp + 02Ch], cl
jb short loc_4304b9
mov byte ptr [esp + 02Ch], al
loc_4304b9:
call near ptr _rand
movzx ecx, byte ptr [esp + 02Ch]
and eax, 0Fh
cmp eax, ecx
ja near ptr loc_431aad
mov edx, dword ptr [ebx + unk_96f854]
mov al, byte ptr [esi + edx*1 + 018h]
test al, al
jns short loc_43054d
cmp edi, 0Dh
mov byte ptr [esp + 01Fh], 1
jne short loc_430519
cmp byte ptr ds:[unk_8e6e68], 1
mov dword ptr [esp + 028h], 01AEh
mov dword ptr [esp + 058h], 018h
je short loc_430543
push 8
push 01AEh
call near ptr _ZN10CStreaming12RequestModelEii
add esp, 8
pop edi
pop esi
pop ebp
pop ebx
add esp, 012Ch
ret
loc_430519:
push 1
mov ecx, offset _ZN11CPopulation13m_LoadedBoatsE
call near ptr sub_611e90
cmp eax, -1
mov dword ptr [esp + 028h], eax
je near ptr loc_431aad
lea eax, [eax + eax*4]
cmp byte ptr [eax*4 + unk_8e4cd0], 1
jne near ptr loc_431aad
loc_430543:
mov dword ptr [esp + 014h], 042200000h
jmp short loc_430555
loc_43054d:
mov dword ptr [esp + 014h], 041000000h
loc_430555:
mov edx, dword ptr [esp + 014h]
push 0
push 0
push 1
push 1
push 0
push 0
push 2
lea ecx, [esp + 048h]
push ecx
push 1
push edx
lea eax, [esp + 0B8h]
push eax
call near ptr _ZN6CWorld25FindObjectsKindaCollidingERK7CVectorfbPssPP7CEntitybbbbb
add esp, 02Ch
cmp word ptr [esp + 02Ch], 0
jne near ptr loc_431aad
mov ecx, dword ptr [ebx + unk_96f854]
add esi, ecx
xor edx, edx
mov dl, byte ptr [esi + 018h]
xor edi, edi
mov ebp, edx
and ebp, 0Fh
jle short loc_4305c9
xor eax, eax
loc_4305a3:
lea ecx, [esp + 048h]
push ecx
movsx ecx, word ptr [esi + 010h]
lea edx, [eax + ecx*1]
mov eax, dword ptr [ebx + unk_96fa94]
lea ecx, [eax + edx*4]
call near ptr sub_420950
test al, al
je short loc_4305c9
inc edi
movsx eax, di
cmp eax, ebp
jl short loc_4305a3
loc_4305c9:
movsx eax, word ptr [esi + 010h]
mov edx, dword ptr [ebx + unk_96fdf4]
movsx ecx, di
add eax, ecx
mov ax, word ptr [edx + eax*2]
mov word ptr [esp + 010h], ax
movzx eax, ax
mov ecx, eax
and eax, 03FFh
imul eax, eax, 0Eh
shr ecx, 0Ah
mov edx, dword ptr [ecx*4 + unk_96f974]
lea esi, [edx + eax*1]
lea eax, [esp + 048h]
push eax
lea ecx, [esi + 4]
call near ptr sub_420920
test al, al
je short loc_430618
mov cl, byte ptr [esi + 0Bh]
and cl, 7
movzx ax, cl
jmp short loc_430625
loc_430618:
mov dl, byte ptr [esi + 0Bh]
shr dl, 3
and dl, 7
movzx ax, dl
loc_430625:
db 066h,03Dh,01h,00h ; cmp ax, 1
mov edi, dword ptr [esp + 028h]
mov dword ptr [esp + 014h], eax
jle short loc_430640
mov ecx, dword ptr [edi*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
cmp dword ptr [ecx + 03Ch], 0Ah
jmp short loc_430652
loc_430640:
cmp edi, 01B5h
je near ptr loc_431aad
cmp edi, 01AFh
loc_430652:
je near ptr loc_431aad
test ax, ax
je near ptr loc_431aad
mov eax, dword ptr ds:[unk_c0bc64]
test eax, eax
je short loc_43069e
lea edx, [esp + 090h]
push 0
push edx
call near ptr _ZN9CTheZones11GetZoneInfoEPK7CVectorPP5CZone
movzx eax, byte ptr [eax + 0Fh]
and eax, 01Fh
add esp, 8
cmp eax, 011h
jl short loc_43069e
cmp eax, 013h
jg short loc_43069e
cmp eax, dword ptr ds:[_ZN9CPopCycle18m_nCurrentZoneTypeE]
jne near ptr loc_431aad
mov byte ptr [esp + 036h], 1
loc_43069e:
push 1
push edi
call near ptr _ZN8CCarCtrl32GetNewVehicleDependingOnCarModelEih
mov ebp, dword ptr [esp + 060h]
mov ecx, dword ptr [esp + 050h]
mov esi, eax
mov eax, dword ptr [esp + 054h]
add esp, 8
cmp ebp, 0Dh
mov word ptr [esi + 0398h], 0FFFFh
mov dword ptr [esi + 0390h], eax
mov dword ptr [esi + 0394h], ecx
je near ptr loc_43080b
cmp ebp, 018h
je near ptr loc_4307d0
push 041A80000h
push 041500000h
call near ptr randomf
add esp, 8
call near ptr __ftol2
cmp ebp, 3
mov byte ptr [esi + 03D0h], al
jne short loc_43070c
push 041D80000h
push 041900000h
jmp short loc_43071b
loc_43070c:
cmp ebp, 1
jne short loc_43072e
push 041700000h
push 041200000h
loc_43071b:
call near ptr randomf
add esp, 8
call near ptr __ftol2
mov byte ptr [esi + 03D0h], al
loc_43072e:
mov cx, word ptr [esi + 022h]
movsx edx, cx
mov eax, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [eax + 014h]
fld dword ptr [eax + 010h]
fsub dword ptr [eax + 4]
fcomp dword ptr ds:[unk_85862c]
fnstsw ax
test ah, 041h
je short loc_430757
cmp ebp, 5
jne short loc_430770
loc_430757:
movzx eax, byte ptr [esi + 03D0h]
lea eax, [eax + eax*2]
cdq
and edx, 3
add eax, edx
sar eax, 2
mov byte ptr [esi + 03D0h], al
loc_430770:
mov al, byte ptr [esp + 01Fh]
test al, al
je short loc_4307b6
cmp cx, 01BEh
je short loc_430799
cmp cx, 01C4h
je short loc_430799
cmp cx, 01EDh
je short loc_430799
push 041C00000h
push 041700000h
jmp short loc_4307a3
loc_430799:
push 0420C0000h
push 041C80000h
loc_4307a3:
call near ptr randomf
add esp, 8
call near ptr __ftol2
mov byte ptr [esi + 03D0h], al
loc_4307b6:
mov byte ptr [esi + 03BAh], 1
mov byte ptr [esi + 03BBh], 0
mov byte ptr [esi + 03B9h], 0
jmp near ptr loc_4308a1
loc_4307d0:
push 041900000h
push 041600000h
mov byte ptr [esi + 03BBh], 0
call near ptr randomf
add esp, 8
call near ptr __ftol2
mov byte ptr [esi + 03D0h], al
mov byte ptr [esi + 03B9h], 2
call near ptr sub_41ca50
mov byte ptr [esi + 03BAh], al
jmp near ptr loc_43089a
loc_43080b:
push -1
mov byte ptr [esi + 03BBh], 0
call near ptr _Z16FindPlayerWantedi
mov ecx, dword ptr [eax + 02Ch]
add esp, 4
test ecx, ecx
jne short loc_430850
push 041C00000h
push 041900000h
call near ptr randomf
add esp, 8
call near ptr __ftol2
mov byte ptr [esi + 03D0h], al
mov byte ptr [esi + 03B9h], 0
mov byte ptr [esi + 03BAh], 1
jmp short loc_430884
loc_430850:
push esi
call near ptr sub_41caa0
add esp, 4
mov ecx, esi
mov byte ptr [esi + 03D0h], al
call near ptr _ZNK8CVehicle20GetVehicleAppearanceEv
cmp eax, 2
jne short loc_430872
call near ptr dummy_41CA40
jmp short loc_430877
loc_430872:
call near ptr sub_41c9d0
loc_430877:
mov byte ptr [esi + 03BAh], al
mov byte ptr [esi + 03B9h], 2
loc_430884:
cmp edi, 01EAh
jne short loc_43089a
mov byte ptr [esi + 0434h], 0
mov byte ptr [esi + 0435h], 0
loc_43089a:
or byte ptr [esi + 042Ch], 1
loc_4308a1:
cmp word ptr [esi + 022h], 01A7h
jne short loc_4308b0
or byte ptr [esi + 042Dh], 080h
loc_4308b0:
mov cx, word ptr [esp + 010h]
mov word ptr [esi + 03A6h], cx
call near ptr _rand
movsx ecx, word ptr [esp + 014h]
cdq
idiv ecx
mov byte ptr [esi + 03B7h], dl
mov byte ptr [esi + 03B8h], dl
call near ptr _ZN10CGameLogic17LaRiotsActiveHereEv
test al, al
je short loc_4308e5
mov eax, 050h
jmp short loc_430909
loc_4308e5:
mov ecx, esi
call near ptr _ZNK8CVehicle20GetVehicleAppearanceEv
sub eax, 2
je short loc_430904
sub eax, 2
je short loc_4308fd
mov eax, 0C8h
jmp short loc_430909
loc_4308fd:
mov eax, 0Ah
jmp short loc_430909
loc_430904:
mov eax, 032h
loc_430909:
mov cl, byte ptr [esp + 01Fh]
test cl, cl
jne short loc_430943
cmp ebp, 0Dh
je short loc_430943
mov cl, byte ptr [esp + 036h]
test cl, cl
jne short loc_430943
push eax
push 0
call near ptr random
add esp, 8
test eax, eax
je short loc_430936
mov al, byte ptr ds:[unk_96914f]
test al, al
je short loc_430943
loc_430936:
mov byte ptr [esp + 047h], 1
mov dword ptr [esp + 024h], 03F800000h
loc_430943:
movsx edx, word ptr [esi + 022h]
mov eax, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [eax + 014h]
mov ecx, dword ptr [ebx + unk_96f854]
mov edx, dword ptr [esp + 074h]
fld dword ptr [eax + 010h]
lea edi, [edx + ecx*1]
fsub dword ptr [eax + 4]
lea eax, [esp + 0DCh]
push eax
fmul dword ptr ds:[unk_858b8c]
mov ecx, edi
fadd dword ptr ds:[fOne]
fstp dword ptr [esp + 018h]
call near ptr CPathNode__GetCoors
mov ecx, dword ptr [eax + 4]
movzx eax, word ptr [esp + 048h]
mov edx, dword ptr [eax*4 + unk_96f854]
mov eax, dword ptr [esp + 054h]
mov dword ptr [esp + 050h], ecx
lea ecx, [esp + 0F8h]
push ecx
mov ecx, edi
lea ebp, [edx + eax*1]
call near ptr CPathNode__GetCoors
mov edx, dword ptr [eax + 4]
lea eax, [esp + 084h]
push eax
mov ecx, edi
mov dword ptr [esp + 014h], edx
call near ptr CPathNode__GetCoors
mov ecx, dword ptr [eax]
lea edx, [esp + 038h]
mov dword ptr [esp + 070h], ecx
push edx
mov ecx, ebp
call near ptr CPathNode__GetCoors
mov dword ptr [esp + 05Ch], eax
lea eax, [esp + 0E8h]
push eax
mov ecx, edi
call near ptr CPathNode__GetCoors
mov ecx, dword ptr [eax]
lea edx, [esp + 0D0h]
mov dword ptr [esp + 060h], ecx
push edx
mov ecx, ebp
call near ptr CPathNode__GetCoors
mov edi, eax
lea eax, [esp + 09Ch]
push eax
mov ecx, ebp
call near ptr CPathNode__GetCoors
fld dword ptr [esp + 010h]
fsub dword ptr [eax + 4]
lea ecx, [esp + 064h]
push ecx
mov ecx, ebp
fstp dword ptr [esp + 014h]
call near ptr CPathNode__GetCoors
fld dword ptr [esp + 050h]
fsub dword ptr [eax + 4]
mov edx, dword ptr [esp + 05Ch]
fmul dword ptr [esp + 010h]
fld dword ptr [esp + 060h]
fsub dword ptr [edi]
fld dword ptr [esp + 070h]
fsub dword ptr [edx]
fmulp st(1), st(0)
faddp st(1), st(0)
fsqrt
fld dword ptr ds:[unk_858b8c]
fmul st(0), st(1)
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 5
jp short loc_430a7d
mov dword ptr [esp + 024h], 03F000000h
loc_430a60:
fstp st(0)
loc_430a62:
lea eax, [esp + 048h]
push eax
lea ecx, [esp + 050h]
call near ptr sub_420980
test al, al
je short loc_430aab
mov byte ptr [esi + 03B6h], 0FFh
jmp short loc_430ab2
loc_430a7d:
fdivr dword ptr [esp + 014h]
fld dword ptr [esp + 024h]
fcomp st(1)
fnstsw ax
test ah, 041h
je short loc_430a92
fst dword ptr [esp + 024h]
loc_430a92:
fsubr dword ptr ds:[fOne]
fld dword ptr [esp + 024h]
fcomp st(1)
fnstsw ax
test ah, 5
jnp short loc_430a60
fstp dword ptr [esp + 024h]
jmp short loc_430a62
loc_430aab:
mov byte ptr [esi + 03B6h], 1
loc_430ab2:
mov ecx, dword ptr [ebx + unk_96f854]
mov edx, dword ptr [esp + 074h]
mov al, byte ptr [edx + ecx*1 + 018h]
lea edi, [edx + ecx*1]
and al, 0Fh
cmp al, 1
je near ptr loc_431aa5
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_430ad0:
call near ptr _rand
xor ecx, ecx
mov cl, byte ptr [edi + 018h]
cdq
mov ebp, dword ptr [esp + 074h]
and ecx, 0Fh
idiv ecx
mov eax, dword ptr [ebx + unk_96f854]
movsx ecx, word ptr [eax + ebp*1 + 010h]
lea edi, [eax + ebp*1]
movsx eax, dx
add ecx, eax
mov eax, dword ptr [ebx + unk_96fdf4]
mov ax, word ptr [eax + ecx*2]
cmp ax, word ptr [esi + 03A6h]
je short loc_430ad0
movzx ecx, ax
shr ecx, 0Ah
mov word ptr [esi + 03A4h], ax
mov eax, dword ptr [ecx*4 + unk_96f854]
test eax, eax
je near ptr loc_431aa5
mov ecx, dword ptr [ebx + unk_96f854]
lea eax, [esp + 04Ch]
push eax
movsx eax, word ptr [ecx + ebp*1 + 010h]
movsx ecx, dx
mov edx, dword ptr [ebx + unk_96fa94]
add eax, ecx
lea ecx, [edx + eax*4]
call near ptr sub_420980
test al, al
je short loc_430b56
mov byte ptr [esi + 03B5h], 0FFh
jmp short loc_430b5d
loc_430b56:
mov byte ptr [esi + 03B5h], 1
loc_430b5d:
movzx eax, word ptr [esp + 048h]
mov edi, dword ptr [eax*4 + unk_96f854]
mov edx, dword ptr [esp + 054h]
mov ecx, dword ptr [ebx + unk_96f854]
lea eax, [esp + 064h]
push eax
add ecx, ebp
add edi, edx
call near ptr CPathNode__GetCoors
push eax
lea ecx, [esp + 0A0h]
push ecx
mov ecx, edi
call near ptr CPathNode__GetCoors
push eax
lea edx, [esp + 0D8h]
push edx
call near ptr CVector__Sub
mov ecx, eax
mov edx, dword ptr [ecx]
mov dword ptr [esp + 0C4h], edx
mov edx, dword ptr [ecx + 4]
mov dword ptr [esp + 0C8h], edx
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 0CCh], ecx
mov ecx, dword ptr [eax + 4]
mov edx, dword ptr [eax]
mov dword ptr [esp + 048h], ecx
fld dword ptr [esp + 048h]
fmul dword ptr [esp + 048h]
mov dword ptr [esp + 044h], edx
fld dword ptr [esp + 044h]
mov edx, dword ptr [eax + 8]
fmul dword ptr [esp + 044h]
add esp, 0Ch
mov dword ptr [esp + 040h], edx
faddp st(1), st(0)
fsqrt
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_430c02
fstp st(0)
mov dword ptr [esp + 038h], 03F800000h
jmp short loc_430c1a
loc_430c02:
fdivr dword ptr ds:[fOne]
fld dword ptr [esp + 038h]
fmul st(0), st(1)
fstp dword ptr [esp + 038h]
fmul dword ptr [esp + 03Ch]
fstp dword ptr [esp + 03Ch]
loc_430c1a:
lea ecx, [esp + 0B8h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 038h]
mov eax, dword ptr [esi + 014h]
fchs
mov ecx, dword ptr [esp + 0B8h]
mov dword ptr [eax + 010h], ecx
mov edx, dword ptr [esi + 014h]
mov eax, dword ptr [esp + 0BCh]
mov dword ptr [edx + 014h], eax
mov ecx, dword ptr [esi + 014h]
mov edx, dword ptr [esp + 0C0h]
mov dword ptr [ecx + 018h], edx
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [eax], ecx
mov edx, dword ptr [esi + 014h]
fstp dword ptr [edx + 4]
mov ecx, dword ptr [esi + 014h]
xor eax, eax
mov dword ptr [ecx + 8], eax
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 020h], eax
mov ecx, dword ptr [esi + 014h]
mov dword ptr [ecx + 024h], eax
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 028h], 03F800000h
mov ebx, dword ptr [esi + 0390h]
mov bp, word ptr [esi + 03A6h]
mov ecx, ebx
shr ecx, 010h
imul ecx, ecx, 01Ch
movzx edx, bx
lea eax, [esp + 064h]
push eax
add ecx, dword ptr [edx*4 + unk_96f854]
mov dword ptr [esp + 014h], ebx
movzx edi, bp
call near ptr CPathNode__GetCoors
mov ecx, edi
and ecx, 03FFh
imul ecx, ecx, 0Eh
mov edx, edi
push eax
shr edx, 0Ah
mov edi, dword ptr [edx*4 + unk_96f974]
lea eax, [esp + 0A0h]
push eax
add ecx, edi
call near ptr sub_420a60
push eax
lea eax, [esp + 0D8h]
push eax
call near ptr CVector__Sub
fld dword ptr [eax + 4]
add esp, 0Ch
fld dword ptr [eax]
mov eax, dword ptr [esi + 0394h]
fld st(0)
lea ecx, [esp + 064h]
fmul st(0), st(1)
push ecx
fld st(2)
mov ecx, eax
fmul st(0), st(3)
shr ecx, 010h
imul ecx, ecx, 01Ch
faddp st(1), st(0)
movzx edx, ax
fsqrt
mov dword ptr [esp + 014h], eax
add ecx, dword ptr [edx*4 + unk_96f854]
movzx edi, bp
fstp st(2)
fstp st(0)
fstp dword ptr [esp + 02Ch]
call near ptr CPathNode__GetCoors
mov ecx, edi
and ecx, 03FFh
imul ecx, ecx, 0Eh
push eax
lea eax, [esp + 0ECh]
mov edx, edi
shr edx, 0Ah
push eax
add ecx, dword ptr [edx*4 + unk_96f974]
call near ptr sub_420a60
push eax
lea eax, [esp + 0E4h]
push eax
call near ptr CVector__Sub
fld dword ptr [eax + 4]
add esp, 0Ch
fld dword ptr [eax]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fadd dword ptr [esp + 028h]
fdivr dword ptr [esp + 028h]
fcomp dword ptr [esp + 024h]
fnstsw ax
test ah, 041h
jne near ptr loc_430e62
mov di, word ptr [esi + 03A4h]
lea ecx, [esp + 064h]
push ecx
mov ecx, ebx
shr ecx, 010h
imul ecx, ecx, 01Ch
movzx edx, bx
add ecx, dword ptr [edx*4 + unk_96f854]
mov dword ptr [esp + 014h], ebx
call near ptr CPathNode__GetCoors
movzx ecx, di
mov edx, ecx
and ecx, 03FFh
imul ecx, ecx, 0Eh
push eax
lea eax, [esp + 0A0h]
shr edx, 0Ah
push eax
add ecx, dword ptr [edx*4 + unk_96f974]
call near ptr sub_420a60
push eax
lea eax, [esp + 0D8h]
push eax
call near ptr CVector__Sub
fld dword ptr [eax + 4]
add esp, 0Ch
fld dword ptr [eax]
lea ecx, [esp + 064h]
fld st(0)
push ecx
fmul st(0), st(1)
mov ecx, ebx
fld st(2)
shr ecx, 010h
fmul st(0), st(3)
imul ecx, ecx, 01Ch
faddp st(1), st(0)
movzx edx, bx
fsqrt
mov dword ptr [esp + 014h], ebx
add ecx, dword ptr [edx*4 + unk_96f854]
fstp st(2)
fstp st(0)
fstp dword ptr [esp + 018h]
call near ptr CPathNode__GetCoors
push eax
lea eax, [esp + 094h]
push eax
lea ecx, [esp + 0F0h]
push ecx
call near ptr CVector__Sub
fld dword ptr [eax + 4]
fld dword ptr [eax]
add esp, 0Ch
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fadd dword ptr [esp + 014h]
fld dword ptr [esp + 014h]
fadd dword ptr [esp + 028h]
jmp near ptr loc_430fd3
loc_430e62:
push esi
call near ptr _ZN8CCarCtrl20PickNextNodeRandomlyEP8CVehicle
mov ebx, dword ptr [esi + 0390h]
mov bp, word ptr [esi + 03A6h]
mov ecx, ebx
shr ecx, 010h
imul ecx, ecx, 01Ch
movzx eax, bx
add esp, 4
lea edx, [esp + 064h]
push edx
add ecx, dword ptr [eax*4 + unk_96f854]
mov dword ptr [esp + 014h], ebx
movzx edi, bp
call near ptr CPathNode__GetCoors
push eax
lea ecx, [esp + 0A0h]
push ecx
mov ecx, edi
and ecx, 03FFh
imul ecx, ecx, 0Eh
mov edx, edi
shr edx, 0Ah
add ecx, dword ptr [edx*4 + unk_96f974]
call near ptr sub_420a60
push eax
lea eax, [esp + 0D8h]
push eax
call near ptr CVector__Sub
mov di, word ptr [esi + 03A4h]
add esp, 0Ch
lea ecx, [esp + 0E8h]
push ecx
mov ecx, ebx
shr ecx, 010h
imul ecx, ecx, 01Ch
movzx edx, bx
mov dword ptr [esp + 054h], eax
add ecx, dword ptr [edx*4 + unk_96f854]
mov dword ptr [esp + 014h], ebx
call near ptr CPathNode__GetCoors
movzx ecx, di
mov edx, ecx
and ecx, 03FFh
imul ecx, ecx, 0Eh
push eax
lea eax, [esp + 0E0h]
shr edx, 0Ah
push eax
add ecx, dword ptr [edx*4 + unk_96f974]
call near ptr sub_420a60
push eax
lea eax, [esp + 0100h]
push eax
call near ptr CVector__Sub
fld dword ptr [eax + 4]
add esp, 0Ch
fld dword ptr [eax]
lea ecx, [esp + 0E8h]
fld st(0)
push ecx
fmul st(0), st(1)
mov ecx, ebx
fld st(2)
movzx edx, bx
fmul st(0), st(3)
shr ecx, 010h
mov dword ptr [esp + 014h], ebx
imul ecx, ecx, 01Ch
faddp st(1), st(0)
mov ebx, dword ptr [edx*4 + unk_96f854]
fsqrt
fstp st(2)
fstp st(0)
fstp dword ptr [esp + 018h]
add ecx, ebx
call near ptr CPathNode__GetCoors
push eax
lea eax, [esp + 094h]
push eax
lea ecx, [esp + 08Ch]
push ecx
call near ptr CVector__Sub
fld dword ptr [eax + 4]
fld dword ptr [eax]
mov eax, dword ptr [esp + 05Ch]
fld st(0)
mov edx, dword ptr [eax + 4]
fmul st(0), st(1)
mov eax, dword ptr [eax]
fld st(2)
mov dword ptr [esp + 034h], eax
fmul st(0), st(3)
mov dword ptr [esp + 02Ch], edx
add esp, 0Ch
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fsubr dword ptr [esp + 014h]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 028h]
fld dword ptr [esp + 020h]
fmul dword ptr [esp + 020h]
faddp st(1), st(0)
fsqrt
fxch st(1)
fxch st(1)
fadd dword ptr [esp + 014h]
loc_430fd3:
fdivp st(1), st(0)
fstp dword ptr [esp + 020h]
fld dword ptr ds:[fZero]
fcomp dword ptr [esp + 020h]
fnstsw ax
test ah, 041h
je short loc_431005
fld dword ptr ds:[fOne]
fcomp dword ptr [esp + 020h]
fnstsw ax
test ah, 5
jp short loc_43100d
mov dword ptr [esp + 020h], 03F800000h
jmp short loc_43100d
loc_431005:
mov dword ptr [esp + 020h], 0
loc_43100d:
movsx ecx, byte ptr [esi + 03B5h]
movzx eax, di
mov edx, eax
and eax, 03FFh
imul eax, eax, 0Eh
mov dword ptr [esp + 010h], ecx
shr edx, 0Ah
mov ecx, dword ptr [edx*4 + unk_96f974]
fild dword ptr [esp + 010h]
movsx edx, byte ptr [ecx + eax*1 + 8]
movzx eax, di
mov ecx, eax
and eax, 03FFh
imul eax, eax, 0Eh
shr ecx, 0Ah
mov dword ptr [esp + 010h], edx
mov edx, dword ptr [ecx*4 + unk_96f974]
movsx eax, byte ptr [edx + eax*1 + 9]
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858c58]
movsx ecx, byte ptr [esi + 03B6h]
mov dword ptr [esp + 010h], eax
movzx eax, bp
mov edx, eax
and eax, 03FFh
imul eax, eax, 0Eh
shr edx, 0Ah
fmul st(0), st(1)
fstp dword ptr [esp + 070h]
fild dword ptr [esp + 010h]
mov dword ptr [esp + 010h], ecx
mov ecx, dword ptr [edx*4 + unk_96f974]
movsx edx, byte ptr [ecx + eax*1 + 8]
fmul dword ptr ds:[unk_858c58]
movzx eax, bp
mov ecx, eax
fmul st(0), st(1)
and eax, 03FFh
imul eax, eax, 0Eh
fstp dword ptr [esp + 060h]
fstp st(0)
fild dword ptr [esp + 010h]
mov dword ptr [esp + 010h], edx
shr ecx, 0Ah
fild dword ptr [esp + 010h]
mov edx, dword ptr [ecx*4 + unk_96f974]
movsx eax, byte ptr [edx + eax*1 + 9]
fmul dword ptr ds:[unk_858c58]
movzx ecx, di
fmul st(0), st(1)
mov dword ptr [esp + 010h], eax
mov edx, ecx
fstp dword ptr [esp + 0A8h]
and ecx, 03FFh
fild dword ptr [esp + 010h]
imul ecx, ecx, 0Eh
fmul dword ptr ds:[unk_858c58]
shr edx, 0Ah
mov eax, dword ptr [edx*4 + unk_96f974]
fmul st(0), st(1)
add ecx, eax
fstp dword ptr [esp + 05Ch]
fstp st(0)
call near ptr sub_44db00
movzx ecx, word ptr [esi + 03A6h]
movsx eax, byte ptr [esi + 03B7h]
mov edx, ecx
mov dword ptr [esp + 010h], eax
and ecx, 03FFh
fiadd dword ptr [esp + 010h]
imul ecx, ecx, 0Eh
shr edx, 0Ah
fmul dword ptr ds:[unk_858c50]
mov edi, dword ptr [edx*4 + unk_96f974]
add ecx, edi
fstp dword ptr [esp + 028h]
call near ptr sub_44db00
movsx eax, byte ptr [esi + 03B8h]
mov dword ptr [esp + 010h], eax
mov eax, dword ptr [esi + 0594h]
cmp eax, 0Ah
fiadd dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858c50]
fstp dword ptr [esp + 014h]
jne short loc_43118d
fld dword ptr [esp + 028h]
fadd dword ptr ds:[unk_859010]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 014h]
fadd dword ptr ds:[unk_859010]
fstp dword ptr [esp + 014h]
loc_43118d:
mov eax, dword ptr [esi + 0394h]
mov edx, eax
shr edx, 010h
imul edx, edx, 01Ch
movzx ecx, ax
mov dword ptr [esp + 010h], eax
mov eax, dword ptr [ecx*4 + unk_96f854]
movzx eax, byte ptr [eax + edx*1 + 019h]
shr al, 4
and al, 3
mov byte ptr [esi + 03D1h], al
push eax
call near ptr sub_424130
fst dword ptr [esi + 03D4h]
movzx ecx, byte ptr [esi + 03D0h]
mov dword ptr [esp + 014h], ecx
mov cx, word ptr [esi + 03A6h]
fild dword ptr [esp + 014h]
movzx eax, cx
fmul st(0), st(1)
mov edx, eax
and eax, 03FFh
imul eax, eax, 0Eh
fstp dword ptr [esi + 03C8h]
fstp st(0)
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 0ACh]
fstp dword ptr [esp + 054h]
shr edx, 0Ah
mov edx, dword ptr [edx*4 + unk_96f974]
movsx eax, word ptr [edx + eax*1 + 2]
mov dword ptr [esp + 014h], eax
mov di, word ptr [esi + 03A4h]
fild dword ptr [esp + 014h]
movzx eax, cx
fmul dword ptr ds:[unk_858c48]
mov edx, eax
and eax, 03FFh
imul eax, eax, 0Eh
shr edx, 0Ah
mov edx, dword ptr [edx*4 + unk_96f974]
movsx eax, word ptr [edx + eax*1]
mov dword ptr [esp + 014h], eax
movzx eax, di
fsub dword ptr [esp + 054h]
fld dword ptr [esp + 018h]
mov edx, eax
fmul dword ptr [esp + 060h]
and eax, 03FFh
imul eax, eax, 0Eh
fstp dword ptr [esp + 018h]
fild dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858c48]
shr edx, 0Ah
fadd dword ptr [esp + 018h]
mov edx, dword ptr [edx*4 + unk_96f974]
mov dword ptr [esp + 044h], 0
fstp dword ptr [esp + 03Ch]
fstp dword ptr [esp + 040h]
movsx eax, word ptr [edx + eax*1 + 2]
fld dword ptr [esp + 02Ch]
mov dword ptr [esp + 01Ch], eax
fmul dword ptr [esp + 074h]
movzx eax, di
fstp dword ptr [esp + 014h]
mov edx, eax
fild dword ptr [esp + 01Ch]
and eax, 03FFh
shr edx, 0Ah
imul eax, eax, 0Eh
fmul dword ptr ds:[unk_858c48]
mov edx, dword ptr [edx*4 + unk_96f974]
movsx eax, word ptr [edx + eax*1]
mov dword ptr [esp + 01Ch], eax
fsub dword ptr [esp + 014h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 064h]
fstp dword ptr [esp + 02Ch]
fild dword ptr [esp + 01Ch]
movsx edx, byte ptr [esi + 03B6h]
movsx ebx, byte ptr [esi + 03B5h]
fmul dword ptr ds:[unk_858c48]
movzx eax, cx
mov dword ptr [esp + 01Ch], edx
fadd dword ptr [esp + 02Ch]
movzx ecx, cx
mov dword ptr [esp + 090h], 0
fstp dword ptr [esp + 088h]
movzx edx, di
fstp dword ptr [esp + 08Ch]
fild dword ptr [esp + 01Ch]
mov dword ptr [esp + 01Ch], ebx
mov ebx, eax
and eax, 03FFh
fild dword ptr [esp + 01Ch]
imul eax, eax, 0Eh
shr ebx, 0Ah
mov ebx, dword ptr [ebx*4 + unk_96f974]
movsx eax, byte ptr [ebx + eax*1 + 9]
mov dword ptr [esp + 01Ch], eax
mov eax, ecx
and ecx, 03FFh
fild dword ptr [esp + 01Ch]
imul ecx, ecx, 0Eh
fmul dword ptr ds:[unk_858c58]
shr eax, 0Ah
mov eax, dword ptr [eax*4 + unk_96f974]
movsx ecx, byte ptr [eax + ecx*1 + 8]
mov eax, edx
and edx, 03FFh
imul edx, edx, 0Eh
fmul st(0), st(2)
fstp dword ptr [esp]
mov dword ptr [esp + 01Ch], ecx
shr eax, 0Ah
mov ecx, dword ptr [eax*4 + unk_96f974]
fild dword ptr [esp + 01Ch]
movsx edx, byte ptr [ecx + edx*1 + 9]
fmul dword ptr ds:[unk_858c58]
movzx edi, di
mov eax, edi
sub esp, 0Ch
fmul st(0), st(2)
mov dword ptr [esp + 028h], edx
and edi, 03FFh
imul edi, edi, 0Eh
fstp dword ptr [esp + 8]
fild dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858c58]
shr eax, 0Ah
mov ecx, dword ptr [eax*4 + unk_96f974]
movsx edx, byte ptr [ecx + edi*1 + 8]
mov dword ptr [esp + 028h], edx
fmul st(0), st(1)
lea eax, [esp + 048h]
lea ecx, [esp + 094h]
fstp dword ptr [esp + 4]
fild dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858c58]
fmul st(0), st(1)
fstp dword ptr [esp]
push eax
push ecx
fstp st(0)
fstp st(0)
call near ptr sub_43c710
fld dword ptr ds:[unk_858c4c]
add esp, 018h
fdiv dword ptr [esi + 03C8h]
fmulp st(1), st(0)
call near ptr __ftol2
mov edi, eax
mov dword ptr [esp + 018h], edi
fild dword ptr [esp + 018h]
mov dword ptr [esi + 03A0h], edi
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
fild dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
test edx, edx
jge short loc_431432
fadd dword ptr ds:[unk_858c54]
loc_431432:
fld dword ptr [esp + 020h]
fmul st(0), st(2)
fsubp st(1), st(0)
call near ptr __ftol2
mov edx, dword ptr [esp + 05Ch]
mov ecx, dword ptr [esp + 0A8h]
mov dword ptr [esp + 084h], ecx
mov ecx, dword ptr [esp + 070h]
mov dword ptr [esp + 088h], edx
mov edx, dword ptr [esp + 060h]
mov dword ptr [esp + 038h], ecx
mov dword ptr [esp + 03Ch], edx
mov dx, word ptr [esi + 03A6h]
movzx ecx, dx
mov ebx, ecx
and ecx, 03FFh
imul ecx, ecx, 0Eh
mov dword ptr [esi + 039Ch], eax
shr ebx, 0Ah
mov ebx, dword ptr [ebx*4 + unk_96f974]
mov dword ptr [esp + 08Ch], 0
mov dword ptr [esp + 040h], 0
movsx ecx, word ptr [ebx + ecx*1 + 2]
mov dword ptr [esp + 018h], ecx
movzx ecx, dx
fild dword ptr [esp + 018h]
mov edx, ecx
and ecx, 03FFh
fmul dword ptr ds:[unk_858c48]
imul ecx, ecx, 0Eh
shr edx, 0Ah
mov edx, dword ptr [edx*4 + unk_96f974]
movsx ecx, word ptr [edx + ecx*1]
mov dx, word ptr [esi + 03A4h]
mov dword ptr [esp + 018h], ecx
movzx ecx, dx
mov ebx, ecx
and ecx, 03FFh
imul ecx, ecx, 0Eh
fsub dword ptr [esp + 050h]
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858c48]
shr ebx, 0Ah
fadd dword ptr [esp + 014h]
mov ebx, dword ptr [ebx*4 + unk_96f974]
mov dword ptr [esp + 0100h], 0
fstp dword ptr [esp + 0F8h]
fstp dword ptr [esp + 0FCh]
movsx ecx, word ptr [ebx + ecx*1 + 2]
mov dword ptr [esp + 018h], ecx
movzx ecx, dx
fild dword ptr [esp + 018h]
mov edx, ecx
and ecx, 03FFh
fmul dword ptr ds:[unk_858c48]
imul ecx, ecx, 0Eh
shr edx, 0Ah
mov edx, dword ptr [edx*4 + unk_96f974]
movsx ecx, word ptr [edx + ecx*1]
mov dword ptr [esp + 018h], ecx
lea edx, [esp + 0104h]
fsub dword ptr [esp + 010h]
push edx
fild dword ptr [esp + 01Ch]
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
sub edx, eax
lea ecx, [esp + 094h]
fmul dword ptr ds:[unk_858c48]
push ecx
mov dword ptr [esp + 020h], edx
fadd dword ptr [esp + 030h]
mov dword ptr [esp + 0ECh], 0
push edi
test edx, edx
fstp dword ptr [esp + 0E8h]
fstp dword ptr [esp + 0ECh]
fild dword ptr [esp + 024h]
jge short loc_4315a6
fadd dword ptr ds:[unk_858c54]
loc_4315a6:
fdiv st(0), st(1)
push ecx
lea eax, [esp + 094h]
lea ecx, [esp + 048h]
lea edx, [esp + 0108h]
fstp dword ptr [esp]
push eax
push ecx
fstp st(0)
push edx
lea eax, [esp + 0F8h]
push eax
call near ptr sub_43c900
mov ecx, dword ptr [esp + 050h]
mov edx, dword ptr [ecx + unk_96f854]
mov eax, dword ptr [esp + 094h]
lea edi, [eax + edx*1]
movzx eax, word ptr [esp + 068h]
mov ecx, dword ptr [eax*4 + unk_96f854]
mov edx, dword ptr [esp + 074h]
add esp, 020h
lea ebp, [ecx + edx*1]
lea eax, [esp + 064h]
push eax
mov ecx, ebp
call near ptr CPathNode__GetCoors
push eax
lea ecx, [esp + 0A0h]
push ecx
mov ecx, edi
call near ptr CPathNode__GetCoors
push eax
lea edx, [esp + 0D8h]
push edx
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 044h], ecx
add esp, 0Ch
lea ecx, [esp + 038h]
mov dword ptr [esp + 03Ch], edx
mov dword ptr [esp + 040h], eax
call near ptr CVector__Magnitude
fld dword ptr ds:[unk_858ca0]
fdiv st(0), st(1)
push ecx
lea ecx, [esp + 03Ch]
lea edx, [esp + 068h]
fstp dword ptr [esp]
push ecx
push edx
fstp st(0)
call near ptr CVector__Scale_0
push eax
lea eax, [esp + 0A0h]
push eax
lea ecx, [esp + 0B0h]
push ecx
call near ptr CVector__Add
mov ebx, dword ptr [eax]
mov dword ptr [esp + 090h], ebx
mov edx, dword ptr [eax + 4]
add esp, 018h
lea ecx, [esp + 064h]
mov dword ptr [esp + 07Ch], edx
mov eax, dword ptr [eax + 8]
push ecx
mov ecx, edi
mov dword ptr [esp + 084h], eax
call near ptr CPathNode__GetCoors
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 024h]
lea edx, [esp + 0E8h]
push edx
fmul dword ptr [eax + 8]
fstp dword ptr [esp + 034h]
mov ecx, ebp
call near ptr CPathNode__GetCoors
fld dword ptr [esp + 024h]
fmul dword ptr [eax + 8]
mov al, byte ptr [esp + 01Fh]
test al, al
mov dword ptr [esp + 024h], 04E6E6B28h
fadd dword ptr [esp + 030h]
push 0
fstp dword ptr [esp + 084h]
je short loc_431719
mov ecx, dword ptr [esp + 084h]
mov edx, dword ptr [esp + 080h]
push 1
lea eax, [esp + 038h]
push eax
push ecx
push edx
push ebx
call near ptr _ZN11CWaterLevel13GetWaterLevelEfffPfbP7CVector
add esp, 018h
test al, al
je near ptr loc_431b2d
mov ecx, dword ptr [esp + 030h]
mov dword ptr [esp + 024h], ecx
jmp near ptr loc_4317df
loc_431719:
push 0
push 1
push 0
push 0
push 0
push 1
lea edx, [esp + 0110h]
push edx
lea eax, [esp + 0130h]
push eax
lea ecx, [esp + 09Ch]
push 0447A0000h
push ecx
call near ptr _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly
add esp, 02Ch
test al, al
je short loc_431759
mov edx, dword ptr [esp + 0118h]
mov dword ptr [esp + 024h], edx
loc_431759:
push 0
push 0
push 1
push 0
push 0
push 0
push 1
lea eax, [esp + 0110h]
push eax
lea ecx, [esp + 0130h]
push ecx
lea edx, [esp + 09Ch]
push 0C47A0000h
push edx
call near ptr _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly
add esp, 02Ch
test al, al
je short loc_4317df
fld dword ptr [esp + 0118h]
fsub dword ptr [esp + 080h]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_4317ad
fchs
loc_4317ad:
fld dword ptr [esp + 024h]
fsub dword ptr [esp + 080h]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_4317c7
fchs
loc_4317c7:
fxch st(1)
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_4317df
mov eax, dword ptr [esp + 0118h]
mov dword ptr [esp + 024h], eax
loc_4317df:
fld dword ptr [esp + 024h]
fcomp dword ptr ds:[unk_858fec]
fnstsw ax
test ah, 044h
jnp near ptr loc_431aa5
fld dword ptr [esp + 024h]
fsub dword ptr [esp + 080h]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_43180e
fchs
loc_43180e:
fcomp dword ptr ds:[unk_858f48]
fnstsw ax
test ah, 041h
je near ptr loc_431aa5
movsx ecx, word ptr [esi + 022h]
push ecx
call near ptr _ZN10CModelInfo11IsBoatModelEi
add esp, 4
test al, al
je short loc_431846
mov edx, dword ptr [esp + 024h]
mov dword ptr [esp + 080h], edx
mov word ptr [esi + 04A6h], 0FFh
jmp short loc_43185b
loc_431846:
mov eax, dword ptr [esi]
mov ecx, esi
call dword ptr [eax + 0D4h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 080h]
loc_43185b:
lea ecx, [esp + 078h]
push ecx
mov ecx, esi
call near ptr CPlaceable__SetPositionVector
lea ebp, [esi + 044h]
mov dword ptr [esp + 038h], 0
mov eax, dword ptr [esp + 038h]
mov edx, ebp
mov dword ptr [edx], eax
mov dword ptr [esp + 03Ch], 0
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [edx + 4], ecx
lea ecx, [esp + 0ACh]
push ecx
mov dword ptr [esp + 044h], 0
mov eax, dword ptr [esp + 044h]
mov dword ptr [edx + 8], eax
push 042700000h
lea edx, [esp + 010Ch]
push edx
lea eax, [esp + 070h]
push eax
call near ptr _scaleVector
add esp, 0Ch
push eax
lea ecx, [esp + 0A4h]
push ecx
call near ptr CVector__Sub
fld dword ptr [esp + 09Ch]
fsub dword ptr [esp + 0D0h]
mov edx, dword ptr [eax]
mov ebx, dword ptr [esp + 064h]
mov ecx, dword ptr [eax + 4]
fstp dword ptr [esp + 0B8h]
mov dword ptr [esp + 044h], edx
fld dword ptr [esp + 0A0h]
mov edx, dword ptr [eax + 8]
fsub dword ptr [esp + 0D4h]
add esp, 0Ch
cmp ebx, 0Dh
mov dword ptr [esp + 03Ch], ecx
fstp dword ptr [esp + 0B0h]
mov dword ptr [esp + 040h], edx
je short loc_43194c
cmp ebx, 018h
je short loc_43193e
mov al, byte ptr [esp + 01Fh]
test al, al
mov al, byte ptr [esi + 036h]
je short loc_43192b
and al, 7
or al, 018h
mov byte ptr [esi + 036h], al
jmp short loc_43196d
loc_43192b:
mov cl, al
and cl, 0F8h
cmp cl, 018h
je short loc_43196d
and al, 7
or al, 010h
mov byte ptr [esi + 036h], al
jmp short loc_43196d
loc_43193e:
mov dl, byte ptr [esi + 036h]
and dl, 7
or dl, 018h
mov byte ptr [esi + 036h], dl
jmp short loc_43196d
loc_43194c:
cmp byte ptr [esi + 03BAh], 1
jne short loc_431961
mov al, byte ptr [esi + 036h]
and al, 7
or al, 010h
mov byte ptr [esi + 036h], al
jmp short loc_43196d
loc_431961:
mov cl, byte ptr [esi + 036h]
and cl, 7
or cl, 018h
mov byte ptr [esi + 036h], cl
loc_43196d:
mov edx, dword ptr [esi + 018h]
push 0
push edx
call near ptr _ZN18CVisibilityPlugins13SetClumpAlphaEP7RpClumpi
mov al, byte ptr ds:[unk_969176]
add esp, 8
test al, al
je short loc_43199d
mov eax, dword ptr [esi + 0590h]
test eax, eax
jne short loc_43199d
movzx eax, word ptr ds:[MI_HYDRAULICS]
push eax
mov ecx, esi
call near ptr _ZN8CVehicle17AddVehicleUpgradeEi
loc_43199d:
mov ecx, esi
call near ptr _ZN7CEntity13GetIsOnScreenEv
mov edi, dword ptr [esi + 014h]
test al, al
lea eax, [edi + 030h]
je near ptr loc_431ab8
test edi, edi
jne short loc_4319b9
lea eax, [esi + 4]
loc_4319b9:
push eax
lea ecx, [esp + 0C8h]
push ecx
lea edx, [esp + 06Ch]
push edx
call near ptr CVector__Sub
fld dword ptr [eax + 4]
fld dword ptr [eax]
movsx eax, word ptr [esi + 04A6h]
fld st(0)
mov dword ptr [esp + 03Ch], eax
fmul st(0), st(1)
add esp, 8
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fstp dword ptr [esp + 014h]
fild dword ptr [esp + 034h]
fstp dword ptr [esp]
push 0432A0000h
call near ptr _max_0
fmul dword ptr ds:[unk_b6f11c]
fcomp dword ptr [esp + 018h]
add esp, 8
fnstsw ax
test ah, 5
jnp near ptr loc_431aa5
fld dword ptr ds:[unk_b6f11c]
fmul dword ptr ds:[fTrainPlaneLODDistance]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
je short loc_431aa5
test edi, edi
lea ecx, [edi + 030h]
jne short loc_431a3d
lea ecx, [esi + 4]
loc_431a3d:
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_431a4b
add eax, 030h
jmp short loc_431a50
loc_431a4b:
mov eax, offset unk_b6f02c
loc_431a50:
push ecx
push eax
lea ecx, [esp + 06Ch]
push ecx
call near ptr CVector__Sub
fld dword ptr [eax + 4]
fld dword ptr [eax]
add esp, 0Ch
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fld dword ptr ds:[unk_b6f11c]
fmul dword ptr ds:[unk_858bb0]
fcompp
fnstsw ax
test ah, 041h
db 0Fh,084h,09Bh,04h,00h,00h ; je 0x431f28
mov al, byte ptr [esp + 037h]
test al, al
db 0Fh,085h,08Fh,04h,00h,00h ; jne 0x431f28
cmp word ptr [esi + 022h], 01E4h
jne near ptr loc_431b40
loc_431aa5:
mov edx, dword ptr [esi]
mov ecx, esi
push 1
call dword ptr [edx]
loc_431aad:
pop edi
pop esi
pop ebp
pop ebx
add esp, 012Ch
ret
loc_431ab8:
test edi, edi
jne short loc_431abf
lea eax, [esi + 4]
loc_431abf:
push eax
lea eax, [esp + 0C8h]
push eax
lea ecx, [esp + 06Ch]
push ecx
call near ptr CVector__Sub
fld dword ptr [eax + 4]
fld dword ptr [eax]
movsx edx, word ptr [esi + 04A6h]
fld st(0)
add esp, 0Ch
fmul st(0), st(1)
mov dword ptr [esp + 030h], edx
fld st(2)
push 0432A0000h
fmul st(0), st(3)
push ecx
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fstp dword ptr [esp + 020h]
fild dword ptr [esp + 038h]
fstp dword ptr [esp]
call near ptr _max_0
fmul dword ptr ds:[unk_858f94]
add esp, 8
fmul dword ptr ds:[unk_858cb4]
fcomp dword ptr [esp + 018h]
fnstsw ax
test ah, 5
jp short loc_431b40
mov al, byte ptr [esp + 037h]
test al, al
jne short loc_431b40
loc_431b2d:
mov eax, dword ptr [esi]
push 1
mov ecx, esi
call dword ptr [eax]
pop edi
pop esi
pop ebp
pop ebx
add esp, 012Ch
ret
loc_431b40:
test edi, edi
movsx ecx, word ptr [esi + 022h]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [edx + 014h]
mov ecx, dword ptr [eax + 024h]
mov dword ptr [esp + 030h], ecx
lea eax, [edi + 030h]
jne short loc_431b5f
lea eax, [esi + 4]
loc_431b5f:
mov ecx, dword ptr [esp + 030h]
push 0
push 0
push 1
push 1
push 0
push 0
push 2
lea edx, [esp + 048h]
push edx
push 1
push ecx
push eax
call near ptr _ZN6CWorld25FindObjectsKindaCollidingERK7CVectorfbPssPP7CEntitybbbbb
add esp, 02Ch
cmp word ptr [esp + 02Ch], 0
db 0Fh,085h,09Ah,03h,00h,00h ; jne 0x431f28
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 0ACh]
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 0B0h]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
db 0Fh,08Ah,071h,03h,00h,00h ; jp 0x431f28
push 1
lea edx, [esi + 0437h]
push edx
lea eax, [esi + 0436h]
push eax
movsx eax, word ptr [esi + 022h]
lea ecx, [esi + 0435h]
push ecx
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
lea edx, [esi + 0434h]
push edx
call near ptr _ZN17CVehicleModelInfo19ChooseVehicleColourERhS0_S0_S0_i
push esi
call near ptr _ZN6CWorld3AddEP7CEntity
mov ax, word ptr [esi + 022h]
add esp, 4
cmp ax, 0213h
je short loc_431c07
cmp ax, 0214h
je short loc_431c07
cmp dword ptr [esi + 0594h], 0Ah
jne short loc_431c22
loc_431c07:
movzx ecx, byte ptr [esi + 03D0h]
mov eax, 055555556h
imul ecx
mov ecx, edx
shr ecx, 01Fh
add edx, ecx
mov byte ptr [esi + 03D0h], dl
loc_431c22:
call near ptr _ZN10CGameLogic17LaRiotsActiveHereEv
test al, al
je short loc_431c46
call near ptr _rand
cdq
mov ecx, 03E8h
idiv ecx
mov dword ptr [esp + 030h], edx
fild dword ptr [esp + 030h]
fstp dword ptr [esi + 04C0h]
loc_431c46:
cmp ebx, 0Dh
jne short loc_431c57
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr ds:[_ZN8CCarCtrl26LastTimeLawEnforcerCreatedE], edx
loc_431c57:
cmp word ptr [esi + 022h], 01C9h
jne short loc_431c70
mov al, byte ptr [esi + 036h]
and al, 7
or al, 018h
mov byte ptr [esi + 036h], al
mov byte ptr [esi + 03B9h], 2
loc_431c70:
mov eax, dword ptr [esi + 0590h]
test eax, eax
db 075h,03Fh ; jne 0x431cb9
cmp ebx, 017h
db 077h,03Ah ; ja 0x431cb9
db 0Fh,0B6h,08Bh ; movzx ecx, byte ptr [ebx + 0x431f68]
dd offset loc_431f68
db 0FFh,024h,08Dh ; jmp dword ptr [ecx*4 + 0x431f5c]
dd offset loc_431f5c
loc_431c8d:
push 014h
push 0
call near ptr random
add esp, 8
test eax, eax
jne short loc_431cb9
push eax
jmp short loc_431cb2
loc_431ca0:
push 8
push 0
call near ptr random
add esp, 8
test eax, eax
jne short loc_431cb9
push 1
loc_431cb2:
mov ecx, esi
call near ptr _ZN11CAutomobile15SetRandomDamageEb
loc_431cb9:
cmp dword ptr [esi + 0594h], 9
jne short loc_431cdf
mov al, byte ptr [esi + 03B9h]
test al, al
jne short loc_431cdf
mov dl, byte ptr [esi + 036h]
and dl, 7
or dl, 018h
mov byte ptr [esi + 036h], dl
mov byte ptr [esi + 03B9h], 6
loc_431cdf:
mov al, byte ptr [esp + 01Fh]
test al, al
jne near ptr loc_431d7d
cmp ebx, 0Dh
je near ptr loc_431d7d
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
mov ecx, eax
call near ptr CPed__GetWantedLevel
test eax, eax
jne short loc_431d7d
mov al, byte ptr ds:[unk_96914f]
test al, al
jne short loc_431d25
fld dword ptr ds:[_ZN8CCarCtrl29TimeNextMadDriverChaseCreatedE]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp short loc_431d7d
loc_431d25:
mov al, byte ptr [esp + 036h]
test al, al
jne short loc_431d7d
mov eax, dword ptr [esp + 04Ch]
push eax
push ebx
push esi
call near ptr _ZN8CCarCtrl17CreatePoliceChaseEP8CVehiclei12CNodeAddress
add esp, 0Ch
test al, al
je short loc_431d7d
call near ptr _ZN10CGameLogic17LaRiotsActiveHereEv
test al, al
je short loc_431d63
push 043F00000h
push 043700000h
call near ptr randomf
fstp dword ptr ds:[_ZN8CCarCtrl29TimeNextMadDriverChaseCreatedE]
jmp near ptr loc_431eea
loc_431d63:
push 044960000h
push 044160000h
call near ptr randomf
fstp dword ptr ds:[_ZN8CCarCtrl29TimeNextMadDriverChaseCreatedE]
jmp near ptr loc_431eea
loc_431d7d:
mov al, byte ptr [esp + 047h]
test al, al
je near ptr loc_431eb6
mov ax, word ptr [esi + 022h]
cmp ax, 01CFh
je short loc_431db1
cmp ax, 01CDh
je short loc_431db1
cmp ax, 0209h
je short loc_431db1
cmp ax, 020Ah
je short loc_431db1
cmp ax, 0245h
je short loc_431db1
cmp ax, 024Ah
jne short loc_431def
loc_431db1:
mov al, byte ptr ds:[gbLARiots]
test al, al
jne short loc_431def
push 7
push 0
call near ptr random
add esp, 8
test eax, eax
jne short loc_431def
push ebx
push esi
call near ptr _ZN8CCarCtrl12CreateConvoyEP8CVehiclei
add esp, 8
test al, al
je short loc_431def
push 063h
push 0
push 1
push 1
push ebx
push esi
call near ptr _ZN8CCarCtrl34SetUpDriverAndPassengersForVehicleEP8CVehicleiibbi
add esp, 018h
jmp near ptr loc_431eed
loc_431def:
push 063h
push 0
push 1
push 1
push ebx
push esi
call near ptr _ZN8CCarCtrl34SetUpDriverAndPassengersForVehicleEP8CVehicleiibbi
movzx edx, byte ptr [esi + 03D0h]
mov cl, byte ptr [esi + 036h]
mov dword ptr [esp + 048h], edx
and cl, 7
fild dword ptr [esp + 048h]
or cl, 018h
add esp, 018h
mov byte ptr [esi + 036h], cl
fadd dword ptr ds:[unk_85862c]
mov byte ptr [esi + 03B9h], 2
call near ptr __ftol2
mov byte ptr [esi + 03D0h], al
movzx eax, al
push 03CA3D70Ah
mov dword ptr [esp + 034h], eax
push ecx
fild dword ptr [esp + 038h]
lea ecx, [esp + 06Ch]
fstp dword ptr [esp]
push ecx
mov ecx, esi
call near ptr CPlaceable__getTopVector
push eax
lea edx, [esp + 0A8h]
push edx
call near ptr CVector__Scale_0
add esp, 0Ch
push eax
lea eax, [esp + 0D8h]
push eax
call near ptr CVector__Scale_0
mov ecx, dword ptr [eax]
mov dword ptr [ebp], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [ebp + 4], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [ebp + 8], eax
call near ptr _ZN10CGameLogic17LaRiotsActiveHereEv
test al, al
jne short loc_431e99
mov al, byte ptr ds:[unk_96914f]
test al, al
je short loc_431ead
loc_431e99:
mov eax, dword ptr [esi + 0460h]
test eax, eax
je short loc_431ead
or dword ptr [eax + 0478h], 0800h
loc_431ead:
or byte ptr [esi + 042Eh], 8
jmp short loc_431eed
loc_431eb6:
cmp ebx, 0Dh
je short loc_431ee2
cmp ebx, 018h
je short loc_431ee2
push 063h
push 0
push 0
push 0
push ebx
push esi
mov byte ptr ds:[unk_9690cc], 1
call near ptr _ZN8CCarCtrl34SetUpDriverAndPassengersForVehicleEP8CVehicleiibbi
add esp, 018h
mov byte ptr ds:[unk_9690cc], 0
jmp short loc_431eed
loc_431ee2:
push 0
push esi
call near ptr _ZN6CCarAI21AddPoliceCarOccupantsEP8CVehicleb
loc_431eea:
add esp, 8
loc_431eed:
cmp ebx, 0Dh
je short loc_431ef7
cmp ebx, 018h
jne short loc_431f00
loc_431ef7:
push 1
mov ecx, esi
call near ptr _ZN8CVehicle22ChangeLawEnforcerStateEh
loc_431f00:
movsx ecx, word ptr [esi + 022h]
push ecx
call near ptr _ZN10CStreaming33PossiblyStreamCarOutAfterCreationEi
movsx edx, word ptr [esi + 022h]
mov ecx, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
add esp, 4
call near ptr dummy_421120
pop edi
pop esi
pop ebp
pop ebx
add esp, 012Ch
ret
loc_431f28:
mov eax, dword ptr [esi]
mov ecx, esi
push 1
call dword ptr [eax]
pop edi
pop esi
pop ebp
pop ebx
add esp, 012Ch
ret
nop
loc_431f3c:
dd offset loc_430383
dd offset loc_430383
dd offset loc_4303d9
dd offset loc_430338
loc_431f4c:
dd offset loc_430383
dd offset loc_4303d9
dd offset loc_430338
dd offset loc_430338
loc_431f5c:
dd offset loc_431c8d
dd offset loc_431ca0
dd offset loc_431cb9
loc_431f68:
db 00h,01h,02h,02h,00h,00h,00h,02h,02h,02h,02h,02h,02h,00h,01h,01h
db 01h,01h,01h,01h,01h,01h,01h,01h
.text ends
end
