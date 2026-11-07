.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CPlaceable10GetHeadingEv:near
extern CVector__Add:near
extern CVector__Scale_0:near
extern CVector__Scale_1:near
extern CVector__Sub:near
extern TheCamera:byte
extern _Pi:byte
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z13CamShakeNoPosP7CCameraf:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN22CTaskSimpleGangDriveBy7FireGunEP4CPed:near
extern _ZN22CTaskSimpleGangDriveByC2EP7CEntityPK7CVectorfaab:near
extern _ZN22CTaskSimpleGangDriveByD2Ev:near
extern _ZN4CCam18RotCamIfInFrontCarERK7CVectorf:near
extern _ZN4CPad14GetCarGunFiredEv:near
extern _ZN4CPad15AimWeaponUpDownEP4CPed:near
extern _ZN4CPad18AimWeaponLeftRightEP4CPed:near
extern _ZN4CPad6GetPadEi:near
extern _ZN4CPed14GetWeaponSkillEv:near
extern _ZN5CDraw15ms_fAspectRatioE:byte
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CWorld7PlayersE:byte
extern _ZN7CEntity11GetColModelEv:near
extern _ZN7CWeapon38FindNearestTargetEntityWithScreenCoorsEfff7CVectorPfS1_:near
extern _ZN7CWeapon6UpdateEP4CPed:near
extern _ZNK7CWeapon11IsTypeMeleeEv:near
extern _ZNK8CVehicle13CanPedLeanOutEP4CPed:near
extern _ZNK8CVehicle20GetVehicleAppearanceEv:near
extern __CIpow:near
extern __ftol2:near
extern _eh_handler_519810:near
extern _minusPi:byte
extern _twoPi:byte
extern _vectorOpPlus:near
extern fOne:byte
extern fVehicleLODDistance:byte
extern fZero:byte
extern strength:byte
extern sub_509ce0:near
extern sub_514030:near
extern unk_858628:byte
extern unk_858b3c:byte
extern unk_858bb0:byte
extern unk_858c20:byte
extern unk_858c58:byte
extern unk_858cac:byte
extern unk_858f0c:byte
extern unk_858f44:byte
extern unk_858fb8:byte
extern unk_858fc4:byte
extern unk_858fe4:byte
extern unk_859ab0:byte
extern unk_859b50:byte
extern unk_85a5c4:byte
extern unk_862f60:byte
extern unk_862f64:byte
extern unk_862f68:byte
extern unk_862f6c:byte
extern unk_862f70:byte
extern unk_862f74:byte
extern unk_862f78:byte
extern unk_862f7c:byte
extern unk_862f80:byte
extern unk_862f84:byte
extern unk_862f88:byte
extern unk_862f8c:byte
extern unk_862f90:byte
extern unk_862f94:byte
extern unk_8631ac:byte
extern unk_8631d4:byte
extern unk_8631f8:byte
extern unk_8cc53c:byte
extern unk_8cc540:byte
extern unk_8cc544:byte
extern unk_8cc600:byte
extern unk_8cc608:byte
extern unk_8ccd1c:byte
extern unk_b7cf28:byte
public _ZN4CCam38Process_Cam_TwoPlayer_InCarAndShootingEv
public loc_51985e
public loc_519861
public loc_51988a
public loc_51988d
public loc_5198b6
public loc_5198c9
public loc_5198db
public loc_51992f
public loc_51996f
public loc_51998e
public loc_5199ab
public loc_519a8e
public loc_519a91
public loc_519b4d
public loc_519b68
public loc_519bba
public loc_519bd5
public loc_519be1
public loc_519c17
public loc_519c45
public loc_519c82
public loc_519cbf
public loc_519d3a
public loc_519d66
public loc_519d6a
public loc_519e09
public loc_519e4e
public loc_519e50
public loc_519ebb
public loc_519eee
public loc_519efd
public loc_519f17
public loc_519f19
public loc_519f81
public loc_519fc1
public loc_519ff8
public loc_51a022
public loc_51a037
public loc_51a054
public loc_51a185
public loc_51a1f2
public loc_51a1f5
public loc_51a20e
public loc_51a2f2
public loc_51a304
public loc_51a35c
public loc_51a36f
public loc_51a388
public loc_51a42d
.text segment byte public use32 'CODE'
_ZN4CCam38Process_Cam_TwoPlayer_InCarAndShootingEv:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_519810
push eax
mov dword ptr fs:[0], esp
sub esp, 0C4h
push ebx
push ebp
push esi
mov esi, ecx
mov eax, dword ptr [esi + 021Ch]
mov cl, byte ptr [eax + 036h]
and cl, 7
cmp cl, 2
push edi
jne near ptr loc_51a42d
mov ecx, dword ptr ds:[_ZN6CWorld7PlayersE]
mov ebx, dword ptr [ecx + 058Ch]
mov eax, dword ptr [ebx + 014h]
test eax, eax
je short loc_51985e
add eax, 030h
jmp short loc_519861
loc_51985e:
lea eax, [ebx + 4]
loc_519861:
mov edx, dword ptr [eax]
mov dword ptr [esp + 01Ch], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 024h], eax
mov eax, dword ptr [ebx + 014h]
test eax, eax
mov dword ptr [esp + 020h], edx
je short loc_51988a
fld dword ptr [eax + 014h]
fld dword ptr [eax + 010h]
fchs
fxch st(1)
fpatan
jmp short loc_51988d
loc_51988a:
fld dword ptr [ebx + 010h]
loc_51988d:
fsub dword ptr ds:[unk_858fe4]
mov eax, dword ptr [ebx + 0460h]
cmp eax, ecx
fstp dword ptr [esp + 030h]
jne short loc_5198b6
push 1
call near ptr _ZN4CPad6GetPadEi
mov ebp, dword ptr ds:[unk_b7cf28]
mov edi, eax
mov dword ptr [esp + 030h], edi
jmp short loc_5198c9
loc_5198b6:
push 0
call near ptr _ZN4CPad6GetPadEi
mov ebp, dword ptr ds:[_ZN6CWorld7PlayersE]
mov dword ptr [esp + 030h], eax
mov edi, eax
loc_5198c9:
mov eax, dword ptr [ebx + 0594h]
add esp, 4
test eax, eax
je short loc_5198db
cmp eax, 9
jne short loc_51992f
loc_5198db:
mov ecx, dword ptr [ebx + 014h]
fld dword ptr [ebx + 04Ch]
fmul dword ptr [ecx + 018h]
fld dword ptr [ebx + 048h]
fmul dword ptr [ecx + 014h]
faddp st(1), st(0)
fld dword ptr [ebx + 044h]
fmul dword ptr [ecx + 010h]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_8cc540]
fnstsw ax
test ah, 041h
jne short loc_51992f
fld dword ptr [ebx + 04Ch]
fmul dword ptr [ecx + 018h]
fld dword ptr [ebx + 048h]
fmul dword ptr [ecx + 014h]
faddp st(1), st(0)
fld dword ptr [ecx + 010h]
fmul dword ptr [ebx + 044h]
faddp st(1), st(0)
fsub dword ptr ds:[unk_8cc540]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fadd dword ptr [esi + 0B4h]
fstp dword ptr [esi + 0B4h]
loc_51992f:
fld dword ptr [esi + 0B4h]
fcomp dword ptr ds:[fVehicleLODDistance]
fnstsw ax
test ah, 041h
jne short loc_51996f
fld dword ptr ds:[unk_8cc544]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
fld dword ptr [esi + 0B4h]
fsub dword ptr ds:[fVehicleLODDistance]
fmul st(0), st(1)
fadd dword ptr ds:[fVehicleLODDistance]
fstp dword ptr [esi + 0B4h]
fstp st(0)
loc_51996f:
fld dword ptr [esi + 0B4h]
fcomp dword ptr ds:[unk_858628]
fnstsw ax
test ah, 041h
jne short loc_51998e
mov dword ptr [esi + 0B4h], 042C80000h
jmp short loc_5199ab
loc_51998e:
fld dword ptr [esi + 0B4h]
fcomp dword ptr ds:[fVehicleLODDistance]
fnstsw ax
test ah, 5
jp short loc_5199ab
mov dword ptr [esi + 0B4h], 0428C0000h
loc_5199ab:
push ebp
mov ecx, edi
call near ptr _ZN4CPad18AimWeaponLeftRightEP4CPed
movsx ecx, ax
mov dword ptr [esp + 010h], ecx
push ebp
mov ecx, edi
fild dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
call near ptr _ZN4CPad15AimWeaponUpDownEP4CPed
movsx edx, ax
neg edx
mov dword ptr [esp + 028h], edx
mov ecx, ebp
fild dword ptr [esp + 028h]
fld dword ptr [esp + 010h]
fabs
fst dword ptr [esp + 018h]
fld dword ptr [esi + 0B4h]
fmul dword ptr ds:[unk_85a5c4]
fst dword ptr [esp + 028h]
fmul dword ptr ds:[unk_859b50]
fmul st(0), st(1)
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_862f8c]
fmul dword ptr ds:[unk_862f8c]
fmul dword ptr [esp + 010h]
fadd dword ptr [esi + 0108h]
fstp dword ptr [esi + 0108h]
fstp st(0)
fld st(0)
fabs
fst dword ptr [esp + 010h]
fld dword ptr [esp + 028h]
fmul dword ptr ds:[unk_8631ac]
fmul st(0), st(1)
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_862f8c]
fmul dword ptr ds:[unk_862f8c]
fmul st(0), st(2)
fadd dword ptr [esi + 010Ch]
fstp dword ptr [esi + 010Ch]
movsx eax, byte ptr [ebp + 0718h]
imul eax, eax, 01Ch
fstp st(0)
fstp st(0)
mov edi, dword ptr [eax + ebp*1 + 05A0h]
lea eax, [eax + ebp*1 + 05A0h]
call near ptr _ZN4CPed14GetWeaponSkillEv
push eax
push edi
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov ecx, dword ptr [ebp + 014h]
add esp, 8
test ecx, ecx
mov dword ptr [esp + 038h], eax
je short loc_519a8e
add ecx, 030h
jmp short loc_519a91
loc_519a8e:
lea ecx, [ebp + 4]
loc_519a91:
fld dword ptr [eax + 8]
lea edx, [esp + 050h]
push edx
db 0DCh,0C0h ; fadd st(0), st(0)
lea eax, [esp + 050h]
push eax
mov eax, dword ptr [ecx]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [edx + 4], eax
mov eax, dword ptr [esi + 0108h]
push ecx
mov dword ptr [edx + 8], ecx
fstp dword ptr [esp]
mov edx, dword ptr [esi + 010Ch]
push edx
push eax
call near ptr _ZN7CWeapon38FindNearestTargetEntityWithScreenCoorsEfff7CVectorPfS1_
mov edi, eax
add esp, 020h
test edi, edi
mov dword ptr [esp + 048h], edi
je near ptr loc_519be1
fld dword ptr [esp + 018h]
fcomp dword ptr ds:[unk_858bb0]
fnstsw ax
test ah, 5
jp near ptr loc_519be1
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_858bb0]
fnstsw ax
test ah, 5
jp near ptr loc_519be1
fld dword ptr ds:[unk_862f90]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
fsubr dword ptr ds:[fOne]
fld dword ptr [esp + 04Ch]
fsub dword ptr [esi + 0108h]
fmulp st(1), st(0)
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_862f94]
fstp dword ptr [esp + 014h]
fcom dword ptr [esp + 014h]
fnstsw ax
test ah, 041h
jne short loc_519b4d
fstp st(0)
fld dword ptr [esp + 014h]
jmp short loc_519b68
loc_519b4d:
fld dword ptr [esp + 014h]
fchs
fstp dword ptr [esp + 014h]
fcom dword ptr [esp + 014h]
fnstsw ax
test ah, 5
jp short loc_519b68
fstp st(0)
fld dword ptr [esp + 014h]
loc_519b68:
fadd dword ptr [esi + 0108h]
fstp dword ptr [esi + 0108h]
fld dword ptr ds:[unk_862f90]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
fsubr dword ptr ds:[fOne]
fld dword ptr [esp + 050h]
fsub dword ptr [esi + 010Ch]
fmulp st(1), st(0)
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_862f94]
fstp dword ptr [esp + 014h]
fcom dword ptr [esp + 014h]
fnstsw ax
test ah, 041h
jne short loc_519bba
fstp st(0)
fld dword ptr [esp + 014h]
jmp short loc_519bd5
loc_519bba:
fld dword ptr [esp + 014h]
fchs
fstp dword ptr [esp + 014h]
fcom dword ptr [esp + 014h]
fnstsw ax
test ah, 5
jp short loc_519bd5
fstp st(0)
fld dword ptr [esp + 014h]
loc_519bd5:
fadd dword ptr [esi + 010Ch]
fstp dword ptr [esi + 010Ch]
loc_519be1:
fld dword ptr [esi + 0108h]
mov dword ptr [esp + 028h], 0
fcomp dword ptr ds:[unk_858c20]
mov edx, 03F666666h
fnstsw ax
test ah, 041h
jne short loc_519c17
fld dword ptr [esi + 0108h]
mov dword ptr [esi + 0108h], edx
fsub dword ptr ds:[unk_858c20]
fstp dword ptr [esp + 028h]
loc_519c17:
fld dword ptr [esi + 0108h]
mov ecx, 0BF666666h
fcomp dword ptr ds:[unk_858cac]
fnstsw ax
test ah, 5
jp short loc_519c45
fld dword ptr [esi + 0108h]
mov dword ptr [esi + 0108h], ecx
fadd dword ptr ds:[unk_858c20]
fstp dword ptr [esp + 028h]
loc_519c45:
fld dword ptr [esi + 010Ch]
fcomp dword ptr ds:[unk_858c20]
fnstsw ax
test ah, 041h
jne short loc_519c82
fld dword ptr [esi + 010Ch]
fsub dword ptr ds:[unk_858c20]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
mov dword ptr [esi + 010Ch], edx
fmul dword ptr ds:[unk_862f6c]
fsubr dword ptr [esi + 0ACh]
fstp dword ptr [esi + 0ACh]
loc_519c82:
fld dword ptr [esi + 010Ch]
fcomp dword ptr ds:[unk_858cac]
fnstsw ax
test ah, 5
jp short loc_519cbf
fld dword ptr [esi + 010Ch]
fadd dword ptr ds:[unk_858c20]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
mov dword ptr [esi + 010Ch], ecx
fmul dword ptr ds:[unk_862f6c]
fsubr dword ptr [esi + 0ACh]
fstp dword ptr [esi + 0ACh]
loc_519cbf:
fld dword ptr [esp + 018h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp near ptr loc_519d6a
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp near ptr loc_519d6a
test edi, edi
jne short loc_519d6a
fld dword ptr [esi + 0108h]
fld dword ptr [esi + 010Ch]
fsub dword ptr ds:[unk_858f0c]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_858f44]
fstp dword ptr [esp + 018h]
fcom dword ptr [esp + 018h]
fnstsw ax
test ah, 5
jp short loc_519d3a
fstp st(0)
mov dword ptr [esi + 0108h], edi
mov dword ptr [esi + 010Ch], 0BECCCCCDh
jmp short loc_519d66
loc_519d3a:
fdivr dword ptr ds:[fOne]
fld dword ptr [esp + 018h]
fmul st(0), st(1)
fmul st(0), st(3)
fsubr dword ptr [esi + 0108h]
fstp dword ptr [esi + 0108h]
fmul dword ptr [esp + 018h]
fmul st(0), st(1)
fsubr dword ptr [esi + 010Ch]
fstp dword ptr [esi + 010Ch]
loc_519d66:
fstp st(0)
fstp st(0)
loc_519d6a:
mov ecx, ebx
call near ptr _ZN7CEntity11GetColModelEv
mov ecx, dword ptr [eax + 014h]
mov dword ptr [esp + 018h], ecx
mov ecx, ebx
call near ptr _ZN7CEntity11GetColModelEv
fld dword ptr [eax + 4]
mov edx, dword ptr ds:[unk_862f68]
fabs
db 0DCh,0C0h ; fadd st(0), st(0)
fld dword ptr ds:[unk_862f60]
mov ecx, ebx
mov dword ptr [esp + 034h], edx
fadd st(0), st(1)
fstp dword ptr [esp + 014h]
fstp st(0)
call near ptr _ZNK8CVehicle20GetVehicleAppearanceEv
cmp eax, 3
jne short loc_519e09
mov al, byte ptr [ebx + 036h]
and al, 0F8h
cmp al, 040h
je short loc_519e09
mov eax, dword ptr [ebx + 014h]
fld dword ptr ds:[unk_8cc53c]
fmul dword ptr [eax + 028h]
fld dword ptr ds:[unk_8cc53c]
fmul dword ptr [eax + 024h]
fld dword ptr ds:[unk_8cc53c]
fmul dword ptr [eax + 020h]
fstp dword ptr [esp + 03Ch]
fxch st(1)
fmul dword ptr [esp + 018h]
fstp dword ptr [esp + 010h]
fmul dword ptr [esp + 018h]
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 018h]
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 01Ch]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 010h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
jmp short loc_519e50
loc_519e09:
fld dword ptr ds:[unk_8cc600]
fmul dword ptr [esp + 018h]
fsub dword ptr ds:[unk_8cc608]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_519e4e
fld dword ptr [esp + 024h]
fadd st(0), st(1)
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 014h]
fadd st(0), st(1)
fstp dword ptr [esp + 014h]
fld dword ptr ds:[unk_8ccd1c]
fdiv dword ptr [esp + 014h]
fmul st(0), st(1)
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 034h]
loc_519e4e:
fstp st(0)
loc_519e50:
fld dword ptr [esp + 014h]
lea edi, [esi + 019Ch]
fmul dword ptr ds:[unk_858c20]
fstp dword ptr [esp + 010h]
fld dword ptr ds:[unk_862f64]
mov ecx, dword ptr [esp + 010h]
fadd dword ptr [esp + 014h]
mov dword ptr [esi + 0CCh], ecx
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
mov dword ptr [esi + 0D0h], edx
fld dword ptr [edi + 4]
fsub dword ptr [esp + 020h]
fld dword ptr [edi]
fsub dword ptr [esp + 01Ch]
fst dword ptr [esp + 03Ch]
fmul dword ptr [esp + 03Ch]
fld st(1)
fmul st(0), st(2)
faddp st(1), st(0)
fsqrt
fst dword ptr [esi + 070h]
fcom qword ptr ds:[unk_8631f8]
fnstsw ax
test ah, 5
jp short loc_519ebb
fstp st(0)
fld dword ptr ds:[unk_858f44]
loc_519ebb:
fld dword ptr [esp + 020h]
fsub dword ptr [esi + 01A0h]
fld dword ptr [esp + 01Ch]
fsub dword ptr [edi]
fchs
fxch st(1)
fpatan
fsub dword ptr ds:[unk_858fe4]
fstp dword ptr [esi + 0BCh]
fcom dword ptr [esp + 018h]
fnstsw ax
test ah, 041h
jne short loc_519eee
fdivr dword ptr [esp + 018h]
jmp short loc_519efd
loc_519eee:
fcom dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jp short loc_519f17
fdivr dword ptr [esp + 010h]
loc_519efd:
fld dword ptr [esp + 03Ch]
fmul st(0), st(1)
fadd dword ptr [esp + 01Ch]
fstp dword ptr [edi]
fmul st(0), st(1)
fadd dword ptr [esp + 020h]
fstp dword ptr [esi + 01A0h]
jmp short loc_519f19
loc_519f17:
fstp st(0)
loc_519f19:
fstp st(0)
fld dword ptr [ebx + 04Ch]
fld dword ptr [ebx + 048h]
fld dword ptr [ebx + 044h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fcomp dword ptr ds:[unk_858fc4]
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 041h
fstp st(0)
jne near ptr loc_519ff8
fld dword ptr [ebx + 048h]
mov eax, dword ptr [ebx + 0594h]
cmp eax, 3
fld dword ptr [ebx + 044h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fstp st(2)
fstp st(0)
fsqrt
fld dword ptr [ebx + 04Ch]
fxch st(1)
fpatan
fld dword ptr ds:[unk_862f7c]
jne short loc_519f81
fstp st(0)
fld dword ptr ds:[unk_862f88]
loc_519f81:
fld dword ptr [ebx + 04Ch]
fld dword ptr [ebx + 048h]
fld dword ptr [ebx + 044h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fstp st(3)
fstp st(0)
fstp st(0)
fsqrt
fsub dword ptr ds:[unk_858c58]
fmulp st(1), st(0)
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_519fc1
fstp st(0)
fld dword ptr ds:[fOne]
loc_519fc1:
fmulp st(1), st(0)
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 034h]
fld dword ptr ds:[unk_862f78]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fmul dword ptr [esp + 034h]
fxch st(1)
fmul dword ptr [esi + 0ACh]
faddp st(1), st(0)
fstp dword ptr [esi + 0ACh]
loc_519ff8:
mov eax, dword ptr ds:[unk_862f74]
fld dword ptr ds:[unk_862f70]
mov dword ptr [esp + 010h], eax
cmp dword ptr [ebx + 0594h], 3
jne short loc_51a022
mov ecx, dword ptr ds:[unk_862f84]
fstp st(0)
fld dword ptr ds:[unk_862f80]
mov dword ptr [esp + 010h], ecx
loc_51a022:
fcom dword ptr [esi + 0ACh]
fnstsw ax
test ah, 041h
jne short loc_51a037
fstp dword ptr [esi + 0ACh]
jmp short loc_51a054
loc_51a037:
fstp st(0)
fld dword ptr [esi + 0ACh]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne short loc_51a054
mov edx, dword ptr [esp + 010h]
mov dword ptr [esi + 0ACh], edx
loc_51a054:
fld dword ptr [esi + 0ACh]
mov eax, dword ptr [esp + 030h]
fsin
push eax
lea ecx, [esp + 020h]
push ecx
mov ecx, esi
fmul dword ptr [esp + 020h]
fsubr dword ptr [esp + 02Ch]
fstp dword ptr [esi + 01A4h]
call near ptr _ZN4CCam18RotCamIfInFrontCarERK7CVectorf
mov ecx, dword ptr [esp + 01Ch]
lea eax, [esi + 0148h]
mov edx, eax
mov dword ptr [edx], ecx
mov ecx, dword ptr [esp + 020h]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 024h]
mov dword ptr [edx + 8], ecx
mov edx, edi
mov ecx, dword ptr [edx]
mov dword ptr [esp + 03Ch], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 040h], ecx
mov ecx, dword ptr [esi + 0B4h]
push ecx
push edi
mov dword ptr [esp + 04Ch], edx
push eax
lea edx, [esp + 048h]
push edx
mov ecx, offset TheCamera
call near ptr sub_514030
fld dword ptr [edi]
fsub dword ptr [esp + 01Ch]
lea eax, [esi + 0190h]
fld dword ptr [esi + 01A0h]
fsub dword ptr [esp + 020h]
fld dword ptr [esp + 028h]
fsin
fld st(0)
fld dword ptr [esp + 028h]
fcos
fstp dword ptr [esp + 010h]
fmul st(0), st(2)
fld dword ptr [esp + 010h]
fmul st(0), st(4)
faddp st(1), st(0)
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 010h]
mov dword ptr [esp + 010h], eax
fmul st(0), st(2)
fxch st(1)
fmul st(0), st(3)
fsubp st(1), st(0)
fstp st(2)
fstp st(0)
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 01Ch]
fstp dword ptr [edi]
fadd dword ptr [esp + 020h]
fstp dword ptr [esi + 01A0h]
fld dword ptr [esp + 024h]
fsub dword ptr [edi + 8]
fld dword ptr [esp + 020h]
fsub dword ptr [edi + 4]
fld dword ptr [esp + 01Ch]
fsub dword ptr [edi]
mov byte ptr [esi + 0Ah], 0
fstp dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [eax], ecx
fstp dword ptr [esp + 020h]
mov edx, dword ptr [esp + 020h]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 024h]
mov dword ptr [eax + 8], ecx
mov ecx, esi
call near ptr sub_509ce0
push ebp
mov ecx, ebx
call near ptr _ZNK8CVehicle13CanPedLeanOutEP4CPed
test al, al
jne short loc_51a185
movsx edx, byte ptr [ebp + 0718h]
imul edx, edx, 01Ch
push ebp
lea ecx, [edx + ebp*1 + 05A0h]
call near ptr _ZN7CWeapon6UpdateEP4CPed
loc_51a185:
mov ecx, dword ptr [esp + 02Ch]
call near ptr _ZN4CPad14GetCarGunFiredEv
test ax, ax
je near ptr loc_51a42d
push ebp
mov ecx, ebx
call near ptr _ZNK8CVehicle13CanPedLeanOutEP4CPed
test al, al
jne near ptr loc_51a42d
movsx eax, byte ptr [ebp + 0718h]
imul eax, eax, 01Ch
lea ecx, [eax + ebp*1 + 05A0h]
call near ptr _ZNK7CWeapon11IsTypeMeleeEv
test al, al
jne near ptr loc_51a42d
movsx ecx, byte ptr [ebp + 0718h]
imul ecx, ecx, 01Ch
mov eax, dword ptr [ecx + ebp*1 + 05A4h]
test eax, eax
jne near ptr loc_51a42d
mov ecx, dword ptr [esp + 048h]
test ecx, ecx
je short loc_51a20e
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_51a1f2
add eax, 030h
jmp short loc_51a1f5
loc_51a1f2:
lea eax, [ecx + 4]
loc_51a1f5:
mov edx, dword ptr [eax]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], edx
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 020h], ecx
mov dword ptr [esp + 024h], edx
jmp near ptr loc_51a2f2
loc_51a20e:
lea eax, [esi + 01B4h]
push eax
mov eax, dword ptr [esp + 014h]
push eax
lea ecx, [esp + 044h]
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
fld dword ptr [esi + 0B4h]
fmul dword ptr ds:[unk_8631d4]
add esp, 8
lea eax, [esi + 01B4h]
lea edx, [esp + 088h]
fst dword ptr [esp + 04Ch]
fptan
fstp st(0)
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 04Ch]
fptan
fstp st(0)
fdiv dword ptr ds:[_ZN5CDraw15ms_fAspectRatioE]
fmul dword ptr [esi + 010Ch]
fstp dword ptr [esp]
push eax
push edx
call near ptr CVector__Scale_0
mov ecx, dword ptr [esi + 0108h]
add esp, 0Ch
push eax
mov eax, dword ptr [esp + 034h]
push eax
push ecx
lea edx, [esp + 048h]
push edx
lea eax, [esp + 07Ch]
push eax
call near ptr CVector__Scale_0
add esp, 0Ch
push eax
lea ecx, [esp + 084h]
push ecx
call near ptr CVector__Scale_0
mov edx, dword ptr [esp + 020h]
push eax
push edx
lea eax, [esp + 078h]
push eax
call near ptr CVector__Add
add esp, 018h
push eax
lea ecx, [esp + 05Ch]
push ecx
call near ptr CVector__Sub
mov edx, dword ptr [eax]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 028h], edx
mov edx, dword ptr [eax + 8]
mov eax, dword ptr [esp + 044h]
fld dword ptr [eax + 8]
mov dword ptr [esp + 02Ch], ecx
fmul dword ptr ds:[unk_858b3c]
add esp, 8
lea ecx, [esp + 020h]
mov dword ptr [esp + 028h], edx
fstp dword ptr [esp]
call near ptr CVector__Scale_1
push edi
lea ecx, [esp + 020h]
call near ptr _vectorOpPlus
loc_51a2f2:
cmp ebp, dword ptr [ebx + 0468h]
mov byte ptr [esp + 02Ch], 1
jne short loc_51a304
mov byte ptr [esp + 02Ch], 0
loc_51a304:
push edi
lea ecx, [esp + 020h]
push ecx
lea edx, [esp + 05Ch]
push edx
call near ptr CVector__Sub
mov eax, dword ptr [eax + 4]
push edi
lea ecx, [esp + 02Ch]
push ecx
lea edx, [esp + 074h]
push edx
mov dword ptr [esp + 050h], eax
call near ptr CVector__Sub
fld dword ptr [eax]
fchs
add esp, 018h
fld dword ptr [esp + 038h]
mov ecx, ebx
fpatan
fstp dword ptr [esp + 038h]
call near ptr _ZNK10CPlaceable10GetHeadingEv
fsubr dword ptr [esp + 038h]
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
jne short loc_51a35c
fsub dword ptr ds:[_twoPi]
jmp short loc_51a36f
loc_51a35c:
fcom dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jp short loc_51a36f
fadd dword ptr ds:[_twoPi]
loc_51a36f:
fadd dword ptr ds:[unk_859ab0]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_51a388
fadd dword ptr ds:[_twoPi]
loc_51a388:
fmul dword ptr ds:[unk_858fb8]
call near ptr __ftol2
mov ebx, eax
mov eax, dword ptr [esp + 02Ch]
push eax
push 8
push 064h
push 042C80000h
push 0
push 0
lea ecx, [esp + 0A8h]
call near ptr _ZN22CTaskSimpleGangDriveByC2EP7CEntityPK7CVectorfaab
movsx ecx, byte ptr [ebp + 0718h]
imul ecx, ecx, 01Ch
mov esi, dword ptr [ecx + ebp*1 + 05A0h]
lea eax, [ecx + ebp*1 + 05A0h]
mov ecx, ebp
mov dword ptr [esp + 0DCh], 0
call near ptr _ZN4CPed14GetWeaponSkillEv
push eax
push esi
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
add esp, 8
push ebp
lea ecx, [esp + 094h]
mov dword ptr [esp + 0C4h], eax
mov byte ptr [esp + 0A8h], bl
call near ptr _ZN22CTaskSimpleGangDriveBy7FireGunEP4CPed
mov edx, dword ptr ds:[strength]
push edx
push offset TheCamera
call near ptr _Z13CamShakeNoPosP7CCameraf
add esp, 8
lea ecx, [esp + 090h]
mov dword ptr [esp + 0DCh], 0FFFFFFFFh
call near ptr _ZN22CTaskSimpleGangDriveByD2Ev
loc_51a42d:
mov ecx, dword ptr [esp + 0D4h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0D0h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
