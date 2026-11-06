.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CPed__GetWantedLevel:near
extern CVector__Magnitude:near
extern CVector__Sub:near
extern Camera:byte
extern _CPool_CVehicle__atIndex:near
extern _Z11Multiply3x3RK7CMatrixRK7CVector:near
extern _Z13FindPlayerPedi:near
extern _Z15FindPlayerCoorsi:near
extern _Z15FindPlayerSpeedi:near
extern _Z16FindPlayerEntityi:near
extern _Z17FindPlayerVehicleib:near
extern _Z24RwCameraSetNearClipPlaneP8RwCameraf:near
extern _Z26CameraObscuredByWaterLevelv:near
extern _ZN11CWaterLevel20GetWaterLevelNoWavesEfffPfS0_S0_:near
extern _ZN4CCam19Process_DW_BirdyCamEb:near
extern _ZN4CCam20Process_DW_CamManCamEb:near
extern _ZN4CCam20Process_DW_PlaneCam1Eb:near
extern _ZN4CCam20Process_DW_PlaneCam2Eb:near
extern _ZN4CCam20Process_DW_PlaneCam3Eb:near
extern _ZN4CCam23Process_DW_HeliChaseCamEb:near
extern _ZN4CCam26Process_DW_PlaneSpotterCamEb:near
extern _ZN6CPools15ms_pVehiclePoolE:byte
extern _ZN6CWorld19FindRoofZFor3DCoordEfffPb:near
extern _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity:near
extern _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb:near
extern _ZN7CCamera11TakeControlEP7CEntityssi:near
extern _ZN7CCamera26SetCamPositionForFixedModeERK7CVectorS2_:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CGeneral11GetATanOfXYEff:near
extern _vectorOpPlus:near
extern fOne:byte
extern fZero:byte
extern g_blendDist_:byte
extern unk_858a10:byte
extern unk_858b3c:byte
extern unk_858b40:byte
extern unk_858b44:byte
extern unk_858b48:byte
extern unk_858b8c:byte
extern unk_858b90:byte
extern unk_858c80:byte
extern unk_858c98:byte
extern unk_858ca0:byte
extern unk_858ca4:byte
extern unk_858ce8:byte
extern unk_858f84:byte
extern unk_858fa0:byte
extern unk_858fe8:byte
extern unk_858ff8:byte
extern unk_859000:byte
extern unk_859024:byte
extern unk_859028:byte
extern unk_8599d0:byte
extern unk_859b4c:byte
extern unk_85a5c0:byte
extern unk_85b320:byte
extern unk_8630f8:byte
extern unk_8631b0:byte
extern unk_863204:byte
extern unk_863208:byte
extern unk_863210:byte
extern unk_863214:byte
extern unk_86321c:byte
extern unk_863220:byte
extern unk_863224:byte
extern unk_863228:byte
extern unk_86322c:byte
extern unk_8cc8c0:byte
extern unk_8cc8c4:byte
extern unk_b6f059:byte
public _ZN7CCamera20TryToStartNewCamModeEi
public loc_51e587
public loc_51e5b8
public loc_51e627
public loc_51e62a
public loc_51e64c
public loc_51e64f
public loc_51e690
public loc_51e77f
public loc_51e7ba
public loc_51e7f5
public loc_51e7f7
public loc_51e8bc
public loc_51e8cb
public loc_51e8e0
public loc_51e90a
public loc_51e943
public loc_51ea34
public loc_51ea6f
public loc_51ea71
public loc_51eb36
public loc_51ebbc
public loc_51ed1f
public loc_51ee10
public loc_51ee4b
public loc_51ee4d
public loc_51eeb7
public loc_51eede
public loc_51ef45
public loc_51ef60
public loc_51efc0
public loc_51efe7
public loc_51f00f
public loc_51f012
public loc_51f0dc
public loc_51f0e4
public loc_51f0ec
public loc_51f0fb
public loc_51f163
public loc_51f167
public loc_51f1ba
public loc_51f1e1
public loc_51f209
public loc_51f20c
public loc_51f316
public loc_51f329
public loc_51f32c
public loc_51f36d
public loc_51f375
public loc_51f38c
public loc_51f477
public loc_51f559
public loc_51f56d
public loc_51f6b9
public loc_51f716
public loc_51f71a
public loc_51f731
public loc_51f733
public loc_51f7bc
public loc_51f908
public loc_51f965
public loc_51f969
public loc_51f980
public loc_51f982
public loc_51fa7b
public loc_51fa8f
public loc_51fae9
public loc_51faf3
public loc_51fbf4
public loc_51fc4f
public loc_51fc53
public loc_51fc6a
public loc_51fc6c
public loc_51fd0a
public loc_51fd64
public loc_51fd6e
public loc_51fe6f
public loc_51feca
public loc_51fece
public loc_51fee5
public loc_51fee7
public loc_51ff87
public loc_51ffad
public loc_51ffd7
public loc_51ffff
public loc_520027
public loc_520052
public loc_520068
public loc_520093
public loc_5200be
public loc_5200e9
public loc_520101
public loc_520110
.text segment byte public use32 'CODE'
_ZN7CCamera20TryToStartNewCamModeEi:
sub esp, 0290h
mov eax, dword ptr [esp + 0294h]
cmp eax, 01Dh
push ebx
push ebp
push esi
push edi
mov edi, ecx
mov dword ptr [esp + 05Ch], edi
db 0Fh,087h,06Ch,0Bh,00h,00h ; ja 0x51f0ec
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x520110]
dd offset loc_520110
loc_51e587:
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov esi, eax
add esp, 8
test esi, esi
je near ptr loc_51f0ec
cmp dword ptr [esi + 0590h], 5
jne short loc_51e5b8
mov eax, dword ptr [edi + 0958h]
cmp word ptr [eax + 022h], 01CCh
jne near ptr loc_51f0ec
loc_51e5b8:
cmp word ptr [esi + 022h], 01B0h
je near ptr loc_51f0ec
push 0
push -1
mov dword ptr [esp + 068h], 0BFB33333h
mov dword ptr [esp + 06Ch], 0C0133333h
mov dword ptr [esp + 070h], 03E99999Ah
call near ptr _Z17FindPlayerVehicleib
mov eax, dword ptr [eax + 014h]
lea ecx, [esp + 068h]
push ecx
push eax
lea edx, [esp + 0148h]
push edx
call near ptr _Z11Multiply3x3RK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 040h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 044h], edx
mov eax, dword ptr [eax + 8]
push 0
push -1
mov dword ptr [esp + 050h], eax
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 014h]
add esp, 01Ch
test ecx, ecx
je short loc_51e627
lea eax, [ecx + 030h]
jmp short loc_51e62a
loc_51e627:
add eax, 4
loc_51e62a:
push eax
lea ecx, [esp + 030h]
call near ptr _vectorOpPlus
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov eax, dword ptr [esi + 014h]
add esp, 8
test eax, eax
je short loc_51e64c
add eax, 030h
jmp short loc_51e64f
loc_51e64c:
lea eax, [esi + 4]
loc_51e64f:
push 0
push 0
push 0
push 0
push 0
push 0
push 1
lea ecx, [esp + 048h]
push ecx
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_51f0ec
push 2
push 2
push 0Eh
push esi
mov ecx, edi
call near ptr _ZN7CCamera11TakeControlEP7CEntityssi
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 0290h
ret 4
loc_51e690:
lea edx, [esp + 090h]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
mov ecx, dword ptr [eax]
mov dword ptr [esp + 018h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], edx
mov eax, dword ptr [eax + 8]
push -1
mov dword ptr [esp + 024h], eax
call near ptr _Z15FindPlayerSpeedi
mov ecx, dword ptr [eax]
mov dword ptr [esp + 02Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 030h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 034h], eax
add esp, 0Ch
lea ecx, [esp + 020h]
mov dword ptr [esp + 028h], 0
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 020h]
fmul dword ptr ds:[g_blendDist_]
push 0
fld dword ptr [esp + 028h]
push -1
fmul dword ptr ds:[g_blendDist_]
fld dword ptr [esp + 030h]
fmul dword ptr ds:[g_blendDist_]
fstp dword ptr [esp + 03Ch]
fxch st(1)
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
fadd dword ptr [esp + 01Ch]
fld dword ptr [esp + 020h]
fadd dword ptr [esp + 03Ch]
fld dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_858b3c]
fld dword ptr [esp + 028h]
fmul dword ptr ds:[unk_859024]
fxch st(1)
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
fxch st(2)
fadd st(0), st(2)
fstp dword ptr [esp + 01Ch]
fstp st(1)
fstp dword ptr [esp + 020h]
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_51e77f
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 0590h]
add esp, 8
cmp ecx, 5
jne short loc_51e77f
mov ecx, dword ptr [edi + 0958h]
cmp word ptr [ecx + 022h], 01CCh
jne near ptr loc_51f0ec
loc_51e77f:
fld dword ptr [esp + 018h]
mov eax, dword ptr [esp + 014h]
fadd dword ptr ds:[unk_858c80]
push 0
lea edx, [esp + 023h]
push edx
push ecx
mov ecx, dword ptr [esp + 01Ch]
fstp dword ptr [esp]
push eax
push ecx
call near ptr _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity
mov al, byte ptr [esp + 033h]
add esp, 014h
test al, al
je short loc_51e7ba
fadd dword ptr ds:[unk_858ce8]
fstp dword ptr [esp + 018h]
jmp short loc_51e7f7
loc_51e7ba:
mov eax, dword ptr [esp + 014h]
fstp st(0)
fld dword ptr [esp + 018h]
lea edx, [esp + 01Fh]
fsub dword ptr ds:[unk_858c80]
push edx
push ecx
mov ecx, dword ptr [esp + 018h]
fstp dword ptr [esp]
push eax
push ecx
call near ptr _ZN6CWorld19FindRoofZFor3DCoordEfffPb
mov al, byte ptr [esp + 02Fh]
add esp, 010h
test al, al
je short loc_51e7f5
fadd dword ptr ds:[unk_858ce8]
fstp dword ptr [esp + 018h]
jmp short loc_51e7f7
loc_51e7f5:
fstp st(0)
loc_51e7f7:
push 0
push 0
push 0
push 0
push 0
push 0
push 1
lea edx, [esp + 02Ch]
push edx
lea eax, [esp + 01B8h]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_51f0ec
lea ecx, [esp + 010h]
push ecx
lea edx, [esp + 0ACh]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
lea eax, [esp + 0260h]
push eax
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 054h], ecx
mov dword ptr [esp + 05Ch], eax
add esp, 0Ch
lea ecx, [esp + 048h]
mov dword ptr [esp + 04Ch], edx
mov dword ptr [esp + 050h], 0
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858a10]
fnstsw ax
test ah, 041h
jne short loc_51e8bc
push -1
call near ptr _Z15FindPlayerSpeedi
fld dword ptr [esp + 050h]
fmul dword ptr [eax + 4]
add esp, 4
fld dword ptr [esp + 048h]
fmul dword ptr [eax]
faddp st(1), st(0)
fld dword ptr [eax + 8]
fmul dword ptr ds:[fZero]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je near ptr loc_51f0ec
loc_51e8bc:
lea ecx, [esp + 048h]
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_863214]
loc_51e8cb:
fnstsw ax
test ah, 5
jnp near ptr loc_51f0ec
lea ecx, [esp + 02Ch]
push ecx
lea edx, [esp + 014h]
push edx
loc_51e8e0:
mov ecx, edi
mov dword ptr [esp + 034h], 0
mov dword ptr [esp + 038h], 0
mov dword ptr [esp + 03Ch], 0
call near ptr _ZN7CCamera26SetCamPositionForFixedModeERK7CVectorS2_
push 2
push 2
push 0Fh
jmp near ptr loc_51ffad
loc_51e90a:
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_51e943
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 0590h]
add esp, 8
cmp ecx, 5
jne short loc_51e943
mov eax, dword ptr [edi + 0958h]
cmp word ptr [eax + 022h], 01CCh
jne near ptr loc_51f0ec
loc_51e943:
lea ecx, [esp + 0C0h]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
mov edx, dword ptr [eax]
mov dword ptr [esp + 018h], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], ecx
mov edx, dword ptr [eax + 8]
push -1
mov dword ptr [esp + 024h], edx
call near ptr _Z15FindPlayerSpeedi
mov ecx, dword ptr [eax]
mov dword ptr [esp + 02Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 030h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 034h], eax
add esp, 0Ch
lea ecx, [esp + 020h]
mov dword ptr [esp + 028h], 0
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_8599d0]
push 0
fld dword ptr [esp + 028h]
lea ecx, [esp + 023h]
fmul dword ptr ds:[unk_8599d0]
push ecx
fld dword ptr [esp + 030h]
push ecx
fmul dword ptr ds:[unk_8599d0]
fstp dword ptr [esp + 040h]
fxch st(1)
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 01Ch]
fadd dword ptr [esp + 020h]
fld dword ptr [esp + 040h]
fadd dword ptr [esp + 024h]
fld dword ptr [esp + 030h]
fmul dword ptr ds:[unk_858fa0]
fld dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_8631b0]
fxch st(1)
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 01Ch]
fxch st(2)
fadd st(0), st(2)
fstp dword ptr [esp + 020h]
mov edx, dword ptr [esp + 020h]
fstp st(1)
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 024h]
fadd dword ptr ds:[unk_858c80]
fstp dword ptr [esp]
push edx
push eax
call near ptr _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity
mov al, byte ptr [esp + 033h]
add esp, 014h
test al, al
je short loc_51ea34
fadd dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 018h]
jmp short loc_51ea71
loc_51ea34:
mov edx, dword ptr [esp + 014h]
fstp st(0)
fld dword ptr [esp + 018h]
mov eax, dword ptr [esp + 010h]
fsub dword ptr ds:[unk_858c80]
lea ecx, [esp + 01Fh]
push ecx
push ecx
fstp dword ptr [esp]
push edx
push eax
call near ptr _ZN6CWorld19FindRoofZFor3DCoordEfffPb
mov al, byte ptr [esp + 02Fh]
add esp, 010h
test al, al
je short loc_51ea6f
fadd dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 018h]
jmp short loc_51ea71
loc_51ea6f:
fstp st(0)
loc_51ea71:
push 0
push 0
push 0
push 0
push 0
push 0
push 1
lea ecx, [esp + 02Ch]
push ecx
lea edx, [esp + 01D0h]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_51f0ec
lea eax, [esp + 010h]
push eax
lea ecx, [esp + 0DCh]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
lea edx, [esp + 0230h]
push edx
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 054h], ecx
mov dword ptr [esp + 05Ch], eax
add esp, 0Ch
lea ecx, [esp + 048h]
mov dword ptr [esp + 04Ch], edx
mov dword ptr [esp + 050h], 0
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_863210]
fnstsw ax
test ah, 041h
jne short loc_51eb36
push -1
call near ptr _Z15FindPlayerSpeedi
fld dword ptr [esp + 050h]
fmul dword ptr [eax + 4]
add esp, 4
fld dword ptr [eax + 8]
fmul dword ptr ds:[fZero]
faddp st(1), st(0)
fld dword ptr [esp + 048h]
fmul dword ptr [eax]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je near ptr loc_51f0ec
loc_51eb36:
lea ecx, [esp + 048h]
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 5
jnp near ptr loc_51f0ec
lea ecx, [esp + 02Ch]
push ecx
lea edx, [esp + 014h]
push edx
mov ecx, edi
mov dword ptr [esp + 034h], 0
mov dword ptr [esp + 038h], 0
mov dword ptr [esp + 03Ch], 0
call near ptr _ZN7CCamera26SetCamPositionForFixedModeERK7CVectorS2_
push 2
push 2
push 0Fh
push -1
call near ptr _Z16FindPlayerEntityi
add esp, 4
push eax
mov ecx, edi
call near ptr _ZN7CCamera11TakeControlEP7CEntityssi
mov eax, dword ptr ds:[Camera]
push 03E19999Ah
push eax
call near ptr _Z24RwCameraSetNearClipPlaneP8RwCameraf
add esp, 8
call near ptr _Z26CameraObscuredByWaterLevelv
pop edi
neg al
pop esi
sbb al, al
pop ebp
inc al
pop ebx
add esp, 0290h
ret 4
loc_51ebbc:
lea ecx, [esp + 0F0h]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
mov edx, dword ptr [eax]
mov dword ptr [esp + 018h], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], ecx
mov edx, dword ptr [eax + 8]
push -1
mov dword ptr [esp + 024h], edx
call near ptr _Z15FindPlayerSpeedi
mov ecx, dword ptr [eax]
mov dword ptr [esp + 02Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 030h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 034h], eax
add esp, 0Ch
lea ecx, [esp + 020h]
mov dword ptr [esp + 028h], 0
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858ca4]
push 0
fld dword ptr [esp + 028h]
push 0
fmul dword ptr ds:[unk_858ca4]
push 0
fld dword ptr [esp + 034h]
push 0
fmul dword ptr ds:[unk_858ca4]
push 0
push 0
push 1
fstp dword ptr [esp + 050h]
fxch st(1)
lea ecx, [esp + 02Ch]
fadd dword ptr [esp + 02Ch]
push ecx
lea edx, [esp + 01E8h]
push -1
fstp dword ptr [esp + 034h]
push edx
fadd dword ptr [esp + 03Ch]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 040h]
fld dword ptr [esp + 04Ch]
fmul dword ptr ds:[unk_859000]
fld dword ptr [esp + 048h]
fmul dword ptr ds:[unk_85b320]
fxch st(1)
fadd dword ptr [esp + 038h]
fstp dword ptr [esp + 038h]
fxch st(2)
fadd st(0), st(2)
fstp dword ptr [esp + 03Ch]
fstp st(1)
fadd dword ptr ds:[unk_8599d0]
fstp dword ptr [esp + 040h]
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_51f0ec
lea eax, [esp + 02Ch]
push eax
lea ecx, [esp + 014h]
push ecx
mov ecx, edi
mov dword ptr [esp + 034h], 0
mov dword ptr [esp + 038h], 0
mov dword ptr [esp + 03Ch], 0
call near ptr _ZN7CCamera26SetCamPositionForFixedModeERK7CVectorS2_
push 2
push 2
push 0Fh
push -1
call near ptr _Z16FindPlayerEntityi
add esp, 4
push eax
mov ecx, edi
call near ptr _ZN7CCamera11TakeControlEP7CEntityssi
call near ptr _Z26CameraObscuredByWaterLevelv
test al, al
jne near ptr loc_51f0ec
mov edx, dword ptr ds:[Camera]
push 03E19999Ah
push edx
call near ptr _Z24RwCameraSetNearClipPlaneP8RwCameraf
add esp, 8
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 0290h
ret 4
loc_51ed1f:
lea eax, [esp + 0108h]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
mov ecx, dword ptr [eax]
mov dword ptr [esp + 018h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], edx
mov eax, dword ptr [eax + 8]
push -1
mov dword ptr [esp + 024h], eax
call near ptr _Z15FindPlayerSpeedi
mov ecx, dword ptr [eax]
mov dword ptr [esp + 02Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 030h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 034h], eax
add esp, 0Ch
lea ecx, [esp + 020h]
mov dword ptr [esp + 028h], 0
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858ca4]
push 0
fld dword ptr [esp + 028h]
lea ecx, [esp + 023h]
fmul dword ptr ds:[unk_858ca4]
push ecx
fld dword ptr [esp + 030h]
push ecx
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 040h]
fxch st(1)
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 01Ch]
fadd dword ptr [esp + 020h]
fld dword ptr [esp + 040h]
fadd dword ptr [esp + 024h]
fld dword ptr [esp + 030h]
fmul dword ptr ds:[unk_85a5c0]
fld dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_858b44]
fxch st(1)
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 01Ch]
fxch st(2)
fadd st(0), st(2)
fstp dword ptr [esp + 020h]
mov edx, dword ptr [esp + 020h]
fstp st(1)
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 024h]
fadd dword ptr ds:[unk_858c80]
fstp dword ptr [esp]
push edx
push eax
call near ptr _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity
mov al, byte ptr [esp + 033h]
add esp, 014h
test al, al
je short loc_51ee10
fadd dword ptr ds:[unk_859028]
fstp dword ptr [esp + 018h]
jmp short loc_51ee4d
loc_51ee10:
mov edx, dword ptr [esp + 014h]
fstp st(0)
fld dword ptr [esp + 018h]
mov eax, dword ptr [esp + 010h]
fsub dword ptr ds:[unk_858c80]
lea ecx, [esp + 01Fh]
push ecx
push ecx
fstp dword ptr [esp]
push edx
push eax
call near ptr _ZN6CWorld19FindRoofZFor3DCoordEfffPb
mov al, byte ptr [esp + 02Fh]
add esp, 010h
test al, al
je short loc_51ee4b
fadd dword ptr ds:[unk_859028]
fstp dword ptr [esp + 018h]
jmp short loc_51ee4d
loc_51ee4b:
fstp st(0)
loc_51ee4d:
push 0
push 0
push 0
push 0
push 0
push 0
push 1
lea ecx, [esp + 02Ch]
push ecx
lea edx, [esp + 02A8h]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_51f0ec
lea eax, [esp + 02Ch]
push eax
lea ecx, [esp + 014h]
push ecx
mov ecx, edi
mov dword ptr [esp + 034h], 0
mov dword ptr [esp + 038h], 0
mov dword ptr [esp + 03Ch], 0
call near ptr _ZN7CCamera26SetCamPositionForFixedModeERK7CVectorS2_
push 2
push 2
push 0Fh
jmp near ptr loc_51ffad
loc_51eeb7:
push 2
push 2
push 010h
push -1
call near ptr _Z16FindPlayerEntityi
add esp, 4
push eax
mov ecx, edi
call near ptr _ZN7CCamera11TakeControlEP7CEntityssi
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 0290h
ret 4
loc_51eede:
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
mov ecx, eax
call near ptr CPed__GetWantedLevel
cmp eax, 1
jl near ptr loc_51f0ec
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je near ptr loc_51f0ec
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_51ef45
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 0590h]
add esp, 8
cmp ecx, 5
jne short loc_51ef45
mov edx, dword ptr [edi + 0958h]
cmp word ptr [edx + 022h], 01CCh
jne near ptr loc_51f0ec
loc_51ef45:
mov ebp, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
mov ebx, dword ptr [ebp + 8]
test ebx, ebx
mov dword ptr [esp + 040h], ebp
je near ptr loc_51f0ec
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_51ef60:
dec ebx
push ebx
mov ecx, ebp
mov dword ptr [esp + 040h], ebx
call near ptr _CPool_CVehicle__atIndex
mov esi, eax
test esi, esi
je near ptr loc_51f0e4
mov eax, dword ptr [esi + 0590h]
test eax, eax
jne near ptr loc_51f0e4
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
cmp esi, eax
je near ptr loc_51f0e4
test byte ptr [esi + 0428h], 1
je near ptr loc_51f0e4
mov al, byte ptr [esi + 036h]
and al, 0F8h
cmp al, 018h
jne near ptr loc_51f0e4
mov eax, dword ptr [esi + 014h]
test eax, eax
lea edi, [eax + 030h]
jne short loc_51efc0
lea edi, [esi + 4]
loc_51efc0:
lea ecx, [esp + 0120h]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [edi]
fsub dword ptr [eax]
mov eax, dword ptr [esi + 014h]
add esp, 8
test eax, eax
fstp dword ptr [esp + 054h]
lea edi, [eax + 030h]
jne short loc_51efe7
lea edi, [esi + 4]
loc_51efe7:
lea edx, [esp + 01E0h]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [edi + 4]
fsub dword ptr [eax + 4]
mov eax, dword ptr [esi + 014h]
add esp, 8
test eax, eax
fstp dword ptr [esp + 058h]
je short loc_51f00f
add eax, 030h
jmp short loc_51f012
loc_51f00f:
lea eax, [esi + 4]
loc_51f012:
push eax
lea eax, [esp + 07Ch]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
lea ecx, [esp + 0248h]
push ecx
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858ca4]
fnstsw ax
test ah, 5
jp near ptr loc_51f0e4
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov edi, dword ptr [eax + 014h]
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
fld dword ptr [esp + 068h]
mov edx, dword ptr [eax + 014h]
fmul dword ptr [edx + 014h]
add esp, 010h
fld dword ptr [esp + 054h]
fmul dword ptr [edi + 010h]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_51f0e4
mov edi, dword ptr [esi + 014h]
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ebx, dword ptr [eax + 014h]
mov ebp, dword ptr [esi + 014h]
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov eax, dword ptr [eax + 014h]
fld dword ptr [eax + 014h]
add esp, 010h
fmul dword ptr [ebp + 014h]
fld dword ptr [ebx + 010h]
fmul dword ptr [edi + 010h]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_858c98]
fnstsw ax
test ah, 041h
jne short loc_51f0dc
mov ecx, dword ptr [esp + 05Ch]
push 2
push 2
push 012h
push esi
call near ptr _ZN7CCamera11TakeControlEP7CEntityssi
call near ptr _Z26CameraObscuredByWaterLevelv
test al, al
je near ptr loc_520101
loc_51f0dc:
mov ebp, dword ptr [esp + 040h]
mov ebx, dword ptr [esp + 03Ch]
loc_51f0e4:
test ebx, ebx
jne near ptr loc_51ef60
loc_51f0ec:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 0290h
ret 4
loc_51f0fb:
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
mov ecx, eax
call near ptr CPed__GetWantedLevel
cmp eax, 1
jl short loc_51f0ec
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_51f0ec
mov ebp, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
mov ebx, dword ptr [ebp + 8]
push 0
push -1
mov dword ptr [esp + 060h], ebp
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_51f163
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 0590h]
add esp, 8
cmp ecx, 5
jne short loc_51f163
mov ecx, dword ptr [edi + 0958h]
cmp word ptr [ecx + 022h], 01CCh
jne short loc_51f0ec
loc_51f163:
test ebx, ebx
je short loc_51f0ec
loc_51f167:
dec ebx
push ebx
mov ecx, ebp
mov dword ptr [esp + 040h], ebx
call near ptr _CPool_CVehicle__atIndex
mov esi, eax
test esi, esi
je near ptr loc_51f375
mov eax, dword ptr [esi + 0590h]
test eax, eax
jne near ptr loc_51f375
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
cmp esi, eax
je near ptr loc_51f375
test byte ptr [esi + 0428h], 1
je near ptr loc_51f375
mov eax, dword ptr [esi + 014h]
test eax, eax
lea edi, [eax + 030h]
jne short loc_51f1ba
lea edi, [esi + 4]
loc_51f1ba:
lea edx, [esp + 0150h]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [edi]
fsub dword ptr [eax]
mov eax, dword ptr [esi + 014h]
add esp, 8
test eax, eax
fstp dword ptr [esp + 054h]
lea edi, [eax + 030h]
jne short loc_51f1e1
lea edi, [esi + 4]
loc_51f1e1:
lea eax, [esp + 01F8h]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [edi + 4]
fsub dword ptr [eax + 4]
mov eax, dword ptr [esi + 014h]
add esp, 8
test eax, eax
fstp dword ptr [esp + 040h]
je short loc_51f209
add eax, 030h
jmp short loc_51f20c
loc_51f209:
lea eax, [esi + 4]
loc_51f20c:
push eax
lea ecx, [esp + 016Ch]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
lea edx, [esp + 0278h]
push edx
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858ca4]
fnstsw ax
test ah, 5
jp near ptr loc_51f375
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov edi, dword ptr [eax + 014h]
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
fld dword ptr [esp + 050h]
mov eax, dword ptr [eax + 014h]
fmul dword ptr [eax + 014h]
add esp, 010h
fld dword ptr [esp + 054h]
fmul dword ptr [edi + 010h]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp near ptr loc_51f375
mov edi, dword ptr [esi + 014h]
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ebx, dword ptr [eax + 014h]
mov ebp, dword ptr [esi + 014h]
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 014h]
fld dword ptr [ecx + 014h]
add esp, 010h
fmul dword ptr [ebp + 014h]
fld dword ptr [ebx + 010h]
fmul dword ptr [edi + 010h]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_858c98]
fnstsw ax
test ah, 041h
jne near ptr loc_51f36d
lea edx, [esp + 06Ch]
mov dword ptr [esp + 06Ch], 0BFB33333h
mov dword ptr [esp + 070h], 0C0133333h
mov dword ptr [esp + 074h], 03E99999Ah
mov eax, dword ptr [esi + 014h]
push edx
push eax
lea eax, [esp + 0188h]
push eax
call near ptr _Z11Multiply3x3RK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov edi, dword ptr [esi + 014h]
mov dword ptr [esp + 038h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 03Ch], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
test edi, edi
mov dword ptr [esp + 034h], eax
lea eax, [edi + 030h]
jne short loc_51f316
lea eax, [esi + 4]
loc_51f316:
push eax
lea ecx, [esp + 030h]
call near ptr _vectorOpPlus
test edi, edi
je short loc_51f329
add edi, 030h
jmp short loc_51f32c
loc_51f329:
lea edi, [esi + 4]
loc_51f32c:
push 0
push 0
push 0
push 0
push 0
push 0
push 1
lea ecx, [esp + 048h]
push ecx
push edi
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_51f0ec
mov ecx, dword ptr [esp + 05Ch]
push 2
push 2
push 0Eh
push esi
call near ptr _ZN7CCamera11TakeControlEP7CEntityssi
call near ptr _Z26CameraObscuredByWaterLevelv
test al, al
je near ptr loc_520101
loc_51f36d:
mov ebp, dword ptr [esp + 058h]
mov ebx, dword ptr [esp + 03Ch]
loc_51f375:
test ebx, ebx
jne near ptr loc_51f167
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 0290h
ret 4
loc_51f38c:
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je near ptr loc_51f0ec
lea edx, [esp + 0210h]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
mov ecx, dword ptr [eax]
mov dword ptr [esp + 018h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], edx
mov eax, dword ptr [eax + 8]
push -1
mov dword ptr [esp + 024h], eax
call near ptr _Z15FindPlayerSpeedi
mov ecx, dword ptr [eax]
mov dword ptr [esp + 02Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 030h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 034h], eax
add esp, 0Ch
lea ecx, [esp + 020h]
mov dword ptr [esp + 028h], 0
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_86322c]
lea ecx, [esp + 084h]
fld dword ptr [esp + 024h]
push -1
fmul dword ptr ds:[unk_86322c]
push ecx
fld dword ptr [esp + 030h]
fmul dword ptr ds:[unk_86322c]
fstp dword ptr [esp + 03Ch]
fxch st(1)
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
fadd st(0), st(1)
fstp dword ptr [esp + 01Ch]
fstp st(0)
fld dword ptr [esp + 03Ch]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [eax + 8]
push 0
fadd dword ptr ds:[unk_858b8c]
push -1
fstp dword ptr [esp + 028h]
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 0590h]
add esp, 010h
cmp ecx, 5
jne short loc_51f477
fld dword ptr [esp + 018h]
fadd dword ptr ds:[fOne]
fstp dword ptr [esp + 018h]
loc_51f477:
push 0
push 0
push 0
push 0
push 0
push 0
push 1
lea edx, [esp + 02Ch]
push edx
lea eax, [esp + 0BCh]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_51f0ec
lea ecx, [esp + 010h]
push ecx
lea edx, [esp + 0B8h]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
lea eax, [esp + 034h]
push eax
call near ptr CVector__Sub
add esp, 0Ch
lea ecx, [esp + 010h]
push ecx
lea edx, [esp + 0D0h]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
lea eax, [esp + 0ECh]
push eax
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 054h], ecx
add esp, 0Ch
lea ecx, [esp + 02Ch]
mov dword ptr [esp + 04Ch], edx
mov dword ptr [esp + 050h], eax
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858ff8]
fnstsw ax
test ah, 041h
jne short loc_51f559
push -1
call near ptr _Z15FindPlayerSpeedi
fld dword ptr [esp + 050h]
fmul dword ptr [eax + 4]
add esp, 4
fld dword ptr [eax + 8]
fmul dword ptr ds:[fZero]
faddp st(1), st(0)
fld dword ptr [esp + 048h]
fmul dword ptr [eax]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je near ptr loc_51f0ec
loc_51f559:
lea ecx, [esp + 02Ch]
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858b3c]
jmp near ptr loc_51e8cb
loc_51f56d:
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je near ptr loc_51f0ec
lea eax, [esp + 0FCh]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
mov ecx, dword ptr [eax]
mov dword ptr [esp + 018h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], edx
mov eax, dword ptr [eax + 8]
push -1
mov dword ptr [esp + 024h], eax
call near ptr _Z15FindPlayerSpeedi
mov ecx, dword ptr [eax]
mov dword ptr [esp + 02Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 030h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 034h], eax
add esp, 0Ch
lea ecx, [esp + 020h]
mov dword ptr [esp + 028h], 0
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [esp + 024h]
mov edx, dword ptr [esp + 020h]
push ecx
push edx
call near ptr _ZN8CGeneral11GetATanOfXYEff
fadd dword ptr ds:[unk_8630f8]
mov eax, dword ptr [esp + 030h]
add esp, 8
fld st(0)
lea ecx, [esp + 020h]
fcos
mov dword ptr [esp + 028h], eax
fxch st(1)
fsin
fstp dword ptr [esp + 030h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 020h]
lea ecx, [esp + 0114h]
fmul dword ptr ds:[unk_858ca4]
push -1
fld dword ptr [esp + 028h]
push ecx
fmul dword ptr ds:[unk_858ca4]
fld dword ptr [esp + 030h]
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 03Ch]
fxch st(1)
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
fadd st(0), st(1)
fstp dword ptr [esp + 01Ch]
fstp st(0)
fld dword ptr [esp + 03Ch]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [eax + 8]
mov ecx, dword ptr [esp + 01Ch]
fsub dword ptr ds:[unk_859b4c]
lea edx, [esp + 042h]
push edx
mov edx, dword ptr [esp + 01Ch]
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
push eax
mov byte ptr [esp + 04Ah], 0
push ecx
push edx
call near ptr _ZN6CWorld19FindRoofZFor3DCoordEfffPb
fstp dword ptr [esp + 054h]
mov al, byte ptr [esp + 052h]
add esp, 018h
cmp al, 1
jne short loc_51f6b9
fld dword ptr [esp + 03Ch]
fadd dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 018h]
jmp short loc_51f733
loc_51f6b9:
mov ecx, dword ptr [esp + 018h]
mov edx, dword ptr [esp + 014h]
push 0
push 0
lea eax, [esp + 044h]
push eax
mov eax, dword ptr [esp + 01Ch]
push ecx
push edx
push eax
call near ptr _ZN11CWaterLevel20GetWaterLevelNoWavesEfffPfS0_S0_
add esp, 018h
test al, al
je short loc_51f733
mov ecx, dword ptr ds:[unk_8cc8c0]
push 0
push -1
mov dword ptr [esp + 048h], ecx
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_51f716
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 0590h]
add esp, 8
cmp ecx, 5
jne short loc_51f716
fld dword ptr ds:[unk_8cc8c4]
jmp short loc_51f71a
loc_51f716:
fld dword ptr [esp + 040h]
loc_51f71a:
fadd dword ptr [esp + 03Ch]
fld dword ptr [esp + 018h]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_51f731
fstp dword ptr [esp + 018h]
jmp short loc_51f733
loc_51f731:
fstp st(0)
loc_51f733:
push 0
push 0
push 0
push 0
push 0
push 0
push 1
lea edx, [esp + 02Ch]
push edx
lea eax, [esp + 014Ch]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_51f0ec
lea ecx, [esp + 010h]
push ecx
lea edx, [esp + 0148h]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
lea eax, [esp + 034h]
push eax
call near ptr CVector__Sub
add esp, 0Ch
lea ecx, [esp + 02Ch]
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858b40]
fnstsw ax
test ah, 041h
je near ptr loc_51f0ec
lea ecx, [esp + 02Ch]
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858b3c]
jmp near ptr loc_51e8cb
loc_51f7bc:
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je near ptr loc_51f0ec
lea eax, [esp + 015Ch]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
mov ecx, dword ptr [eax]
mov dword ptr [esp + 018h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], edx
mov eax, dword ptr [eax + 8]
push -1
mov dword ptr [esp + 024h], eax
call near ptr _Z15FindPlayerSpeedi
mov ecx, dword ptr [eax]
mov dword ptr [esp + 02Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 030h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 034h], eax
add esp, 0Ch
lea ecx, [esp + 020h]
mov dword ptr [esp + 028h], 0
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [esp + 024h]
mov edx, dword ptr [esp + 020h]
push ecx
push edx
call near ptr _ZN8CGeneral11GetATanOfXYEff
fadd dword ptr ds:[unk_863228]
mov eax, dword ptr [esp + 030h]
add esp, 8
fld st(0)
lea ecx, [esp + 020h]
fcos
mov dword ptr [esp + 028h], eax
fxch st(1)
fsin
fstp dword ptr [esp + 030h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 020h]
lea ecx, [esp + 0174h]
fmul dword ptr ds:[unk_858fe8]
push -1
fld dword ptr [esp + 028h]
push ecx
fmul dword ptr ds:[unk_858fe8]
fld dword ptr [esp + 030h]
fmul dword ptr ds:[unk_858fe8]
fstp dword ptr [esp + 03Ch]
fxch st(1)
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
fadd st(0), st(1)
fstp dword ptr [esp + 01Ch]
fstp st(0)
fld dword ptr [esp + 03Ch]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [eax + 8]
mov ecx, dword ptr [esp + 01Ch]
fsub dword ptr ds:[fOne]
lea edx, [esp + 042h]
push edx
mov edx, dword ptr [esp + 01Ch]
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
push eax
mov byte ptr [esp + 04Ah], 0
push ecx
push edx
call near ptr _ZN6CWorld19FindRoofZFor3DCoordEfffPb
fstp dword ptr [esp + 054h]
mov al, byte ptr [esp + 052h]
add esp, 018h
cmp al, 1
jne short loc_51f908
fld dword ptr [esp + 03Ch]
fadd dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 018h]
jmp short loc_51f982
loc_51f908:
mov ecx, dword ptr [esp + 018h]
mov edx, dword ptr [esp + 014h]
push 0
push 0
lea eax, [esp + 044h]
push eax
mov eax, dword ptr [esp + 01Ch]
push ecx
push edx
push eax
call near ptr _ZN11CWaterLevel20GetWaterLevelNoWavesEfffPfS0_S0_
add esp, 018h
test al, al
je short loc_51f982
mov ecx, dword ptr ds:[unk_8cc8c0]
push 0
push -1
mov dword ptr [esp + 048h], ecx
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_51f965
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 0590h]
add esp, 8
cmp ecx, 5
jne short loc_51f965
fld dword ptr ds:[unk_8cc8c4]
jmp short loc_51f969
loc_51f965:
fld dword ptr [esp + 040h]
loc_51f969:
fadd dword ptr [esp + 03Ch]
fld dword ptr [esp + 018h]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_51f980
fstp dword ptr [esp + 018h]
jmp short loc_51f982
loc_51f980:
fstp st(0)
loc_51f982:
push 0
push 0
push 0
push 0
push 0
push 0
push 1
lea edx, [esp + 02Ch]
push edx
lea eax, [esp + 01ACh]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_51f0ec
lea ecx, [esp + 010h]
push ecx
lea edx, [esp + 01A8h]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
lea eax, [esp + 01C4h]
push eax
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [esp + 02Ch], ecx
lea ecx, [esp + 010h]
push ecx
mov dword ptr [esp + 034h], edx
lea edx, [esp + 01D8h]
push -1
push edx
mov dword ptr [esp + 040h], eax
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
lea eax, [esp + 01F4h]
push eax
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 054h], ecx
add esp, 0Ch
lea ecx, [esp + 02Ch]
mov dword ptr [esp + 04Ch], edx
mov dword ptr [esp + 050h], eax
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858b40]
fnstsw ax
test ah, 041h
jne short loc_51fa7b
push -1
call near ptr _Z15FindPlayerSpeedi
fld dword ptr [esp + 050h]
fmul dword ptr [eax + 4]
add esp, 4
fld dword ptr [eax + 8]
fmul dword ptr ds:[fZero]
faddp st(1), st(0)
fld dword ptr [esp + 048h]
fmul dword ptr [eax]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je near ptr loc_51f0ec
loc_51fa7b:
lea ecx, [esp + 02Ch]
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858ca0]
jmp near ptr loc_51e8cb
loc_51fa8f:
lea eax, [esp + 0204h]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
mov ecx, dword ptr [eax]
mov dword ptr [esp + 018h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], edx
mov eax, dword ptr [eax + 8]
push 0
push -1
mov dword ptr [esp + 028h], eax
call near ptr _Z17FindPlayerVehicleib
add esp, 010h
test eax, eax
mov esi, 5
je short loc_51fae9
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 0590h]
add esp, 8
cmp ecx, esi
jne short loc_51fae9
fld dword ptr [esp + 018h]
fadd dword ptr ds:[unk_858f84]
jmp short loc_51faf3
loc_51fae9:
fld dword ptr [esp + 018h]
fsub dword ptr ds:[unk_858f84]
loc_51faf3:
push -1
fstp dword ptr [esp + 01Ch]
call near ptr _Z15FindPlayerSpeedi
mov ecx, dword ptr [eax]
mov dword ptr [esp + 024h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 028h], edx
mov eax, dword ptr [eax + 8]
push edx
push ecx
mov dword ptr [esp + 034h], eax
call near ptr _ZN8CGeneral11GetATanOfXYEff
fadd dword ptr ds:[unk_863224]
add esp, 0Ch
lea ecx, [esp + 020h]
fld st(0)
mov dword ptr [esp + 028h], 0
fcos
fxch st(1)
fsin
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 020h]
fadd st(0), st(1)
fstp dword ptr [esp + 020h]
fstp st(0)
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 020h]
push 0
fmul dword ptr ds:[unk_858b48]
lea ecx, [esp + 03Fh]
fld dword ptr [esp + 028h]
push ecx
fmul dword ptr ds:[unk_858b48]
mov byte ptr [esp + 043h], 0
fld dword ptr [esp + 030h]
fmul dword ptr ds:[unk_858b48]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 018h]
fadd st(0), st(2)
fstp dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
fadd st(0), st(1)
fstp dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 01Ch]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 03Ch]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
mov edx, dword ptr [esp + 020h]
push edx
push eax
push ecx
call near ptr _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity
fst dword ptr [esp + 058h]
fcomp dword ptr ds:[fOne]
add esp, 014h
fnstsw ax
test ah, 044h
jp short loc_51fbf4
fld dword ptr [esp + 018h]
fcomp dword ptr [esp + 044h]
fnstsw ax
test ah, 5
jp near ptr loc_51fc6c
fld dword ptr [esp + 044h]
fadd dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 018h]
jmp short loc_51fc6c
loc_51fbf4:
mov eax, dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 014h]
push 0
push 0
lea edx, [esp + 04Ch]
push edx
mov edx, dword ptr [esp + 01Ch]
push eax
push ecx
push edx
call near ptr _ZN11CWaterLevel20GetWaterLevelNoWavesEfffPfS0_S0_
add esp, 018h
test al, al
je short loc_51fc6c
mov eax, dword ptr ds:[unk_8cc8c0]
push 0
push -1
mov dword ptr [esp + 048h], eax
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_51fc4f
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 0590h]
add esp, 8
cmp ecx, esi
jne short loc_51fc4f
fld dword ptr ds:[unk_8cc8c4]
jmp short loc_51fc53
loc_51fc4f:
fld dword ptr [esp + 040h]
loc_51fc53:
fadd dword ptr [esp + 044h]
fld dword ptr [esp + 018h]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_51fc6a
fstp dword ptr [esp + 018h]
jmp short loc_51fc6c
loc_51fc6a:
fstp st(0)
loc_51fc6c:
push 0
push 0
push 0
push 0
push 0
push 0
push 1
lea ecx, [esp + 02Ch]
push ecx
lea edx, [esp + 023Ch]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_51f0ec
lea eax, [esp + 010h]
push eax
lea ecx, [esp + 0238h]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
lea edx, [esp + 034h]
push edx
call near ptr CVector__Sub
add esp, 0Ch
lea ecx, [esp + 02Ch]
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_863208]
fnstsw ax
test ah, 041h
je near ptr loc_51f0ec
lea ecx, [esp + 02Ch]
call near ptr CVector__Magnitude
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jnp near ptr loc_51f0ec
lea eax, [esp + 02Ch]
push eax
lea ecx, [esp + 014h]
push ecx
jmp near ptr loc_51e8e0
loc_51fd0a:
lea edx, [esp + 024Ch]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
mov ecx, dword ptr [eax]
mov dword ptr [esp + 018h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], edx
mov eax, dword ptr [eax + 8]
push 0
push -1
mov dword ptr [esp + 028h], eax
call near ptr _Z17FindPlayerVehicleib
add esp, 010h
test eax, eax
mov esi, 5
je short loc_51fd64
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 0590h]
add esp, 8
cmp ecx, esi
jne short loc_51fd64
fld dword ptr [esp + 018h]
fadd dword ptr ds:[unk_858b90]
jmp short loc_51fd6e
loc_51fd64:
fld dword ptr [esp + 018h]
fsub dword ptr ds:[fOne]
loc_51fd6e:
push -1
fstp dword ptr [esp + 01Ch]
call near ptr _Z15FindPlayerSpeedi
mov ecx, dword ptr [eax]
mov dword ptr [esp + 024h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 028h], edx
mov eax, dword ptr [eax + 8]
push edx
push ecx
mov dword ptr [esp + 034h], eax
call near ptr _ZN8CGeneral11GetATanOfXYEff
fadd dword ptr ds:[unk_863220]
add esp, 0Ch
lea ecx, [esp + 020h]
fld st(0)
mov dword ptr [esp + 028h], 0
fcos
fxch st(1)
fsin
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 020h]
fadd st(0), st(1)
fstp dword ptr [esp + 020h]
fstp st(0)
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 020h]
push 0
fmul dword ptr ds:[unk_86321c]
lea ecx, [esp + 03Fh]
fld dword ptr [esp + 028h]
push ecx
fmul dword ptr ds:[unk_86321c]
mov byte ptr [esp + 043h], 0
fld dword ptr [esp + 030h]
fmul dword ptr ds:[unk_86321c]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 018h]
fadd st(0), st(2)
fstp dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
fadd st(0), st(1)
fstp dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 01Ch]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 03Ch]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
mov edx, dword ptr [esp + 020h]
push edx
push eax
push ecx
call near ptr _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity
fst dword ptr [esp + 058h]
fcomp dword ptr ds:[fOne]
add esp, 014h
fnstsw ax
test ah, 044h
jp short loc_51fe6f
fld dword ptr [esp + 018h]
fcomp dword ptr [esp + 044h]
fnstsw ax
test ah, 5
jp near ptr loc_51fee7
fld dword ptr [esp + 044h]
fadd dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 018h]
jmp short loc_51fee7
loc_51fe6f:
mov eax, dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 014h]
push 0
push 0
lea edx, [esp + 04Ch]
push edx
mov edx, dword ptr [esp + 01Ch]
push eax
push ecx
push edx
call near ptr _ZN11CWaterLevel20GetWaterLevelNoWavesEfffPfS0_S0_
add esp, 018h
test al, al
je short loc_51fee7
mov eax, dword ptr ds:[unk_8cc8c0]
push 0
push -1
mov dword ptr [esp + 048h], eax
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_51feca
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 0590h]
add esp, 8
cmp ecx, esi
jne short loc_51feca
fld dword ptr ds:[unk_8cc8c4]
jmp short loc_51fece
loc_51feca:
fld dword ptr [esp + 040h]
loc_51fece:
fadd dword ptr [esp + 044h]
fld dword ptr [esp + 018h]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_51fee5
fstp dword ptr [esp + 018h]
jmp short loc_51fee7
loc_51fee5:
fstp st(0)
loc_51fee7:
push 0
push 0
push 0
push 0
push 0
push 0
push 1
lea ecx, [esp + 02Ch]
push ecx
lea edx, [esp + 0284h]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_51f0ec
lea eax, [esp + 010h]
push eax
lea ecx, [esp + 0280h]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
lea edx, [esp + 029Ch]
push edx
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 038h], ecx
add esp, 0Ch
lea ecx, [esp + 02Ch]
mov dword ptr [esp + 030h], edx
mov dword ptr [esp + 034h], eax
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_863204]
fnstsw ax
test ah, 041h
je near ptr loc_51f0ec
lea ecx, [esp + 02Ch]
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858ca0]
jmp near ptr loc_51e8cb
loc_51ff87:
movzx eax, byte ptr [edi + 059h]
imul eax, eax, 0238h
push 1
lea ecx, [eax + edi*1 + 0174h]
call near ptr _ZN4CCam23Process_DW_HeliChaseCamEb
test al, al
je near ptr loc_51f0ec
push 2
push 2
push 038h
loc_51ffad:
push -1
call near ptr _Z16FindPlayerEntityi
add esp, 4
push eax
mov ecx, edi
call near ptr _ZN7CCamera11TakeControlEP7CEntityssi
call near ptr _Z26CameraObscuredByWaterLevelv
pop edi
neg al
pop esi
sbb al, al
pop ebp
inc al
pop ebx
add esp, 0290h
ret 4
loc_51ffd7:
movzx ecx, byte ptr [edi + 059h]
imul ecx, ecx, 0238h
push 1
lea ecx, [ecx + edi*1 + 0174h]
call near ptr _ZN4CCam20Process_DW_CamManCamEb
test al, al
je near ptr loc_51f0ec
push 2
push 2
push 039h
jmp short loc_51ffad
loc_51ffff:
movzx edx, byte ptr [edi + 059h]
imul edx, edx, 0238h
push 1
lea ecx, [edx + edi*1 + 0174h]
call near ptr _ZN4CCam19Process_DW_BirdyCamEb
test al, al
je near ptr loc_51f0ec
push 2
push 2
push 03Ah
jmp short loc_51ffad
loc_520027:
movzx eax, byte ptr [edi + 059h]
imul eax, eax, 0238h
push 1
lea ecx, [eax + edi*1 + 0174h]
call near ptr _ZN4CCam26Process_DW_PlaneSpotterCamEb
test al, al
je near ptr loc_51f0ec
push 2
push 2
push 03Bh
jmp near ptr loc_51ffad
loc_520052:
pop edi
pop esi
pop ebp
mov byte ptr ds:[unk_b6f059], 0
xor al, al
pop ebx
add esp, 0290h
ret 4
loc_520068:
movzx ecx, byte ptr [edi + 059h]
imul ecx, ecx, 0238h
push 1
lea ecx, [ecx + edi*1 + 0174h]
call near ptr _ZN4CCam20Process_DW_PlaneCam1Eb
test al, al
je near ptr loc_51f0ec
push 2
push 2
push 03Eh
jmp near ptr loc_51ffad
loc_520093:
movzx edx, byte ptr [edi + 059h]
imul edx, edx, 0238h
push 1
lea ecx, [edx + edi*1 + 0174h]
call near ptr _ZN4CCam20Process_DW_PlaneCam2Eb
test al, al
je near ptr loc_51f0ec
push 2
push 2
push 03Fh
jmp near ptr loc_51ffad
loc_5200be:
movzx eax, byte ptr [edi + 059h]
imul eax, eax, 0238h
push 1
lea ecx, [eax + edi*1 + 0174h]
call near ptr _ZN4CCam20Process_DW_PlaneCam3Eb
test al, al
je near ptr loc_51f0ec
push 2
push 2
push 040h
jmp near ptr loc_51ffad
loc_5200e9:
push 2
push 2
push 012h
push -1
call near ptr _Z16FindPlayerEntityi
add esp, 4
push eax
mov ecx, edi
call near ptr _ZN7CCamera11TakeControlEP7CEntityssi
loc_520101:
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 0290h
ret 4
loc_520110:
dd offset loc_51e587
dd offset loc_51e690
dd offset loc_51e90a
dd offset loc_51ebbc
dd offset loc_51f0ec
dd offset loc_51ed1f
dd offset loc_51eeb7
dd offset loc_51eede
dd offset loc_51f0fb
dd offset loc_51f0ec
dd offset loc_51f0ec
dd offset loc_51f0ec
dd offset loc_51f0ec
dd offset loc_51f0ec
dd offset loc_51f0ec
dd offset loc_51f38c
dd offset loc_51f56d
dd offset loc_51f7bc
dd offset loc_51fa8f
dd offset loc_51fd0a
dd offset loc_51ff87
dd offset loc_51ffd7
dd offset loc_51ffff
dd offset loc_520027
dd offset loc_520052
dd offset loc_520052
dd offset loc_520068
dd offset loc_520093
dd offset loc_5200be
dd offset loc_5200e9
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
