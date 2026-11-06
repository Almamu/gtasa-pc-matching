.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__Add:near
extern CVector__Scale:near
extern CVector__Scale_0:near
extern _Z13FindPlayerPedi:near
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN12CPostEffects30m_bSpeedFXUserFlagCurrentFrameE:byte
extern _ZN14CWeaponEffects25ClearCrossHairImmediatelyEi:near
extern _ZN4CCam13Process_FixedERK7CVectorfff:near
extern _ZN4CCam13Process_FlyByERK7CVectorfff:near
extern _ZN4CCam14Process_EditorERK7CVectorfff:near
extern _ZN4CCam14Process_RocketERK7CVectorfffb:near
extern _ZN4CCam16Process_WheelCamERK7CVectorfff:near
extern _ZN4CCam17Process_1stPersonERK7CVectorfff:near
extern _ZN4CCam17Process_AimWeaponERK7CVectorfff:near
extern _ZN4CCam19ProcessArrestCamOneEv:near
extern _ZN4CCam19ProcessPedsDeadBabyEv:near
extern _ZN4CCam19Process_AttachedCamEv:near
extern _ZN4CCam19Process_DW_BirdyCamEb:near
extern _ZN4CCam20Process_DW_CamManCamEb:near
extern _ZN4CCam20Process_DW_PlaneCam1Eb:near
extern _ZN4CCam20Process_DW_PlaneCam2Eb:near
extern _ZN4CCam20Process_DW_PlaneCam3Eb:near
extern _ZN4CCam20Process_FollowCar_SAERK7CVectorfffb:near
extern _ZN4CCam20Process_FollowPed_SAERK7CVectorfffb:near
extern _ZN4CCam21Process_Cam_TwoPlayerEv:near
extern _ZN4CCam21Process_M16_1stPersonERK7CVectorfff:near
extern _ZN4CCam22Using3rdPersonMouseCamEv:near
extern _ZN4CCam23Process_DW_HeliChaseCamEb:near
extern _ZN4CCam25Process_1rstPersonPedOnPCERK7CVectorfff:near
extern _ZN4CCam26Process_DW_PlaneSpotterCamEb:near
extern _ZN4CCam26Process_FollowPedWithMouseERK7CVectorfff:near
extern _ZN4CCam29Process_SpecialFixedForSyphonERK7CVectorfff:near
extern _ZN4CCam35Process_Cam_TwoPlayer_Separate_CarsEv:near
extern _ZN4CCam38Process_Cam_TwoPlayer_InCarAndShootingEv:near
extern _ZN4CCam43Process_Cam_TwoPlayer_Separate_Cars_TopDownEv:near
extern _ZN4CPad11GetLookLeftEv:near
extern _ZN4CPad12GetLookRightEv:near
extern _ZN4CPad19GetLookBehindForCarEv:near
extern _ZN4CPad19GetLookBehindForPedEv:near
extern _ZN4CPad6GetPadEi:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN7CCamera20m_bUseMouse3rdPersonE:byte
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CGeneral11GetATanOfXYEff:near
extern _ZNK16CPedIntelligence15GetTaskFightingEv:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _ZNK8CVehicle20GetVehicleAppearanceEv:near
extern __CIpow:near
extern _max_0:near
extern _scaleVector:near
extern fOne:byte
extern fZero:byte
extern gCurDistForCam:byte
extern inVec:byte
extern sub_509ce0:near
extern sub_509df0:near
extern sub_520690:near
extern sub_520e40:near
extern sub_601180:near
extern sub_67a390:near
extern unk_858b8c:byte
extern unk_858cc4:byte
extern unk_85eed4:byte
extern unk_863250:byte
extern unk_863254:byte
extern unk_863258:byte
extern unk_86325c:byte
extern unk_8cc384:byte
extern unk_8cc388:byte
extern unk_8cc394:byte
extern unk_8cc398:byte
extern unk_8cc39c:byte
extern unk_8cc488:byte
extern unk_8ccc3c:byte
extern unk_8ccc40:byte
extern unk_8ccc44:byte
extern unk_8ccf00:byte
extern unk_b6ec20:byte
extern unk_b6ec80:byte
extern unk_b6ec84:byte
extern unk_b6f042:byte
extern unk_b6f043:byte
extern unk_b6f04e:byte
extern unk_b6f050:byte
extern unk_b6f052:byte
extern unk_b6f059:byte
extern unk_b6f062:byte
extern unk_b6f077:byte
extern unk_b6f080:byte
extern unk_b6f081:byte
extern unk_b6f19c:byte
extern unk_b6f1a8:byte
extern unk_b6f980:byte
extern unk_b6f999:byte
extern unk_b6fca8:byte
extern unk_b6fcac:byte
extern unk_b6fcb0:byte
extern unk_b6fcb4:byte
extern unk_b6fcdd:byte
extern unk_b6fce0:byte
extern unk_b6fd08:byte
extern unk_b6fd0c:byte
extern unk_b6fd10:byte
extern unk_b6fd14:byte
extern unk_b6fdc8:byte
extern unk_b6fe34:byte
extern unk_c0b184:byte
extern unk_c8a860:byte
public _ZN4CCam7ProcessEv
public loc_526fe2
public loc_527009
public loc_527037
public loc_527060
public loc_52706a
public loc_527081
public loc_5270b7
public loc_5270ba
public loc_5270e8
public loc_527117
public loc_527134
public loc_527150
public loc_52716f
public loc_527186
public loc_5271ba
public loc_5271e0
public loc_52722e
public loc_527230
public loc_527282
public loc_52729f
public loc_5272a1
public loc_5272a5
public loc_527312
public loc_52731e
public loc_527348
public loc_52734b
public loc_5273a6
public loc_5274b3
public loc_527621
public loc_52762d
public loc_527651
public loc_52767e
public loc_52768a
public loc_52768d
public loc_52769d
public loc_5276c7
public loc_5276f6
public loc_527713
public loc_52772f
public loc_52774e
public loc_527765
public loc_527779
public loc_527793
public loc_5277ec
public loc_527817
public loc_52781b
public loc_52781d
public loc_527851
public loc_527883
public loc_5278b5
public loc_5278ba
public loc_5278c8
public loc_5278f9
public loc_527902
public loc_52790e
public loc_527914
public loc_52792a
public loc_52792f
public loc_527949
public loc_527972
public loc_527997
public loc_5279bb
public loc_5279ef
public loc_527a13
public loc_527a37
public loc_527a5b
public loc_527a7d
public loc_527a9f
public loc_527ac1
public loc_527ae3
public loc_527b05
public loc_527b27
public loc_527b49
public loc_527b63
public loc_527b6f
public SHITTTTT
public shit2
public loc_527b93
public @@freecam
public loc_527bd7
public loc_527be3
public loc_527bef
public loc_527bfd
public loc_527c0b
public loc_527c19
public loc_527c27
public loc_527c33
public loc_527c41
public loc_527c4f
public loc_527c5d
public loc_527cf3
public loc_527d03
public loc_527d0d
public loc_527db4
public loc_527e0b
public loc_527e16
public loc_527e1d
public loc_527e26
public loc_527e42
public loc_527e6e
public loc_527ecc
public loc_527ed4
public loc_527f4c
.text segment byte public use32 'CODE'
_ZN4CCam7ProcessEv:
fild dword ptr ds:[unk_b6fe34]
sub esp, 07Ch
push esi
mov esi, ecx
fcomp dword ptr ds:[unk_b6fdc8]
push edi
mov cl, 0FEh
fnstsw ax
test ah, 041h
je short loc_526fe2
and byte ptr ds:[unk_c0b184], cl
loc_526fe2:
movzx eax, byte ptr ds:[unk_b6f081]
imul eax, eax, 0238h
cmp word ptr [eax + unk_b6f1a8], 4
je short loc_527009
and byte ptr ds:[unk_c0b184], cl
mov dword ptr ds:[unk_b6fe34], 0
loc_527009:
mov eax, dword ptr [esi + 021Ch]
test eax, eax
lea edi, [esi + 021Ch]
mov dword ptr [esp + 8], 0
mov dword ptr [esp + 0Ch], 0
jne short loc_527037
mov ecx, dword ptr ds:[unk_b6f980]
push edi
mov dword ptr [edi], ecx
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
loc_527037:
cmp byte ptr ds:[unk_c8a860], 1
jne short loc_52706a
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
test eax, eax
je short loc_527060
mov eax, dword ptr [eax + 058Ch]
test eax, eax
je short loc_527060
cmp word ptr [eax + 022h], 0208h
je short loc_52706a
loc_527060:
push 0
call near ptr _ZN14CWeaponEffects25ClearCrossHairImmediatelyEi
add esp, 4
loc_52706a:
mov edx, dword ptr [esi + 01Ch]
mov ecx, dword ptr [esi + 018h]
inc edx
mov eax, edx
cmp eax, ecx
mov dword ptr [esi + 01Ch], edx
jle short loc_527081
mov dword ptr [esi + 01Ch], 1
loc_527081:
mov edx, dword ptr [esi + 01Ch]
cmp edx, dword ptr [esi + 014h]
sete al
mov byte ptr [esi + 3], al
mov al, byte ptr [esi + 2]
test al, al
push ebx
push ebp
jne near ptr loc_527779
mov ebp, dword ptr [edi]
mov cl, byte ptr [ebp + 036h]
and cl, 7
cmp cl, 2
jne near ptr loc_52731e
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_5270b7
add eax, 030h
jmp short loc_5270ba
loc_5270b7:
lea eax, [ebp + 4]
loc_5270ba:
mov edx, dword ptr [eax]
mov dword ptr [esp + 020h], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 024h], ecx
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 028h], edx
mov eax, dword ptr [ebp + 014h]
test eax, eax
jne short loc_5270e8
mov ecx, ebp
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [ebp + 014h]
push eax
lea ecx, [ebp + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5270e8:
mov ecx, dword ptr [ebp + 014h]
fld dword ptr [ecx + 010h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_527134
mov ebp, dword ptr [edi]
mov eax, dword ptr [ebp + 014h]
test eax, eax
jne short loc_527117
mov ecx, ebp
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [ebp + 014h]
push edx
lea ecx, [ebp + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_527117:
mov eax, dword ptr [ebp + 014h]
fld dword ptr [eax + 014h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_527134
mov dword ptr [esp + 014h], 0
jmp short loc_527186
loc_527134:
mov ebp, dword ptr [edi]
mov eax, dword ptr [ebp + 014h]
test eax, eax
jne short loc_527150
mov ecx, ebp
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [ebp + 014h]
push ecx
lea ecx, [ebp + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_527150:
mov ebx, dword ptr [ebp + 014h]
mov ebp, dword ptr [edi]
mov eax, dword ptr [ebp + 014h]
test eax, eax
jne short loc_52716f
mov ecx, ebp
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [ebp + 014h]
push edx
lea ecx, [ebp + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_52716f:
mov ebp, dword ptr [ebp + 014h]
mov eax, dword ptr [ebx + 014h]
mov ecx, dword ptr [ebp + 010h]
push eax
push ecx
call near ptr _ZN8CGeneral11GetATanOfXYEff
fstp dword ptr [esp + 01Ch]
add esp, 8
loc_527186:
mov ebp, dword ptr [edi]
mov dword ptr [esp + 02Ch], 0
mov dword ptr [esp + 030h], 0
mov dword ptr [esp + 034h], 0
mov eax, dword ptr [ebp + 014h]
test eax, eax
jne short loc_5271ba
mov ecx, ebp
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [ebp + 014h]
push edx
lea ecx, [ebp + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5271ba:
mov eax, dword ptr [ebp + 014h]
mov ecx, dword ptr [eax + 010h]
mov ebp, dword ptr [edi]
mov dword ptr [esp + 02Ch], ecx
mov eax, dword ptr [ebp + 014h]
test eax, eax
jne short loc_5271e0
mov ecx, ebp
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [ebp + 014h]
push edx
lea ecx, [ebp + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5271e0:
mov eax, dword ptr [ebp + 014h]
mov ecx, dword ptr [eax + 014h]
mov dword ptr [esp + 030h], ecx
lea ecx, [esp + 02Ch]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 030h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 02Ch]
faddp st(1), st(0)
fsqrt
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp short loc_52722e
fdivr dword ptr ds:[fOne]
fld dword ptr [esp + 02Ch]
fmul st(0), st(1)
fstp dword ptr [esp + 02Ch]
fmul dword ptr [esp + 030h]
fstp dword ptr [esp + 030h]
jmp short loc_527230
loc_52722e:
fstp st(0)
loc_527230:
mov eax, dword ptr [edi]
fld dword ptr [esp + 02Ch]
fmul dword ptr [eax + 044h]
fld dword ptr [esp + 030h]
fmul dword ptr [eax + 048h]
fld st(0)
fadd st(0), st(2)
fcomp dword ptr ds:[fZero]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
fnstsw ax
faddp st(1), st(0)
test ah, 041h
fsqrt
fstp st(2)
fstp st(0)
jne short loc_527282
fmul dword ptr ds:[unk_86325c]
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_5272a1
fstp st(0)
mov dword ptr [esp + 010h], 03F800000h
jmp short loc_5272a5
loc_527282:
fmul dword ptr ds:[unk_863258]
fld dword ptr ds:[unk_858b8c]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_52729f
fstp st(0)
fld dword ptr ds:[unk_858b8c]
loc_52729f:
fchs
loc_5272a1:
fstp dword ptr [esp + 010h]
loc_5272a5:
fld dword ptr [esp + 010h]
mov eax, dword ptr [esi + 028h]
cmp eax, 3
fmul dword ptr ds:[unk_863254]
fld dword ptr [esi + 0D4h]
fmul dword ptr ds:[unk_863250]
faddp st(1), st(0)
fstp dword ptr [esi + 0D4h]
je near ptr loc_527793
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad19GetLookBehindForCarEv
test al, al
je short loc_527312
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad11GetLookLeftEv
test al, al
jne short loc_527312
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad12GetLookRightEv
test al, al
je near ptr loc_527793
loc_527312:
mov byte ptr ds:[unk_b6f042], 1
jmp near ptr loc_527793
loc_52731e:
mov edi, dword ptr [edi]
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
cmp edi, eax
jne near ptr loc_52767e
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 014h]
add esp, 4
test ecx, ecx
je short loc_527348
lea eax, [ecx + 030h]
jmp short loc_52734b
loc_527348:
add eax, 4
loc_52734b:
mov edx, dword ptr [eax]
mov dword ptr [esp + 02Ch], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 030h], ecx
mov edx, dword ptr [eax + 8]
push -1
mov dword ptr [esp + 038h], edx
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 047Ch]
add esp, 4
call near ptr sub_601180
test eax, eax
je short loc_5273a6
push -1
call near ptr _Z13FindPlayerPedi
mov edi, dword ptr [eax + 047Ch]
add esp, 4
lea eax, [esp + 02Ch]
push eax
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
push eax
mov ecx, edi
call near ptr sub_601180
mov ecx, eax
call near ptr sub_67a390
loc_5273a6:
fld dword ptr ds:[unk_8ccc3c]
fsub dword ptr [esp + 02Ch]
fld dword ptr ds:[unk_8ccc40]
fsub dword ptr [esp + 030h]
fld dword ptr ds:[unk_8ccc44]
fsub dword ptr [esp + 034h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fcomp dword ptr ds:[unk_85eed4]
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 041h
fstp st(0)
je near ptr loc_527621
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fcomp dword ptr ds:[unk_858cc4]
fnstsw ax
test ah, 5
jnp near ptr loc_527621
mov ecx, esi
call near ptr _ZN4CCam22Using3rdPersonMouseCamEv
test al, al
jne near ptr loc_527621
mov al, byte ptr ds:[unk_b6f042]
test al, al
jne near ptr loc_527621
mov al, byte ptr ds:[unk_b6f043]
test al, al
jne near ptr loc_527621
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 047Ch]
add esp, 4
call near ptr _ZNK16CPedIntelligence15GetTaskFightingEv
test eax, eax
je short loc_5274b3
cmp word ptr [esi + 0Ch], 035h
jne short loc_5274b3
fld dword ptr ds:[unk_8cc39c]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
fstp dword ptr [esp + 018h]
fld dword ptr ds:[fOne]
lea ecx, [esp + 02Ch]
fsub dword ptr [esp + 018h]
push ecx
push ecx
lea edx, [esp + 04Ch]
fstp dword ptr [esp]
push edx
call near ptr CVector__Scale
add esp, 0Ch
push eax
mov eax, dword ptr [esp + 01Ch]
push offset unk_8ccc3c
push eax
lea ecx, [esp + 044h]
push ecx
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea edx, [esp + 058h]
push edx
call near ptr CVector__Add
mov edi, dword ptr [eax]
mov ebp, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
add esp, 0Ch
jmp near ptr loc_52762d
loc_5274b3:
fld dword ptr ds:[unk_8cc394]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
fsubr dword ptr ds:[fOne]
fstp dword ptr [esp + 018h]
fld dword ptr ds:[unk_8cc398]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
mov ebx, dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
push ebx
fsubr dword ptr ds:[fOne]
lea eax, [esp + 054h]
push offset inVec
push eax
fstp dword ptr [esp + 028h]
call near ptr CVector__Scale_0
push eax
lea ecx, [esp + 054h]
push offset unk_8ccc3c
push ecx
call near ptr CVector__Add
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 030h]
add esp, 018h
push eax
push ecx
lea edx, [esp + 064h]
fstp dword ptr [esp]
push edx
call near ptr CVector__Scale
mov ecx, dword ptr [esp + 024h]
add esp, 0Ch
push eax
lea eax, [esp + 030h]
push eax
push ecx
lea edx, [esp + 074h]
push edx
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea eax, [esp + 07Ch]
push eax
call near ptr CVector__Add
mov edi, dword ptr [eax]
mov ebp, dword ptr [eax + 4]
mov ecx, dword ptr [eax + 8]
mov edx, dword ptr [esp + 040h]
mov dword ptr [esp + 044h], edi
fld dword ptr [esp + 044h]
fsub dword ptr ds:[unk_8ccc3c]
mov dword ptr [esp + 048h], ebp
add esp, 0Ch
push offset inVec
fstp dword ptr [esp + 048h]
push ecx
fld dword ptr [esp + 044h]
lea eax, [esp + 07Ch]
fsub dword ptr ds:[unk_8ccc40]
mov dword ptr [esp + 048h], ecx
mov dword ptr [esp + 048h], edx
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 03Ch]
fsub dword ptr ds:[unk_8ccc44]
fstp dword ptr [esp + 054h]
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 024h]
fstp dword ptr [esp]
push eax
call near ptr CVector__Scale
add esp, 0Ch
push eax
push ebx
push 03F800000h
call near ptr _max_0
mov edx, dword ptr [esp + 028h]
fstp dword ptr [esp + 4]
add esp, 4
lea ecx, [esp + 04Ch]
push ecx
push edx
lea eax, [esp + 078h]
push eax
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea ecx, [esp + 068h]
push ecx
call near ptr _scaleVector
add esp, 0Ch
push eax
lea edx, [esp + 088h]
push edx
call near ptr CVector__Add
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 058h], eax
mov eax, dword ptr [esp + 04Ch]
mov dword ptr [esp + 058h], 0
mov ebx, dword ptr [esp + 058h]
add esp, 0Ch
jmp short loc_527651
loc_527621:
mov edi, dword ptr [esp + 02Ch]
mov ebp, dword ptr [esp + 030h]
mov eax, dword ptr [esp + 034h]
loc_52762d:
mov dword ptr [esp + 038h], 0
mov ecx, dword ptr [esp + 038h]
mov dword ptr [esp + 03Ch], 0
mov edx, dword ptr [esp + 03Ch]
mov dword ptr [esp + 040h], 0
mov ebx, dword ptr [esp + 040h]
loc_527651:
mov dword ptr [esp + 020h], edi
mov dword ptr [esp + 024h], ebp
mov dword ptr ds:[unk_8ccc3c], edi
mov dword ptr ds:[unk_8ccc40], ebp
mov dword ptr ds:[unk_8ccc44], eax
mov dword ptr ds:[inVec], ecx
mov dword ptr ds:[unk_b6ec80], edx
mov dword ptr ds:[unk_b6ec84], ebx
jmp short loc_52769d
loc_52767e:
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_52768a
add eax, 030h
jmp short loc_52768d
loc_52768a:
lea eax, [edi + 4]
loc_52768d:
mov ecx, dword ptr [eax]
mov dword ptr [esp + 020h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 024h], edx
mov eax, dword ptr [eax + 8]
loc_52769d:
mov ebp, dword ptr [esi + 021Ch]
lea edi, [esi + 021Ch]
mov dword ptr [esp + 028h], eax
mov eax, dword ptr [ebp + 014h]
test eax, eax
jne short loc_5276c7
mov ecx, ebp
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [ebp + 014h]
push ecx
lea ecx, [ebp + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5276c7:
mov edx, dword ptr [ebp + 014h]
fld dword ptr [edx + 010h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_527713
mov ebp, dword ptr [edi]
mov eax, dword ptr [ebp + 014h]
test eax, eax
jne short loc_5276f6
mov ecx, ebp
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [ebp + 014h]
push eax
lea ecx, [ebp + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5276f6:
mov ecx, dword ptr [ebp + 014h]
fld dword ptr [ecx + 014h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_527713
mov dword ptr [esp + 014h], 0
jmp short loc_527765
loc_527713:
mov ebp, dword ptr [edi]
mov eax, dword ptr [ebp + 014h]
test eax, eax
jne short loc_52772f
mov ecx, ebp
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [ebp + 014h]
push edx
lea ecx, [ebp + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_52772f:
mov ebx, dword ptr [ebp + 014h]
mov ebp, dword ptr [edi]
mov eax, dword ptr [ebp + 014h]
test eax, eax
jne short loc_52774e
mov ecx, ebp
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [ebp + 014h]
push eax
lea ecx, [ebp + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_52774e:
mov ebp, dword ptr [ebp + 014h]
mov ecx, dword ptr [ebx + 014h]
mov edx, dword ptr [ebp + 010h]
push ecx
push edx
call near ptr _ZN8CGeneral11GetATanOfXYEff
fstp dword ptr [esp + 01Ch]
add esp, 8
loc_527765:
mov dword ptr [esp + 010h], 0
mov dword ptr [esi + 0D4h], 0
jmp short loc_527793
loc_527779:
lea eax, [esi + 0154h]
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 020h], ecx
mov dword ptr [esp + 024h], edx
mov dword ptr [esp + 028h], eax
loc_527793:
mov ecx, dword ptr ds:[unk_8cc384]
mov dword ptr [esi + 028h], ecx
movzx edx, byte ptr ds:[unk_b6f081]
imul edx, edx, 0238h
add edx, offset unk_b6f19c
cmp edx, esi
mov dword ptr ds:[unk_8cc384], 3
jne near ptr loc_52792f
mov dl, byte ptr ds:[unk_b6f080]
mov ax, word ptr [esi + 0Ch]
test dl, dl
sete bl
db 066h,03Dh,012h,00h ; cmp ax, 0x12
je short loc_5277ec
db 066h,03Dh,010h,00h ; cmp ax, 0x10
je short loc_5277ec
db 066h,03Dh,016h,00h ; cmp ax, 0x16
je short loc_5277ec
db 066h,03Dh,03h,00h ; cmp ax, 3
jne near ptr loc_5278c8
loc_5277ec:
mov ecx, dword ptr [edi]
mov dl, byte ptr [ecx + 036h]
and dl, 7
cmp dl, 2
jne near ptr loc_5278c8
test ecx, ecx
je short loc_52781b
call near ptr _ZNK8CVehicle20GetVehicleAppearanceEv
cmp eax, 3
je short loc_527817
mov ecx, dword ptr [edi]
call near ptr _ZNK8CVehicle20GetVehicleAppearanceEv
cmp eax, 5
jne short loc_52781b
loc_527817:
mov bl, 1
jmp short loc_52781d
loc_52781b:
xor bl, bl
loc_52781d:
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad19GetLookBehindForCarEv
test al, al
je short loc_527851
mov byte ptr ds:[unk_b6f080], 0
mov byte ptr ds:[unk_b6f077], 0
mov byte ptr ds:[unk_b6f062], 0
mov eax, dword ptr [esi + 028h]
test eax, eax
jmp near ptr loc_5278f9
loc_527851:
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad11GetLookLeftEv
test al, al
je short loc_527883
test bl, bl
jne short loc_527883
mov byte ptr ds:[unk_b6f080], bl
mov byte ptr ds:[unk_b6f077], bl
mov byte ptr ds:[unk_b6f062], bl
mov eax, 1
jmp short loc_5278ba
loc_527883:
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad12GetLookRightEv
test al, al
je short loc_5278b5
test bl, bl
jne short loc_5278b5
mov byte ptr ds:[unk_b6f080], bl
mov byte ptr ds:[unk_b6f077], bl
mov byte ptr ds:[unk_b6f062], bl
mov eax, 2
jmp short loc_5278ba
loc_5278b5:
mov eax, 3
loc_5278ba:
cmp dword ptr [esi + 028h], eax
je short loc_52792a
mov byte ptr ds:[unk_b6f052], 1
jmp short loc_52792a
loc_5278c8:
db 066h,03Dh,04h,00h ; cmp ax, 4
jne short loc_52790e
mov ecx, dword ptr [edi]
mov dl, byte ptr [ecx + 036h]
and dl, 7
cmp dl, 3
jne short loc_52790e
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad19GetLookBehindForPedEv
test al, al
je short loc_527914
mov eax, dword ptr [esi + 028h]
test eax, eax
je short loc_527902
test bl, bl
loc_5278f9:
je short loc_527902
mov byte ptr ds:[unk_b6f052], 1
loc_527902:
mov dword ptr ds:[unk_8cc384], 0
jmp short loc_52792f
loc_52790e:
db 066h,03Dh,035h,00h ; cmp ax, 0x35
jne short loc_52792f
loc_527914:
mov ecx, dword ptr [esi + 028h]
mov eax, 3
cmp ecx, eax
je short loc_52792a
mov dword ptr ds:[gCurDistForCam], 03F800000h
loc_52792a:
mov dword ptr ds:[unk_8cc384], eax
loc_52792f:
mov al, byte ptr ds:[unk_b6f052]
test al, al
je short loc_527949
mov dword ptr ds:[gCurDistForCam], 03F800000h
mov byte ptr ds:[unk_b6f999], 1
loc_527949:
mov ax, word ptr [esi + 0Ch]
db 066h,03Dh,03h,00h ; cmp ax, 3
je short loc_527972
db 066h,03Dh,012h,00h ; cmp ax, 0x12
je short loc_527972
db 066h,03Dh,016h,00h ; cmp ax, 0x16
je short loc_527972
db 066h,03Dh,010h,00h ; cmp ax, 0x10
je short loc_527972
db 066h,03Dh,031h,00h ; cmp ax, 0x31
je short loc_527972
mov byte ptr ds:[_ZN12CPostEffects30m_bSpeedFXUserFlagCurrentFrameE], 0
loc_527972:
mov byte ptr ds:[unk_b6ec20], 0
movsx eax, word ptr [esi + 0Ch]
add eax, -3
cmp eax, 03Eh
db 0Fh,087h,0D4h,02h,00h,00h ; ja 0x527c5d
db 0Fh,0B6h,080h ; movzx eax, byte ptr [eax + 0x527f4c]
dd offset loc_527f4c
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x527ed4]
dd offset loc_527ed4
loc_527997:
mov ecx, dword ptr [esp + 010h]
mov edx, dword ptr [esi + 0D4h]
mov eax, dword ptr [esp + 014h]
push 0
push ecx
push edx
push eax
lea ecx, [esp + 030h]
push ecx
mov ecx, esi
call near ptr _ZN4CCam20Process_FollowCar_SAERK7CVectorfffb
jmp near ptr loc_527cf3
loc_5279bb:
mov al, byte ptr ds:[_ZN7CCamera20m_bUseMouse3rdPersonE]
test al, al
je short loc_5279ef
mov al, byte ptr ds:[unk_8ccf00]
test al, al
jne short loc_5279ef
mov edx, dword ptr [esp + 010h]
mov eax, dword ptr [esi + 0D4h]
mov ecx, dword ptr [esp + 014h]
push edx
push eax
push ecx
lea edx, [esp + 02Ch]
push edx
mov ecx, esi
call near ptr _ZN4CCam26Process_FollowPedWithMouseERK7CVectorfff
jmp near ptr loc_527cf3
loc_5279ef:
mov eax, dword ptr [esp + 010h]
mov ecx, dword ptr [esi + 0D4h]
mov edx, dword ptr [esp + 014h]
push 0
push eax
push ecx
push edx
lea eax, [esp + 030h]
push eax
mov ecx, esi
call near ptr _ZN4CCam20Process_FollowPed_SAERK7CVectorfffb
jmp near ptr loc_527cf3
loc_527a13:
mov edx, dword ptr [esp + 010h]
mov eax, dword ptr [esi + 0D4h]
mov ecx, dword ptr [esp + 014h]
push 0
push edx
push eax
push ecx
lea edx, [esp + 030h]
push edx
mov ecx, esi
call near ptr _ZN4CCam14Process_RocketERK7CVectorfffb
jmp near ptr loc_527cf3
loc_527a37:
mov eax, dword ptr [esp + 010h]
mov ecx, dword ptr [esi + 0D4h]
mov edx, dword ptr [esp + 014h]
push 1
push eax
push ecx
push edx
lea eax, [esp + 030h]
push eax
mov ecx, esi
call near ptr _ZN4CCam14Process_RocketERK7CVectorfffb
jmp near ptr loc_527cf3
loc_527a5b:
mov ecx, dword ptr [esp + 010h]
mov edx, dword ptr [esi + 0D4h]
mov eax, dword ptr [esp + 014h]
push ecx
push edx
push eax
lea ecx, [esp + 02Ch]
push ecx
mov ecx, esi
call near ptr _ZN4CCam21Process_M16_1stPersonERK7CVectorfff
jmp near ptr loc_527cf3
loc_527a7d:
mov edx, dword ptr [esp + 010h]
mov eax, dword ptr [esi + 0D4h]
mov ecx, dword ptr [esp + 014h]
push edx
push eax
push ecx
lea edx, [esp + 02Ch]
push edx
mov ecx, esi
call near ptr _ZN4CCam17Process_AimWeaponERK7CVectorfff
jmp near ptr loc_527cf3
loc_527a9f:
mov eax, dword ptr [esp + 010h]
mov ecx, dword ptr [esi + 0D4h]
mov edx, dword ptr [esp + 014h]
push eax
push ecx
push edx
lea eax, [esp + 02Ch]
push eax
mov ecx, esi
call near ptr _ZN4CCam16Process_WheelCamERK7CVectorfff
jmp near ptr loc_527cf3
loc_527ac1:
mov ecx, dword ptr [esp + 010h]
mov edx, dword ptr [esi + 0D4h]
mov eax, dword ptr [esp + 014h]
push ecx
push edx
push eax
lea ecx, [esp + 02Ch]
push ecx
mov ecx, esi
call near ptr _ZN4CCam13Process_FixedERK7CVectorfff
jmp near ptr loc_527cf3
loc_527ae3:
mov edx, dword ptr [esp + 010h]
mov eax, dword ptr [esi + 0D4h]
mov ecx, dword ptr [esp + 014h]
push edx
push eax
push ecx
lea edx, [esp + 02Ch]
push edx
mov ecx, esi
call near ptr _ZN4CCam29Process_SpecialFixedForSyphonERK7CVectorfff
jmp near ptr loc_527cf3
loc_527b05:
mov eax, dword ptr [esp + 010h]
mov ecx, dword ptr [esi + 0D4h]
mov edx, dword ptr [esp + 014h]
push eax
push ecx
push edx
lea eax, [esp + 02Ch]
push eax
mov ecx, esi
call near ptr _ZN4CCam17Process_1stPersonERK7CVectorfff
jmp near ptr loc_527cf3
loc_527b27:
mov ecx, dword ptr [esp + 010h]
mov edx, dword ptr [esi + 0D4h]
mov eax, dword ptr [esp + 014h]
push ecx
push edx
push eax
lea ecx, [esp + 02Ch]
push ecx
mov ecx, esi
call near ptr _ZN4CCam13Process_FlyByERK7CVectorfff
jmp near ptr loc_527cf3
loc_527b49:
mov ecx, esi
call near ptr _ZN4CCam19ProcessPedsDeadBabyEv
mov byte ptr ds:[unk_b6f04e], 0
mov byte ptr ds:[unk_b6f050], 0
jmp near ptr loc_527cf3
loc_527b63:
mov ecx, esi
call near ptr _ZN4CCam21Process_Cam_TwoPlayerEv
jmp near ptr loc_527cf3
loc_527b6f:
mov ecx, esi
call near ptr _ZN4CCam38Process_Cam_TwoPlayer_InCarAndShootingEv
jmp near ptr loc_527cf3
SHITTTTT:
mov ecx, esi
call near ptr _ZN4CCam35Process_Cam_TwoPlayer_Separate_CarsEv
jmp near ptr loc_527cf3
shit2:
mov ecx, esi
call near ptr _ZN4CCam43Process_Cam_TwoPlayer_Separate_Cars_TopDownEv
jmp near ptr loc_527cf3
loc_527b93:
mov edx, dword ptr [esp + 010h]
mov eax, dword ptr [esi + 0D4h]
mov ecx, dword ptr [esp + 014h]
push edx
push eax
push ecx
lea edx, [esp + 02Ch]
push edx
mov ecx, esi
call near ptr _ZN4CCam14Process_EditorERK7CVectorfff
jmp near ptr loc_527cf3
@@freecam:
mov eax, dword ptr [esp + 010h]
mov ecx, dword ptr [esi + 0D4h]
mov edx, dword ptr [esp + 014h]
push eax
push ecx
push edx
lea eax, [esp + 02Ch]
push eax
mov ecx, esi
call near ptr _ZN4CCam25Process_1rstPersonPedOnPCERK7CVectorfff
jmp near ptr loc_527cf3
loc_527bd7:
mov ecx, esi
call near ptr _ZN4CCam19ProcessArrestCamOneEv
jmp near ptr loc_527cf3
loc_527be3:
mov ecx, esi
call near ptr _ZN4CCam19Process_AttachedCamEv
jmp near ptr loc_527cf3
loc_527bef:
push 0
mov ecx, esi
call near ptr _ZN4CCam23Process_DW_HeliChaseCamEb
jmp near ptr loc_527cf3
loc_527bfd:
push 0
mov ecx, esi
call near ptr _ZN4CCam20Process_DW_CamManCamEb
jmp near ptr loc_527cf3
loc_527c0b:
push 0
mov ecx, esi
call near ptr _ZN4CCam19Process_DW_BirdyCamEb
jmp near ptr loc_527cf3
loc_527c19:
push 0
mov ecx, esi
call near ptr _ZN4CCam26Process_DW_PlaneSpotterCamEb
jmp near ptr loc_527cf3
loc_527c27:
mov byte ptr ds:[unk_b6f059], 0
jmp near ptr loc_527cf3
loc_527c33:
push 0
mov ecx, esi
call near ptr _ZN4CCam20Process_DW_PlaneCam1Eb
jmp near ptr loc_527cf3
loc_527c41:
push 0
mov ecx, esi
call near ptr _ZN4CCam20Process_DW_PlaneCam2Eb
jmp near ptr loc_527cf3
loc_527c4f:
push 0
mov ecx, esi
call near ptr _ZN4CCam20Process_DW_PlaneCam3Eb
jmp near ptr loc_527cf3
loc_527c5d:
mov dword ptr [esp + 038h], 0
mov edx, dword ptr [esp + 038h]
lea ecx, [esi + 019Ch]
mov dword ptr [ecx], edx
mov dword ptr [esp + 03Ch], 0
mov eax, dword ptr [esp + 03Ch]
mov dword ptr [ecx + 4], eax
mov dword ptr [esp + 040h], 0
mov edx, dword ptr [esp + 040h]
mov dword ptr [ecx + 8], edx
mov dword ptr [esp + 038h], 0
mov ecx, dword ptr [esp + 038h]
lea eax, [esi + 0190h]
mov dword ptr [eax], ecx
mov dword ptr [esp + 03Ch], 03F800000h
mov edx, dword ptr [esp + 03Ch]
mov dword ptr [eax + 4], edx
mov dword ptr [esp + 040h], 0
mov ecx, dword ptr [esp + 040h]
mov dword ptr [eax + 8], ecx
mov dword ptr [esp + 038h], 0
mov eax, dword ptr [esp + 038h]
lea edx, [esi + 01B4h]
mov dword ptr [edx], eax
mov dword ptr [esp + 03Ch], 0
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [esp + 040h], 03F800000h
mov eax, dword ptr [esp + 040h]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
loc_527cf3:
mov ax, word ptr [esi + 0Ch]
db 066h,03Dh,038h,00h ; cmp ax, 0x38
jl short loc_527d03
db 066h,03Dh,040h,00h ; cmp ax, 0x40
jle short loc_527d0d
loc_527d03:
mov dword ptr ds:[unk_8cc488], 0FFFFFFFFh
loc_527d0d:
fld dword ptr [esi + 019Ch]
movsx ecx, word ptr [esi + 0Ch]
fsub dword ptr [esi + 0148h]
lea edi, [esi + 019Ch]
lea ebp, [esi + 0148h]
mov dword ptr ds:[unk_8cc388], ecx
fstp dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 02Ch]
fld dword ptr [edi + 4]
lea ebx, [esi + 0A0h]
fsub dword ptr [ebp + 4]
fstp dword ptr [esp + 030h]
fld dword ptr [edi + 8]
mov edx, dword ptr [esp + 030h]
fsub dword ptr [ebp + 8]
push edx
push eax
fstp dword ptr [esp + 03Ch]
call near ptr _ZN8CGeneral11GetATanOfXYEff
fstp dword ptr [ebx]
fld dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 03Ch]
fmul dword ptr [esp + 038h]
add esp, 8
fld dword ptr [esp + 02Ch]
push ecx
fmul dword ptr [esp + 030h]
push ecx
faddp st(1), st(0)
fsqrt
fstp dword ptr [esp]
call near ptr _ZN8CGeneral11GetATanOfXYEff
fstp dword ptr [esi + 0A4h]
mov al, byte ptr ds:[unk_b6f080]
add esp, 8
test al, al
jne short loc_527db4
lea edx, [esi + 0B4h]
push edx
push ebx
lea eax, [esi + 0A4h]
push eax
lea eax, [esi + 01B4h]
push eax
push ebp
push edi
mov ecx, esi
call near ptr sub_509df0
loc_527db4:
mov edx, edi
mov eax, dword ptr [edx]
lea ecx, [esi + 01A8h]
mov dword ptr [ecx], eax
mov eax, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [ecx + 4], eax
mov byte ptr [esi + 9], 0
mov byte ptr [esi + 8], 0
mov byte ptr [esi + 7], 0
mov dword ptr [ecx + 8], edx
movzx eax, byte ptr ds:[unk_b6f081]
imul eax, eax, 0238h
add eax, offset unk_b6f19c
cmp eax, esi
pop ebp
pop ebx
jne short loc_527e26
mov eax, dword ptr ds:[unk_8cc384]
sub eax, 0
je short loc_527e16
dec eax
je short loc_527e0b
dec eax
jne short loc_527e1d
push 1
mov ecx, esi
call near ptr sub_520e40
jmp short loc_527e1d
loc_527e0b:
push 0
mov ecx, esi
call near ptr sub_520e40
jmp short loc_527e1d
loc_527e16:
mov ecx, esi
call near ptr sub_520690
loc_527e1d:
mov ecx, dword ptr ds:[unk_8cc384]
mov dword ptr [esi + 028h], ecx
loc_527e26:
mov al, byte ptr ds:[unk_b6fcdd]
test al, al
je short loc_527e42
mov edx, dword ptr ds:[unk_b6fce0]
mov dword ptr [esi + 0B4h], edx
mov byte ptr ds:[unk_b6fcdd], 0
loc_527e42:
mov al, byte ptr ds:[unk_b6fd14]
test al, al
je short loc_527e6e
mov ecx, dword ptr ds:[unk_b6fd08]
mov eax, edi
mov dword ptr [eax], ecx
mov edx, dword ptr ds:[unk_b6fd0c]
mov dword ptr [eax + 4], edx
mov ecx, dword ptr ds:[unk_b6fd10]
mov dword ptr [eax + 8], ecx
mov byte ptr ds:[unk_b6fd14], 0
loc_527e6e:
mov al, byte ptr ds:[unk_b6fcb4]
test al, al
je short loc_527ecc
fld dword ptr ds:[unk_b6fca8]
lea ecx, [esi + 0190h]
fsub dword ptr [edi]
mov edx, ecx
fstp dword ptr [esp + 030h]
mov eax, dword ptr [esp + 030h]
fld dword ptr ds:[unk_b6fcac]
fsub dword ptr [edi + 4]
fstp dword ptr [esp + 034h]
fld dword ptr ds:[unk_b6fcb0]
fsub dword ptr [edi + 8]
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 034h]
mov dword ptr [edx + 4], eax
fstp dword ptr [esp + 038h]
mov eax, dword ptr [esp + 038h]
mov dword ptr [edx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
mov ecx, esi
call near ptr sub_509ce0
mov byte ptr ds:[unk_b6fcb4], 0
loc_527ecc:
pop edi
pop esi
add esp, 07Ch
ret
mov edi, edi
loc_527ed4:
dd offset loc_527997
dd offset loc_5279bb
dd offset loc_527a5b
dd offset loc_527a13
dd offset loc_527a9f
dd offset loc_527ac1
dd offset loc_527b05
dd offset loc_527b27
dd offset loc_527b49
dd offset loc_527bd7
dd offset loc_527cf3
dd offset loc_527ae3
dd offset @@freecam
dd offset loc_527b93
dd offset loc_527be3
dd offset loc_527b63
dd offset loc_527b6f
dd offset SHITTTTT
dd offset loc_527a37
dd offset loc_527a7d
dd offset shit2
dd offset loc_527bef
dd offset loc_527bfd
dd offset loc_527c0b
dd offset loc_527c19
dd offset loc_527c27
dd offset loc_527c33
dd offset loc_527c41
dd offset loc_527c4f
dd offset loc_527c5d
loc_527f4c:
db 00h,01h,01Dh,01Dh,02h,03h,01Dh,01Dh,01Dh,01Dh,01Dh,04h,05h,06h,07h,00h
db 01Dh,01Dh,01Dh,00h,01Dh,01Dh,01Dh,01Dh,01Dh,01Dh,08h,01Dh,01Dh,09h,0Ah,02h
db 0Bh,01Dh,01Dh,01Dh,0Ch,0Ch,0Ch,0Ch,0Ch,0Dh,02h,02h,0Eh,0Fh,010h,011h
db 012h,0Ch,013h,014h,013h,015h,016h,017h,018h,019h,019h,01Ah,01Bh,01Ch,013h,090h
db 090h,090h,090h,090h
.text ends
end
