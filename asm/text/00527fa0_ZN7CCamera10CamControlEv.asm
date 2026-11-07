.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AudioEngine:byte
extern CCullZone__getCenterPoint:near
extern CGarage__IsPointInAGarageCameraZone:near
extern CGarages__CameraShouldBeOutside:near
extern CPlaceable__GetMatrix:near
extern _ZNK10CPlaceable10GetHeadingEv:near
extern CVector__Add:near
extern CVector__Magnitude:near
extern CVector__Scale:near
extern CVector__Scale_0:near
extern CVector__Sub:near
extern _Pi:byte
extern _Z13FindPlayerPedi:near
extern _Z17FindPlayerVehicleib:near
extern _ZN10CCullZones18CamStairsForPlayerEv:near
extern _ZN10CCullZones19CamCloseInForPlayerEv:near
extern _ZN10CGameLogic17IsCoopGameGoingOnEv:near
extern _ZN12CAudioEngine24ReportFrontendAudioEventEiff:near
extern _ZN12CPostEffects30m_bSpeedFXUserFlagCurrentFrameE:byte
extern _ZN4CCam22Using3rdPersonMouseCamEv:near
extern _ZN4CPad14TargetJustDownEv:near
extern _ZN4CPad16GetPedWalkUpDownEv:near
extern _ZN4CPad16LookAroundUpDownEv:near
extern _ZN4CPad19GetPedWalkLeftRightEv:near
extern _ZN4CPad19LookAroundLeftRightEv:near
extern _ZN4CPad23CycleCameraModeJustDownEv:near
extern _ZN4CPad25CycleCameraModeUpJustDownEv:near
extern _ZN4CPad27CycleCameraModeDownJustDownEv:near
extern _ZN4CPad6GetPadEi:near
extern _ZN4CPad9GetTargetEv:near
extern _ZN4CPed14IsPedInControlEv:near
extern _ZN6CTimer11m_CodePauseE:byte
extern _ZN6CTimer11m_UserPauseE:byte
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld13PlayerInFocusE:byte
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity:near
extern _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb:near
extern _ZN6CWorld7PlayersE:byte
extern _ZN7CCamera18RestoreWithJumpCutEv:near
extern _ZN7CCamera20m_bUseMouse3rdPersonE:byte
extern _ZN7CCamera21ClearPlayerWeaponModeEv:near
extern _ZN7CCamera26ProcessObbeCinemaCameraCarEv:near
extern _ZN7CCamera26SetCamPositionForFixedModeERK7CVectorS2_:near
extern _ZN7CCamera27ProcessObbeCinemaCameraBoatEv:near
extern _ZN7CCamera27ProcessObbeCinemaCameraHeliEv:near
extern _ZN7CCamera28ProcessObbeCinemaCameraPlaneEv:near
extern _ZN7CCamera28ProcessObbeCinemaCameraTrainEv:near
extern _ZN7CCamera48SetCameraDirectlyBehindForFollowPed_CamOnAStringEv:near
extern _ZN7CCamera7RestoreEv:near
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _ZN7CEntity19CleanUpOldReferenceEPPS_:near
extern _ZN7CGarage19FindDoorsWithGarageEPP7CObjectS2_:near
extern _ZN7CReplay4ModeE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CGeneral11GetATanOfXYEff:near
extern _ZNK12CTaskManager16GetTaskSecondaryEi:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern _ZNK16CPedIntelligence11GetTaskHoldEb:near
extern _ZNK16CPedIntelligence14GetTaskJetPackEv:near
extern _ZNK8CVehicle20GetVehicleAppearanceEv:near
extern _findCullZoneForPoint:near
extern _twoPi:byte
extern currentCamMode:byte
extern fZero:byte
extern sub_509ae0:near
extern sub_509dc0:near
extern sub_50af00:near
extern sub_515200:near
extern sub_5e88e0:near
extern unk_858b48:byte
extern unk_858b8c:byte
extern unk_858b90:byte
extern unk_858c54:byte
extern unk_858ca0:byte
extern unk_858cb0:byte
extern unk_858cc4:byte
extern unk_858ce8:byte
extern unk_858fe4:byte
extern unk_8595ec:byte
extern unk_859974:byte
extern unk_85a6f0:byte
extern unk_863260:byte
extern unk_863264:byte
extern unk_863268:byte
extern unk_86326c:byte
extern unk_863270:byte
extern unk_863274:byte
extern unk_8cc380:byte
extern unk_8cc3e0:byte
extern unk_8cc3f4:byte
extern unk_8cc408:byte
extern unk_8cc46c:byte
extern unk_8cc824:byte
extern unk_8ccf04:byte
extern unk_8ccf08:byte
extern unk_8ccf0c:byte
extern unk_8ccf10:byte
extern unk_8ccf14:byte
extern unk_8ccf18:byte
extern unk_8ccf1c:byte
extern unk_b6ec2d:byte
extern unk_b6ec34:byte
extern unk_b6f0fc:byte
extern unk_b70134:byte
extern unk_b70138:byte
extern unk_b7013c:byte
extern unk_b7013d:byte
extern unk_b7cf28:byte
extern unk_ba6728:byte
public _ZN7CCamera10CamControlEv
public loc_52802d
public loc_528050
public loc_52805e
public loc_528062
public loc_528075
public loc_5280a1
public loc_528103
public loc_52811c
public loc_528148
public loc_528160
public loc_52818e
public loc_5281c3
public loc_5281ee
public loc_5281ef
public loc_528206
public loc_528214
public loc_52823c
public loc_528260
public loc_528266
public loc_52826d
public loc_528283
public loc_52829e
public loc_5282c6
public loc_5282d8
public loc_5282e6
public loc_5282f4
public loc_5282f7
public loc_52832f
public loc_528338
public loc_528345
public loc_528351
public loc_528363
public loc_528375
public loc_528378
public loc_5283a9
public loc_5283ca
public loc_5283e1
public loc_5283f0
public loc_528407
public loc_52840a
public loc_52842e
public loc_528445
public loc_5284c4
public loc_5284c7
public loc_528501
public loc_528517
public loc_528527
public loc_52853b
public loc_52855e
public loc_528562
public loc_52856f
public loc_528577
public loc_528586
public loc_52858d
public loc_528593
public loc_5285aa
public loc_5285df
public loc_5285e2
public loc_528615
public loc_528657
public loc_52865a
public loc_52867a
public loc_528692
public loc_528696
public loc_5286e2
public loc_528704
public loc_528707
public loc_528713
public loc_528716
public loc_528741
public loc_528764
public loc_528780
public loc_5287b8
public loc_5287bb
public loc_52884a
public loc_52884d
public loc_52887a
public loc_528894
public loc_528897
public loc_5288c8
public loc_52894b
public loc_528968
public loc_528986
public loc_5289e8
public loc_528a6e
public loc_528a7f
public loc_528a93
public loc_528aa1
public loc_528ab0
public loc_528abf
public loc_528ac6
public loc_528b0a
public loc_528b1c
public loc_528b2d
public loc_528b3d
public loc_528b43
public loc_528b4a
public loc_528b60
public loc_528b7f
public loc_528bc0
public loc_528bcb
public loc_528bf1
public loc_528c36
public loc_528c41
public loc_528c66
public loc_528c94
public loc_528ca7
public loc_528caf
public loc_528cd9
public loc_528d11
public loc_528d43
public loc_528d6f
public loc_528d96
public loc_528d97
public loc_528dae
public loc_528dbd
public loc_528dd7
public loc_528dfe
public loc_528e55
public loc_528f07
public loc_528f2d
public loc_528f31
public loc_528f66
public loc_528f6a
public loc_528f8b
public loc_528faf
public loc_528fc4
public loc_528fd7
public loc_52901d
public loc_529028
public loc_52904e
public loc_529093
public loc_52909e
public loc_5290c3
public loc_5290f1
public loc_529104
public loc_52910c
public loc_529136
public loc_529180
public loc_529192
public loc_529195
public loc_5291cd
public loc_5291d6
public loc_529209
public loc_52923c
public loc_52925d
public loc_529274
public loc_529297
public loc_52929a
public loc_5292be
public loc_5292d5
public loc_52933d
public loc_529340
public loc_529376
public loc_52938c
public loc_52939c
public loc_5293ac
public loc_5293cf
public loc_5293d3
public loc_5293e0
public loc_5293e8
public loc_5293f7
public loc_5293fe
public loc_529404
public loc_52941b
public loc_529450
public loc_529453
public loc_529486
public loc_5294c8
public loc_5294cb
public loc_5294eb
public loc_529503
public loc_529507
public loc_529557
public loc_529575
public loc_529578
public loc_529584
public loc_529587
public loc_5295b2
public loc_5295d5
public loc_5295f1
public loc_529629
public loc_52962c
public loc_529678
public loc_5296cf
public loc_5296eb
public loc_529705
public loc_529715
public loc_529733
public loc_529737
public loc_529745
public loc_52974d
public loc_529757
public loc_52975e
public loc_529764
public loc_5297b5
public loc_5297d4
public loc_529817
public loc_52983d
public loc_529858
public loc_52989c
public loc_52989f
public loc_5298d1
public loc_5298df
public loc_52990c
public loc_529973
public loc_529976
public loc_5299a3
public loc_5299bd
public loc_5299c0
public loc_5299f1
public loc_529a74
public loc_529a91
public loc_529aaf
public loc_529b26
public loc_529b9e
public loc_529baf
public loc_529bcd
public loc_529bdc
public loc_529beb
public loc_529bf4
public loc_529c41
public loc_529c48
public loc_529c5d
public loc_529c64
public loc_529cfc
public loc_529cff
public loc_529d77
public loc_529ddc
public loc_529deb
public loc_529e89
public loc_529ec5
public loc_529ec9
public loc_529ee9
public loc_529ef0
public loc_529efa
public loc_529f21
public loc_529f24
public loc_529f76
public loc_529f79
public loc_529fcf
public loc_529fed
public loc_529ffb
public loc_52a002
public loc_52a07a
public loc_52a086
public loc_52a0d2
public loc_52a0e1
public loc_52a0e7
public loc_52a0ed
public loc_52a0f1
public loc_52a0f8
public loc_52a125
public loc_52a13b
public loc_52a164
public loc_52a168
public loc_52a16a
public loc_52a195
public loc_52a1a1
public loc_52a1a8
public loc_52a1f6
public loc_52a222
public loc_52a226
public loc_52a262
public loc_52a26e
public loc_52a271
public loc_52a298
public loc_52a2aa
public loc_52a2bc
public loc_52a2c0
public loc_52a2c7
public loc_52a323
public loc_52a3a1
public loc_52a44a
public loc_52a4aa
public loc_52a4bc
public loc_52a4e3
public loc_52a4fe
public loc_52a50b
public loc_52a536
public loc_52a569
public loc_52a58a
public loc_52a59c
public loc_52a5a3
public loc_52a673
public loc_52a67d
public loc_52a690
public loc_52a6a2
public loc_52a6ed
public loc_52a707
public loc_52a71a
public loc_52a72d
public loc_52a73b
public loc_52a74b
public loc_52a757
public loc_52a7a6
public loc_52a7c5
public loc_52a7ca
public loc_52a7e0
public loc_52a810
public loc_52a85f
public loc_52a86b
public loc_52a86e
public loc_52a88b
public loc_52a892
public loc_52a8b7
public loc_52a8d4
public loc_52a8fd
public loc_52a900
public loc_52a937
public loc_52a93c
public loc_52a94c
public loc_52a958
public loc_52a976
public loc_52a992
public loc_52a994
public loc_52a9b9
public loc_52a9c5
public loc_52a9ca
public loc_52a9d6
public loc_52a9e0
public loc_52a9ec
public loc_52a9f6
public loc_52aa50
public loc_52aa65
public loc_52aad9
public loc_52aaf3
public loc_52ab70
public loc_52ab89
public loc_52abab
public loc_52abad
public loc_52abc5
public loc_52abcc
public loc_52ac62
public loc_52acbb
public loc_52acef
public loc_52ad28
public loc_52ad2b
public loc_52ad7b
public loc_52ad98
public loc_52adb3
public loc_52adcb
public loc_52adcf
public loc_52add1
public loc_52add6
public loc_52adff
public loc_52ae23
public loc_52ae46
public loc_52ae5c
public loc_52ae5f
public loc_52ae85
public loc_52ae88
public loc_52aec8
public loc_52aedc
public loc_52af23
public loc_52af2b
public loc_52af36
public loc_52af89
public loc_52afe8
public loc_52b093
public loc_52b0f8
public loc_52b110
public loc_52b113
public loc_52b135
public loc_52b138
public loc_52b15b
public loc_52b15e
public loc_52b1a7
public loc_52b1ad
public loc_52b1b6
public loc_52b1d1
public loc_52b207
public loc_52b215
public loc_52b22c
public loc_52b251
public loc_52b270
public loc_52b294
public loc_52b2cd
public loc_52b2d4
public loc_52b306
public loc_52b30a
public loc_52b339
public loc_52b349
public loc_52b351
public loc_52b379
public loc_52b39c
public loc_52b3b5
public loc_52b40f
public loc_52b4b5
public loc_52b4fb
public loc_52b53b
public loc_52b58e
public loc_52b5a8
public loc_52b5f9
public loc_52b636
public loc_52b680
public loc_52b6b0
public loc_52b6dc
public loc_52b708
public loc_52b71b
.text segment byte public use32 'CODE'
_ZN7CCamera10CamControlEv:
sub esp, 0B4h
push ebx
push ebp
push esi
mov esi, ecx
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
movsx ecx, word ptr [eax + esi*1 + 0180h]
add eax, esi
mov dword ptr [esp + 090h], ecx
mov byte ptr [esi + 02Eh], 0
mov byte ptr [esi + 02Fh], 0
mov byte ptr [esi + 037h], 0
mov byte ptr [esi + 036h], 0
mov byte ptr [esi + 028h], 0
mov byte ptr [esi + 035h], 0
mov byte ptr [esi + 022h], 0
mov byte ptr [esi + 020h], 0
mov ecx, dword ptr [eax + 0390h]
test ecx, ecx
push edi
mov byte ptr [esp + 010h], 0
mov byte ptr [esp + 011h], 0
mov byte ptr ds:[unk_b6ec34], 0
jne short loc_52802d
mov ecx, dword ptr [esi + 0958h]
test ecx, ecx
lea eax, [esi + 0958h]
jne short loc_52802d
movzx edx, byte ptr ds:[_ZN6CWorld13PlayerInFocusE]
imul edx, edx, 0190h
mov ecx, dword ptr [edx + _ZN6CWorld7PlayersE]
push eax
mov dword ptr [eax], ecx
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
loc_52802d:
mov edi, dword ptr [esi + 0ACh]
mov eax, dword ptr [esi + 0A8h]
inc edi
mov ecx, edi
cmp ecx, eax
mov dword ptr [esi + 0ACh], edi
jle short loc_528050
mov dword ptr [esi + 0ACh], 1
loc_528050:
cmp dword ptr [esi + 0ACh], eax
jne short loc_52805e
mov byte ptr [esi + 01Eh], 1
jmp short loc_528062
loc_52805e:
mov byte ptr [esi + 01Eh], 0
loc_528062:
cmp byte ptr [esi + 01Eh], 1
jne short loc_528075
call near ptr _ZN10CCullZones19CamCloseInForPlayerEv
test al, al
setne al
mov byte ptr [esi + 054h], al
loc_528075:
cmp byte ptr [esi + 02Bh], 1
jne short loc_5280a1
push 0
call near ptr _ZN4CPad6GetPadEi
and byte ptr [eax + 010Eh], 0FEh
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 01Ch]
add eax, 01Ch
add esp, 8
or ecx, 080h
mov dword ptr [eax], ecx
loc_5280a1:
mov al, byte ptr ds:[_ZN6CTimer11m_UserPauseE]
test al, al
mov ebp, 012h
mov ebx, 2
mov edi, 6
jne near ptr loc_529ffb
mov al, byte ptr ds:[_ZN6CTimer11m_CodePauseE]
test al, al
jne near ptr loc_529ffb
mov al, byte ptr [esi + 021h]
test al, al
jne near ptr loc_529ffb
cmp byte ptr [esi + 034h], 1
mov dword ptr [esp + 020h], 0
mov dword ptr [esp + 03Ch], 0
jne short loc_52811c
mov eax, dword ptr [esi + 0958h]
mov cl, byte ptr [eax + 036h]
and cl, 7
db 03Ah,0CBh ; cmp cl, bl
jne short loc_528103
cmp dword ptr [eax + 0590h], edi
je short loc_52811c
loc_528103:
mov ecx, esi
call near ptr _ZN7CCamera7RestoreEv
cmp byte ptr [esi + 03Dh], 1
sete dl
mov byte ptr [esi + 035h], 1
mov byte ptr [esi + 034h], 0
mov byte ptr [esi + 03Ch], dl
loc_52811c:
mov ecx, dword ptr [esi + 0958h]
mov al, byte ptr [ecx + 036h]
and al, 7
cmp al, 2
jne near ptr loc_528d11
mov eax, dword ptr ds:[unk_8cc824]
test eax, eax
jle short loc_528148
mov word ptr ds:[currentCamMode], ax
mov dword ptr ds:[unk_8cc824], 0FFFFFFFFh
loc_528148:
cmp dword ptr [ecx + 0590h], edi
jne short loc_528160
mov di, 3
mov word ptr ds:[currentCamMode], di
jmp near ptr loc_52a002
loc_528160:
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad25CycleCameraModeUpJustDownEv
test al, al
jne short loc_52818e
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad27CycleCameraModeDownJustDownEv
test al, al
je near ptr loc_528266
loc_52818e:
cmp byte ptr ds:[_ZN7CReplay4ModeE], 1
je near ptr loc_528266
mov al, byte ptr [esi + 03Dh]
test al, al
jne near ptr loc_528266
mov al, byte ptr [esi + 054h]
test al, al
jne near ptr loc_52826d
cmp byte ptr [esi + 02Bh], 1
je short loc_5281c3
cmp dword ptr [esi + 0B0h], ebx
jne near ptr loc_528266
loc_5281c3:
call near ptr _ZN10CGameLogic17IsCoopGameGoingOnEv
test al, al
jne near ptr loc_528266
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad25CycleCameraModeUpJustDownEv
test al, al
mov eax, dword ptr [esi + 0B4h]
je short loc_5281ee
dec eax
jmp short loc_5281ef
loc_5281ee:
inc eax
loc_5281ef:
cmp eax, 5
mov dword ptr [esi + 0B4h], eax
jle short loc_528206
mov dword ptr [esi + 0B4h], 0
jmp short loc_528214
loc_528206:
test eax, eax
jge short loc_528214
mov dword ptr [esi + 0B4h], 5
loc_528214:
mov eax, dword ptr [esi + 0B4h]
cmp eax, 4
jne short loc_52823c
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad25CycleCameraModeUpJustDownEv
neg al
sbb eax, eax
and eax, 0FFFFFFFEh
add eax, 5
jmp short loc_528260
loc_52823c:
test eax, eax
jne short loc_528266
mov al, byte ptr [esi + 045h]
test al, al
je short loc_528266
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad25CycleCameraModeUpJustDownEv
neg al
sbb eax, eax
and eax, 4
inc eax
loc_528260:
mov dword ptr [esi + 0B4h], eax
loc_528266:
mov al, byte ptr [esi + 054h]
test al, al
je short loc_528283
loc_52826d:
mov eax, dword ptr [esi + 0B4h]
cmp eax, 4
je short loc_528283
test eax, eax
je short loc_528283
mov word ptr ds:[currentCamMode], bp
loc_528283:
mov ecx, dword ptr [esi + 0958h]
mov eax, dword ptr [ecx + 0590h]
cmp eax, 5
jne short loc_5282d8
cmp word ptr [ecx + 022h], 01CCh
jne short loc_5282e6
xor eax, eax
loc_52829e:
xor edi, edi
cmp eax, 9
mov dword ptr [esp + 04Ch], edi
jne short loc_5282c6
call near ptr _ZN10CCullZones18CamStairsForPlayerEv
test al, al
je short loc_5282c6
call near ptr _findCullZoneForPoint
mov edi, eax
test edi, edi
mov dword ptr [esp + 04Ch], edi
je short loc_5282c6
mov byte ptr [esp + 011h], 1
loc_5282c6:
mov eax, dword ptr [esi + 0958h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_5282f4
lea eax, [ecx + 030h]
jmp short loc_5282f7
loc_5282d8:
test eax, eax
je short loc_52829e
cmp eax, 9
je short loc_52829e
jmp near ptr loc_528ac6
loc_5282e6:
mov word ptr ds:[currentCamMode], 016h
jmp near ptr loc_528ac6
loc_5282f4:
add eax, 4
loc_5282f7:
mov edx, dword ptr [eax]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
call near ptr CGarage__IsPointInAGarageCameraZone
add esp, 0Ch
test al, al
jne short loc_528338
mov al, byte ptr [esp + 011h]
test al, al
jne short loc_528338
mov al, byte ptr [esi + 026h]
test al, al
je short loc_52832f
mov byte ptr [esi + 028h], 1
mov byte ptr [esi + 026h], 0
loc_52832f:
mov byte ptr [esi + 04Eh], 0
jmp near ptr loc_528abf
loc_528338:
mov al, byte ptr [esi + 04Eh]
test al, al
jne short loc_528345
cmp byte ptr [esi + 02Bh], 1
je short loc_528351
loc_528345:
cmp dword ptr [esi + 0B0h], ebx
jne near ptr loc_528a6e
loc_528351:
mov ecx, dword ptr [esi + 081Ch]
test ecx, ecx
jne short loc_528363
test edi, edi
je near ptr loc_528a6e
loc_528363:
mov edx, dword ptr [esi + 0958h]
mov eax, dword ptr [edx + 014h]
test eax, eax
je short loc_528375
add eax, 030h
jmp short loc_528378
loc_528375:
lea eax, [edx + 4]
loc_528378:
test ecx, ecx
je near ptr loc_528445
lea edx, [esp + 078h]
push edx
lea eax, [esp + 078h]
push eax
call near ptr _ZN7CGarage19FindDoorsWithGarageEPP7CObjectS2_
mov ecx, dword ptr [esp + 074h]
test ecx, ecx
je short loc_5283e1
mov eax, dword ptr [ecx + 014h]
test eax, eax
mov edi, 1
lea edx, [eax + 030h]
jne short loc_5283a9
lea edx, [ecx + 4]
loc_5283a9:
test eax, eax
mov edx, dword ptr [edx]
mov dword ptr [esp + 030h], edx
je short loc_5283ca
add eax, 030h
mov eax, dword ptr [eax + 4]
mov dword ptr [esp + 034h], eax
mov dword ptr [esp + 038h], 0
jmp near ptr loc_528696
loc_5283ca:
lea eax, [ecx + 4]
mov eax, dword ptr [eax + 4]
mov dword ptr [esp + 034h], eax
mov dword ptr [esp + 038h], 0
jmp near ptr loc_528696
loc_5283e1:
mov eax, dword ptr [esp + 078h]
test eax, eax
je short loc_5283f0
mov edi, ebx
jmp near ptr loc_528696
loc_5283f0:
mov eax, dword ptr [esi + 0958h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
mov edi, 1
je short loc_528407
add ecx, 030h
jmp short loc_52840a
loc_528407:
lea ecx, [eax + 4]
loc_52840a:
mov ecx, dword ptr [ecx]
mov dword ptr [esp + 030h], ecx
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_52842e
mov edx, dword ptr [ecx + 034h]
lea eax, [ecx + 030h]
mov dword ptr [esp + 034h], edx
mov dword ptr [esp + 048h], 0
jmp near ptr loc_528696
loc_52842e:
mov edx, dword ptr [eax + 8]
add eax, 4
mov dword ptr [esp + 034h], edx
mov dword ptr [esp + 048h], 0
jmp near ptr loc_528696
loc_528445:
movzx ecx, byte ptr [esi + 059h]
imul ecx, ecx, 0238h
lea ecx, [ecx + esi*1 + 0310h]
mov ebx, dword ptr [ecx]
mov dword ptr [esp + 030h], ebx
mov ebx, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 038h], ecx
mov ecx, dword ptr [eax]
mov dword ptr [esp + 050h], ecx
mov ecx, dword ptr [eax + 4]
fld dword ptr [esp + 050h]
mov dword ptr [esp + 054h], ecx
fsub dword ptr [esp + 030h]
mov dword ptr [esp + 034h], ebx
fld dword ptr [esp + 054h]
mov eax, dword ptr [eax + 8]
fsub dword ptr [esp + 034h]
mov dword ptr [esp + 058h], eax
fld st(0)
mov edi, 1
fmul st(0), st(1)
mov dword ptr [esp + 05Ch], edi
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr ds:[unk_858b48]
fnstsw ax
test ah, 041h
jne near ptr loc_528696
mov eax, dword ptr [edx + 014h]
test eax, eax
je short loc_5284c4
lea edx, [eax + 030h]
jmp short loc_5284c7
loc_5284c4:
add edx, 4
loc_5284c7:
lea ecx, [esp + 050h]
push ecx
push edx
lea edx, [esp + 048h]
push edx
call near ptr CVector__Sub
add esp, 0Ch
lea ecx, [esp + 040h]
mov dword ptr [esp + 048h], 0
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [esp + 04Ch]
mov ax, word ptr [ecx + 4]
test ax, ax
movsx eax, ax
mov dword ptr [esp + 070h], eax
jge short loc_528501
neg eax
loc_528501:
mov dword ptr [esp + 03Ch], eax
mov ax, word ptr [ecx + 8]
test ax, ax
movsx ebx, ax
mov dword ptr [esp + 060h], ebx
jge short loc_528517
neg ebx
loc_528517:
mov ax, word ptr [ecx + 6]
test ax, ax
movsx edx, ax
mov edi, edx
jge short loc_528527
neg edi
loc_528527:
mov eax, dword ptr [esp + 04Ch]
mov bp, word ptr [eax + 0Ah]
test bp, bp
movsx ecx, bp
mov eax, ecx
jge short loc_52853b
neg eax
loc_52853b:
add eax, edi
mov edi, dword ptr [esp + 03Ch]
add ebx, edi
cmp ebx, eax
jle short loc_528577
mov ecx, dword ptr [esp + 04Ch]
mov ax, word ptr [ecx + 4]
test ax, ax
jge short loc_52855e
mov eax, dword ptr [esp + 070h]
neg eax
mov edx, eax
jmp short loc_528562
loc_52855e:
mov edx, dword ptr [esp + 070h]
loc_528562:
cmp word ptr [ecx + 8], 0
mov eax, dword ptr [esp + 060h]
jge short loc_52856f
neg eax
loc_52856f:
add eax, edx
mov dword ptr [esp + 03Ch], eax
jmp short loc_528593
loc_528577:
mov eax, dword ptr [esp + 04Ch]
mov ax, word ptr [eax + 6]
test ax, ax
jge short loc_528586
neg edx
loc_528586:
test bp, bp
jge short loc_52858d
neg ecx
loc_52858d:
add ecx, edx
mov dword ptr [esp + 03Ch], ecx
loc_528593:
mov edi, dword ptr [esi + 0958h]
fild dword ptr [esp + 03Ch]
mov eax, dword ptr [edi + 014h]
test eax, eax
lea ebp, [eax + 030h]
jne short loc_5285aa
lea ebp, [edi + 4]
loc_5285aa:
db 0DCh,0C0h ; fadd st(0), st(0)
lea ecx, [esp + 040h]
push ecx
lea edx, [esp + 068h]
fstp dword ptr [esp + 040h]
mov ebx, dword ptr [esp + 040h]
push ebx
push edx
call near ptr CVector__Scale
push eax
lea eax, [esp + 024h]
push ebp
push eax
call near ptr CVector__Add
mov eax, dword ptr [edi + 014h]
add esp, 018h
test eax, eax
je short loc_5285df
add eax, 030h
jmp short loc_5285e2
loc_5285df:
lea eax, [edi + 4]
loc_5285e2:
push 1
push 0
push 0
push 0
push 0
push 0
push 1
lea ecx, [esp + 030h]
push ecx
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
jne short loc_52867a
mov edi, dword ptr [esi + 0958h]
mov eax, dword ptr [edi + 014h]
test eax, eax
lea ebp, [eax + 030h]
jne short loc_528615
lea ebp, [edi + 4]
loc_528615:
lea edx, [esp + 040h]
push edx
lea eax, [esp + 068h]
push ebx
push eax
call near ptr CVector__Scale
push eax
lea ecx, [esp + 098h]
push ebp
push ecx
call near ptr CVector__Sub
mov edx, dword ptr [eax]
mov dword ptr [esp + 02Ch], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 030h], ecx
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 034h], edx
mov eax, dword ptr [edi + 014h]
add esp, 018h
test eax, eax
je short loc_528657
add eax, 030h
jmp short loc_52865a
loc_528657:
lea eax, [edi + 4]
loc_52865a:
push 1
push 0
push 0
push 0
push 0
push 0
push 1
lea ecx, [esp + 030h]
push ecx
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je short loc_528692
loc_52867a:
mov edx, dword ptr [esp + 014h]
mov eax, dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [esp + 030h], edx
mov dword ptr [esp + 034h], eax
mov dword ptr [esp + 038h], ecx
loc_528692:
mov edi, dword ptr [esp + 05Ch]
loc_528696:
mov eax, dword ptr [esi + 081Ch]
test eax, eax
je short loc_5286e2
fld dword ptr [eax + 02Ch]
mov dword ptr [esp + 01Ch], 0
fadd dword ptr [eax + 028h]
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [esp + 058h], ecx
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 014h]
mov edx, dword ptr [esp + 014h]
fld dword ptr [eax + 034h]
mov dword ptr [esp + 050h], edx
fadd dword ptr [eax + 030h]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 018h]
mov eax, dword ptr [esp + 018h]
mov dword ptr [esp + 054h], eax
jmp short loc_528741
loc_5286e2:
mov eax, dword ptr [esp + 04Ch]
test eax, eax
mov dword ptr [esp + 038h], 0
jne short loc_528741
mov eax, dword ptr [esi + 0958h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_528704
add ecx, 030h
jmp short loc_528707
loc_528704:
lea ecx, [eax + 4]
loc_528707:
mov edx, dword ptr [eax + 014h]
test edx, edx
je short loc_528713
lea eax, [edx + 030h]
jmp short loc_528716
loc_528713:
add eax, 4
loc_528716:
mov edx, dword ptr [eax]
fld dword ptr [ecx + 4]
fstp dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 018h]
mov eax, edx
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 01Ch], 0
mov edx, dword ptr [esp + 01Ch]
mov dword ptr [esp + 050h], eax
mov dword ptr [esp + 054h], ecx
mov dword ptr [esp + 058h], edx
loc_528741:
cmp edi, 1
jne short loc_528764
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 050h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 034h]
fsub dword ptr [esp + 054h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 038h]
jmp short loc_528780
loc_528764:
fld dword ptr [esp + 040h]
fsub dword ptr [esp + 050h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 044h]
fsub dword ptr [esp + 054h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 048h]
loc_528780:
fsub dword ptr [esp + 058h]
mov eax, dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 018h]
mov dword ptr [esp + 07Ch], eax
mov eax, dword ptr [esi + 0958h]
fstp dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 01Ch]
mov dword ptr [esp + 080h], ecx
mov dword ptr [esp + 084h], edx
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_5287b8
lea eax, [ecx + 030h]
jmp short loc_5287bb
loc_5287b8:
add eax, 4
loc_5287bb:
mov edi, dword ptr [eax]
mov ebx, dword ptr [eax + 4]
mov ebp, dword ptr [eax + 8]
push 0
lea eax, [esp + 017h]
push eax
push ebp
push ebx
push edi
mov dword ptr [esp + 09Ch], edi
mov dword ptr [esp + 0A0h], ebx
mov dword ptr [esp + 0A4h], ebp
call near ptr _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity
fstp st(0)
add esp, 014h
lea ecx, [esp + 07Ch]
mov dword ptr [esp + 084h], 0
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esp + 074h]
test eax, eax
mov dword ptr [esp + 030h], 0
mov dword ptr [esp + 034h], 0
mov dword ptr [esp + 038h], 0
mov dword ptr [esp + 040h], 0
mov dword ptr [esp + 044h], 0
mov dword ptr [esp + 048h], 0
je short loc_52887a
mov ecx, dword ptr [eax + 0170h]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_52884a
add eax, 030h
jmp short loc_52884d
loc_52884a:
lea eax, [ecx + 4]
loc_52884d:
mov edx, dword ptr [eax]
mov dword ptr [esp + 030h], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 034h], edx
mov dword ptr [esp + 038h], eax
call near ptr CPlaceable__GetMatrix
mov ecx, dword ptr [eax]
mov dword ptr [esp + 024h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 028h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 02Ch], eax
loc_52887a:
mov eax, dword ptr [esp + 078h]
test eax, eax
je short loc_5288c8
mov ecx, dword ptr [eax + 0170h]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_528894
add eax, 030h
jmp short loc_528897
loc_528894:
lea eax, [ecx + 4]
loc_528897:
mov edx, dword ptr [eax]
mov dword ptr [esp + 040h], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 044h], edx
mov dword ptr [esp + 048h], eax
call near ptr CPlaceable__GetMatrix
mov ecx, dword ptr [eax]
mov dword ptr [esp + 024h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 028h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 02Ch], eax
mov eax, dword ptr [esp + 078h]
loc_5288c8:
mov ecx, dword ptr [esp + 074h]
test ecx, ecx
je near ptr loc_528968
test eax, eax
je short loc_52894b
fld dword ptr [esp + 040h]
fsub dword ptr [esp + 030h]
fld dword ptr [esp + 044h]
fsub dword ptr [esp + 034h]
fld dword ptr [esp + 048h]
fsub dword ptr [esp + 038h]
fstp dword ptr [esp + 01Ch]
fxch st(1)
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 040h]
fmul dword ptr ds:[unk_858b8c]
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858b8c]
fld dword ptr [esp + 040h]
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 014h]
fxch st(1)
mov dword ptr [esp + 064h], ecx
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
fadd dword ptr [esp + 038h]
mov dword ptr [esp + 068h], edx
fstp dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [esp + 06Ch], eax
jmp near ptr loc_5289e8
loc_52894b:
mov ecx, dword ptr [esp + 030h]
mov edx, dword ptr [esp + 034h]
mov eax, dword ptr [esp + 038h]
mov dword ptr [esp + 064h], ecx
mov dword ptr [esp + 068h], edx
mov dword ptr [esp + 06Ch], eax
jmp near ptr loc_5289e8
loc_528968:
test eax, eax
je short loc_528986
mov ecx, dword ptr [esp + 040h]
mov edx, dword ptr [esp + 044h]
mov eax, dword ptr [esp + 048h]
mov dword ptr [esp + 064h], ecx
mov dword ptr [esp + 068h], edx
mov dword ptr [esp + 06Ch], eax
jmp short loc_5289e8
loc_528986:
fld dword ptr [esp + 088h]
mov dword ptr [esp + 064h], edi
fsub dword ptr [esp + 050h]
mov dword ptr [esp + 068h], ebx
mov dword ptr [esp + 06Ch], ebp
fstp dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 014h]
fld dword ptr [esp + 08Ch]
mov dword ptr [esp + 024h], ecx
fsub dword ptr [esp + 054h]
lea ecx, [esp + 024h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 090h]
mov edx, dword ptr [esp + 018h]
fsub dword ptr [esp + 058h]
mov dword ptr [esp + 028h], edx
fstp dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [esp + 02Ch], eax
mov dword ptr [esp + 02Ch], 0
call near ptr _ZN7CVector9NormaliseEv
loc_5289e8:
mov ecx, dword ptr ds:[unk_8ccf1c]
push ecx
lea edx, [esp + 028h]
push edx
lea eax, [esp + 01Ch]
push eax
call near ptr CVector__Scale_0
push eax
lea ecx, [esp + 074h]
push ecx
lea edx, [esp + 054h]
push edx
call near ptr CVector__Add
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 050h], eax
fld dword ptr [esp + 050h]
fadd dword ptr ds:[unk_8ccf18]
mov dword ptr [esp + 048h], ecx
add esp, 018h
lea ecx, [esp + 014h]
mov dword ptr [esp + 034h], edx
fstp dword ptr [esp + 038h]
push ecx
lea edx, [esp + 034h]
push edx
mov ecx, esi
mov dword ptr [esp + 01Ch], 0
mov dword ptr [esp + 020h], 0
mov dword ptr [esp + 024h], 0
call near ptr _ZN7CCamera26SetCamPositionForFixedModeERK7CVectorS2_
mov edi, dword ptr [esp + 04Ch]
mov byte ptr [esi + 04Eh], 1
mov ebp, 012h
mov ebx, 2
loc_528a6e:
call near ptr CGarages__CameraShouldBeOutside
test al, al
jne short loc_528a7f
mov al, byte ptr [esp + 011h]
test al, al
je short loc_528ab0
loc_528a7f:
cmp byte ptr [esi + 04Eh], 1
jne short loc_528ab0
cmp byte ptr [esi + 02Bh], 1
je short loc_528a93
cmp dword ptr [esi + 0B0h], ebx
jne short loc_528ab0
loc_528a93:
mov eax, dword ptr [esi + 081Ch]
test eax, eax
jne short loc_528aa1
test edi, edi
je short loc_528ac6
loc_528aa1:
mov word ptr ds:[currentCamMode], 0Fh
mov byte ptr [esi + 026h], 1
jmp short loc_528ac6
loc_528ab0:
mov al, byte ptr [esi + 026h]
test al, al
je short loc_528abf
mov byte ptr [esi + 028h], 1
mov byte ptr [esi + 026h], 0
loc_528abf:
mov word ptr ds:[currentCamMode], bp
loc_528ac6:
mov ecx, dword ptr [esi + 0958h]
lea eax, [esp + 05Ch]
push eax
mov dword ptr [esp + 060h], 0
call near ptr _ZNK8CVehicle20GetVehicleAppearanceEv
push eax
mov ecx, esi
call near ptr sub_50af00
mov ecx, dword ptr [esi + 0B4h]
test ecx, ecx
jne short loc_528b0a
mov al, byte ptr [esi + 026h]
test al, al
jne short loc_528b0a
mov di, 010h
mov dword ptr [esi + 0B8h], ecx
mov word ptr ds:[currentCamMode], di
jmp short loc_528b4a
loc_528b0a:
cmp ecx, 1
jne short loc_528b1c
mov edx, dword ptr [esp + 05Ch]
mov eax, dword ptr [edx*4 + unk_8cc3e0]
jmp short loc_528b3d
loc_528b1c:
cmp ecx, ebx
jne short loc_528b2d
mov edx, dword ptr [esp + 05Ch]
mov eax, dword ptr [edx*4 + unk_8cc3f4]
jmp short loc_528b3d
loc_528b2d:
cmp ecx, 3
jne short loc_528b43
mov edx, dword ptr [esp + 05Ch]
mov eax, dword ptr [edx*4 + unk_8cc408]
loc_528b3d:
mov dword ptr [esi + 0B8h], eax
loc_528b43:
mov di, word ptr ds:[currentCamMode]
loc_528b4a:
cmp ecx, 4
jne short loc_528b60
mov al, byte ptr [esi + 026h]
test al, al
jne short loc_528b60
mov dword ptr [esi + 0B8h], 03F800000h
loc_528b60:
fld dword ptr [esi + 0BCh]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_528b7f
mov edx, dword ptr [esi + 0B8h]
mov dword ptr [esi + 0BCh], edx
loc_528b7f:
mov al, byte ptr [esi + 039h]
fld dword ptr [esi + 0C0h]
cmp al, 1
jne short loc_528bf1
fcomp dword ptr [esi + 0C4h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_85a6f0]
fnstsw ax
test ah, 5
jp short loc_528bcb
fadd dword ptr [esi + 0C0h]
fcom dword ptr [esi + 0C4h]
fnstsw ax
test ah, 041h
jne short loc_528bc0
fstp st(0)
fld dword ptr [esi + 0C4h]
loc_528bc0:
fstp dword ptr [esi + 0C0h]
jmp near ptr loc_528cd9
loc_528bcb:
fsubr dword ptr [esi + 0C0h]
fcom dword ptr [esi + 0C4h]
fnstsw ax
test ah, 5
jp short loc_528bc0
fstp st(0)
fld dword ptr [esi + 0C4h]
fstp dword ptr [esi + 0C0h]
jmp near ptr loc_528cd9
loc_528bf1:
mov al, byte ptr [esi + 054h]
test al, al
je short loc_528c66
fcomp dword ptr ds:[unk_863274]
mov dword ptr [esp + 020h], 03F266666h
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_85a6f0]
fnstsw ax
test ah, 5
jp short loc_528c41
fadd dword ptr [esi + 0C0h]
fld dword ptr ds:[unk_863274]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_528c36
fstp st(0)
fld dword ptr ds:[unk_863274]
loc_528c36:
fstp dword ptr [esi + 0C0h]
jmp near ptr loc_528cd9
loc_528c41:
fsubr dword ptr [esi + 0C0h]
fld dword ptr ds:[unk_863274]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_528c36
fstp st(0)
fld dword ptr ds:[unk_863274]
fstp dword ptr [esi + 0C0h]
jmp short loc_528cd9
loc_528c66:
fcomp dword ptr [esi + 0B8h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_85a6f0]
fnstsw ax
test ah, 5
jp short loc_528c94
fadd dword ptr [esi + 0C0h]
fcom dword ptr [esi + 0B8h]
fnstsw ax
test ah, 041h
jne short loc_528caf
jmp short loc_528ca7
loc_528c94:
fsubr dword ptr [esi + 0C0h]
fcom dword ptr [esi + 0B8h]
fnstsw ax
test ah, 5
jp short loc_528caf
loc_528ca7:
fstp st(0)
fld dword ptr [esi + 0B8h]
loc_528caf:
cmp ecx, 3
fstp dword ptr [esi + 0C0h]
jne short loc_528cd9
fld dword ptr [esi + 0B8h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_528cd9
mov eax, dword ptr [esi + 0B8h]
mov dword ptr [esi + 0C0h], eax
loc_528cd9:
movzx ecx, byte ptr [esi + 059h]
imul ecx, ecx, 0238h
push 0
push 03E800000h
lea eax, [ecx + esi*1]
lea edx, [eax + 01DCh]
push 03DCCCCCDh
push edx
add eax, 01D8h
push eax
mov eax, dword ptr [esp + 034h]
push eax
call near ptr sub_509ae0
add esp, 018h
jmp near ptr loc_52a002
loc_528d11:
cmp al, 3
jne near ptr loc_529ffb
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad25CycleCameraModeUpJustDownEv
test al, al
jne short loc_528d43
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad27CycleCameraModeDownJustDownEv
test al, al
je short loc_528dbd
loc_528d43:
cmp byte ptr ds:[_ZN7CReplay4ModeE], 1
je short loc_528dbd
mov al, byte ptr [esi + 03Dh]
test al, al
jne short loc_528dbd
mov al, byte ptr [esi + 054h]
test al, al
jne short loc_528dbd
mov al, byte ptr [esi + 01Fh]
test al, al
jne short loc_528dbd
cmp byte ptr [esi + 02Bh], 1
je short loc_528d6f
cmp dword ptr [esi + 0B0h], ebx
jne short loc_528dbd
loc_528d6f:
call near ptr _ZN10CGameLogic17IsCoopGameGoingOnEv
test al, al
jne short loc_528dbd
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad25CycleCameraModeUpJustDownEv
test al, al
mov eax, dword ptr [esi + 0C8h]
je short loc_528d96
dec eax
jmp short loc_528d97
loc_528d96:
inc eax
loc_528d97:
cmp eax, 3
mov dword ptr [esi + 0C8h], eax
jle short loc_528dae
mov dword ptr [esi + 0C8h], 1
jmp short loc_528dbd
loc_528dae:
cmp eax, 1
jge short loc_528dbd
mov dword ptr [esi + 0C8h], 3
loc_528dbd:
cmp byte ptr [esi + 02Bh], 1
mov word ptr ds:[currentCamMode], 4
je short loc_528dd7
mov al, byte ptr [esi + 041h]
test al, al
je near ptr loc_528f2d
loc_528dd7:
mov ecx, dword ptr [esi + 0958h]
mov dl, byte ptr [ecx + 036h]
and dl, 7
cmp dl, 3
jne near ptr loc_528f2d
mov al, byte ptr [esi + 03Dh]
test al, al
je short loc_528dfe
mov al, byte ptr [esi + 041h]
test al, al
je near ptr loc_528f2d
loc_528dfe:
lea ecx, [esi + 0174h]
call near ptr _ZN4CCam22Using3rdPersonMouseCamEv
test al, al
jne near ptr loc_528f2d
push -1
call near ptr _Z13FindPlayerPedi
mov eax, dword ptr [eax + 047Ch]
add esp, 4
push 0
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager16GetTaskSecondaryEi
test eax, eax
jne short loc_528e55
push eax
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad19LookAroundLeftRightEv
test ax, ax
jne short loc_528e55
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad16LookAroundUpDownEv
loc_528e55:
mov al, byte ptr [esi + 01Fh]
test al, al
je near ptr loc_528f31
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad19GetPedWalkLeftRightEv
test ax, ax
jne near ptr loc_528f2d
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad16GetPedWalkUpDownEv
test ax, ax
jne near ptr loc_528f2d
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr [eax + 01Ch], 0
jne near ptr loc_528f2d
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr [eax + 01Eh], 0
jne short loc_528f2d
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr [eax + 020h], 0
jne short loc_528f2d
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr [eax + 022h], 0
jne short loc_528f2d
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr [eax + 01Ah], 0
jne short loc_528f2d
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
sub eax, dword ptr [esi + 060h]
test eax, eax
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 020h]
jge short loc_528f07
fadd dword ptr ds:[unk_858c54]
loc_528f07:
fcomp dword ptr ds:[unk_863270]
fnstsw ax
test ah, 041h
je short loc_528f2d
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad14TargetJustDownEv
test al, al
je short loc_528f31
mov byte ptr [esi + 020h], 1
loc_528f2d:
mov byte ptr [esi + 01Fh], 0
loc_528f31:
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPed14IsPedInControlEv
test al, al
je short loc_528f66
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 0480h]
fld dword ptr [ecx + 014h]
add esp, 4
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_528f6a
loc_528f66:
mov byte ptr [esi + 01Fh], 0
loc_528f6a:
mov al, byte ptr [esi + 01Fh]
test al, al
je short loc_528f8b
push 0
mov word ptr ds:[currentCamMode], 010h
call near ptr _ZN4CPad6GetPadEi
add esp, 4
or byte ptr [eax + 010Eh], 1
loc_528f8b:
mov edx, dword ptr [esi + 0C8h]
mov eax, edx
dec eax
je short loc_528fc4
sub eax, ebx
je short loc_528faf
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
lea ecx, [eax + esi*1]
mov eax, dword ptr [ecx + 0254h]
jmp short loc_528fd7
loc_528faf:
movzx ecx, byte ptr [esi + 059h]
imul ecx, ecx, 0238h
mov eax, dword ptr [ecx + esi*1 + 0258h]
add ecx, esi
jmp short loc_528fd7
loc_528fc4:
movzx ecx, byte ptr [esi + 059h]
imul ecx, ecx, 0238h
mov eax, dword ptr [ecx + esi*1 + 0250h]
add ecx, esi
loc_528fd7:
fld dword ptr [esi + 0D4h]
mov dword ptr [esi + 0CCh], eax
cmp byte ptr [esi + 038h], 1
jne short loc_52904e
fcomp dword ptr [esi + 0D8h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_85a6f0]
fnstsw ax
test ah, 5
jp short loc_529028
fadd dword ptr [esi + 0D4h]
fcom dword ptr [esi + 0D8h]
fnstsw ax
test ah, 041h
jne short loc_52901d
fstp st(0)
fld dword ptr [esi + 0D8h]
loc_52901d:
fstp dword ptr [esi + 0D4h]
jmp near ptr loc_529136
loc_529028:
fsubr dword ptr [esi + 0D4h]
fcom dword ptr [esi + 0D8h]
fnstsw ax
test ah, 5
jp short loc_52901d
fstp st(0)
fld dword ptr [esi + 0D8h]
fstp dword ptr [esi + 0D4h]
jmp near ptr loc_529136
loc_52904e:
mov al, byte ptr [esi + 054h]
test al, al
je short loc_5290c3
fcomp dword ptr ds:[unk_8ccf14]
mov dword ptr [esp + 03Ch], 03F333333h
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_85a6f0]
fnstsw ax
test ah, 5
jp short loc_52909e
fadd dword ptr [esi + 0D4h]
fld dword ptr ds:[unk_8ccf14]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_529093
fstp st(0)
fld dword ptr ds:[unk_8ccf14]
loc_529093:
fstp dword ptr [esi + 0D4h]
jmp near ptr loc_529136
loc_52909e:
fsubr dword ptr [esi + 0D4h]
fld dword ptr ds:[unk_8ccf14]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_529093
fstp st(0)
fld dword ptr ds:[unk_8ccf14]
fstp dword ptr [esi + 0D4h]
jmp short loc_529136
loc_5290c3:
fcomp dword ptr [esi + 0CCh]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_85a6f0]
fnstsw ax
test ah, 5
jp short loc_5290f1
fadd dword ptr [esi + 0D4h]
fcom dword ptr [esi + 0CCh]
fnstsw ax
test ah, 041h
jne short loc_52910c
jmp short loc_529104
loc_5290f1:
fsubr dword ptr [esi + 0D4h]
fcom dword ptr [esi + 0CCh]
fnstsw ax
test ah, 5
jp short loc_52910c
loc_529104:
fstp st(0)
fld dword ptr [esi + 0CCh]
loc_52910c:
cmp edx, 3
fstp dword ptr [esi + 0D4h]
jne short loc_529136
fld dword ptr [esi + 0CCh]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_529136
mov edx, dword ptr [esi + 0CCh]
mov dword ptr [esi + 0D4h], edx
loc_529136:
push 0
push 03CCCCCCDh
lea eax, [ecx + 01D4h]
push 03DCCCCCDh
push eax
add ecx, 01D0h
push ecx
mov ecx, dword ptr [esp + 050h]
push ecx
call near ptr sub_509ae0
xor ebp, ebp
add esp, 018h
mov dword ptr [esp + 070h], ebp
call near ptr _ZN10CCullZones18CamStairsForPlayerEv
test al, al
je short loc_529180
call near ptr _findCullZoneForPoint
mov ebp, eax
test ebp, ebp
mov dword ptr [esp + 070h], ebp
je short loc_529180
mov byte ptr [esp + 011h], 1
loc_529180:
mov eax, dword ptr [esi + 0958h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_529192
lea eax, [ecx + 030h]
jmp short loc_529195
loc_529192:
add eax, 4
loc_529195:
mov ecx, dword ptr [eax]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
call near ptr CGarage__IsPointInAGarageCameraZone
add esp, 0Ch
test al, al
jne short loc_5291d6
mov al, byte ptr [esp + 011h]
test al, al
jne short loc_5291d6
mov al, byte ptr [esi + 026h]
test al, al
je short loc_5291cd
mov byte ptr [esi + 028h], 1
mov byte ptr [esi + 026h], 0
loc_5291cd:
mov byte ptr [esi + 04Eh], 0
jmp near ptr loc_529bf4
loc_5291d6:
mov al, byte ptr [esi + 04Eh]
test al, al
jne near ptr loc_529b9e
cmp byte ptr [esi + 02Bh], 1
jne near ptr loc_529b9e
mov ecx, dword ptr [esi + 081Ch]
test ecx, ecx
jne short loc_529209
mov al, byte ptr [esp + 011h]
test al, al
je near ptr loc_52990c
test ecx, ecx
je near ptr loc_5292d5
loc_529209:
mov edx, dword ptr [esi + 0958h]
lea eax, [esp + 03Ch]
mov dword ptr [esp + 020h], edx
push eax
lea edx, [esp + 024h]
push edx
call near ptr _ZN7CGarage19FindDoorsWithGarageEPP7CObjectS2_
mov ecx, dword ptr [esp + 020h]
test ecx, ecx
je short loc_529274
mov eax, dword ptr [ecx + 014h]
test eax, eax
mov ebx, 1
lea edx, [eax + 030h]
jne short loc_52923c
lea edx, [ecx + 4]
loc_52923c:
test eax, eax
mov edx, dword ptr [edx]
mov dword ptr [esp + 030h], edx
je short loc_52925d
add eax, 030h
mov eax, dword ptr [eax + 4]
mov dword ptr [esp + 034h], eax
mov dword ptr [esp + 038h], 0
jmp near ptr loc_529507
loc_52925d:
lea eax, [ecx + 4]
mov eax, dword ptr [eax + 4]
mov dword ptr [esp + 034h], eax
mov dword ptr [esp + 038h], 0
jmp near ptr loc_529507
loc_529274:
mov eax, dword ptr [esp + 03Ch]
test eax, eax
jne near ptr loc_529507
mov eax, dword ptr [esi + 0958h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
mov ebx, 1
je short loc_529297
add ecx, 030h
jmp short loc_52929a
loc_529297:
lea ecx, [eax + 4]
loc_52929a:
mov ecx, dword ptr [ecx]
mov dword ptr [esp + 030h], ecx
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_5292be
mov edx, dword ptr [ecx + 034h]
lea eax, [ecx + 030h]
mov dword ptr [esp + 034h], edx
mov dword ptr [esp + 048h], 0
jmp near ptr loc_529507
loc_5292be:
mov edx, dword ptr [eax + 8]
add eax, 4
mov dword ptr [esp + 034h], edx
mov dword ptr [esp + 048h], 0
jmp near ptr loc_529507
loc_5292d5:
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
test ebp, ebp
lea ecx, [eax + esi*1 + 0310h]
mov edx, dword ptr [ecx]
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov ebx, 1
mov dword ptr [esp + 05Ch], ebx
mov dword ptr [esp + 030h], edx
mov dword ptr [esp + 034h], eax
mov dword ptr [esp + 038h], ecx
je near ptr loc_529507
lea edx, [esp + 024h]
push edx
mov ecx, ebp
call near ptr CCullZone__getCenterPoint
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 058h], eax
mov eax, dword ptr [esi + 0958h]
mov dword ptr [esp + 050h], ecx
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
mov dword ptr [esp + 054h], edx
je short loc_52933d
lea eax, [ecx + 030h]
jmp short loc_529340
loc_52933d:
add eax, 4
loc_529340:
lea ecx, [esp + 050h]
push ecx
push eax
lea edx, [esp + 048h]
push edx
call near ptr CVector__Sub
add esp, 0Ch
lea ecx, [esp + 040h]
mov dword ptr [esp + 048h], 0
call near ptr _ZN7CVector9NormaliseEv
mov ax, word ptr [ebp + 4]
test ax, ax
movsx eax, ax
mov dword ptr [esp + 04Ch], eax
jge short loc_529376
neg eax
loc_529376:
mov dword ptr [esp + 020h], eax
mov ax, word ptr [ebp + 8]
test ax, ax
movsx ebx, ax
mov dword ptr [esp + 060h], ebx
jge short loc_52938c
neg ebx
loc_52938c:
mov ax, word ptr [ebp + 6]
test ax, ax
movsx edx, ax
mov edi, edx
jge short loc_52939c
neg edi
loc_52939c:
mov bp, word ptr [ebp + 0Ah]
test bp, bp
movsx ecx, bp
mov eax, ecx
jge short loc_5293ac
neg eax
loc_5293ac:
add eax, edi
mov edi, dword ptr [esp + 020h]
add ebx, edi
cmp ebx, eax
jle short loc_5293e8
mov ecx, dword ptr [esp + 070h]
mov ax, word ptr [ecx + 4]
test ax, ax
jge short loc_5293cf
mov eax, dword ptr [esp + 04Ch]
neg eax
mov edx, eax
jmp short loc_5293d3
loc_5293cf:
mov edx, dword ptr [esp + 04Ch]
loc_5293d3:
cmp word ptr [ecx + 8], 0
mov eax, dword ptr [esp + 060h]
jge short loc_5293e0
neg eax
loc_5293e0:
add eax, edx
mov dword ptr [esp + 020h], eax
jmp short loc_529404
loc_5293e8:
mov eax, dword ptr [esp + 070h]
mov ax, word ptr [eax + 6]
test ax, ax
jge short loc_5293f7
neg edx
loc_5293f7:
test bp, bp
jge short loc_5293fe
neg ecx
loc_5293fe:
add ecx, edx
mov dword ptr [esp + 020h], ecx
loc_529404:
mov edi, dword ptr [esi + 0958h]
fild dword ptr [esp + 020h]
mov eax, dword ptr [edi + 014h]
test eax, eax
lea ebp, [eax + 030h]
jne short loc_52941b
lea ebp, [edi + 4]
loc_52941b:
db 0DCh,0C0h ; fadd st(0), st(0)
lea ecx, [esp + 040h]
push ecx
lea edx, [esp + 068h]
fstp dword ptr [esp + 024h]
mov ebx, dword ptr [esp + 024h]
push ebx
push edx
call near ptr CVector__Scale
push eax
lea eax, [esp + 034h]
push ebp
push eax
call near ptr CVector__Add
mov eax, dword ptr [edi + 014h]
add esp, 018h
test eax, eax
je short loc_529450
add eax, 030h
jmp short loc_529453
loc_529450:
lea eax, [edi + 4]
loc_529453:
push 1
push 0
push 0
push 0
push 0
push 0
push 1
lea ecx, [esp + 040h]
push ecx
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
jne short loc_5294eb
mov edi, dword ptr [esi + 0958h]
mov eax, dword ptr [edi + 014h]
test eax, eax
lea ebp, [eax + 030h]
jne short loc_529486
lea ebp, [edi + 4]
loc_529486:
lea edx, [esp + 040h]
push edx
lea eax, [esp + 068h]
push ebx
push eax
call near ptr CVector__Scale
push eax
lea ecx, [esp + 098h]
push ebp
push ecx
call near ptr CVector__Sub
mov edx, dword ptr [eax]
mov dword ptr [esp + 03Ch], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 040h], ecx
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 044h], edx
mov eax, dword ptr [edi + 014h]
add esp, 018h
test eax, eax
je short loc_5294c8
add eax, 030h
jmp short loc_5294cb
loc_5294c8:
lea eax, [edi + 4]
loc_5294cb:
push 1
push 0
push 0
push 0
push 0
push 0
push 1
lea ecx, [esp + 040h]
push ecx
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je short loc_529503
loc_5294eb:
mov edx, dword ptr [esp + 024h]
mov eax, dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [esp + 030h], edx
mov dword ptr [esp + 034h], eax
mov dword ptr [esp + 038h], ecx
loc_529503:
mov ebx, dword ptr [esp + 05Ch]
loc_529507:
mov eax, dword ptr [esi + 081Ch]
test eax, eax
mov edi, dword ptr [esp + 070h]
je short loc_529557
fld dword ptr [eax + 02Ch]
mov dword ptr [esp + 02Ch], 0
fadd dword ptr [eax + 028h]
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [esp + 058h], ecx
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 024h]
mov edx, dword ptr [esp + 024h]
fld dword ptr [eax + 034h]
mov dword ptr [esp + 050h], edx
fadd dword ptr [eax + 030h]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 028h]
mov eax, dword ptr [esp + 028h]
mov dword ptr [esp + 054h], eax
jmp short loc_5295b2
loc_529557:
test edi, edi
mov dword ptr [esp + 038h], 0
jne short loc_5295b2
mov eax, dword ptr [esi + 0958h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_529575
add ecx, 030h
jmp short loc_529578
loc_529575:
lea ecx, [eax + 4]
loc_529578:
mov edx, dword ptr [eax + 014h]
test edx, edx
je short loc_529584
lea eax, [edx + 030h]
jmp short loc_529587
loc_529584:
add eax, 4
loc_529587:
mov edx, dword ptr [eax]
fld dword ptr [ecx + 4]
fstp dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 028h]
mov eax, edx
mov dword ptr [esp + 024h], edx
mov dword ptr [esp + 02Ch], 0
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [esp + 050h], eax
mov dword ptr [esp + 054h], ecx
mov dword ptr [esp + 058h], edx
loc_5295b2:
cmp ebx, 1
jne short loc_5295d5
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 050h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 034h]
fsub dword ptr [esp + 054h]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 038h]
jmp short loc_5295f1
loc_5295d5:
fld dword ptr [esp + 040h]
fsub dword ptr [esp + 050h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 044h]
fsub dword ptr [esp + 054h]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 048h]
loc_5295f1:
fsub dword ptr [esp + 058h]
mov eax, dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 028h]
mov dword ptr [esp + 07Ch], eax
mov eax, dword ptr [esi + 0958h]
fstp dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [esp + 080h], ecx
mov dword ptr [esp + 084h], edx
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_529629
lea eax, [ecx + 030h]
jmp short loc_52962c
loc_529629:
add eax, 4
loc_52962c:
mov edx, dword ptr [eax]
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
push 0
lea ebp, [esp + 017h]
push ebp
push eax
push ecx
push edx
mov dword ptr [esp + 09Ch], edx
mov dword ptr [esp + 0A0h], ecx
mov dword ptr [esp + 0A4h], eax
call near ptr _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity
fstp dword ptr [esp + 050h]
mov al, byte ptr [esp + 027h]
add esp, 014h
test al, al
jne short loc_529678
fld dword ptr [esp + 090h]
fsub dword ptr ds:[unk_858cc4]
fstp dword ptr [esp + 03Ch]
loc_529678:
cmp ebx, 1
mov dword ptr [esp + 084h], 0
jne near ptr loc_529817
mov eax, dword ptr [esi + 081Ch]
test eax, eax
jne near ptr loc_5297d4
mov al, byte ptr [esp + 011h]
test al, al
je near ptr loc_5297d4
lea ecx, [esp + 07Ch]
call near ptr _ZN7CVector9NormaliseEv
test edi, edi
je near ptr loc_5297b5
xor eax, eax
mov ax, word ptr [edi + 4]
test ax, ax
mov dword ptr [esp + 074h], eax
movsx eax, ax
mov dword ptr [esp + 04Ch], eax
jge short loc_5296cf
neg eax
loc_5296cf:
mov dword ptr [esp + 020h], eax
xor eax, eax
mov ax, word ptr [edi + 8]
test ax, ax
movsx ebx, ax
mov dword ptr [esp + 060h], ebx
mov dword ptr [esp + 078h], eax
jge short loc_5296eb
neg ebx
loc_5296eb:
mov ecx, dword ptr [esp + 070h]
xor eax, eax
mov ax, word ptr [ecx + 6]
test ax, ax
movsx edx, ax
mov edi, edx
mov dword ptr [esp + 05Ch], eax
jge short loc_529705
neg edi
loc_529705:
mov bp, word ptr [ecx + 0Ah]
test bp, bp
movsx ecx, bp
mov eax, ecx
jge short loc_529715
neg eax
loc_529715:
add eax, edi
mov edi, dword ptr [esp + 020h]
add ebx, edi
cmp ebx, eax
jle short loc_52974d
cmp word ptr [esp + 074h], 0
jge short loc_529733
mov eax, dword ptr [esp + 04Ch]
neg eax
mov ecx, eax
jmp short loc_529737
loc_529733:
mov ecx, dword ptr [esp + 04Ch]
loc_529737:
cmp word ptr [esp + 078h], 0
mov eax, dword ptr [esp + 060h]
jge short loc_529745
neg eax
loc_529745:
add eax, ecx
mov dword ptr [esp + 020h], eax
jmp short loc_529764
loc_52974d:
cmp word ptr [esp + 05Ch], 0
jge short loc_529757
neg edx
loc_529757:
test bp, bp
jge short loc_52975e
neg ecx
loc_52975e:
add ecx, edx
mov dword ptr [esp + 020h], ecx
loc_529764:
fild dword ptr [esp + 020h]
lea eax, [esp + 07Ch]
push eax
lea edx, [esp + 028h]
fmul dword ptr ds:[unk_858cb0]
fadd dword ptr ds:[unk_86326c]
fstp dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 024h]
push ecx
push edx
call near ptr CVector__Scale
push eax
lea eax, [esp + 060h]
push eax
lea ecx, [esp + 054h]
push ecx
call near ptr CVector__Add
mov edx, dword ptr [eax]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 048h], edx
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 04Ch], ecx
mov dword ptr [esp + 050h], edx
jmp near ptr loc_529858
loc_5297b5:
lea eax, [esp + 07Ch]
push eax
lea ecx, [esp + 028h]
push 040700000h
push ecx
call near ptr CVector__Scale
push eax
lea edx, [esp + 040h]
lea eax, [esp + 050h]
jmp short loc_52983d
loc_5297d4:
lea ecx, [esp + 07Ch]
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 07Ch]
push ecx
lea edx, [esp + 028h]
push 041500000h
push edx
call near ptr CVector__Scale
push eax
lea eax, [esp + 040h]
push eax
lea ecx, [esp + 054h]
push ecx
call near ptr CVector__Add
mov edx, dword ptr [eax]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 048h], edx
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 04Ch], ecx
mov dword ptr [esp + 050h], edx
jmp short loc_529858
loc_529817:
lea ecx, [esp + 07Ch]
call near ptr _ZN7CVector9NormaliseEv
lea eax, [esp + 07Ch]
push eax
lea ecx, [esp + 028h]
push 041500000h
push ecx
call near ptr CVector__Scale
push eax
lea edx, [esp + 050h]
lea eax, [esp + 074h]
loc_52983d:
push edx
push eax
call near ptr CVector__Add
mov edx, dword ptr [eax + 4]
mov ecx, dword ptr [eax]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 048h], ecx
mov dword ptr [esp + 04Ch], edx
mov dword ptr [esp + 050h], eax
loc_529858:
mov eax, dword ptr [esi + 0C8h]
add esp, 018h
cmp eax, 4
jne short loc_5298d1
mov al, byte ptr [esp + 011h]
test al, al
jne short loc_5298d1
mov ecx, dword ptr [esp + 050h]
mov edx, dword ptr [esp + 054h]
mov eax, dword ptr [esp + 058h]
push -1
mov dword ptr [esp + 034h], ecx
mov dword ptr [esp + 038h], edx
mov dword ptr [esp + 03Ch], eax
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 014h]
add esp, 4
test ecx, ecx
je short loc_52989c
lea eax, [ecx + 030h]
jmp short loc_52989f
loc_52989c:
add eax, 4
loc_52989f:
fld dword ptr [esp + 058h]
mov ecx, dword ptr [esi + 081Ch]
test ecx, ecx
fadd dword ptr [eax + 8]
fadd dword ptr ds:[unk_859974]
fstp dword ptr [esp + 038h]
je short loc_5298df
fld dword ptr [esp + 038h]
fcomp dword ptr [ecx + 02Ch]
fnstsw ax
test ah, 041h
jne short loc_5298df
mov ecx, dword ptr [ecx + 02Ch]
mov dword ptr [esp + 038h], ecx
jmp short loc_5298df
loc_5298d1:
fld dword ptr [esp + 03Ch]
fadd dword ptr ds:[unk_863268]
fstp dword ptr [esp + 038h]
loc_5298df:
lea edx, [esp + 024h]
push edx
lea eax, [esp + 034h]
push eax
mov ecx, esi
mov dword ptr [esp + 02Ch], 0
mov dword ptr [esp + 030h], 0
mov dword ptr [esp + 034h], 0
call near ptr _ZN7CCamera26SetCamPositionForFixedModeERK7CVectorS2_
mov byte ptr [esi + 04Eh], 1
loc_52990c:
mov ecx, dword ptr [esi + 081Ch]
test ecx, ecx
mov dword ptr [esp + 064h], 0
mov dword ptr [esp + 068h], 0
mov dword ptr [esp + 06Ch], 0
mov dword ptr [esp + 024h], 0
mov dword ptr [esp + 028h], 0
mov dword ptr [esp + 02Ch], 0
je near ptr loc_529b9e
lea edx, [esp + 020h]
push edx
lea eax, [esp + 040h]
push eax
call near ptr _ZN7CGarage19FindDoorsWithGarageEPP7CObjectS2_
mov eax, dword ptr [esp + 03Ch]
test eax, eax
je short loc_5299a3
mov ecx, dword ptr [eax + 0170h]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_529973
add eax, 030h
jmp short loc_529976
loc_529973:
lea eax, [ecx + 4]
loc_529976:
mov edx, dword ptr [eax]
mov dword ptr [esp + 064h], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 068h], edx
mov dword ptr [esp + 06Ch], eax
call near ptr CPlaceable__GetMatrix
mov ecx, dword ptr [eax]
mov dword ptr [esp + 014h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 018h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 01Ch], eax
loc_5299a3:
mov eax, dword ptr [esp + 020h]
test eax, eax
je short loc_5299f1
mov ecx, dword ptr [eax + 0170h]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_5299bd
add eax, 030h
jmp short loc_5299c0
loc_5299bd:
lea eax, [ecx + 4]
loc_5299c0:
mov edx, dword ptr [eax]
mov dword ptr [esp + 024h], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 028h], edx
mov dword ptr [esp + 02Ch], eax
call near ptr CPlaceable__GetMatrix
mov ecx, dword ptr [eax]
mov dword ptr [esp + 014h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 018h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 01Ch], eax
mov eax, dword ptr [esp + 020h]
loc_5299f1:
mov ecx, dword ptr [esp + 03Ch]
test ecx, ecx
je near ptr loc_529a91
test eax, eax
je short loc_529a74
fld dword ptr [esp + 024h]
fsub dword ptr [esp + 064h]
fld dword ptr [esp + 028h]
fsub dword ptr [esp + 068h]
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 06Ch]
fstp dword ptr [esp + 02Ch]
fxch st(1)
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 040h]
fmul dword ptr ds:[unk_858b8c]
fld dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_858b8c]
fld dword ptr [esp + 040h]
fadd dword ptr [esp + 064h]
fstp dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 024h]
fxch st(1)
mov dword ptr [esp + 040h], ecx
fadd dword ptr [esp + 068h]
fstp dword ptr [esp + 028h]
mov edx, dword ptr [esp + 028h]
fadd dword ptr [esp + 06Ch]
mov dword ptr [esp + 044h], edx
fstp dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 02Ch]
mov dword ptr [esp + 048h], eax
jmp near ptr loc_529b26
loc_529a74:
mov ecx, dword ptr [esp + 064h]
mov edx, dword ptr [esp + 068h]
mov eax, dword ptr [esp + 06Ch]
mov dword ptr [esp + 040h], ecx
mov dword ptr [esp + 044h], edx
mov dword ptr [esp + 048h], eax
jmp near ptr loc_529b26
loc_529a91:
test eax, eax
je short loc_529aaf
mov ecx, dword ptr [esp + 024h]
mov edx, dword ptr [esp + 028h]
mov eax, dword ptr [esp + 02Ch]
mov dword ptr [esp + 040h], ecx
mov dword ptr [esp + 044h], edx
mov dword ptr [esp + 048h], eax
jmp short loc_529b26
loc_529aaf:
fld dword ptr [esp + 088h]
mov ecx, dword ptr [esp + 088h]
fsub dword ptr [esp + 050h]
mov eax, dword ptr [esp + 090h]
mov edx, dword ptr [esp + 08Ch]
mov dword ptr [esp + 040h], ecx
fstp dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 024h]
fld dword ptr [esp + 08Ch]
mov dword ptr [esp + 048h], eax
fsub dword ptr [esp + 054h]
mov dword ptr [esp + 044h], edx
mov dword ptr [esp + 014h], ecx
lea ecx, [esp + 014h]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 090h]
mov edx, dword ptr [esp + 028h]
fsub dword ptr [esp + 058h]
mov dword ptr [esp + 018h], edx
fstp dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 02Ch]
mov dword ptr [esp + 01Ch], eax
mov dword ptr [esp + 01Ch], 0
call near ptr _ZN7CVector9NormaliseEv
loc_529b26:
mov ecx, dword ptr ds:[unk_8ccf10]
push ecx
lea edx, [esp + 018h]
push edx
lea eax, [esp + 02Ch]
push eax
call near ptr CVector__Scale_0
push eax
lea ecx, [esp + 050h]
push ecx
lea edx, [esp + 078h]
push edx
call near ptr CVector__Add
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 050h], eax
fld dword ptr [esp + 050h]
fadd dword ptr ds:[unk_8ccf0c]
mov dword ptr [esp + 048h], ecx
add esp, 018h
lea ecx, [esp + 014h]
mov dword ptr [esp + 034h], edx
fstp dword ptr [esp + 038h]
push ecx
lea edx, [esp + 034h]
push edx
mov ecx, esi
mov dword ptr [esp + 01Ch], 0
mov dword ptr [esp + 020h], 0
mov dword ptr [esp + 024h], 0
call near ptr _ZN7CCamera26SetCamPositionForFixedModeERK7CVectorS2_
mov byte ptr [esi + 04Eh], 1
loc_529b9e:
call near ptr CGarages__CameraShouldBeOutside
test al, al
jne short loc_529baf
mov al, byte ptr [esp + 011h]
test al, al
je short loc_529bdc
loc_529baf:
cmp byte ptr [esi + 02Bh], 1
jne short loc_529bdc
cmp byte ptr [esi + 04Eh], 1
jne short loc_529bdc
mov eax, dword ptr [esi + 081Ch]
test eax, eax
jne short loc_529bcd
mov al, byte ptr [esp + 011h]
test al, al
je short loc_529bf4
loc_529bcd:
mov word ptr ds:[currentCamMode], 0Fh
mov byte ptr [esi + 026h], 1
jmp short loc_529bf4
loc_529bdc:
mov al, byte ptr [esi + 026h]
test al, al
je short loc_529beb
mov byte ptr [esi + 028h], 1
mov byte ptr [esi + 026h], 0
loc_529beb:
mov word ptr ds:[currentCamMode], 4
loc_529bf4:
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad9GetTargetEv
test al, al
jne short loc_529c48
mov ax, word ptr [esi + 0830h]
test ax, ax
je short loc_529c48
db 066h,03Dh,02Dh,00h ; cmp ax, 0x2d
je short loc_529c48
db 066h,03Dh,037h,00h ; cmp ax, 0x37
je short loc_529c48
db 066h,03Dh,041h,00h ; cmp ax, 0x41
je short loc_529c48
db 066h,03Dh,02Eh,00h ; cmp ax, 0x2e
jne short loc_529c41
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 0FCh]
add esp, 4
test ecx, ecx
jne short loc_529c48
loc_529c41:
mov ecx, esi
call near ptr _ZN7CCamera21ClearPlayerWeaponModeEv
loc_529c48:
mov di, word ptr [esi + 0824h]
test di, di
je short loc_529c5d
mov word ptr ds:[currentCamMode], di
jmp short loc_529c64
loc_529c5d:
mov di, word ptr ds:[currentCamMode]
loc_529c64:
mov bp, word ptr [esi + 0830h]
test bp, bp
je near ptr loc_52a002
mov al, byte ptr [esp + 011h]
test al, al
jne near ptr loc_52a002
cmp bp, 7
je near ptr loc_52a086
cmp bp, 8
je near ptr loc_52a086
cmp bp, 033h
je near ptr loc_52a086
cmp bp, 022h
je near ptr loc_52a086
cmp bp, 02Dh
je near ptr loc_52a086
cmp bp, 02Eh
je near ptr loc_52a086
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
lea ebx, [eax + esi*1]
lea ecx, [ebx + 0174h]
call near ptr sub_509dc0
test al, al
jne near ptr loc_52a086
cmp di, 025h
je near ptr loc_52a002
mov byte ptr [esp + 012h], al
mov eax, dword ptr [esi + 0958h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_529cfc
lea eax, [ecx + 030h]
jmp short loc_529cff
loc_529cfc:
add eax, 4
loc_529cff:
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 024h], ecx
lea ecx, [esp + 024h]
mov dword ptr [esp + 028h], edx
push ecx
lea edx, [esi + 0854h]
mov dword ptr [esp + 030h], eax
push edx
lea eax, [esp + 01Ch]
push eax
call near ptr CVector__Sub
lea ecx, [esp + 030h]
push ecx
add ebx, 0310h
lea edx, [esp + 050h]
push ebx
push edx
call near ptr CVector__Sub
push -1
mov dword ptr [esp + 03Ch], 0
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 071Ch]
add esp, 01Ch
test ecx, ecx
jne short loc_529d77
push -1
call near ptr _Z13FindPlayerPedi
mov eax, dword ptr [eax + 0480h]
mov cl, byte ptr [eax + 034h]
add esp, 4
test cl, 8
je near ptr loc_529ffb
loc_529d77:
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 071Ch]
add esp, 4
test ecx, ecx
je short loc_529deb
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 071Ch]
mov dl, byte ptr [ecx + 036h]
and dl, 7
add esp, 4
cmp dl, 3
jne short loc_529deb
push -1
call near ptr _Z13FindPlayerPedi
mov eax, dword ptr [eax + 071Ch]
mov ecx, dword ptr [eax + 0530h]
add esp, 4
cmp ecx, 037h
je short loc_529ddc
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 071Ch]
mov eax, dword ptr [ecx + 0530h]
add esp, 4
cmp eax, 036h
jne short loc_529deb
loc_529ddc:
mov edx, dword ptr ds:[unk_8ccf08]
mov byte ptr [esp + 012h], 1
mov dword ptr [esp + 020h], edx
loc_529deb:
fld dword ptr [esp + 018h]
mov eax, dword ptr [esp + 044h]
fmul dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 040h]
fld dword ptr [esp + 014h]
push eax
fmul dword ptr [esp + 018h]
push ecx
faddp st(1), st(0)
fsqrt
fstp dword ptr [esp + 080h]
call near ptr _ZN8CGeneral11GetATanOfXYEff
fstp dword ptr [esp + 044h]
mov edx, dword ptr [esp + 020h]
mov eax, dword ptr [esp + 01Ch]
push edx
push eax
call near ptr _ZN8CGeneral11GetATanOfXYEff
fstp st(0)
mov di, word ptr [esi + 0830h]
add esp, 010h
cmp di, 035h
mov word ptr ds:[currentCamMode], di
mov dword ptr [esp + 074h], 0
jne near ptr loc_529ef0
mov al, byte ptr [esp + 012h]
test al, al
je near ptr loc_52a07a
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 071Ch]
add esp, 4
test ecx, ecx
je short loc_529ee9
mov al, byte ptr [esi + 058h]
test al, al
je short loc_529e89
movzx ecx, byte ptr [esi + 059h]
imul ecx, ecx, 0238h
cmp word ptr [ecx + esi*1 + 0180h], 023h
jne short loc_529ee9
loc_529e89:
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
mov edi, 023h
cmp word ptr [edx + esi*1 + 0180h], di
jne short loc_529ec5
push -1
call near ptr _Z13FindPlayerPedi
mov eax, dword ptr [eax + 071Ch]
mov cl, byte ptr [eax + 036h]
and cl, 7
add esp, 4
cmp cl, 3
jne short loc_529ec5
fld dword ptr ds:[unk_8ccf04]
jmp short loc_529ec9
loc_529ec5:
fld dword ptr [esp + 020h]
loc_529ec9:
fld dword ptr [esp + 078h]
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_529ee9
mov dword ptr [esp + 074h], 040B33333h
mov word ptr ds:[currentCamMode], di
jmp short loc_529efa
loc_529ee9:
mov di, word ptr ds:[currentCamMode]
loc_529ef0:
cmp di, 023h
jne near ptr loc_52a07a
loc_529efa:
mov al, byte ptr ds:[unk_b7013d]
test al, al
jne near ptr loc_52a002
mov ecx, dword ptr [esi + 0958h]
mov dword ptr [esp + 020h], 0
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_529f21
add eax, 030h
jmp short loc_529f24
loc_529f21:
lea eax, [ecx + 4]
loc_529f24:
fld dword ptr [esp + 03Ch]
mov edx, dword ptr [eax]
fcos
mov dword ptr [esp + 014h], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 018h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 01Ch], eax
fmul dword ptr [esp + 074h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 03Ch]
fsin
fmul dword ptr [esp + 074h]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
fadd dword ptr ds:[unk_863264]
fstp dword ptr [esp + 01Ch]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_529f76
add eax, 030h
jmp short loc_529f79
loc_529f76:
lea eax, [ecx + 4]
loc_529f79:
push 0
push 1
push 1
push 0
push 1
push 0
push 0
push 1
lea ecx, [esp + 040h]
push ecx
lea edx, [esp + 0BCh]
push edx
lea ecx, [esp + 03Ch]
push ecx
push eax
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
lea edx, [esp + 014h]
je short loc_529fcf
push edx
lea eax, [esp + 09Ch]
mov dword ptr [esp + 018h], 0
mov dword ptr [esp + 01Ch], 0
mov dword ptr [esp + 020h], 0
push eax
jmp short loc_529fed
loc_529fcf:
lea ecx, [esp + 024h]
push ecx
mov dword ptr [esp + 028h], 0
mov dword ptr [esp + 02Ch], 0
mov dword ptr [esp + 030h], 0
push edx
loc_529fed:
mov ecx, esi
call near ptr _ZN7CCamera26SetCamPositionForFixedModeERK7CVectorS2_
mov byte ptr ds:[unk_b7013d], 1
loc_529ffb:
mov di, word ptr ds:[currentCamMode]
loc_52a002:
mov al, byte ptr [esi + 043h]
test al, al
je near ptr loc_52a0f8
mov eax, dword ptr ds:[_ZN6CWorld7PlayersE]
test eax, eax
je near ptr loc_52a0f8
mov ecx, dword ptr ds:[unk_b7cf28]
test ecx, ecx
je near ptr loc_52a0f8
mov edi, dword ptr [eax + 046Ch]
mov edx, 0100h
db 085h,0FAh ; test edx, edi
je near ptr loc_52a0ed
test dword ptr [ecx + 046Ch], edx
je near ptr loc_52a0ed
mov eax, dword ptr [eax + 058Ch]
test eax, eax
je near ptr loc_52a0ed
mov ecx, dword ptr [ecx + 058Ch]
test ecx, ecx
je near ptr loc_52a0ed
cmp eax, ecx
mov dword ptr [esi + 0958h], eax
jne short loc_52a0e7
mov cl, byte ptr [esi + 044h]
test cl, cl
je short loc_52a0e1
mov di, word ptr [esi + 048h]
jmp short loc_52a0f1
loc_52a07a:
mov byte ptr ds:[unk_b7013d], 0
jmp near ptr loc_52a002
loc_52a086:
movzx eax, byte ptr ds:[_ZN6CWorld13PlayerInFocusE]
imul eax, eax, 0190h
mov ecx, dword ptr [eax + _ZN6CWorld7PlayersE]
cmp dword ptr [ecx + 0530h], 018h
jne short loc_52a0d2
cmp di, 025h
je short loc_52a0d2
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
lea ecx, [edx + esi*1 + 0174h]
call near ptr sub_509dc0
test al, al
jne short loc_52a0d2
mov di, 4
mov word ptr ds:[currentCamMode], di
jmp near ptr loc_52a002
loc_52a0d2:
mov di, bp
mov word ptr ds:[currentCamMode], di
jmp near ptr loc_52a002
loc_52a0e1:
mov di, word ptr [esi + 04Ah]
jmp short loc_52a0f1
loc_52a0e7:
mov di, word ptr [esi + 046h]
jmp short loc_52a0f1
loc_52a0ed:
mov di, word ptr [esi + 04Ch]
loc_52a0f1:
mov word ptr ds:[currentCamMode], di
loc_52a0f8:
movzx eax, byte ptr ds:[_ZN6CWorld13PlayerInFocusE]
imul eax, eax, 0190h
mov eax, dword ptr [eax + _ZN6CWorld7PlayersE]
mov eax, dword ptr [eax + 0530h]
xor cl, cl
cmp eax, 03Fh
mov byte ptr [esp + 013h], cl
jne short loc_52a125
mov byte ptr ds:[unk_b7013c], 1
jmp short loc_52a13b
loc_52a125:
mov dl, byte ptr ds:[unk_b7013c]
test dl, dl
je short loc_52a13b
mov byte ptr [esp + 013h], 1
mov byte ptr ds:[unk_b7013c], 0
loc_52a13b:
cmp dword ptr ds:[unk_b70138], 03Fh
je short loc_52a168
cmp eax, 03Fh
jne short loc_52a168
mov edx, dword ptr [esi + 0B4h]
test edx, edx
jne short loc_52a164
mov edx, dword ptr [esi + 0958h]
mov dl, byte ptr [edx + 036h]
and dl, 7
cmp dl, 2
je short loc_52a16a
loc_52a164:
mov cl, 1
jmp short loc_52a16a
loc_52a168:
xor cl, cl
loc_52a16a:
cmp cl, 1
mov dword ptr ds:[unk_b70138], eax
jne short loc_52a195
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
mov di, 020h
mov dword ptr ds:[unk_b70134], 020h
mov byte ptr [eax + esi*1 + 017Eh], cl
jmp short loc_52a1a1
loc_52a195:
cmp eax, 03Fh
jne short loc_52a1a8
mov di, word ptr ds:[unk_b70134]
loc_52a1a1:
mov word ptr ds:[currentCamMode], di
loc_52a1a8:
movzx ecx, byte ptr ds:[_ZN6CWorld13PlayerInFocusE]
imul ecx, ecx, 0190h
mov edx, dword ptr [ecx + _ZN6CWorld7PlayersE]
cmp dword ptr [edx + 0530h], 037h
jne near ptr loc_52a2c7
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
mov byte ptr [esi + 02Fh], 0
mov ax, word ptr [eax + esi*1 + 0180h]
db 066h,03Dh,01Dh,00h ; cmp ax, 0x1d
je near ptr loc_52a2bc
db 066h,03Dh,020h,00h ; cmp ax, 0x20
jne short loc_52a1f6
mov di, ax
jmp near ptr loc_52a2c0
loc_52a1f6:
mov ebx, dword ptr [esi + 0958h]
mov cl, byte ptr [ebx + 036h]
and cl, 7
cmp cl, 3
jne near ptr loc_52a2aa
mov eax, dword ptr [ebx + 047Ch]
add eax, 0130h
xor ecx, ecx
mov dword ptr [esp + 03Ch], eax
mov dword ptr [esp + 020h], ecx
jmp short loc_52a226
loc_52a222:
mov eax, dword ptr [esp + 03Ch]
loc_52a226:
mov edi, dword ptr [eax + ecx*4]
test edi, edi
je short loc_52a298
mov eax, dword ptr [edi + 047Ch]
push 044Ch
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
je short loc_52a298
mov ebp, dword ptr [eax + 8]
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
cmp ebp, eax
jne short loc_52a298
mov eax, dword ptr [ebx + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_52a262
lea ecx, [ebx + 4]
loc_52a262:
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_52a26e
add eax, 030h
jmp short loc_52a271
loc_52a26e:
lea eax, [edi + 4]
loc_52a271:
push ecx
push eax
lea edx, [esp + 01Ch]
push edx
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858b90]
fnstsw ax
test ah, 5
jnp near ptr loc_52a4e3
loc_52a298:
mov ecx, dword ptr [esp + 020h]
inc ecx
cmp ecx, 010h
mov dword ptr [esp + 020h], ecx
jl near ptr loc_52a222
loc_52a2aa:
movzx ecx, byte ptr [esi + 059h]
imul ecx, ecx, 0238h
mov byte ptr [ecx + esi*1 + 017Eh], 1
loc_52a2bc:
mov di, 01Dh
loc_52a2c0:
mov word ptr ds:[currentCamMode], di
loc_52a2c7:
cmp byte ptr [esi + 030h], 1
jne near ptr loc_52a4aa
cmp di, 4
je short loc_52a323
cmp di, 022h
je short loc_52a323
cmp di, 7
je short loc_52a323
cmp di, 8
je short loc_52a323
cmp di, 033h
je short loc_52a323
cmp di, 02Eh
je short loc_52a323
cmp di, 0Bh
je short loc_52a323
cmp di, 01Ch
je short loc_52a323
cmp di, 023h
je short loc_52a323
cmp di, 012h
je short loc_52a323
cmp di, 3
je short loc_52a323
mov al, byte ptr ds:[_ZN7CCamera20m_bUseMouse3rdPersonE]
test al, al
jne short loc_52a323
mov ecx, esi
call near ptr _ZN7CCamera48SetCameraDirectlyBehindForFollowPed_CamOnAStringEv
loc_52a323:
movzx edx, byte ptr [esi + 059h]
mov ax, word ptr [esi + 0C38h]
imul edx, edx, 0238h
mov word ptr [edx + esi*1 + 0180h], ax
mov word ptr ds:[currentCamMode], ax
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
mov byte ptr [esi + 02Ah], 1
mov byte ptr [eax + esi*1 + 017Eh], 1
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
lea eax, [edx + esi*1 + 02C8h]
lea ecx, [esi + 0860h]
mov edx, dword ptr [ecx]
mov dword ptr [eax], edx
mov edx, dword ptr [ecx + 4]
mov dword ptr [eax + 4], edx
mov ecx, dword ptr [ecx + 8]
mov dword ptr [eax + 8], ecx
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
mov ecx, dword ptr [edx + esi*1 + 0390h]
test ecx, ecx
lea eax, [edx + esi*1 + 0390h]
je short loc_52a3a1
push eax
call near ptr _ZN7CEntity19CleanUpOldReferenceEPPS_
loc_52a3a1:
movzx eax, byte ptr [esi + 059h]
mov ecx, dword ptr [esi + 0958h]
imul eax, eax, 0238h
mov dword ptr [eax + esi*1 + 0390h], ecx
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
mov ecx, dword ptr [edx + esi*1 + 0390h]
lea eax, [edx + esi*1 + 0390h]
push eax
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
movzx ecx, byte ptr [esi + 059h]
imul ecx, ecx, 0238h
lea edx, [ecx + esi*1 + 02D4h]
lea eax, [esi + 086Ch]
mov ecx, dword ptr [eax]
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 8], eax
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
lea eax, [edx + esi*1 + 02E0h]
lea ecx, [esi + 0878h]
mov edx, dword ptr [ecx]
mov dword ptr [eax], edx
mov edx, dword ptr [ecx + 4]
mov dword ptr [eax + 4], edx
mov ecx, dword ptr [ecx + 8]
mov dword ptr [eax + 8], ecx
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
mov byte ptr [edx + esi*1 + 0176h], 0
movzx eax, byte ptr [esi + 059h]
lea ecx, [eax + 1]
and ecx, 080000001h
jns short loc_52a44a
dec ecx
or ecx, 0FFFFFFFEh
inc ecx
loc_52a44a:
imul ecx, ecx, 0238h
imul eax, eax, 0238h
lea edx, [ecx + esi*1 + 02ECh]
mov ecx, dword ptr [edx]
lea eax, [eax + esi*1 + 02ECh]
mov dword ptr [eax], ecx
mov ecx, dword ptr [edx + 4]
mov dword ptr [eax + 4], ecx
mov edx, dword ptr [edx + 8]
mov dword ptr [eax + 8], edx
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
mov byte ptr [esi + 030h], 0
mov byte ptr [eax + esi*1 + 017Eh], 1
mov ecx, dword ptr [esi + 0B8h]
mov edx, dword ptr [esi + 0CCh]
mov dword ptr [esi + 0C0h], ecx
mov dword ptr [esi + 0D4h], edx
mov byte ptr [esi + 058h], 0
mov byte ptr [esi + 04Fh], 0
loc_52a4aa:
mov al, byte ptr ds:[unk_ba6728]
test al, al
je short loc_52a4bc
mov word ptr ds:[currentCamMode], 9
loc_52a4bc:
mov eax, dword ptr [esi + 0958h]
test eax, eax
mov byte ptr [esp + 012h], 1
je short loc_52a50b
mov al, byte ptr [eax + 036h]
and al, 7
cmp al, 2
je short loc_52a4fe
cmp dword ptr [esi + 0C8h], 5
jne short loc_52a50b
mov byte ptr [esi + 02Eh], 1
jmp short loc_52a50b
loc_52a4e3:
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
mov di, 020h
mov byte ptr [eax + esi*1 + 017Eh], 1
jmp near ptr loc_52a2c0
loc_52a4fe:
cmp dword ptr [esi + 0B4h], 5
jne short loc_52a50b
mov byte ptr [esi + 02Fh], 1
loc_52a50b:
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_52a536
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 0590h]
add esp, 8
cmp ecx, 6
jne short loc_52a536
mov byte ptr [esi + 02Fh], 1
loc_52a536:
mov eax, dword ptr [esi + 0958h]
test eax, eax
je short loc_52a59c
mov cl, byte ptr [eax + 036h]
and cl, 7
cmp cl, 2
jne short loc_52a59c
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
test eax, eax
je short loc_52a59c
mov ecx, dword ptr [eax + 0530h]
cmp ecx, 03Fh
je short loc_52a569
cmp ecx, 037h
jne short loc_52a59c
loc_52a569:
mov byte ptr [esi + 02Eh], 0
mov eax, dword ptr [eax + 0530h]
cmp eax, 03Fh
mov byte ptr [esp + 012h], 0
jne short loc_52a58a
mov dx, 020h
mov word ptr ds:[currentCamMode], dx
jmp short loc_52a5a3
loc_52a58a:
cmp eax, 037h
jne short loc_52a59c
mov dx, 01Dh
mov word ptr ds:[currentCamMode], dx
jmp short loc_52a5a3
loc_52a59c:
mov dx, word ptr ds:[currentCamMode]
loc_52a5a3:
cmp byte ptr [esi + 034h], 1
je near ptr loc_52a673
cmp dx, 01Dh
je near ptr loc_52a673
cmp dx, 017h
je near ptr loc_52a673
cmp dx, 01Ch
je near ptr loc_52a673
cmp dx, 0Bh
je near ptr loc_52a673
cmp dx, 7
je near ptr loc_52a673
cmp dx, 023h
je near ptr loc_52a673
cmp dx, 8
je near ptr loc_52a673
cmp dx, 033h
je short loc_52a673
cmp dx, 020h
je short loc_52a673
cmp dx, 021h
je short loc_52a673
cmp dx, 022h
je short loc_52a673
cmp dx, 024h
je short loc_52a673
cmp dx, 027h
je short loc_52a673
cmp dx, 028h
je short loc_52a673
cmp dx, 034h
je short loc_52a673
cmp dx, 02Ah
je short loc_52a673
cmp dx, 02Bh
je short loc_52a673
cmp dx, 029h
je short loc_52a673
cmp dx, 02Dh
je short loc_52a673
cmp dx, 02Eh
je short loc_52a673
mov eax, dword ptr [esi + 0B0h]
mov ebp, 1
cmp eax, ebp
je short loc_52a673
mov al, byte ptr [esi + 028h]
test al, al
jne short loc_52a673
mov al, byte ptr [esi + 026h]
test al, al
jne short loc_52a673
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
cmp word ptr [eax + esi*1 + 0180h], 01Dh
jne short loc_52a67d
loc_52a673:
mov byte ptr [esp + 012h], 0
mov ebp, 1
loc_52a67d:
mov al, byte ptr [esi + 0CF0h]
test al, al
je short loc_52a690
mov byte ptr [esi + 02Fh], 1
mov byte ptr [esp + 012h], 1
loc_52a690:
mov al, byte ptr [esi + 02Eh]
test al, al
je short loc_52a6a2
cmp byte ptr [esp + 012h], 1
je near ptr loc_52a757
loc_52a6a2:
mov al, byte ptr [esi + 02Fh]
test al, al
je near ptr loc_52a73b
cmp byte ptr [esp + 012h], 1
jne near ptr loc_52a73b
mov byte ptr ds:[_ZN12CPostEffects30m_bSpeedFXUserFlagCurrentFrameE], 0
mov ecx, dword ptr [esi + 0958h]
mov al, byte ptr [ecx + 036h]
and al, 7
cmp al, 2
jne near ptr loc_52a757
mov edi, dword ptr [ecx + 0594h]
cmp edi, 4
jne short loc_52a6ed
mov ecx, esi
call near ptr _ZN7CCamera28ProcessObbeCinemaCameraPlaneEv
mov dx, word ptr ds:[currentCamMode]
jmp short loc_52a757
loc_52a6ed:
call near ptr _ZNK8CVehicle20GetVehicleAppearanceEv
cmp eax, 3
mov ecx, esi
jne short loc_52a707
call near ptr _ZN7CCamera27ProcessObbeCinemaCameraHeliEv
mov dx, word ptr ds:[currentCamMode]
jmp short loc_52a757
loc_52a707:
cmp edi, 5
jne short loc_52a71a
call near ptr _ZN7CCamera27ProcessObbeCinemaCameraBoatEv
mov dx, word ptr ds:[currentCamMode]
jmp short loc_52a757
loc_52a71a:
cmp edi, 6
jne short loc_52a72d
call near ptr _ZN7CCamera28ProcessObbeCinemaCameraTrainEv
mov dx, word ptr ds:[currentCamMode]
jmp short loc_52a757
loc_52a72d:
call near ptr _ZN7CCamera26ProcessObbeCinemaCameraCarEv
mov dx, word ptr ds:[currentCamMode]
jmp short loc_52a757
loc_52a73b:
mov cl, byte ptr [esi + 026h]
test cl, cl
je short loc_52a74b
test al, al
je short loc_52a74b
mov byte ptr [esp + 010h], 1
loc_52a74b:
mov byte ptr [esp + 012h], 0
mov byte ptr ds:[unk_b6ec2d], 0
loc_52a757:
cmp byte ptr [esi + 02Bh], 1
jne near ptr loc_52b215
cmp dx, bp
je short loc_52a7c5
cmp dx, 010h
je short loc_52a7c5
cmp dx, 025h
je short loc_52a7c5
cmp dx, 012h
je short loc_52a7a6
cmp dx, 016h
je short loc_52a7a6
cmp dx, 0Fh
jne short loc_52a7ca
movzx ecx, byte ptr [esi + 059h]
imul ecx, ecx, 0238h
cmp word ptr [ecx + esi*1 + 0180h], bp
jne near ptr loc_52a994
mov byte ptr [esp + 010h], 1
jmp near ptr loc_52a994
loc_52a7a6:
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
movsx eax, word ptr [eax + esi*1 + 0180h]
dec eax
je short loc_52a7c5
sub eax, 0Fh
je short loc_52a7c5
sub eax, 015h
jne short loc_52a7ca
loc_52a7c5:
mov byte ptr [esp + 010h], 1
loc_52a7ca:
cmp dx, 035h
je short loc_52a7e0
cmp dx, 037h
je short loc_52a7e0
cmp dx, 041h
jne near ptr loc_52a958
loc_52a7e0:
mov eax, dword ptr [esi + 0958h]
test eax, eax
je near ptr loc_52a958
mov cl, byte ptr [eax + 036h]
and cl, 7
cmp cl, 3
jne near ptr loc_52a958
mov ecx, dword ptr [eax + 047Ch]
xor bl, bl
call near ptr _ZNK16CPedIntelligence14GetTaskJetPackEv
test eax, eax
je short loc_52a810
mov bl, 1
loc_52a810:
cmp word ptr ds:[currentCamMode], 035h
jne near ptr loc_52a94c
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
cmp word ptr [edx + esi*1 + 0180h], 4
lea ebp, [edx + esi*1]
jne near ptr loc_52a94c
test bl, bl
jne near ptr loc_52a94c
mov edi, dword ptr [esi + 0958h]
mov eax, dword ptr [edi + 071Ch]
test eax, eax
je short loc_52a88b
mov ecx, dword ptr [edi + 014h]
test ecx, ecx
lea edx, [ecx + 030h]
jne short loc_52a85f
lea edx, [edi + 4]
loc_52a85f:
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_52a86b
lea eax, [ecx + 030h]
jmp short loc_52a86e
loc_52a86b:
add eax, 4
loc_52a86e:
push edx
push eax
lea eax, [esp + 01Ch]
push eax
call near ptr CVector__Sub
fld dword ptr [esp + 020h]
fchs
add esp, 0Ch
fld dword ptr [esp + 018h]
fpatan
jmp short loc_52a892
loc_52a88b:
mov ecx, edi
call near ptr _ZNK10CPlaceable10GetHeadingEv
loc_52a892:
fsub dword ptr ds:[unk_858fe4]
fld dword ptr [ebp + 0230h]
fadd dword ptr ds:[_Pi]
fld st(1)
fcompp
fnstsw ax
test ah, 041h
jne short loc_52a8b7
fsub dword ptr ds:[_twoPi]
jmp short loc_52a8d4
loc_52a8b7:
fld dword ptr [ebp + 0230h]
fsub dword ptr ds:[_Pi]
fld st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_52a8d4
fadd dword ptr ds:[_twoPi]
loc_52a8d4:
fsub dword ptr [ebp + 0230h]
fabs
fld dword ptr ds:[unk_8cc46c]
fmul dword ptr ds:[unk_8595ec]
fcompp
fnstsw ax
test ah, 5
jnp short loc_52a937
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_52a8fd
lea edi, [eax + 030h]
jmp short loc_52a900
loc_52a8fd:
add edi, 4
loc_52a900:
lea ecx, [esi + 09A4h]
push ecx
lea edx, [esp + 018h]
push edi
push edx
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
fld dword ptr ds:[unk_b6f0fc]
fadd dword ptr ds:[unk_858ca0]
fmul dword ptr ds:[unk_858ce8]
fcompp
fnstsw ax
test ah, 5
jp short loc_52a93c
loc_52a937:
mov byte ptr [esp + 010h], 1
loc_52a93c:
mov al, byte ptr ds:[_ZN7CCamera20m_bUseMouse3rdPersonE]
test al, al
je short loc_52a994
mov byte ptr [esp + 010h], 0
jmp short loc_52a994
loc_52a94c:
mov dx, word ptr ds:[currentCamMode]
mov byte ptr [esp + 010h], 1
loc_52a958:
cmp dx, 030h
jne short loc_52a976
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
mov ax, word ptr [eax + esi*1 + 0180h]
db 066h,03Dh,031h,00h ; cmp ax, 0x31
jmp short loc_52a992
loc_52a976:
cmp dx, 031h
jne short loc_52a994
movzx ecx, byte ptr [esi + 059h]
imul ecx, ecx, 0238h
mov ax, word ptr [ecx + esi*1 + 0180h]
db 066h,03Dh,030h,00h ; cmp ax, 0x30
loc_52a992:
jne short loc_52a9c5
loc_52a994:
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
mov ax, word ptr [edx + esi*1 + 0180h]
db 066h,03Dh,030h,00h ; cmp ax, 0x30
mov dx, word ptr ds:[currentCamMode]
jne short loc_52a9b9
cmp dx, 031h
jne short loc_52a9c5
loc_52a9b9:
db 066h,03Dh,031h,00h ; cmp ax, 0x31
jne short loc_52a9ca
cmp dx, 030h
je short loc_52a9ca
loc_52a9c5:
mov byte ptr [esp + 010h], 1
loc_52a9ca:
cmp dx, 1
jne short loc_52a9d6
db 066h,03Dh,025h,00h ; cmp ax, 0x25
jmp short loc_52a9e0
loc_52a9d6:
cmp dx, 025h
jne short loc_52a9f6
db 066h,03Dh,01h,00h ; cmp ax, 1
loc_52a9e0:
je short loc_52a9ec
db 066h,03Dh,01Dh,00h ; cmp ax, 0x1d
jne near ptr loc_52add6
loc_52a9ec:
mov byte ptr [esp + 010h], 0
jmp near ptr loc_52adcb
loc_52a9f6:
cmp dx, 010h
je short loc_52aa50
cmp dx, 7
je short loc_52aa50
cmp dx, 022h
je short loc_52aa50
cmp dx, 8
je short loc_52aa50
cmp dx, 033h
je short loc_52aa50
cmp dx, 027h
je short loc_52aa50
cmp dx, 028h
je short loc_52aa50
cmp dx, 034h
je short loc_52aa50
cmp dx, 02Ah
je short loc_52aa50
cmp dx, 02Bh
je short loc_52aa50
cmp dx, 029h
je short loc_52aa50
cmp dx, 02Dh
je short loc_52aa50
cmp dx, 020h
je short loc_52aa50
cmp dx, 021h
je short loc_52aa50
cmp dx, 02Eh
jne short loc_52aa65
loc_52aa50:
mov ecx, dword ptr [esi + 0958h]
mov cl, byte ptr [ecx + 036h]
and cl, 7
cmp cl, 3
je near ptr loc_52add1
loc_52aa65:
cmp dx, 0Fh
jne near ptr loc_52aaf3
cmp byte ptr [esi + 026h], 1
jne near ptr loc_52adcb
db 066h,03Dh,07h,00h ; cmp ax, 7
je short loc_52aad9
db 066h,03Dh,02Dh,00h ; cmp ax, 0x2d
je short loc_52aad9
db 066h,03Dh,08h,00h ; cmp ax, 8
je short loc_52aad9
db 066h,03Dh,033h,00h ; cmp ax, 0x33
je short loc_52aad9
db 066h,03Dh,022h,00h ; cmp ax, 0x22
je short loc_52aad9
db 066h,03Dh,025h,00h ; cmp ax, 0x25
je short loc_52aad9
mov cl, byte ptr [esp + 011h]
test cl, cl
jne short loc_52aad9
db 066h,03Dh,010h,00h ; cmp ax, 0x10
je short loc_52aad9
db 066h,03Dh,027h,00h ; cmp ax, 0x27
je short loc_52aad9
db 066h,03Dh,028h,00h ; cmp ax, 0x28
je short loc_52aad9
db 066h,03Dh,034h,00h ; cmp ax, 0x34
je short loc_52aad9
db 066h,03Dh,02Ah,00h ; cmp ax, 0x2a
je short loc_52aad9
db 066h,03Dh,02Bh,00h ; cmp ax, 0x2b
je short loc_52aad9
db 066h,03Dh,029h,00h ; cmp ax, 0x29
je short loc_52aad9
db 066h,03Dh,02Eh,00h ; cmp ax, 0x2e
jne near ptr loc_52add6
loc_52aad9:
mov eax, dword ptr [esi + 0958h]
test eax, eax
je near ptr loc_52add6
mov al, byte ptr [eax + 036h]
and al, 7
cmp al, 2
jmp near ptr loc_52adcf
loc_52aaf3:
cmp dx, 4
jne near ptr loc_52adb3
xor bl, bl
db 066h,03Dh,035h,00h ; cmp ax, 0x35
jne near ptr loc_52abcc
mov ecx, dword ptr [esi + 0958h]
call near ptr sub_5e88e0
test al, al
je near ptr loc_52abc5
mov edi, dword ptr [esi + 0958h]
test dword ptr [edi + 046Ch], 04000000h
jne near ptr loc_52abc5
mov ecx, edi
call near ptr _ZNK10CPlaceable10GetHeadingEv
fsub dword ptr ds:[unk_858fe4]
movzx ecx, byte ptr [esi + 059h]
imul ecx, ecx, 0238h
fld dword ptr [ecx + esi*1 + 0230h]
fadd dword ptr ds:[_Pi]
fld st(1)
fcompp
lea ecx, [ecx + esi*1 + 0230h]
fnstsw ax
test ah, 041h
jne short loc_52ab70
fsub dword ptr ds:[_twoPi]
jmp short loc_52ab89
loc_52ab70:
fld dword ptr [ecx]
fsub dword ptr ds:[_Pi]
fld st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_52ab89
fadd dword ptr ds:[_twoPi]
loc_52ab89:
fsub dword ptr [ecx]
fabs
fld dword ptr ds:[unk_8cc46c]
fmul dword ptr ds:[unk_8595ec]
fcompp
fnstsw ax
test ah, 5
jnp short loc_52abab
test byte ptr [edi + 046Ch], 1
jne short loc_52abad
loc_52abab:
mov bl, 1
loc_52abad:
mov al, byte ptr ds:[_ZN7CCamera20m_bUseMouse3rdPersonE]
test al, al
mov dx, word ptr ds:[currentCamMode]
je short loc_52abcc
xor bl, bl
mov byte ptr [esi + 028h], 1
jmp short loc_52abcc
loc_52abc5:
mov dx, word ptr ds:[currentCamMode]
loc_52abcc:
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
lea ecx, [eax + esi*1]
mov ax, word ptr [ecx + 0180h]
db 066h,03Dh,010h,00h ; cmp ax, 0x10
je short loc_52ac62
db 066h,03Dh,07h,00h ; cmp ax, 7
je short loc_52ac62
db 066h,03Dh,022h,00h ; cmp ax, 0x22
je short loc_52ac62
db 066h,03Dh,08h,00h ; cmp ax, 8
je short loc_52ac62
db 066h,03Dh,033h,00h ; cmp ax, 0x33
je short loc_52ac62
db 066h,03Dh,01Dh,00h ; cmp ax, 0x1d
je short loc_52ac62
db 066h,03Dh,020h,00h ; cmp ax, 0x20
je short loc_52ac62
db 066h,03Dh,021h,00h ; cmp ax, 0x21
je short loc_52ac62
db 066h,03Dh,01Eh,00h ; cmp ax, 0x1e
je short loc_52ac62
db 066h,03Dh,027h,00h ; cmp ax, 0x27
je short loc_52ac62
db 066h,03Dh,028h,00h ; cmp ax, 0x28
je short loc_52ac62
db 066h,03Dh,034h,00h ; cmp ax, 0x34
je short loc_52ac62
db 066h,03Dh,02Ah,00h ; cmp ax, 0x2a
je short loc_52ac62
db 066h,03Dh,02Bh,00h ; cmp ax, 0x2b
je short loc_52ac62
db 066h,03Dh,029h,00h ; cmp ax, 0x29
je short loc_52ac62
db 066h,03Dh,02Dh,00h ; cmp ax, 0x2d
je short loc_52ac62
db 066h,03Dh,01h,00h ; cmp ax, 1
je short loc_52ac62
db 066h,03Dh,025h,00h ; cmp ax, 0x25
je short loc_52ac62
db 066h,03Dh,02Eh,00h ; cmp ax, 0x2e
je short loc_52ac62
test bl, bl
jne short loc_52ac62
mov bl, byte ptr [esp + 013h]
test bl, bl
je near ptr loc_52add6
loc_52ac62:
mov bl, byte ptr [esi + 028h]
test bl, bl
jne near ptr loc_52add6
db 066h,03Dh,07h,00h ; cmp ax, 7
je short loc_52acbb
db 066h,03Dh,08h,00h ; cmp ax, 8
je short loc_52acbb
db 066h,03Dh,033h,00h ; cmp ax, 0x33
je short loc_52acbb
db 066h,03Dh,022h,00h ; cmp ax, 0x22
je short loc_52acbb
db 066h,03Dh,010h,00h ; cmp ax, 0x10
je short loc_52acbb
db 066h,03Dh,027h,00h ; cmp ax, 0x27
je short loc_52acbb
db 066h,03Dh,028h,00h ; cmp ax, 0x28
je short loc_52acbb
db 066h,03Dh,034h,00h ; cmp ax, 0x34
je short loc_52acbb
db 066h,03Dh,02Ah,00h ; cmp ax, 0x2a
je short loc_52acbb
db 066h,03Dh,02Bh,00h ; cmp ax, 0x2b
je short loc_52acbb
db 066h,03Dh,029h,00h ; cmp ax, 0x29
je short loc_52acbb
db 066h,03Dh,02Dh,00h ; cmp ax, 0x2d
je short loc_52acbb
db 066h,03Dh,02Eh,00h ; cmp ax, 0x2e
jne short loc_52acef
loc_52acbb:
mov edx, dword ptr [ecx + 0308h]
mov eax, dword ptr [ecx + 0304h]
push edx
push eax
call near ptr _ZN8CGeneral11GetATanOfXYEff
fsub dword ptr ds:[unk_858fe4]
mov ecx, dword ptr [esi + 0958h]
add esp, 8
fst dword ptr [ecx + 0558h]
mov edx, dword ptr [esi + 0958h]
fstp dword ptr [edx + 055Ch]
loc_52acef:
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
add eax, esi
mov byte ptr [esi + 037h], 1
cmp word ptr [eax + 0180h], 025h
mov byte ptr [esp + 010h], 1
jne near ptr loc_52ad98
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 014h]
add esp, 4
test ecx, ecx
je short loc_52ad28
lea eax, [ecx + 030h]
jmp short loc_52ad2b
loc_52ad28:
add eax, 4
loc_52ad2b:
movzx ecx, byte ptr [esi + 059h]
imul ecx, ecx, 0238h
push eax
lea edx, [ecx + esi*1 + 0310h]
push edx
lea eax, [esp + 01Ch]
push eax
call near ptr CVector__Sub
add esp, 0Ch
lea ecx, [esp + 014h]
mov dword ptr [esp + 01Ch], 0
call near ptr _ZN7CVector9NormaliseEv
push 03F800000h
push 03A83126Fh
mov dword ptr [esp + 01Ch], 03A83126Fh
mov dword ptr [esp + 020h], 03F800000h
call near ptr _ZN8CGeneral11GetATanOfXYEff
loc_52ad7b:
movzx ecx, byte ptr [esi + 059h]
mov dx, word ptr ds:[currentCamMode]
add esp, 8
imul ecx, ecx, 0238h
fstp dword ptr [ecx + esi*1 + 0210h]
jmp short loc_52add6
loc_52ad98:
mov edx, dword ptr [eax + 0308h]
mov eax, dword ptr [eax + 0304h]
push edx
push eax
call near ptr _ZN8CGeneral11GetATanOfXYEff
fadd dword ptr ds:[_Pi]
jmp short loc_52ad7b
loc_52adb3:
cmp dx, 026h
je short loc_52add1
cmp dx, 020h
je short loc_52add1
cmp dx, 021h
je short loc_52add1
cmp dx, 01Dh
je short loc_52add1
loc_52adcb:
db 066h,03Dh,01Dh,00h ; cmp ax, 0x1d
loc_52adcf:
jne short loc_52add6
loc_52add1:
mov byte ptr [esp + 010h], 1
loc_52add6:
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
mov bp, word ptr [eax + esi*1 + 0180h]
cmp dx, bp
lea edi, [eax + esi*1]
je short loc_52adff
mov eax, dword ptr [edi + 0390h]
test eax, eax
jne short loc_52adff
mov byte ptr [esp + 010h], 1
loc_52adff:
mov bl, byte ptr [esi + 026h]
test bl, bl
je near ptr loc_52aec8
mov eax, dword ptr [esi + 081Ch]
test eax, eax
je short loc_52ae46
mov al, byte ptr [eax + 04Ch]
cmp al, 2
je short loc_52ae23
cmp al, 3
je short loc_52ae23
cmp al, 4
jne short loc_52ae46
loc_52ae23:
mov eax, dword ptr [esi + 0958h]
mov cl, byte ptr [eax + 036h]
and cl, 7
cmp cl, 2
jne short loc_52ae46
cmp word ptr [eax + 022h], 01A7h
jne short loc_52ae46
cmp dx, bp
je short loc_52ae46
mov byte ptr [esp + 010h], 1
loc_52ae46:
mov ecx, dword ptr [edi + 0390h]
test ecx, ecx
je short loc_52aec8
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_52ae5c
add eax, 030h
jmp short loc_52ae5f
loc_52ae5c:
lea eax, [ecx + 4]
loc_52ae5f:
fld dword ptr [eax]
fsub dword ptr [esi + 086Ch]
fld dword ptr [eax + 4]
fsub dword ptr [esi + 0870h]
fld dword ptr [eax + 8]
mov eax, dword ptr [ecx + 014h]
test eax, eax
fsub dword ptr [esi + 0874h]
je short loc_52ae85
add eax, 030h
jmp short loc_52ae88
loc_52ae85:
lea eax, [ecx + 4]
loc_52ae88:
fld dword ptr [eax]
fsub dword ptr [edi + 0310h]
fld dword ptr [eax + 4]
fsub dword ptr [edi + 0314h]
fld dword ptr [eax + 8]
fsub dword ptr [edi + 0318h]
fxch st(2)
fmul st(0), st(5)
fxch st(2)
fmul st(0), st(3)
faddp st(2), st(0)
fmul st(0), st(3)
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 5
fstp st(0)
jp short loc_52aec8
mov byte ptr [esp + 010h], 1
loc_52aec8:
cmp dx, bp
je short loc_52aedc
mov al, byte ptr [esi + 058h]
test al, al
mov al, byte ptr [esp + 010h]
je short loc_52af23
cmp al, 1
je short loc_52af2b
loc_52aedc:
mov al, byte ptr [esi + 058h]
test al, al
je near ptr loc_52b1d1
cmp dx, bp
je near ptr loc_52b1d1
mov al, byte ptr [esi + 03Ah]
test al, al
jne near ptr loc_52b1b6
mov al, byte ptr [esi + 02Bh]
test al, al
je near ptr loc_52b1b6
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 014h]
add esp, 4
test ecx, ecx
je near ptr loc_52b110
lea eax, [ecx + 030h]
jmp near ptr loc_52b113
loc_52af23:
cmp al, 1
jne near ptr loc_52b0f8
loc_52af2b:
test bl, bl
je short loc_52af36
mov al, byte ptr [esi + 028h]
test al, al
je short loc_52af89
loc_52af36:
cmp dx, 4
je short loc_52af89
cmp dx, 022h
je short loc_52af89
cmp dx, 7
je short loc_52af89
cmp dx, 8
je short loc_52af89
cmp dx, 033h
je short loc_52af89
cmp dx, 02Eh
je short loc_52af89
cmp dx, 0Bh
je short loc_52af89
cmp dx, 010h
je short loc_52af89
cmp dx, 01Ch
je short loc_52af89
cmp dx, 023h
je short loc_52af89
mov al, byte ptr ds:[_ZN7CCamera20m_bUseMouse3rdPersonE]
test al, al
jne short loc_52af89
mov ecx, esi
call near ptr _ZN7CCamera48SetCameraDirectlyBehindForFollowPed_CamOnAStringEv
mov dx, word ptr ds:[currentCamMode]
loc_52af89:
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
mov word ptr [eax + esi*1 + 0180h], dx
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
lea eax, [edx + esi*1 + 02C8h]
lea ecx, [esi + 0860h]
mov edx, dword ptr [ecx]
mov byte ptr [esi + 02Ah], 1
mov dword ptr [eax], edx
mov edx, dword ptr [ecx + 4]
mov dword ptr [eax + 4], edx
mov ecx, dword ptr [ecx + 8]
mov dword ptr [eax + 8], ecx
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
mov ecx, dword ptr [edx + esi*1 + 0390h]
test ecx, ecx
lea eax, [edx + esi*1 + 0390h]
je short loc_52afe8
push eax
call near ptr _ZN7CEntity19CleanUpOldReferenceEPPS_
loc_52afe8:
movzx eax, byte ptr [esi + 059h]
mov ecx, dword ptr [esi + 0958h]
imul eax, eax, 0238h
mov dword ptr [eax + esi*1 + 0390h], ecx
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
mov ecx, dword ptr [edx + esi*1 + 0390h]
lea eax, [edx + esi*1 + 0390h]
push eax
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
movzx ecx, byte ptr [esi + 059h]
imul ecx, ecx, 0238h
lea edx, [ecx + esi*1 + 02D4h]
lea eax, [esi + 086Ch]
mov ecx, dword ptr [eax]
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 8], eax
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
lea eax, [edx + esi*1 + 02E0h]
lea ecx, [esi + 0878h]
mov edx, dword ptr [ecx]
mov dword ptr [eax], edx
mov edx, dword ptr [ecx + 4]
mov dword ptr [eax + 4], edx
mov ecx, dword ptr [ecx + 8]
mov dword ptr [eax + 8], ecx
movzx edx, byte ptr [esi + 059h]
mov al, byte ptr [esi + 02Ch]
imul edx, edx, 0238h
mov byte ptr [edx + esi*1 + 0176h], al
movzx eax, byte ptr [esi + 059h]
lea ecx, [eax + 1]
and ecx, 080000001h
jns short loc_52b093
dec ecx
or ecx, 0FFFFFFFEh
inc ecx
loc_52b093:
imul ecx, ecx, 0238h
imul eax, eax, 0238h
lea edx, [ecx + esi*1 + 02ECh]
mov ecx, dword ptr [edx]
lea eax, [eax + esi*1 + 02ECh]
mov dword ptr [eax], ecx
mov ecx, dword ptr [edx + 4]
mov dword ptr [eax + 4], ecx
mov edx, dword ptr [edx + 8]
mov dword ptr [eax + 8], edx
movzx edx, byte ptr [esi + 059h]
mov eax, dword ptr [esi + 0B8h]
imul edx, edx, 0238h
mov ecx, dword ptr [esi + 0CCh]
mov dword ptr [esi + 0C0h], eax
mov dword ptr [esi + 0D4h], ecx
mov byte ptr [esi + 058h], 0
mov byte ptr [esi + 04Fh], 0
mov byte ptr [esi + 032h], 0
mov byte ptr [edx + esi*1 + 017Eh], 1
jmp near ptr loc_52b4fb
loc_52b0f8:
mov al, byte ptr [esi + 03Ah]
test al, al
jne near ptr loc_52b4fb
push edx
mov ecx, esi
call near ptr sub_515200
jmp near ptr loc_52b4fb
loc_52b110:
add eax, 4
loc_52b113:
fld dword ptr [eax]
push -1
fsub dword ptr [esi + 09A4h]
fstp dword ptr [esp + 018h]
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 014h]
add esp, 4
test ecx, ecx
je short loc_52b135
lea eax, [ecx + 030h]
jmp short loc_52b138
loc_52b135:
add eax, 4
loc_52b138:
fld dword ptr [eax + 4]
push -1
fsub dword ptr [esi + 09A8h]
fstp dword ptr [esp + 01Ch]
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 014h]
add esp, 4
test ecx, ecx
je short loc_52b15b
lea eax, [ecx + 030h]
jmp short loc_52b15e
loc_52b15b:
add eax, 4
loc_52b15e:
fld dword ptr [eax + 8]
mov eax, dword ptr [esi + 0958h]
test eax, eax
fsub dword ptr [esi + 09ACh]
fstp dword ptr [esp + 01Ch]
je short loc_52b1ad
mov al, byte ptr [eax + 036h]
and al, 7
cmp al, 3
jne short loc_52b1ad
lea ecx, [esp + 014h]
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_863260]
fnstsw ax
test ah, 041h
jne short loc_52b1ad
mov dx, word ptr ds:[currentCamMode]
cmp dx, 0Bh
je short loc_52b1a7
cmp dx, 01Ch
jne short loc_52b1b6
loc_52b1a7:
mov byte ptr [esi + 03Ah], 1
jmp short loc_52b1b6
loc_52b1ad:
xor edx, edx
mov dx, word ptr ds:[currentCamMode]
loc_52b1b6:
cmp byte ptr [esi + 03Ah], 1
je near ptr loc_52b4fb
push edx
mov ecx, esi
mov byte ptr [esi + 04Fh], 1
call near ptr sub_515200
jmp near ptr loc_52b4fb
loc_52b1d1:
cmp dx, 0Fh
jne near ptr loc_52b4fb
mov ecx, dword ptr [esi + 0958h]
cmp ecx, dword ptr [edi + 0390h]
je near ptr loc_52b4fb
test bl, bl
je near ptr loc_52b4fb
test al, al
mov ecx, esi
push 0Fh
jne short loc_52b207
call near ptr sub_515200
jmp near ptr loc_52b4fb
loc_52b207:
mov byte ptr [esi + 04Fh], 1
call near ptr sub_515200
jmp near ptr loc_52b4fb
loc_52b215:
mov al, byte ptr [esi + 041h]
xor bl, bl
cmp al, 1
mov byte ptr [esp + 013h], bl
je short loc_52b22c
cmp byte ptr [esi + 042h], 1
jne near ptr loc_52b2d4
loc_52b22c:
cmp dx, 010h
jne short loc_52b251
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
cmp word ptr [eax + esi*1 + 0180h], dx
je near ptr loc_52b2d4
mov bl, 1
jmp near ptr loc_52b2d4
loc_52b251:
mov ax, word ptr [esi + 0830h]
db 066h,03Dh,07h,00h ; cmp ax, 7
je short loc_52b270
db 066h,03Dh,010h,00h ; cmp ax, 0x10
je short loc_52b270
db 066h,03Dh,08h,00h ; cmp ax, 8
je short loc_52b270
db 066h,03Dh,033h,00h ; cmp ax, 0x33
jne short loc_52b294
loc_52b270:
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad9GetTargetEv
test al, al
je short loc_52b294
mov al, byte ptr [esi + 042h]
test al, al
je short loc_52b294
mov bl, 1
mov byte ptr [esp + 013h], bl
jmp short loc_52b2cd
loc_52b294:
movzx ecx, byte ptr [esi + 059h]
imul ecx, ecx, 0238h
mov dx, word ptr [ecx + esi*1 + 0180h]
cmp dx, word ptr [esi + 0C38h]
je short loc_52b2cd
push 0
mov byte ptr [esi + 032h], 1
mov word ptr [esi + 0C3Ch], 2
call near ptr _ZN4CPad6GetPadEi
add esp, 4
and byte ptr [eax + 010Eh], 0FEh
loc_52b2cd:
mov dx, word ptr ds:[currentCamMode]
loc_52b2d4:
mov al, byte ptr [esi + 058h]
test al, al
jne short loc_52b30a
cmp byte ptr [esi + 032h], 1
jne short loc_52b306
cmp word ptr [esi + 0C3Ch], bp
jne short loc_52b306
xor eax, eax
mov ax, word ptr [esi + 0C38h]
mov ecx, esi
mov word ptr ds:[currentCamMode], ax
push eax
call near ptr sub_515200
jmp near ptr loc_52b4fb
loc_52b306:
test al, al
je short loc_52b339
loc_52b30a:
cmp byte ptr [esi + 032h], 1
jne short loc_52b349
cmp word ptr [esi + 0C3Ch], bp
jne short loc_52b339
xor eax, eax
mov ax, word ptr [esi + 0C38h]
mov ecx, esi
mov word ptr ds:[currentCamMode], ax
mov byte ptr [esi + 04Fh], 1
push eax
call near ptr sub_515200
jmp near ptr loc_52b4fb
loc_52b339:
cmp byte ptr [esi + 032h], 1
jne short loc_52b349
cmp word ptr [esi + 0C3Ch], 2
je short loc_52b351
loc_52b349:
test bl, bl
je near ptr loc_52b4fb
loc_52b351:
cmp byte ptr [esi + 041h], 1
mov byte ptr [esi + 058h], 0
mov byte ptr [esi + 04Fh], 0
jne short loc_52b379
cmp dx, 010h
jne short loc_52b379
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
mov word ptr [eax + esi*1 + 0180h], dx
jmp short loc_52b3b5
loc_52b379:
mov al, byte ptr [esp + 013h]
test al, al
je short loc_52b39c
movzx ecx, byte ptr [esi + 059h]
mov dx, word ptr [esi + 0830h]
imul ecx, ecx, 0238h
mov word ptr [ecx + esi*1 + 0180h], dx
jmp short loc_52b3b5
loc_52b39c:
movzx eax, byte ptr [esi + 059h]
mov cx, word ptr [esi + 0C38h]
imul eax, eax, 0238h
mov word ptr [eax + esi*1 + 0180h], cx
loc_52b3b5:
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
mov byte ptr [esi + 02Ah], 1
mov byte ptr [edx + esi*1 + 017Eh], 1
movzx ecx, byte ptr [esi + 059h]
imul ecx, ecx, 0238h
lea edx, [ecx + esi*1 + 02C8h]
lea eax, [esi + 0860h]
mov ecx, dword ptr [eax]
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 8], eax
movzx ecx, byte ptr [esi + 059h]
imul ecx, ecx, 0238h
lea eax, [ecx + esi*1 + 0390h]
mov ecx, dword ptr [eax]
test ecx, ecx
je short loc_52b40f
push eax
call near ptr _ZN7CEntity19CleanUpOldReferenceEPPS_
loc_52b40f:
movzx edx, byte ptr [esi + 059h]
mov eax, dword ptr [esi + 0958h]
imul edx, edx, 0238h
mov dword ptr [edx + esi*1 + 0390h], eax
movzx ecx, byte ptr [esi + 059h]
imul ecx, ecx, 0238h
lea eax, [ecx + esi*1 + 0390h]
mov ecx, dword ptr [eax]
push eax
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
lea ecx, [eax + esi*1 + 02D4h]
lea edx, [esi + 086Ch]
mov eax, dword ptr [edx]
mov dword ptr [ecx], eax
mov eax, dword ptr [edx + 4]
mov dword ptr [ecx + 4], eax
mov edx, dword ptr [edx + 8]
mov dword ptr [ecx + 8], edx
movzx ecx, byte ptr [esi + 059h]
imul ecx, ecx, 0238h
lea edx, [ecx + esi*1 + 02E0h]
lea eax, [esi + 0878h]
mov ecx, dword ptr [eax]
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 8], eax
movzx ecx, byte ptr [esi + 059h]
mov dl, byte ptr [esi + 02Ch]
imul ecx, ecx, 0238h
mov byte ptr [ecx + esi*1 + 0176h], dl
movzx eax, byte ptr [esi + 059h]
lea ecx, [eax + 1]
and ecx, 080000001h
jns short loc_52b4b5
dec ecx
or ecx, 0FFFFFFFEh
inc ecx
loc_52b4b5:
imul ecx, ecx, 0238h
imul eax, eax, 0238h
lea edx, [ecx + esi*1 + 02ECh]
mov ecx, dword ptr [edx]
lea eax, [eax + esi*1 + 02ECh]
mov dword ptr [eax], ecx
mov ecx, dword ptr [edx + 4]
mov dword ptr [eax + 4], ecx
mov edx, dword ptr [edx + 8]
mov dword ptr [eax + 8], edx
mov eax, dword ptr [esi + 0B8h]
mov ecx, dword ptr [esi + 0CCh]
mov byte ptr [esi + 02Ah], 1
mov dword ptr [esi + 0C0h], eax
mov dword ptr [esi + 0D4h], ecx
loc_52b4fb:
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
lea eax, [edx + esi*1 + 0390h]
mov byte ptr [esi + 032h], 0
cmp dword ptr [eax], 0
jne short loc_52b53b
mov ecx, dword ptr [esi + 0958h]
mov dword ptr [eax], ecx
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
mov ecx, dword ptr [edx + esi*1 + 0390h]
lea eax, [edx + esi*1 + 0390h]
push eax
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
loc_52b53b:
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
mov ax, word ptr [eax + esi*1 + 0180h]
db 066h,03Dh,011h,00h ; cmp ax, 0x11
je short loc_52b5a8
mov ecx, dword ptr [esi + 0958h]
mov dl, byte ptr [ecx + 036h]
and dl, 7
cmp dl, 3
jne short loc_52b58e
db 066h,03Dh,010h,00h ; cmp ax, 0x10
je short loc_52b5a8
db 066h,03Dh,07h,00h ; cmp ax, 7
je short loc_52b5a8
db 066h,03Dh,022h,00h ; cmp ax, 0x22
je short loc_52b5a8
db 066h,03Dh,02Eh,00h ; cmp ax, 0x2e
je short loc_52b5a8
db 066h,03Dh,02Dh,00h ; cmp ax, 0x2d
je short loc_52b5a8
db 066h,03Dh,08h,00h ; cmp ax, 8
je short loc_52b5a8
db 066h,03Dh,033h,00h ; cmp ax, 0x33
je short loc_52b5a8
loc_52b58e:
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 01Ch]
add eax, 01Ch
add esp, 4
or ecx, 080h
mov dword ptr [eax], ecx
jmp short loc_52b5f9
loc_52b5a8:
push -1
call near ptr _Z13FindPlayerPedi
mov cl, byte ptr [eax + 01Ch]
add esp, 4
test cl, cl
jns short loc_52b5f9
push -1
call near ptr _Z13FindPlayerPedi
mov ebp, dword ptr [eax + 01Ch]
add eax, 01Ch
and ebp, 0FFFFFF7Fh
push -1
mov dword ptr [eax], ebp
call near ptr _Z13FindPlayerPedi
mov eax, dword ptr [eax + 047Ch]
add esp, 8
push 0
mov ecx, eax
call near ptr _ZNK16CPedIntelligence11GetTaskHoldEb
test eax, eax
je short loc_52b5f9
mov eax, dword ptr [eax + 8]
test eax, eax
je short loc_52b5f9
and dword ptr [eax + 01Ch], 0FFFFFF7Fh
loc_52b5f9:
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
cmp word ptr [eax + esi*1 + 0180h], 0Fh
jne short loc_52b636
push -1
call near ptr _Z13FindPlayerPedi
movzx ecx, byte ptr ds:[unk_8cc380]
mov ebx, dword ptr [eax + 01Ch]
add eax, 01Ch
shl ecx, 7
xor ecx, ebx
and ecx, 080h
mov edx, ebx
add esp, 4
xor edx, ecx
mov dword ptr [eax], edx
loc_52b636:
mov al, byte ptr [esp + 012h]
xor bl, bl
test al, al
mov edi, 2
jne short loc_52b680
cmp dword ptr [esi + 0B0h], edi
jne short loc_52b680
mov ecx, esi
call near ptr _ZN7CCamera18RestoreWithJumpCutEv
mov bl, 1
push -1
mov byte ptr [esi + 01Ah], bl
call near ptr _Z13FindPlayerPedi
add esp, 4
test eax, eax
je short loc_52b680
mov eax, dword ptr [eax + 014h]
mov edx, dword ptr [eax + 014h]
mov eax, dword ptr [eax + 010h]
push edx
push eax
call near ptr _ZN8CGeneral11GetATanOfXYEff
fstp dword ptr [esi + 0120h]
add esp, 8
loc_52b680:
movzx ecx, byte ptr [esi + 059h]
imul ecx, ecx, 0238h
mov ax, word ptr [ecx + esi*1 + 0180h]
mov ecx, dword ptr [esp + 094h]
movsx edx, ax
cmp ecx, edx
jne short loc_52b6b0
test bl, bl
jne short loc_52b6b0
db 066h,03Dh,04h,00h ; cmp ax, 4
je short loc_52b6b0
db 066h,03Dh,012h,00h ; cmp ax, 0x12
jne short loc_52b71b
loc_52b6b0:
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad23CycleCameraModeJustDownEv
test al, al
je short loc_52b71b
cmp byte ptr ds:[_ZN7CReplay4ModeE], 1
je short loc_52b71b
cmp byte ptr [esi + 02Bh], 1
je short loc_52b6dc
cmp dword ptr [esi + 0B0h], edi
jne short loc_52b71b
loc_52b6dc:
mov al, byte ptr [esi + 03Dh]
test al, al
jne short loc_52b71b
cmp dword ptr [esi + 0B0h], edi
jne short loc_52b708
cmp byte ptr ds:[unk_b6ec34], 1
jne short loc_52b71b
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr [eax + 010Eh], 0
jne short loc_52b71b
loc_52b708:
push 03F800000h
push 0
mov ecx, offset AudioEngine
push 020h
call near ptr _ZN12CAudioEngine24ReportFrontendAudioEventEiff
loc_52b71b:
pop edi
pop esi
pop ebp
pop ebx
add esp, 0B4h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
