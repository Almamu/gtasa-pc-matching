.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern TheCamera:byte
extern TheText:byte
extern _?StyledText_3:byte
extern _Z13FindPlayerPedi:near
extern _ZN10CEntryExit33GetPositionRelativeToOutsideWorldER7CVector:near
extern _ZN10CGameLogic10UpdateSkipEv:near
extern _ZN10CGameLogic15TimeOfLastEventE:byte
extern _ZN10CGameLogic17MaxPlayerDistanceE:byte
extern _ZN10CGameLogic18RestorePedsWeaponsEP4CPed:near
extern _ZN10CGameLogic18n2PlayerPedInFocusE:byte
extern _ZN10CGameLogic20bLimitPlayerDistanceE:byte
extern _ZN10CGameLogic20f2PlayerStartHeadingE:byte
extern _ZN10CGameLogic20nPrintFocusHelpTimerE:byte
extern _ZN10CGameLogic22nPrintFocusHelpCounterE:byte
extern _ZN10CGameLogic23bPenaltyForDeathAppliesE:byte
extern _ZN10CGameLogic23vec2PlayerStartLocationE:byte
extern _ZN10CGameLogic24Remove2ndPlayerIfPresentEv:near
extern _ZN10CGameLogic24bPenaltyForArrestAppliesE:byte
extern _ZN10CGameLogic25SortOutStreamingAndMemoryERK7CVectorf:near
extern _ZN10CGameLogic29StopPlayerMovingFromDirectionEi7CVector:near
extern _ZN10CGameLogic36RestorePlayerStuffDuringResurrectionEP10CPlayerPed7CVectorf:near
extern _ZN10CGameLogic43SetPlayerWantedLevelForForbiddenTerritoriesEb:near
extern _ZN10CGameLogic8PassTimeEj:near
extern _ZN10CGameLogic9GameStateE:byte
extern _ZN10CPlayerPed15ClearAdrenalineEv:near
extern _ZN11CPlayerInfo10KillPlayerEv:near
extern _ZN11CPlayerInfo12ArrestPlayerEv:near
extern _ZN11CPlayerInfo6GetPosEv:near
extern _ZN11CPopulation24m_CountDownToPedsAtStartE:byte
extern _ZN11CReferences24RemoveReferencesToPlayerEv:near
extern _ZN11CTheScripts18IsPlayerOnAMissionEv:near
extern _ZN12CCutsceneMgr21ms_cutsceneProcessingE:byte
extern _ZN14CWeaponEffects15ClearCrossHairsEv:near
extern _ZN4CHud14SetHelpMessageEPcbbb:near
extern _ZN4CPad11StopShakingEs:near
extern _ZN4CPad6GetPadEi:near
extern _ZN4CPed12ClearWeaponsEv:near
extern _ZN4CPed3SayEtjfhhh:near
extern _ZN5CText3GetEPKc:near
extern _ZN6CStats17UpdateRespectStatEh:near
extern _ZN6CStats19UpdateSexAppealStatEv:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CTimer30m_snPreviousTimeInMillisecondsE:byte
extern _ZN6CWorld13PlayerInFocusE:byte
extern _ZN6CWorld26ClearExcitingStuffFromAreaERK7CVectorfh:near
extern _ZN6CWorld7PlayersE:byte
extern _ZN7CCamera13SetFadeColourEhhh:near
extern _ZN7CCamera13SetMotionBlurEiiiii:near
extern _ZN7CCamera4FadeEfs:near
extern _ZN7CEntity19CleanUpOldReferenceEPPS_:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CCarCtrl22CountDownToCarsAtStartE:byte
extern _ZN8CCarCtrl27ClearInterestingVehicleListEv:near
extern _ZN8CGarages29CloseHideOutGaragesBeforeSaveEv:near
extern _ZN8CRestart21bFadeInAfterNextDeathE:byte
extern _ZN8CRestart22bFadeInAfterNextArrestE:byte
extern _ZN8CRestart29FindClosestPoliceRestartPointE7CVectorPS0_Pf:near
extern _ZN8CRestart31FindClosestHospitalRestartPointE7CVectorPS0_Pf:near
extern _ZN8CVehicle15RemovePassengerEP4CPed:near
extern _ZN9CMessages13AddBigMessageEPtjt:near
extern _ZN9CMessages13ClearMessagesEh:near
extern _ZNK12CTaskManager21GetSimplestActiveTaskEv:near
extern _radToDeg:byte
extern aBusted:byte
extern aWrn1_2p:byte
extern aWrn2_2p:byte
extern aWrn_2p:byte
extern random:near
extern unk_858628:byte
extern unk_85989c:byte
extern unk_96a9b0:byte
extern unk_96a9b4:byte
extern unk_96ab24:byte
extern unk_b6f079:byte
extern unk_b6f154:byte
extern unk_b7cd9c:byte
extern unk_b7ce50:byte
extern unk_b7ce74:byte
extern unk_b7cedc:byte
extern unk_b7cee9:byte
extern unk_b7ceea:byte
extern unk_b7ceec:byte
extern unk_b7ceee:byte
extern unk_b7cf28:byte
public _ZN10CGameLogic6UpdateEv
public loc_442b0e
public loc_442b18
public loc_442b24
public loc_442b27
public loc_442b33
public loc_442b36
public loc_442b84
public loc_442bc8
public loc_442c37
public loc_442c6e
public loc_442c7c
public loc_442c9f
public loc_442ca8
public loc_442cb0
public loc_442cff
public loc_442d1e
public loc_442d8d
public loc_442daf
public loc_442df7
public loc_442e16
public loc_442e31
public loc_442e4c
public loc_442e59
public loc_442e9e
public loc_442ece
public loc_442ed4
public loc_442f22
public loc_442f25
public loc_442f4d
public loc_442fc5
public loc_443034
public loc_44303b
public loc_443047
public loc_44304a
public loc_4430c3
public loc_44310a
public loc_44314b
public loc_443152
public loc_44318f
public loc_4431a7
public loc_4431ae
public loc_4431b5
public loc_4431bc
public loc_4431c3
public loc_4431ca
public loc_4431cf
public loc_4431ea
public loc_443205
public loc_443212
public loc_443249
public loc_443279
public loc_44327f
public loc_4432cd
public loc_4432d0
public loc_4432f8
public loc_443370
public loc_4433cb
public loc_4433d2
public loc_4433de
public loc_4433e1
public loc_44345a
public loc_44349d
public loc_4434fd
public loc_44352e
public loc_443534
public loc_443578
public loc_44357b
public loc_4435a3
public loc_44361b
public loc_443669
public loc_443670
public loc_44367c
public loc_44367f
public loc_4436df
public loc_4436fd
public loc_443735
public loc_44373c
public loc_44374c
public loc_443753
public loc_44375c
public loc_44375f
public loc_44376c
public loc_44376f
public loc_443778
public loc_443781
public loc_44378a
public loc_443793
public loc_44379c
public loc_4437a5
public loc_4437ae
public loc_4437b6
public loc_4437f8
public loc_443801
public loc_44380a
public loc_443812
public loc_4438bc
public loc_4438c4
public loc_4438d4
.text segment byte public use32 'CODE'
_ZN10CGameLogic6UpdateEv:
sub esp, 04Ch
push ebx
push ebp
push esi
push edi
xor ebp, ebp
push ebp
call near ptr _ZN6CStats17UpdateRespectStatEh
call near ptr _ZN6CStats19UpdateSexAppealStatEv
push ebp
call near ptr _ZN10CGameLogic43SetPlayerWantedLevelForForbiddenTerritoriesEb
mov al, byte ptr ds:[_ZN12CCutsceneMgr21ms_cutsceneProcessingE]
add esp, 8
test al, al
db 0Fh,085h,0C2h,0Dh,00h,00h ; jne 0x4438bc
mov edx, dword ptr ds:[_ZN6CWorld7PlayersE]
cmp edx, ebp
je short loc_442b0e
mov ecx, dword ptr ds:[unk_b7cf28]
cmp ecx, ebp
jne short loc_442b18
loc_442b0e:
call near ptr _ZN10CGameLogic10UpdateSkipEv
jmp near ptr loc_442ca8
loc_442b18:
mov eax, dword ptr [ecx + 014h]
cmp eax, ebp
je short loc_442b24
lea ecx, [eax + 030h]
jmp short loc_442b27
loc_442b24:
add ecx, 4
loc_442b27:
mov eax, dword ptr [edx + 014h]
cmp eax, ebp
je short loc_442b33
add eax, 030h
jmp short loc_442b36
loc_442b33:
lea eax, [edx + 4]
loc_442b36:
fld dword ptr [eax]
fsub dword ptr [ecx]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fst dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_858628]
fnstsw ax
test ah, 041h
jne short loc_442b84
cmp byte ptr ds:[_ZN10CGameLogic9GameStateE], 3
je near ptr loc_442c7c
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov byte ptr ds:[_ZN10CGameLogic9GameStateE], 3
mov dword ptr ds:[_ZN10CGameLogic15TimeOfLastEventE], eax
jmp near ptr loc_442c7c
loc_442b84:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_85989c]
fnstsw ax
test ah, 041h
jne short loc_442bc8
fld dword ptr ds:[unk_96ab24]
fcomp dword ptr ds:[unk_85989c]
fnstsw ax
test ah, 041h
jp short loc_442bc8
push ebp
push ebp
push ebp
push offset aWrn_2p
mov ecx, offset TheText
call near ptr _ZN5CText3GetEPKc
push eax
call near ptr _ZN4CHud14SetHelpMessageEPcbbb
add esp, 010h
jmp near ptr loc_442c7c
loc_442bc8:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[_ZN10CGameLogic17MaxPlayerDistanceE]
fnstsw ax
test ah, 041h
jne near ptr loc_442c7c
cmp dword ptr ds:[_ZN10CGameLogic22nPrintFocusHelpCounterE], 5
jae near ptr loc_442c7c
fld dword ptr ds:[unk_96ab24]
fcomp dword ptr ds:[_ZN10CGameLogic17MaxPlayerDistanceE]
fnstsw ax
test ah, 041h
jp short loc_442c37
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
cmp ecx, dword ptr ds:[_ZN10CGameLogic20nPrintFocusHelpTimerE]
jbe short loc_442c7c
push ebp
push ebp
push ebp
push offset aWrn1_2p
mov ecx, offset TheText
call near ptr _ZN5CText3GetEPKc
push eax
call near ptr _ZN4CHud14SetHelpMessageEPcbbb
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add edx, 03A98h
mov dword ptr ds:[_ZN10CGameLogic20nPrintFocusHelpTimerE], edx
jmp short loc_442c6e
loc_442c37:
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
cmp eax, dword ptr ds:[_ZN10CGameLogic20nPrintFocusHelpTimerE]
jbe short loc_442c7c
push ebp
push ebp
push ebp
push offset aWrn2_2p
mov ecx, offset TheText
call near ptr _ZN5CText3GetEPKc
push eax
call near ptr _ZN4CHud14SetHelpMessageEPcbbb
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, 0EA60h
mov dword ptr ds:[_ZN10CGameLogic20nPrintFocusHelpTimerE], ecx
loc_442c6e:
mov eax, dword ptr ds:[_ZN10CGameLogic22nPrintFocusHelpCounterE]
add esp, 010h
inc eax
mov dword ptr ds:[_ZN10CGameLogic22nPrintFocusHelpCounterE], eax
loc_442c7c:
cmp dword ptr ds:[_ZN10CGameLogic18n2PlayerPedInFocusE], 2
je short loc_442c9f
cmp dword ptr ds:[_ZN10CGameLogic20nPrintFocusHelpTimerE], ebp
jbe short loc_442c9f
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add edx, 07530h
mov dword ptr ds:[_ZN10CGameLogic20nPrintFocusHelpTimerE], edx
loc_442c9f:
mov eax, dword ptr [esp + 014h]
mov dword ptr ds:[unk_96ab24], eax
loc_442ca8:
xor edi, edi
mov ebx, 03Fh
nop
loc_442cb0:
mov esi, edi
imul esi, esi, 0190h
add esi, offset _ZN6CWorld7PlayersE
mov eax, dword ptr [esi]
cmp eax, ebp
je near ptr loc_442d8d
mov cl, byte ptr [esi + 0DCh]
test cl, cl
jne near ptr loc_442d8d
mov ecx, dword ptr [eax + 047Ch]
add ecx, 4
call near ptr _ZNK12CTaskManager21GetSimplestActiveTaskEv
mov ecx, dword ptr [esi]
mov eax, dword ptr [ecx + 0530h]
cmp eax, 037h
je short loc_442cff
cmp eax, 036h
jne short loc_442d1e
test byte ptr [ecx + 0478h], 020h
je short loc_442d1e
loc_442cff:
call near ptr _ZN10CPlayerPed15ClearAdrenalineEv
mov ecx, esi
call near ptr _ZN11CPlayerInfo10KillPlayerEv
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov byte ptr ds:[_ZN10CGameLogic9GameStateE], 1
mov dword ptr ds:[_ZN10CGameLogic15TimeOfLastEventE], ecx
loc_442d1e:
mov ecx, dword ptr [esi]
cmp dword ptr [ecx + 0530h], ebx
jne short loc_442d8d
call near ptr _ZN10CPlayerPed15ClearAdrenalineEv
mov ecx, esi
call near ptr _ZN11CPlayerInfo12ArrestPlayerEv
mov ecx, dword ptr [esi]
push 1
push 1
push 1
push 03F800000h
push 08FCh
push 0Fh
call near ptr _ZN4CPed3SayEtjfhhh
cmp edi, 1
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov byte ptr ds:[_ZN10CGameLogic9GameStateE], 2
mov dword ptr ds:[_ZN10CGameLogic15TimeOfLastEventE], edx
jne short loc_442d8d
mov al, byte ptr ds:[_?StyledText_3]
test al, al
jne short loc_442d8d
push offset aBusted
mov ecx, offset TheText
call near ptr _ZN5CText3GetEPKc
push 2
push 01388h
push eax
call near ptr _ZN9CMessages13AddBigMessageEPtjt
add esp, 0Ch
loc_442d8d:
inc edi
cmp edi, 2
jl near ptr loc_442cb0
movzx eax, byte ptr ds:[_ZN10CGameLogic9GameStateE]
dec eax
cmp eax, 3
db 0Fh,087h,055h,09h,00h,00h ; ja 0x4436fd
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x4438c4]
dd offset loc_4438c4
loc_442daf:
call near ptr _ZN14CWeaponEffects15ClearCrossHairsEv
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov ecx, dword ptr ds:[_ZN10CGameLogic15TimeOfLastEventE]
sub eax, ecx
cmp eax, 0BB8h
db 0Fh,086h,031h,09h,00h,00h ; jbe 0x4436fd
mov eax, dword ptr ds:[_ZN6CTimer30m_snPreviousTimeInMillisecondsE]
sub eax, ecx
cmp eax, 0BB8h
ja short loc_442df7
push ebp
push ebp
push ebp
mov ecx, offset TheCamera
call near ptr _ZN7CCamera13SetFadeColourEhhh
push ebp
push 040000000h
mov ecx, offset TheCamera
call near ptr _ZN7CCamera4FadeEfs
loc_442df7:
mov al, byte ptr ds:[unk_b6f079]
test al, al
db 0Fh,085h,0F9h,08h,00h,00h ; jne 0x4436fd
mov edx, dword ptr ds:[_ZN6CWorld7PlayersE]
cmp edx, ebp
je short loc_442e16
cmp dword ptr ds:[unk_b7cf28], ebp
jne short loc_442e59
loc_442e16:
mov al, byte ptr ds:[_ZN10CGameLogic23bPenaltyForDeathAppliesE]
test al, al
je short loc_442e59
mov al, byte ptr ds:[unk_b7ceea]
test al, al
je short loc_442e31
mov byte ptr ds:[unk_b7ceea], 0
jmp short loc_442e59
loc_442e31:
mov eax, dword ptr ds:[unk_b7ce50]
cmp eax, ebp
jle short loc_442e4c
add eax, -064h
xor ecx, ecx
cmp eax, ebp
setl cl
dec ecx
and eax, ecx
mov dword ptr ds:[unk_b7ce50], eax
loc_442e4c:
mov ecx, edx
call near ptr _ZN4CPed12ClearWeaponsEv
mov edx, dword ptr ds:[_ZN6CWorld7PlayersE]
loc_442e59:
mov byte ptr ds:[unk_b7ce74], 0
mov byte ptr ds:[_ZN10CGameLogic9GameStateE], 0
mov eax, dword ptr [edx + 046Ch]
test ah, 1
je short loc_442ed4
mov ecx, dword ptr [edx + 058Ch]
cmp ecx, ebp
je short loc_442ed4
mov eax, dword ptr [ecx + 0460h]
cmp eax, edx
lea esi, [ecx + 0460h]
jne short loc_442ece
cmp eax, ebp
je short loc_442e9e
push esi
mov ecx, eax
call near ptr _ZN7CEntity19CleanUpOldReferenceEPPS_
mov edx, dword ptr ds:[_ZN6CWorld7PlayersE]
loc_442e9e:
mov edx, dword ptr [edx + 058Ch]
mov dword ptr [edx + 0460h], ebp
mov eax, dword ptr ds:[_ZN6CWorld7PlayersE]
mov eax, dword ptr [eax + 058Ch]
mov cl, byte ptr [eax + 036h]
and cl, 0F8h
cmp cl, 028h
je short loc_442ed4
mov dl, byte ptr [eax + 036h]
and dl, 7
or dl, 020h
mov byte ptr [eax + 036h], dl
jmp short loc_442ed4
loc_442ece:
push edx
call near ptr _ZN8CVehicle15RemovePassengerEP4CPed
loc_442ed4:
push ebp
call near ptr _ZN9CMessages13ClearMessagesEh
push ebp
push ebp
push 1
push ebp
call near ptr _ZN4CHud14SetHelpMessageEPcbbb
add esp, 014h
call near ptr _ZN8CCarCtrl27ClearInterestingVehicleListEv
call near ptr _ZN8CGarages29CloseHideOutGaragesBeforeSaveEv
push 1
push 0457A0000h
lea eax, [esp + 040h]
push eax
mov ecx, offset _ZN6CWorld7PlayersE
call near ptr _ZN11CPlayerInfo6GetPosEv
push eax
call near ptr _ZN6CWorld26ClearExcitingStuffFromAreaERK7CVectorfh
mov ecx, dword ptr ds:[_ZN6CWorld7PlayersE]
mov eax, dword ptr [ecx + 014h]
add esp, 0Ch
cmp eax, ebp
je short loc_442f22
add eax, 030h
jmp short loc_442f25
loc_442f22:
lea eax, [ecx + 4]
loc_442f25:
mov edx, dword ptr [eax]
mov dword ptr [esp + 020h], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 024h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 028h], eax
mov ecx, dword ptr [ecx + 078Ch]
cmp ecx, ebp
je short loc_442f4d
lea edx, [esp + 020h]
push edx
call near ptr _ZN10CEntryExit33GetPositionRelativeToOutsideWorldER7CVector
loc_442f4d:
lea eax, [esp + 010h]
push eax
mov eax, dword ptr [esp + 024h]
lea ecx, [esp + 030h]
push ecx
mov ecx, dword ptr [esp + 02Ch]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 03Ch]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
call near ptr _ZN8CRestart31FindClosestHospitalRestartPointE7CVectorPS0_Pf
mov eax, dword ptr ds:[_ZN6CWorld7PlayersE]
add esp, 014h
cmp eax, ebp
je short loc_442fc5
cmp dword ptr ds:[unk_b7cf28], ebp
je short loc_442fc5
fld dword ptr ds:[_ZN10CGameLogic20f2PlayerStartHeadingE]
mov ecx, dword ptr ds:[_ZN10CGameLogic23vec2PlayerStartLocationE]
fmul dword ptr ds:[_radToDeg]
mov edx, dword ptr ds:[unk_96a9b0]
mov eax, dword ptr ds:[unk_96a9b4]
push ebp
fstp dword ptr [esp + 014h]
mov dword ptr [esp + 030h], ecx
mov dword ptr [esp + 034h], edx
mov dword ptr [esp + 038h], eax
call near ptr _Z13FindPlayerPedi
push eax
call near ptr _ZN10CGameLogic18RestorePedsWeaponsEP4CPed
add esp, 8
loc_442fc5:
call near ptr _ZN10CGameLogic24Remove2ndPlayerIfPresentEv
push 02D0h
call near ptr _ZN10CGameLogic8PassTimeEj
movzx ecx, byte ptr ds:[_ZN6CWorld13PlayerInFocusE]
mov edx, dword ptr [esp + 014h]
imul ecx, ecx, 0190h
add esp, 4
push edx
mov edx, dword ptr [esp + 034h]
mov word ptr [ecx + unk_b7cedc], bp
mov ecx, dword ptr [esp + 030h]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 044h]
mov dword ptr [eax + 4], edx
mov edx, dword ptr ds:[_ZN6CWorld7PlayersE]
push edx
mov dword ptr [eax + 8], ecx
call near ptr _ZN10CGameLogic36RestorePlayerStuffDuringResurrectionEP10CPlayerPed7CVectorf
mov eax, dword ptr ds:[_ZN6CWorld7PlayersE]
mov ecx, dword ptr [eax + 014h]
add esp, 014h
cmp ecx, ebp
je short loc_443034
fld dword ptr [ecx + 010h]
fchs
fld dword ptr [ecx + 014h]
fpatan
fstp dword ptr [esp + 014h]
jmp short loc_44303b
loc_443034:
mov ecx, dword ptr [eax + 010h]
mov dword ptr [esp + 014h], ecx
loc_44303b:
mov ecx, dword ptr [eax + 014h]
cmp ecx, ebp
je short loc_443047
lea eax, [ecx + 030h]
jmp short loc_44304a
loc_443047:
add eax, 4
loc_44304a:
mov edx, dword ptr [esp + 014h]
push edx
push eax
call near ptr _ZN10CGameLogic25SortOutStreamingAndMemoryERK7CVectorf
add esp, 8
push ebp
push ebp
push ebp
push ebp
push ebp
mov ecx, offset TheCamera
mov dword ptr ds:[unk_b6f154], 0
call near ptr _ZN7CCamera13SetMotionBlurEiiiii
push ebp
push ebp
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad11StopShakingEs
call near ptr _ZN11CReferences24RemoveReferencesToPlayerEv
mov al, 0Ah
mov byte ptr ds:[_ZN8CCarCtrl22CountDownToCarsAtStartE], al
mov byte ptr ds:[_ZN11CPopulation24m_CountDownToPedsAtStartE], al
movzx eax, byte ptr ds:[_ZN6CWorld13PlayerInFocusE]
push eax
call near ptr _ZN4CPad6GetPadEi
mov word ptr [eax + 010Eh], bp
mov al, byte ptr ds:[_ZN8CRestart21bFadeInAfterNextDeathE]
add esp, 4
test al, al
db 0Fh,085h,028h,06h,00h,00h ; jne 0x4436df
mov byte ptr ds:[_ZN8CRestart21bFadeInAfterNextDeathE], 1
db 0E9h,03Ah,06h,00h,00h ; jmp 0x4436fd
loc_4430c3:
call near ptr _ZN14CWeaponEffects15ClearCrossHairsEv
mov esi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov eax, dword ptr ds:[_ZN10CGameLogic15TimeOfLastEventE]
sub esi, eax
cmp esi, 0BB8h
jbe short loc_44310a
mov ecx, dword ptr ds:[_ZN6CTimer30m_snPreviousTimeInMillisecondsE]
sub ecx, eax
cmp ecx, 0BB8h
ja short loc_44310a
push ebp
push ebp
push ebp
mov ecx, offset TheCamera
call near ptr _ZN7CCamera13SetFadeColourEhhh
push ebp
push 040000000h
mov ecx, offset TheCamera
call near ptr _ZN7CCamera4FadeEfs
loc_44310a:
call near ptr _ZN11CTheScripts18IsPlayerOnAMissionEv
test al, al
jne short loc_443152
mov al, byte ptr ds:[unk_b7ceec]
test al, al
jne short loc_443152
push 4
push ebp
call near ptr random
add esp, 8
test eax, eax
jne short loc_44314b
movzx eax, word ptr ds:[unk_b7ceee]
cdq
mov ecx, 01Ch
idiv ecx
mov byte ptr ds:[unk_b7ceec], 1
inc edx
mov word ptr ds:[unk_b7ceee], dx
jmp short loc_443152
loc_44314b:
mov byte ptr ds:[unk_b7ceec], 2
loc_443152:
cmp esi, 0FA0h
db 0Fh,082h,09Fh,05h,00h,00h ; jb 0x4436fd
mov al, byte ptr ds:[unk_b6f079]
test al, al
db 0Fh,085h,092h,05h,00h,00h ; jne 0x4436fd
mov esi, dword ptr ds:[_ZN6CWorld7PlayersE]
cmp esi, ebp
mov byte ptr ds:[unk_b7ce74], 0
mov byte ptr ds:[_ZN10CGameLogic9GameStateE], 0
je short loc_44318f
cmp dword ptr ds:[unk_b7cf28], ebp
db 0Fh,085h,083h,00h,00h,00h ; jne 0x443212
loc_44318f:
mov edx, dword ptr ds:[unk_b7cd9c]
mov eax, dword ptr [edx + 02Ch]
add eax, -2
cmp eax, 4
db 077h,02Ah ; ja 0x4431ca
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x4438d4]
dd offset loc_4438d4
loc_4431a7:
mov ecx, 0C8h
jmp short loc_4431cf
loc_4431ae:
mov ecx, 0190h
jmp short loc_4431cf
loc_4431b5:
mov ecx, 0258h
jmp short loc_4431cf
loc_4431bc:
mov ecx, 0384h
jmp short loc_4431cf
loc_4431c3:
mov ecx, 05DCh
jmp short loc_4431cf
loc_4431ca:
mov ecx, 064h
loc_4431cf:
mov al, byte ptr ds:[_ZN10CGameLogic24bPenaltyForArrestAppliesE]
test al, al
je short loc_443212
mov al, byte ptr ds:[unk_b7cee9]
test al, al
je short loc_4431ea
mov byte ptr ds:[unk_b7cee9], 0
jmp short loc_443212
loc_4431ea:
mov eax, dword ptr ds:[unk_b7ce50]
cmp eax, ebp
jle short loc_443205
sub eax, ecx
mov ecx, 0
sets cl
dec ecx
and eax, ecx
mov dword ptr ds:[unk_b7ce50], eax
loc_443205:
mov ecx, esi
call near ptr _ZN4CPed12ClearWeaponsEv
mov esi, dword ptr ds:[_ZN6CWorld7PlayersE]
loc_443212:
mov eax, dword ptr [esi + 046Ch]
test ah, 1
je short loc_44327f
mov ecx, dword ptr [esi + 058Ch]
cmp ecx, ebp
je short loc_44327f
mov eax, dword ptr [ecx + 0460h]
cmp eax, esi
lea edx, [ecx + 0460h]
jne short loc_443279
cmp eax, ebp
je short loc_443249
push edx
mov ecx, eax
call near ptr _ZN7CEntity19CleanUpOldReferenceEPPS_
mov esi, dword ptr ds:[_ZN6CWorld7PlayersE]
loc_443249:
mov edx, dword ptr [esi + 058Ch]
mov dword ptr [edx + 0460h], ebp
mov eax, dword ptr ds:[_ZN6CWorld7PlayersE]
mov eax, dword ptr [eax + 058Ch]
mov cl, byte ptr [eax + 036h]
and cl, 0F8h
cmp cl, 028h
je short loc_44327f
mov dl, byte ptr [eax + 036h]
and dl, 7
or dl, 020h
mov byte ptr [eax + 036h], dl
jmp short loc_44327f
loc_443279:
push esi
call near ptr _ZN8CVehicle15RemovePassengerEP4CPed
loc_44327f:
push ebp
call near ptr _ZN9CMessages13ClearMessagesEh
push ebp
push ebp
push 1
push ebp
call near ptr _ZN4CHud14SetHelpMessageEPcbbb
add esp, 014h
call near ptr _ZN8CCarCtrl27ClearInterestingVehicleListEv
call near ptr _ZN8CGarages29CloseHideOutGaragesBeforeSaveEv
push 1
push 0457A0000h
lea eax, [esp + 04Ch]
push eax
mov ecx, offset _ZN6CWorld7PlayersE
call near ptr _ZN11CPlayerInfo6GetPosEv
push eax
call near ptr _ZN6CWorld26ClearExcitingStuffFromAreaERK7CVectorfh
mov ecx, dword ptr ds:[_ZN6CWorld7PlayersE]
mov eax, dword ptr [ecx + 014h]
add esp, 0Ch
cmp eax, ebp
je short loc_4432cd
add eax, 030h
jmp short loc_4432d0
loc_4432cd:
lea eax, [ecx + 4]
loc_4432d0:
mov edx, dword ptr [eax]
mov dword ptr [esp + 020h], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 024h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 028h], eax
mov ecx, dword ptr [ecx + 078Ch]
cmp ecx, ebp
je short loc_4432f8
lea edx, [esp + 020h]
push edx
call near ptr _ZN10CEntryExit33GetPositionRelativeToOutsideWorldER7CVector
loc_4432f8:
lea eax, [esp + 010h]
push eax
mov eax, dword ptr [esp + 024h]
lea ecx, [esp + 030h]
push ecx
mov ecx, dword ptr [esp + 02Ch]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 03Ch]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
call near ptr _ZN8CRestart29FindClosestPoliceRestartPointE7CVectorPS0_Pf
mov eax, dword ptr ds:[_ZN6CWorld7PlayersE]
add esp, 014h
cmp eax, ebp
je short loc_443370
cmp dword ptr ds:[unk_b7cf28], ebp
je short loc_443370
fld dword ptr ds:[_ZN10CGameLogic20f2PlayerStartHeadingE]
mov ecx, dword ptr ds:[_ZN10CGameLogic23vec2PlayerStartLocationE]
fmul dword ptr ds:[_radToDeg]
mov edx, dword ptr ds:[unk_96a9b0]
mov eax, dword ptr ds:[unk_96a9b4]
push ebp
fstp dword ptr [esp + 014h]
mov dword ptr [esp + 030h], ecx
mov dword ptr [esp + 034h], edx
mov dword ptr [esp + 038h], eax
call near ptr _Z13FindPlayerPedi
push eax
call near ptr _ZN10CGameLogic18RestorePedsWeaponsEP4CPed
add esp, 8
loc_443370:
call near ptr _ZN10CGameLogic24Remove2ndPlayerIfPresentEv
push 02D0h
call near ptr _ZN10CGameLogic8PassTimeEj
mov ecx, dword ptr [esp + 014h]
mov eax, dword ptr [esp + 030h]
add esp, 4
push ecx
mov ecx, dword ptr [esp + 034h]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 044h]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr ds:[_ZN6CWorld7PlayersE]
push ecx
mov dword ptr [edx + 8], eax
call near ptr _ZN10CGameLogic36RestorePlayerStuffDuringResurrectionEP10CPlayerPed7CVectorf
mov eax, dword ptr ds:[_ZN6CWorld7PlayersE]
mov ecx, dword ptr [eax + 014h]
add esp, 014h
cmp ecx, ebp
je short loc_4433cb
fld dword ptr [ecx + 010h]
fchs
fld dword ptr [ecx + 014h]
fpatan
fstp dword ptr [esp + 014h]
jmp short loc_4433d2
loc_4433cb:
mov edx, dword ptr [eax + 010h]
mov dword ptr [esp + 014h], edx
loc_4433d2:
mov ecx, dword ptr [eax + 014h]
cmp ecx, ebp
je short loc_4433de
lea eax, [ecx + 030h]
jmp short loc_4433e1
loc_4433de:
add eax, 4
loc_4433e1:
mov ecx, dword ptr [esp + 014h]
push ecx
push eax
call near ptr _ZN10CGameLogic25SortOutStreamingAndMemoryERK7CVectorf
add esp, 8
push ebp
push ebp
push ebp
push ebp
push ebp
mov ecx, offset TheCamera
mov dword ptr ds:[unk_b6f154], 0
call near ptr _ZN7CCamera13SetMotionBlurEiiiii
push ebp
push ebp
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad11StopShakingEs
call near ptr _ZN11CReferences24RemoveReferencesToPlayerEv
movzx edx, byte ptr ds:[_ZN6CWorld13PlayerInFocusE]
mov al, 0Ah
push edx
mov byte ptr ds:[_ZN8CCarCtrl22CountDownToCarsAtStartE], al
mov byte ptr ds:[_ZN11CPopulation24m_CountDownToPedsAtStartE], al
call near ptr _ZN4CPad6GetPadEi
mov word ptr [eax + 010Eh], bp
mov al, byte ptr ds:[_ZN8CRestart22bFadeInAfterNextArrestE]
add esp, 4
test al, al
jne near ptr loc_4436df
mov byte ptr ds:[_ZN8CRestart22bFadeInAfterNextArrestE], 1
jmp near ptr loc_4436fd
loc_44345a:
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov ecx, dword ptr ds:[_ZN10CGameLogic15TimeOfLastEventE]
sub eax, ecx
cmp eax, 0BB8h
jbe near ptr loc_4436fd
mov eax, dword ptr ds:[_ZN6CTimer30m_snPreviousTimeInMillisecondsE]
sub eax, ecx
cmp eax, 0BB8h
ja short loc_44349d
push ebp
push ebp
push ebp
mov ecx, offset TheCamera
call near ptr _ZN7CCamera13SetFadeColourEhhh
push ebp
push 040000000h
mov ecx, offset TheCamera
call near ptr _ZN7CCamera4FadeEfs
loc_44349d:
mov al, byte ptr ds:[unk_b6f079]
test al, al
jne near ptr loc_4436fd
mov ecx, dword ptr ds:[_ZN6CWorld7PlayersE]
mov byte ptr ds:[unk_b7ce74], 0
mov byte ptr ds:[_ZN10CGameLogic9GameStateE], 0
mov eax, dword ptr [ecx + 046Ch]
test ah, 1
je short loc_443534
mov edx, ecx
mov ecx, dword ptr [edx + 058Ch]
cmp ecx, ebp
je short loc_443534
mov eax, dword ptr [ecx + 0460h]
mov esi, dword ptr ds:[_ZN6CWorld7PlayersE]
cmp eax, esi
lea edx, [ecx + 0460h]
jne short loc_44352e
cmp eax, ebp
je short loc_4434fd
push edx
mov ecx, eax
call near ptr _ZN7CEntity19CleanUpOldReferenceEPPS_
mov esi, dword ptr ds:[_ZN6CWorld7PlayersE]
loc_4434fd:
mov eax, dword ptr [esi + 058Ch]
mov dword ptr [eax + 0460h], ebp
mov ecx, dword ptr ds:[_ZN6CWorld7PlayersE]
mov eax, dword ptr [ecx + 058Ch]
mov dl, byte ptr [eax + 036h]
and dl, 0F8h
cmp dl, 028h
je short loc_443534
mov cl, byte ptr [eax + 036h]
and cl, 7
or cl, 020h
mov byte ptr [eax + 036h], cl
jmp short loc_443534
loc_44352e:
push esi
call near ptr _ZN8CVehicle15RemovePassengerEP4CPed
loc_443534:
push ebp
call near ptr _ZN9CMessages13ClearMessagesEh
add esp, 4
call near ptr _ZN8CCarCtrl27ClearInterestingVehicleListEv
call near ptr _ZN8CGarages29CloseHideOutGaragesBeforeSaveEv
push 1
push 0457A0000h
lea edx, [esp + 058h]
push edx
mov ecx, offset _ZN6CWorld7PlayersE
call near ptr _ZN11CPlayerInfo6GetPosEv
push eax
call near ptr _ZN6CWorld26ClearExcitingStuffFromAreaERK7CVectorfh
mov ecx, dword ptr ds:[_ZN6CWorld7PlayersE]
mov eax, dword ptr [ecx + 014h]
add esp, 0Ch
cmp eax, ebp
je short loc_443578
add eax, 030h
jmp short loc_44357b
loc_443578:
lea eax, [ecx + 4]
loc_44357b:
mov edx, dword ptr [eax]
mov dword ptr [esp + 020h], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 024h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 028h], eax
mov ecx, dword ptr [ecx + 078Ch]
cmp ecx, ebp
je short loc_4435a3
lea edx, [esp + 020h]
push edx
call near ptr _ZN10CEntryExit33GetPositionRelativeToOutsideWorldER7CVector
loc_4435a3:
lea eax, [esp + 010h]
push eax
mov eax, dword ptr [esp + 024h]
lea ecx, [esp + 030h]
push ecx
mov ecx, dword ptr [esp + 02Ch]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 03Ch]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
call near ptr _ZN8CRestart29FindClosestPoliceRestartPointE7CVectorPS0_Pf
mov eax, dword ptr ds:[_ZN6CWorld7PlayersE]
add esp, 014h
cmp eax, ebp
je short loc_44361b
cmp dword ptr ds:[unk_b7cf28], ebp
je short loc_44361b
fld dword ptr ds:[_ZN10CGameLogic20f2PlayerStartHeadingE]
mov ecx, dword ptr ds:[_ZN10CGameLogic23vec2PlayerStartLocationE]
fmul dword ptr ds:[_radToDeg]
mov edx, dword ptr ds:[unk_96a9b0]
mov eax, dword ptr ds:[unk_96a9b4]
push ebp
fstp dword ptr [esp + 014h]
mov dword ptr [esp + 030h], ecx
mov dword ptr [esp + 034h], edx
mov dword ptr [esp + 038h], eax
call near ptr _Z13FindPlayerPedi
push eax
call near ptr _ZN10CGameLogic18RestorePedsWeaponsEP4CPed
add esp, 8
loc_44361b:
call near ptr _ZN10CGameLogic24Remove2ndPlayerIfPresentEv
mov ecx, dword ptr [esp + 010h]
mov eax, dword ptr [esp + 02Ch]
push ecx
mov ecx, dword ptr [esp + 034h]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 044h]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr ds:[_ZN6CWorld7PlayersE]
push ecx
mov dword ptr [edx + 8], eax
call near ptr _ZN10CGameLogic36RestorePlayerStuffDuringResurrectionEP10CPlayerPed7CVectorf
mov eax, dword ptr ds:[_ZN6CWorld7PlayersE]
mov ecx, dword ptr [eax + 014h]
add esp, 014h
cmp ecx, ebp
je short loc_443669
fld dword ptr [ecx + 010h]
fchs
fld dword ptr [ecx + 014h]
fpatan
fstp dword ptr [esp + 014h]
jmp short loc_443670
loc_443669:
mov edx, dword ptr [eax + 010h]
mov dword ptr [esp + 014h], edx
loc_443670:
mov ecx, dword ptr [eax + 014h]
cmp ecx, ebp
je short loc_44367c
lea eax, [ecx + 030h]
jmp short loc_44367f
loc_44367c:
add eax, 4
loc_44367f:
mov ecx, dword ptr [esp + 014h]
push ecx
push eax
call near ptr _ZN10CGameLogic25SortOutStreamingAndMemoryERK7CVectorf
add esp, 8
push ebp
push ebp
push ebp
push ebp
push ebp
mov ecx, offset TheCamera
mov dword ptr ds:[unk_b6f154], 0
call near ptr _ZN7CCamera13SetMotionBlurEiiiii
push ebp
push ebp
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad11StopShakingEs
call near ptr _ZN11CReferences24RemoveReferencesToPlayerEv
movzx edx, byte ptr ds:[_ZN6CWorld13PlayerInFocusE]
mov al, 0Ah
push edx
mov byte ptr ds:[_ZN8CCarCtrl22CountDownToCarsAtStartE], al
mov byte ptr ds:[_ZN11CPopulation24m_CountDownToPedsAtStartE], al
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov word ptr [eax + 010Eh], bp
loc_4436df:
push ebp
push ebp
mov ecx, offset TheCamera
push ebp
call near ptr _ZN7CCamera13SetFadeColourEhhh
push 1
mov ecx, offset TheCamera
push 040400000h
call near ptr _ZN7CCamera4FadeEfs
loc_4436fd:
mov al, byte ptr ds:[_ZN10CGameLogic20bLimitPlayerDistanceE]
test al, al
je near ptr loc_4438bc
mov eax, dword ptr ds:[_ZN6CWorld7PlayersE]
cmp eax, ebp
je near ptr loc_4438bc
mov ebx, dword ptr ds:[unk_b7cf28]
cmp ebx, ebp
je near ptr loc_4438bc
mov edi, dword ptr [eax + 014h]
cmp edi, ebp
je short loc_443735
lea ecx, [edi + 030h]
mov dword ptr [esp + 014h], ecx
jmp short loc_44373c
loc_443735:
lea edx, [eax + 4]
mov dword ptr [esp + 014h], edx
loc_44373c:
mov esi, dword ptr [ebx + 014h]
cmp esi, ebp
je short loc_44374c
lea ecx, [esi + 030h]
mov dword ptr [esp + 018h], ecx
jmp short loc_443753
loc_44374c:
lea edx, [ebx + 4]
mov dword ptr [esp + 018h], edx
loc_443753:
cmp edi, ebp
je short loc_44375c
lea eax, [edi + 030h]
jmp short loc_44375f
loc_44375c:
add eax, 4
loc_44375f:
cmp esi, ebp
mov dword ptr [esp + 01Ch], eax
je short loc_44376c
lea ebx, [esi + 030h]
jmp short loc_44376f
loc_44376c:
add ebx, 4
loc_44376f:
cmp edi, ebp
je short loc_443778
lea ebp, [edi + 030h]
jmp short loc_443781
loc_443778:
mov ebp, dword ptr ds:[_ZN6CWorld7PlayersE]
add ebp, 4
loc_443781:
test esi, esi
je short loc_44378a
lea edx, [esi + 030h]
jmp short loc_443793
loc_44378a:
mov edx, dword ptr ds:[unk_b7cf28]
add edx, 4
loc_443793:
test edi, edi
je short loc_44379c
lea ecx, [edi + 030h]
jmp short loc_4437a5
loc_44379c:
mov ecx, dword ptr ds:[_ZN6CWorld7PlayersE]
add ecx, 4
loc_4437a5:
test esi, esi
je short loc_4437ae
lea eax, [esi + 030h]
jmp short loc_4437b6
loc_4437ae:
mov eax, dword ptr ds:[unk_b7cf28]
add eax, 4
loc_4437b6:
fld dword ptr [ecx + 4]
mov ecx, dword ptr [esp + 014h]
fsub dword ptr [eax + 4]
mov eax, dword ptr [esp + 01Ch]
fld dword ptr [ebp + 4]
fsub dword ptr [edx + 4]
mov edx, dword ptr [esp + 018h]
fmulp st(1), st(0)
fld dword ptr [ecx]
fsub dword ptr [edx]
fld dword ptr [eax]
fsub dword ptr [ebx]
fmulp st(1), st(0)
faddp st(1), st(0)
fsqrt
fcomp dword ptr ds:[_ZN10CGameLogic17MaxPlayerDistanceE]
fnstsw ax
test ah, 041h
jne near ptr loc_4438bc
test edi, edi
je short loc_4437f8
lea ecx, [edi + 030h]
jmp short loc_443801
loc_4437f8:
mov ecx, dword ptr ds:[_ZN6CWorld7PlayersE]
add ecx, 4
loc_443801:
test esi, esi
je short loc_44380a
lea eax, [esi + 030h]
jmp short loc_443812
loc_44380a:
mov eax, dword ptr ds:[unk_b7cf28]
add eax, 4
loc_443812:
fld dword ptr [eax]
fsub dword ptr [ecx]
fstp dword ptr [esp + 038h]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fstp dword ptr [esp + 03Ch]
fld dword ptr [eax + 8]
mov edx, dword ptr [esp + 03Ch]
fsub dword ptr [ecx + 8]
mov ecx, dword ptr [esp + 038h]
mov dword ptr [esp + 02Ch], ecx
lea ecx, [esp + 02Ch]
fstp dword ptr [esp + 040h]
mov eax, dword ptr [esp + 040h]
mov dword ptr [esp + 030h], edx
mov dword ptr [esp + 034h], eax
call near ptr _ZN7CVector9NormaliseEv
mov edx, dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 030h]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 040h]
mov dword ptr [ecx + 4], eax
push 0
mov dword ptr [ecx + 8], edx
call near ptr _ZN10CGameLogic29StopPlayerMovingFromDirectionEi7CVector
fld dword ptr [esp + 03Ch]
fchs
add esp, 4
fstp dword ptr [esp + 044h]
mov eax, dword ptr [esp + 044h]
fld dword ptr [esp + 03Ch]
mov esi, esp
fchs
mov dword ptr [esi], eax
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 040h]
mov ecx, dword ptr [esp + 048h]
fchs
mov dword ptr [esi + 4], ecx
fstp dword ptr [esp + 04Ch]
mov edx, dword ptr [esp + 04Ch]
push 1
mov dword ptr [esp + 03Ch], eax
mov dword ptr [esp + 040h], ecx
mov dword ptr [esp + 044h], edx
mov dword ptr [esi + 8], edx
call near ptr _ZN10CGameLogic29StopPlayerMovingFromDirectionEi7CVector
add esp, 010h
loc_4438bc:
pop edi
pop esi
pop ebp
pop ebx
add esp, 04Ch
ret
loc_4438c4:
dd offset loc_442daf
dd offset loc_4430c3
dd offset loc_44345a
dd offset loc_44345a
loc_4438d4:
dd offset loc_4431a7
dd offset loc_4431ae
dd offset loc_4431b5
dd offset loc_4431bc
dd offset loc_4431c3
nop
nop
nop
nop
nop
nop
nop
nop
.text ends
end
