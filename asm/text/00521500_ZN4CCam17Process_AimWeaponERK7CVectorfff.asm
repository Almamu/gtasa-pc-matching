.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AIMWEAPON_DRIVE_CLOSE_ENOUGH:byte
extern AIMWEAPON_RIFLE1_ZOOM:byte
extern AIMWEAPON_RIFLE2_ZOOM:byte
extern CCamera__Find3rdPersonQuickAimPitch:near
extern _ZN10CPlaceable10SetHeadingEf:near
extern CEntity__updateRwMatrix:near
extern CVector__Add:near
extern CVector__Magnitude:near
extern CVector__Scale:near
extern CVector__Scale_1:near
extern CVector__Sub:near
extern TheCamera:byte
extern _Pi:byte
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN11CTheScripts34fCameraHeadingWhenPlayerIsAttachedE:byte
extern _ZN11CTheScripts38fCameraHeadingStepWhenPlayerIsAttachedE:byte
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN15CPedClothesDesc20HasVisibleNewHairCutEi:near
extern _ZN4CPad14TargetJustDownEv:near
extern _ZN4CPad15AimWeaponUpDownEP4CPed:near
extern _ZN4CPad18AimWeaponLeftRightEP4CPed:near
extern _ZN4CPad6GetPadEi:near
extern _ZN4CPad9GetWeaponEP10CPlayerPed:near
extern _ZN4CPed15GetBonePositionER5RwV3djb:near
extern _ZN5CDraw15ms_fAspectRatioE:byte
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb:near
extern _ZN7CCamera18ResetDuckingSystemEP4CPed:near
extern _ZN7CCamera20m_bUseMouse3rdPersonE:byte
extern _ZN7CCamera20m_fMouseAccelHorzntlE:byte
extern _ZN7CCamera21m_fMouseAccelVerticalE:byte
extern _ZN7CEntity13UpdateRpHAnimEv:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK16CPedIntelligence13GetTaskUseGunEv:near
extern _ZNK16CPedIntelligence14GetTaskJetPackEv:near
extern _ZNK16CPedIntelligence15GetTaskFightingEv:near
extern _ZNK4CPed8IsPlayerEv:near
extern _ZNK7CWeapon11IsTypeMeleeEv:near
extern __CIacos:near
extern __CIasin:near
extern __CIpow:near
extern __ftol2:near
extern _max_0:near
extern _minusPi:byte
extern _twoPi:byte
extern dotProduct:near
extern fMinusOne:byte
extern fOne:byte
extern fVehicleLODDistance:byte
extern fZero:byte
extern sub_509c50:near
extern sub_509ce0:near
extern sub_50cbf0:near
extern sub_50cd30:near
extern sub_50cda0:near
extern sub_50d090:near
extern sub_516b20:near
extern sub_520190:near
extern unk_858b1c:byte
extern unk_858b38:byte
extern unk_858b8c:byte
extern unk_858b90:byte
extern unk_858c4c:byte
extern unk_858c54:byte
extern unk_858ca0:byte
extern unk_858cc4:byte
extern unk_858f20:byte
extern unk_858fb8:byte
extern unk_858fe4:byte
extern unk_859014:byte
extern unk_8595ec:byte
extern unk_859948:byte
extern unk_859b50:byte
extern unk_859ef8:byte
extern unk_85a5c4:byte
extern unk_862f18:byte
extern unk_862f1c:byte
extern unk_862f20:byte
extern unk_862f24:byte
extern unk_862f28:byte
extern unk_862f2c:byte
extern unk_862f30:byte
extern unk_8631ac:byte
extern unk_8631b0:byte
extern unk_863234:byte
extern unk_8cc384:byte
extern unk_8cc39c:byte
extern unk_8cc4a0:byte
extern unk_8cc4a4:byte
extern unk_8cc4a8:byte
extern unk_8cc4ac:byte
extern unk_8cc4c0:byte
extern unk_8cc4c4:byte
extern unk_8cc4c8:byte
extern unk_8cc4cc:byte
extern unk_8cc4d0:byte
extern unk_8cc4d4:byte
extern unk_8cc4d8:byte
extern unk_8cc530:byte
extern unk_8cc534:byte
extern unk_8cc538:byte
extern unk_8cce54:byte
extern unk_8cce58:byte
extern unk_8cce5c:byte
extern unk_8cce60:byte
extern unk_8cce64:byte
extern unk_8d610c:byte
extern unk_b6ec10:byte
extern unk_b6ec14:byte
extern unk_b6ec44:byte
extern unk_b6ec48:byte
extern unk_b6ec4c:byte
extern unk_b6f042:byte
extern unk_b6f043:byte
extern unk_b6f080:byte
extern unk_b6f980:byte
extern unk_b700f4:byte
extern unk_b700f8:byte
extern unk_b700fc:byte
extern unk_b70100:byte
extern unk_b70104:byte
extern unk_b70108:byte
extern unk_b7010c:byte
extern unk_b70110:byte
extern unk_b73424:byte
extern unk_b73428:byte
public _ZN4CCam17Process_AimWeaponERK7CVectorfff
public loc_521534
public loc_52157b
public loc_521599
public loc_5215cb
public loc_5215d5
public loc_5215df
public loc_5215f8
public loc_52161a
public loc_52164e
public loc_521658
public loc_52167a
public loc_5216a5
public loc_5216c6
public loc_5216d2
public loc_5216f8
public loc_52170e
public loc_52176b
public loc_52177e
public loc_52179a
public loc_52179c
public loc_5217c9
public loc_5217ef
public loc_521814
public loc_521849
public loc_521855
public loc_521858
public loc_5218fd
public loc_52190c
public loc_521970
public loc_52198e
public loc_5219e8
public loc_521a4c
public loc_521ac7
public loc_521ae1
public loc_521ae8
public loc_521b02
public loc_521b72
public loc_521b7e
public loc_521b82
public loc_521bb9
public loc_521bbb
public loc_521bf1
public loc_521c3a
public loc_521c4e
public loc_521c65
public loc_521c96
public loc_521c99
public loc_521cf3
public loc_521cfb
public loc_521d3b
public loc_521d7f
public loc_521d8f
public loc_521ded
public loc_521df1
public loc_521e40
public loc_521e61
public loc_521e92
public loc_521ee3
public loc_521eef
public loc_521ef2
public loc_521f06
public loc_521f20
public loc_521fab
public loc_521fc3
public loc_521fc8
public loc_52204b
public loc_5220a6
public loc_5220ac
public loc_5220d2
public loc_5220f7
public loc_52210a
public loc_522129
public loc_522161
public loc_52216b
public loc_522190
public loc_5221a3
public loc_5221db
public loc_5221e5
public loc_5221fc
public loc_522257
public loc_5222cf
public loc_5223a6
public loc_52245e
public loc_522480
public loc_52248b
public loc_522503
public loc_522509
public loc_52253a
public loc_522573
public loc_522586
public loc_5225b0
public loc_5225b9
public loc_5225d3
public loc_5225d7
public loc_5225dd
public loc_5225e3
public loc_522612
public loc_522634
public loc_522641
public loc_52266f
public loc_522679
public loc_5226ba
public loc_522713
public loc_522732
public loc_522745
public loc_52276d
public loc_522784
public loc_52278c
public loc_5227a4
public loc_5227bd
public loc_5227c1
public loc_5227c7
public loc_522826
public loc_522840
public loc_522847
public loc_522875
public loc_522888
public loc_52289f
public loc_5228b6
public loc_5228be
public loc_5228ed
public loc_5228f6
public loc_522913
public loc_522915
public loc_522951
public loc_522955
public loc_52295d
public loc_522a8a
public loc_522b62
public loc_522b88
public loc_522bcb
public loc_522bd7
public loc_522bda
public loc_522bf7
public loc_522c00
public loc_522c11
public loc_522c4f
public loc_522c67
public loc_522c6d
.text segment byte public use32 'CODE'
_ZN4CCam17Process_AimWeaponERK7CVectorfff:
mov al, byte ptr ds:[unk_b70110]
sub esp, 058h
test al, 1
push esi
mov esi, ecx
jne short loc_521534
or dword ptr ds:[unk_b70110], 1
mov dword ptr ds:[unk_b70104], 0
mov dword ptr ds:[unk_b70108], 0
mov dword ptr ds:[unk_b7010c], 0
loc_521534:
mov ecx, dword ptr [esi + 021Ch]
mov al, byte ptr [ecx + 036h]
and al, 7
cmp al, 3
jne near ptr loc_522c6d
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je near ptr loc_522c6d
push ebp
push edi
mov edi, dword ptr [esi + 021Ch]
mov ecx, dword ptr [edi + 047Ch]
call near ptr _ZNK16CPedIntelligence13GetTaskUseGunEv
test eax, eax
je short loc_52157b
mov ecx, dword ptr [edi + 047Ch]
call near ptr _ZNK16CPedIntelligence13GetTaskUseGunEv
mov ebp, dword ptr [eax + 030h]
jmp short loc_521599
loc_52157b:
movsx ecx, byte ptr [edi + 0718h]
imul ecx, ecx, 01Ch
mov eax, dword ptr [ecx + edi*1 + 05A0h]
push 1
push eax
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
add esp, 8
mov ebp, eax
loc_521599:
mov eax, dword ptr [edi + 046Ch]
push ebx
xor ebx, ebx
test ah, 1
mov dword ptr [esp + 01Ch], ebp
mov dword ptr [esp + 018h], ebx
je short loc_5215df
mov eax, dword ptr [edi + 058Ch]
cmp eax, ebx
je short loc_5215d5
cmp dword ptr [eax + 0590h], 9
je short loc_5215cb
cmp dword ptr [eax + 0594h], 2
jne short loc_5215d5
loc_5215cb:
mov dword ptr [esp + 018h], 1
jmp short loc_52161a
loc_5215d5:
mov dword ptr [esp + 018h], 2
jmp short loc_52161a
loc_5215df:
mov ecx, dword ptr [edi + 047Ch]
call near ptr _ZNK16CPedIntelligence14GetTaskJetPackEv
test eax, eax
je short loc_5215f8
mov dword ptr [esp + 018h], 1
jmp short loc_52161a
loc_5215f8:
movsx edx, byte ptr [edi + 0718h]
imul edx, edx, 01Ch
lea ecx, [edx + edi*1 + 05A0h]
call near ptr _ZNK7CWeapon11IsTypeMeleeEv
test al, al
je short loc_52161a
mov dword ptr [esp + 018h], 3
loc_52161a:
movsx eax, byte ptr [edi + 0718h]
imul eax, eax, 01Ch
mov eax, dword ptr [eax + edi*1 + 05A0h]
cmp eax, 01Eh
mov dword ptr [esp + 014h], 0428C0000h
je short loc_52164e
cmp eax, 01Fh
je short loc_52164e
cmp eax, 021h
jne short loc_521658
mov ecx, dword ptr ds:[AIMWEAPON_RIFLE2_ZOOM]
mov dword ptr [esp + 014h], ecx
jmp short loc_521658
loc_52164e:
mov edx, dword ptr ds:[AIMWEAPON_RIFLE1_ZOOM]
mov dword ptr [esp + 014h], edx
loc_521658:
mov cl, byte ptr ds:[unk_b6f080]
test cl, cl
jne short loc_5216d2
mov cl, byte ptr [esi + 0Ah]
test cl, cl
je short loc_52167a
cmp eax, 021h
je short loc_52167a
mov eax, dword ptr [esp + 014h]
mov dword ptr [esi + 0B4h], eax
jmp short loc_5216d2
loc_52167a:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_862f1c]
fst dword ptr [esp + 028h]
fadd dword ptr [esi + 0B4h]
fld dword ptr [esp + 014h]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_5216a5
fstp dword ptr [esi + 0B4h]
jmp short loc_5216d2
loc_5216a5:
fstp st(0)
fld dword ptr [esi + 0B4h]
fsub dword ptr [esp + 028h]
fld dword ptr [esp + 014h]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_5216c6
fstp dword ptr [esi + 0B4h]
jmp short loc_5216d2
loc_5216c6:
mov ecx, dword ptr [esp + 014h]
fstp st(0)
mov dword ptr [esi + 0B4h], ecx
loc_5216d2:
cmp dword ptr [ebp], ebx
jne near ptr loc_52198e
mov eax, dword ptr ds:[unk_b70110]
test al, 2
jne short loc_5216f8
mov edx, dword ptr ds:[unk_862f20]
or eax, 2
mov dword ptr ds:[unk_b70110], eax
mov dword ptr ds:[unk_b70100], edx
loc_5216f8:
test al, 4
jne short loc_52170e
or eax, 4
mov dword ptr ds:[unk_b70110], eax
mov eax, dword ptr ds:[unk_862f24]
mov dword ptr ds:[unk_b700fc], eax
loc_52170e:
mov ecx, dword ptr ds:[unk_862f20]
mov edx, dword ptr ds:[unk_862f24]
mov dword ptr [esp + 020h], ecx
mov ecx, dword ptr [edi + 047Ch]
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 028h], 0
call near ptr _ZNK16CPedIntelligence15GetTaskFightingEv
test eax, eax
je short loc_52179c
cmp dword ptr [edi + 0534h], 4
jge short loc_52179c
mov ebp, dword ptr [edi + 071Ch]
cmp ebp, ebx
je short loc_52179c
fld dword ptr ds:[unk_b700f8]
fcomp dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fnstsw ax
test ah, 041h
jne short loc_5217c9
fld dword ptr ds:[unk_b700f8]
fsub dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
loc_52176b:
fst dword ptr ds:[unk_b700f8]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 1
jne short loc_52179a
loc_52177e:
mov ecx, dword ptr ds:[unk_862f28]
mov edx, dword ptr ds:[unk_862f2c]
mov dword ptr [esp + 020h], ecx
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 028h], 03F800000h
loc_52179a:
xor ebx, ebx
loc_52179c:
mov al, byte ptr [esi + 0Ah]
test al, al
je near ptr loc_52190c
mov eax, dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 014h]
mov dword ptr ds:[unk_b70100], eax
mov dword ptr ds:[unk_b700fc], ecx
mov dword ptr ds:[unk_b700f4], 0
jmp near ptr loc_521970
loc_5217c9:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fchs
fcomp dword ptr ds:[unk_b700f8]
fnstsw ax
test ah, 041h
jne short loc_5217ef
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fadd dword ptr ds:[unk_b700f8]
jmp near ptr loc_52176b
loc_5217ef:
mov ebx, dword ptr [edi + 014h]
test ebx, ebx
mov dword ptr [esp + 02Ch], 0
mov dword ptr [esp + 030h], 0
mov dword ptr [esp + 034h], 03F400000h
lea eax, [ebx + 030h]
jne short loc_521814
lea eax, [edi + 4]
loc_521814:
lea ecx, [esp + 02Ch]
push ecx
push eax
lea edx, [esp + 04Ch]
push edx
call near ptr CVector__Add
add esp, 0Ch
test ebx, ebx
mov dword ptr [esp + 050h], 0
mov dword ptr [esp + 054h], 0
mov dword ptr [esp + 058h], 03F800000h
lea ecx, [ebx + 030h]
jne short loc_521849
lea ecx, [edi + 4]
loc_521849:
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_521855
add eax, 030h
jmp short loc_521858
loc_521855:
lea eax, [ebp + 4]
loc_521858:
lea edx, [esp + 050h]
push edx
push ecx
push eax
lea eax, [esp + 068h]
push eax
call near ptr CVector__Sub
add esp, 0Ch
push eax
lea ecx, [esp + 034h]
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 02Ch]
call near ptr CVector__Magnitude
push ecx
fstp dword ptr [esp]
push 03F333333h
call near ptr _max_0
fdivr dword ptr ds:[unk_858ca0]
add esp, 4
lea ecx, [esp + 030h]
fstp dword ptr [esp]
call near ptr CVector__Scale_1
fld dword ptr [esp + 02Ch]
fadd dword ptr [esp + 044h]
push 1
push 1
push 0
push 1
fstp dword ptr [esp + 060h]
push 0
fld dword ptr [esp + 044h]
push 1
fadd dword ptr [esp + 060h]
push 1
lea edx, [esp + 06Ch]
push edx
fstp dword ptr [esp + 074h]
fld dword ptr [esp + 054h]
lea eax, [esp + 064h]
fadd dword ptr [esp + 06Ch]
push eax
fstp dword ptr [esp + 07Ch]
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je short loc_5218fd
mov dword ptr ds:[unk_b700f8], 042C80000h
jmp near ptr loc_52177e
loc_5218fd:
mov dword ptr ds:[unk_b700f8], 0C2C80000h
jmp near ptr loc_52179a
loc_52190c:
mov al, byte ptr ds:[unk_b6f080]
test al, al
jne short loc_521970
fld dword ptr ds:[unk_862f30]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fld dword ptr [esp + 020h]
fmul st(0), st(1)
fld dword ptr ds:[unk_b70100]
fmul st(0), st(3)
faddp st(1), st(0)
fstp dword ptr ds:[unk_b70100]
fld dword ptr [esp + 014h]
fmul st(0), st(1)
fld dword ptr ds:[unk_b700fc]
fmul st(0), st(3)
faddp st(1), st(0)
fstp dword ptr ds:[unk_b700fc]
fmul dword ptr [esp + 028h]
fld dword ptr ds:[unk_b700f4]
fmul st(0), st(2)
faddp st(1), st(0)
fstp dword ptr ds:[unk_b700f4]
fstp st(0)
loc_521970:
fld dword ptr ds:[unk_b700fc]
fmul dword ptr ds:[unk_8595ec]
fstp dword ptr [esp + 010h]
fld dword ptr ds:[unk_b70100]
fmul dword ptr ds:[unk_8595ec]
jmp short loc_5219e8
loc_52198e:
fld dword ptr [esi + 0B4h]
mov dword ptr ds:[unk_b700f4], 0
fmul dword ptr ds:[unk_858b8c]
fmul dword ptr ds:[unk_8595ec]
fptan
fstp st(0)
fld dword ptr ds:[unk_b6ec14]
fsub dword ptr ds:[unk_858b8c]
db 0DCh,0C0h ; fadd st(0), st(0)
fmul st(0), st(1)
fld1
fpatan
fstp dword ptr [esp + 010h]
fld dword ptr ds:[unk_858b8c]
fsub dword ptr ds:[unk_b6ec10]
db 0DCh,0C0h ; fadd st(0), st(0)
fld dword ptr ds:[fOne]
fdiv dword ptr ds:[_ZN5CDraw15ms_fAspectRatioE]
fmulp st(1), st(0)
fmulp st(1), st(0)
fld1
fpatan
loc_5219e8:
mov al, byte ptr [esi + 0Ah]
test al, al
fstp dword ptr [esp + 020h]
je near ptr loc_521bbb
push edi
mov ecx, offset TheCamera
call near ptr _ZN7CCamera18ResetDuckingSystemEP4CPed
mov byte ptr [esi + 0Bh], 0
mov byte ptr [esi + 3], 1
mov dword ptr [esi + 0B0h], ebx
mov dword ptr [esi + 0C0h], ebx
mov al, byte ptr ds:[_ZN7CCamera20m_bUseMouse3rdPersonE]
test al, al
mov byte ptr ds:[unk_b6ec44], 1
mov dword ptr ds:[unk_b6ec48], 0EA60h
mov dword ptr ds:[unk_8cc530], 0C47A4000h
mov dword ptr ds:[unk_b6ec4c], ebx
je short loc_521a4c
cmp dword ptr [edi + 071Ch], ebx
je near ptr loc_521bbb
loc_521a4c:
mov edx, dword ptr [esp + 018h]
imul edx, edx, 01Ch
mov eax, dword ptr [edx + unk_8cc4cc]
mov dword ptr [esi + 0ACh], eax
mov eax, dword ptr [edi + 046Ch]
test ah, 1
je near ptr loc_521b02
cmp dword ptr [edi + 058Ch], ebx
je near ptr loc_521b02
fld dword ptr [edi + 0558h]
fsub dword ptr ds:[unk_858fe4]
fsub dword ptr [esp + 010h]
fstp dword ptr [esi + 0BCh]
mov ecx, dword ptr [edi + 058Ch]
mov ecx, dword ptr [ecx + 014h]
fld dword ptr ds:[fOne]
fcomp dword ptr [ecx + 018h]
fnstsw ax
test ah, 5
jnp short loc_521ac7
fld dword ptr [ecx + 018h]
fld dword ptr ds:[fMinusOne]
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_521ac7
mov dword ptr [esp + 014h], 0BF800000h
jmp short loc_521ae8
loc_521ac7:
fld dword ptr ds:[fOne]
fcomp dword ptr [ecx + 018h]
fnstsw ax
test ah, 5
jp short loc_521ae1
mov dword ptr [esp + 014h], 03F800000h
jmp short loc_521ae8
loc_521ae1:
mov edx, dword ptr [ecx + 018h]
mov dword ptr [esp + 014h], edx
loc_521ae8:
fld dword ptr [esp + 014h]
call near ptr __CIasin
fadd dword ptr [esi + 0ACh]
fstp dword ptr [esi + 0ACh]
jmp near ptr loc_521bbb
loc_521b02:
cmp dword ptr [edi + 071Ch], ebx
jne near ptr loc_521bbb
fld dword ptr [edi + 0558h]
fsub dword ptr ds:[unk_858fe4]
fadd dword ptr [esp + 010h]
fstp dword ptr [esi + 0BCh]
mov al, byte ptr [edi + 046Ch]
test al, 1
je near ptr loc_521bbb
mov eax, dword ptr [edi + 014h]
add eax, 010h
push eax
lea ecx, [edi + 0578h]
push ecx
call near ptr dotProduct
fld dword ptr ds:[fMinusOne]
fcomp st(1)
add esp, 8
fnstsw ax
test ah, 041h
je short loc_521b72
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_521b7e
fstp st(0)
mov dword ptr [esp + 014h], 03F800000h
jmp short loc_521b82
loc_521b72:
fstp st(0)
mov dword ptr [esp + 014h], 0BF800000h
jmp short loc_521b82
loc_521b7e:
fstp dword ptr [esp + 014h]
loc_521b82:
fld dword ptr [esp + 014h]
call near ptr __CIasin
fsubr dword ptr [esi + 0ACh]
fst dword ptr [esi + 0ACh]
movsx edx, byte ptr [edi + 0718h]
imul edx, edx, 01Ch
cmp dword ptr [edx + edi*1 + 05A0h], 02Ah
jne short loc_521bb9
fadd dword ptr ds:[unk_8d610c]
fstp dword ptr [esi + 0ACh]
jmp short loc_521bbb
loc_521bb9:
fstp st(0)
loc_521bbb:
fld dword ptr ds:[_ZN11CTheScripts38fCameraHeadingStepWhenPlayerIsAttachedE]
fcomp qword ptr ds:[unk_859ef8]
fnstsw ax
test ah, 041h
jne near ptr loc_521c65
fld dword ptr [esi + 0BCh]
fsub dword ptr ds:[_ZN11CTheScripts34fCameraHeadingWhenPlayerIsAttachedE]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_521bf1
fadd dword ptr ds:[_twoPi]
loc_521bf1:
fld dword ptr ds:[_twoPi]
fsub st(0), st(1)
fstp dword ptr [esp + 028h]
fcom dword ptr ds:[_ZN11CTheScripts38fCameraHeadingStepWhenPlayerIsAttachedE]
fnstsw ax
test ah, 5
jnp short loc_521c4e
fld dword ptr [esp + 028h]
fcomp dword ptr ds:[_ZN11CTheScripts38fCameraHeadingStepWhenPlayerIsAttachedE]
fnstsw ax
test ah, 5
jnp short loc_521c4e
fcomp dword ptr [esp + 028h]
fnstsw ax
test ah, 041h
jne short loc_521c3a
fld dword ptr ds:[_ZN11CTheScripts38fCameraHeadingStepWhenPlayerIsAttachedE]
fadd dword ptr [esi + 0BCh]
fstp dword ptr [esi + 0BCh]
jmp short loc_521c65
loc_521c3a:
fld dword ptr [esi + 0BCh]
fsub dword ptr ds:[_ZN11CTheScripts38fCameraHeadingStepWhenPlayerIsAttachedE]
fstp dword ptr [esi + 0BCh]
jmp short loc_521c65
loc_521c4e:
mov eax, dword ptr ds:[_ZN11CTheScripts34fCameraHeadingWhenPlayerIsAttachedE]
fstp st(0)
mov dword ptr [esi + 0BCh], eax
mov dword ptr ds:[_ZN11CTheScripts38fCameraHeadingStepWhenPlayerIsAttachedE], 0
loc_521c65:
mov ecx, dword ptr [esp + 06Ch]
mov edx, dword ptr [ecx]
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 038h], edx
mov edx, ecx
mov dword ptr [esp + 040h], ecx
mov ecx, edi
mov dword ptr [esp + 03Ch], eax
mov dword ptr [esp + 024h], edx
call near ptr _ZN7CEntity13UpdateRpHAnimEv
mov eax, dword ptr [edi + 014h]
cmp eax, ebx
je short loc_521c96
add eax, 030h
jmp short loc_521c99
loc_521c96:
lea eax, [edi + 4]
loc_521c99:
mov ebp, dword ptr [esp + 018h]
fld dword ptr [eax + 8]
fadd dword ptr ds:[unk_858b8c]
imul ebp, ebp, 01Ch
fadd dword ptr [ebp + unk_8cc4d0]
fld dword ptr [esi + 0B4h]
fcomp dword ptr ds:[fVehicleLODDistance]
fnstsw ax
test ah, 5
jp short loc_521cfb
fld dword ptr ds:[fVehicleLODDistance]
fsub dword ptr [esi + 0B4h]
fld dword ptr ds:[fVehicleLODDistance]
fsub dword ptr ds:[AIMWEAPON_RIFLE1_ZOOM]
fdivp st(1), st(0)
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_521cf3
fstp st(0)
fld dword ptr ds:[fOne]
loc_521cf3:
fmul dword ptr ds:[unk_858b1c]
faddp st(1), st(0)
loc_521cfb:
mov eax, dword ptr [esp + 01Ch]
fst dword ptr [esp + 040h]
mov ecx, dword ptr [eax + 018h]
fsub dword ptr [esp + 024h]
shr ecx, 1
test cl, 1
fstp dword ptr [esp + 024h]
mov dword ptr [esp + 06Ch], 03E4CCCCDh
jne short loc_521d3b
mov eax, dword ptr [edi + 0480h]
mov ecx, dword ptr [eax + 4]
push 1
call near ptr _ZN15CPedClothesDesc20HasVisibleNewHairCutEi
test al, al
je short loc_521d3b
mov dword ptr [esp + 06Ch], 03E99999Ah
jmp short loc_521d8f
loc_521d3b:
fld dword ptr [esi + 0B4h]
fcomp dword ptr ds:[fVehicleLODDistance]
fnstsw ax
test ah, 5
jp short loc_521d8f
fld dword ptr ds:[fVehicleLODDistance]
fsub dword ptr [esi + 0B4h]
fld dword ptr ds:[fVehicleLODDistance]
fsub dword ptr ds:[AIMWEAPON_RIFLE2_ZOOM]
fdivp st(1), st(0)
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_521d7f
fstp st(0)
fld dword ptr ds:[fOne]
loc_521d7f:
fmul dword ptr ds:[unk_858b1c]
fadd dword ptr ds:[unk_858cc4]
fstp dword ptr [esp + 06Ch]
loc_521d8f:
mov al, byte ptr ds:[unk_8cce64]
test al, al
je near ptr loc_521e61
lea edx, [esi + 01B4h]
push edx
lea eax, [esi + 0190h]
push eax
lea ecx, [esp + 034h]
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
fld dword ptr [esp + 03Ch]
mov eax, dword ptr [edi + 014h]
fmul dword ptr [eax + 4]
add esp, 0Ch
fld dword ptr [esp + 034h]
fmul dword ptr [eax + 8]
faddp st(1), st(0)
fld dword ptr [esp + 02Ch]
fmul dword ptr [eax]
faddp st(1), st(0)
fstp dword ptr [esp + 014h]
fld dword ptr ds:[fOne]
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 5
jp short loc_521e40
fld dword ptr ds:[fOne]
loc_521ded:
fstp dword ptr [esp + 028h]
loc_521df1:
fld dword ptr [esp + 028h]
call near ptr __CIacos
fmul dword ptr ds:[unk_858fb8]
fsubr dword ptr ds:[fOne]
fmul dword ptr [esp + 06Ch]
fld dword ptr [esp + 02Ch]
fmul st(0), st(1)
fld dword ptr [esp + 030h]
fmul st(0), st(2)
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 034h]
fmul st(0), st(2)
fstp dword ptr [esp + 058h]
fadd dword ptr [esp + 038h]
fstp dword ptr [esp + 038h]
fstp st(0)
fld dword ptr [esp + 03Ch]
fadd dword ptr [esp + 054h]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 058h]
jmp short loc_521e92
loc_521e40:
fld dword ptr [esp + 014h]
fld dword ptr ds:[fZero]
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 041h
jne short loc_521ded
fstp st(0)
mov dword ptr [esp + 028h], 0
jmp short loc_521df1
loc_521e61:
mov eax, dword ptr [edi + 014h]
fld dword ptr [esp + 06Ch]
fmul dword ptr [eax]
fld dword ptr [esp + 06Ch]
fmul dword ptr [eax + 4]
fld dword ptr [esp + 06Ch]
fmul dword ptr [eax + 8]
fstp dword ptr [esp + 064h]
fxch st(1)
fadd dword ptr [esp + 038h]
fstp dword ptr [esp + 038h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 064h]
loc_521e92:
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 040h]
mov ecx, dword ptr [edi + 071Ch]
cmp ecx, ebx
je near ptr loc_521fc8
mov dword ptr [esp + 02Ch], 0
mov dword ptr [esp + 030h], 0
mov dword ptr [esp + 034h], 0
mov dl, byte ptr [ecx + 036h]
and dl, 7
cmp dl, 3
jne short loc_521ee3
mov eax, dword ptr [esp + 01Ch]
cmp dword ptr [eax], ebx
je short loc_521ee3
push 1
push 3
lea edx, [esp + 034h]
push edx
call near ptr _ZN4CPed15GetBonePositionER5RwV3djb
jmp short loc_521f06
loc_521ee3:
mov eax, dword ptr [ecx + 014h]
cmp eax, ebx
je short loc_521eef
add eax, 030h
jmp short loc_521ef2
loc_521eef:
lea eax, [ecx + 4]
loc_521ef2:
mov ecx, dword ptr [eax]
mov dword ptr [esp + 02Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 030h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 034h], eax
loc_521f06:
mov ecx, dword ptr [esp + 01Ch]
cmp dword ptr [ecx], ebx
jne short loc_521f20
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_8cce60]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 034h]
loc_521f20:
mov al, byte ptr [esi + 0Ah]
test al, al
jne near ptr loc_521fab
mov ecx, dword ptr [edi + 047Ch]
call near ptr _ZNK16CPedIntelligence15GetTaskFightingEv
test eax, eax
je short loc_521fab
fld dword ptr ds:[unk_8cc39c]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
fstp dword ptr [esp + 06Ch]
fld dword ptr ds:[fOne]
lea edx, [esp + 02Ch]
fsub dword ptr [esp + 06Ch]
push edx
push ecx
lea eax, [esp + 064h]
fstp dword ptr [esp]
push eax
call near ptr CVector__Scale
mov ecx, dword ptr [esp + 078h]
add esp, 0Ch
push eax
push offset unk_b70104
push ecx
lea edx, [esp + 05Ch]
push edx
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea eax, [esp + 04Ch]
push eax
call near ptr CVector__Add
mov ecx, dword ptr [eax]
mov dword ptr ds:[unk_b70104], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr ds:[unk_b70108], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
jmp short loc_521fc3
loc_521fab:
mov ecx, dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 030h]
mov eax, dword ptr [esp + 034h]
mov dword ptr ds:[unk_b70104], ecx
mov dword ptr ds:[unk_b70108], edx
loc_521fc3:
mov dword ptr ds:[unk_b7010c], eax
loc_521fc8:
cmp dword ptr [edi + 071Ch], ebx
je near ptr loc_5221fc
fld dword ptr ds:[unk_b70104]
mov ecx, dword ptr [esp + 01Ch]
fsub dword ptr [esp + 038h]
mov eax, dword ptr [ecx]
cmp eax, ebx
fld dword ptr ds:[unk_b70108]
fsub dword ptr [esp + 03Ch]
fld dword ptr ds:[unk_b7010c]
fsub dword ptr [esp + 040h]
fstp dword ptr [esp + 058h]
fld st(1)
fchs
fld st(1)
fpatan
fsub dword ptr ds:[unk_858fe4]
fstp dword ptr [esp + 02Ch]
fld st(1)
fmul st(0), st(2)
fld st(1)
fmul st(0), st(2)
faddp st(1), st(0)
fstp dword ptr [esp + 028h]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 058h]
fld dword ptr [esp + 028h]
fsqrt
fxch st(1)
fxch st(1)
fpatan
fstp dword ptr [esp + 06Ch]
jne short loc_52204b
fld dword ptr [esp + 010h]
fcos
fmul dword ptr [esp + 06Ch]
fstp dword ptr [esp + 06Ch]
jmp near ptr loc_5220d2
loc_52204b:
fld dword ptr [esp + 038h]
lea ecx, [esi + 019Ch]
fsub dword ptr [ecx]
fld dword ptr [esp + 03Ch]
fsub dword ptr [ecx + 4]
fld dword ptr [esp + 040h]
fsub dword ptr [ecx + 8]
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
fcomp dword ptr [ebp + unk_8cc4c0]
fnstsw ax
test ah, 5
jp short loc_5220a6
push ecx
lea edx, [esp + 03Ch]
push edx
lea eax, [esp + 064h]
push eax
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
jmp short loc_5220ac
loc_5220a6:
fld dword ptr [ebp + unk_8cc4c0]
loc_5220ac:
fld dword ptr [esp + 058h]
fmul dword ptr [esp + 058h]
fadd dword ptr [esp + 028h]
fsqrt
fld st(0)
faddp st(2), st(0)
fdivp st(1), st(0)
fld dword ptr [esp + 020h]
fmul st(0), st(1)
fstp dword ptr [esp + 020h]
fmul dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
loc_5220d2:
fld dword ptr [esp + 02Ch]
fadd dword ptr [esp + 010h]
fld dword ptr [esp + 06Ch]
fsub dword ptr [esp + 020h]
fcom dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jp short loc_5220f7
fadd dword ptr ds:[_twoPi]
jmp short loc_52210a
loc_5220f7:
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
jne short loc_52210a
fsub dword ptr ds:[_twoPi]
loc_52210a:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
mov al, byte ptr [esi + 0Ah]
test al, al
fmul dword ptr ds:[unk_8cc4a4]
fstp dword ptr [esp + 06Ch]
je short loc_522129
mov dword ptr [esp + 06Ch], 0447A0000h
loc_522129:
fld st(0)
fsub dword ptr [esi + 0ACh]
fst dword ptr [esp + 014h]
fabs
fcomp dword ptr [esp + 06Ch]
fnstsw ax
test ah, 5
jnp short loc_52216b
fstp st(0)
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_522161
fld dword ptr [esi + 0ACh]
fsub dword ptr [esp + 06Ch]
jmp short loc_52216b
loc_522161:
fld dword ptr [esp + 06Ch]
fadd dword ptr [esi + 0ACh]
loc_52216b:
fstp dword ptr [esi + 0ACh]
fld st(0)
fsub dword ptr [esi + 0BCh]
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
jne short loc_522190
fstp st(0)
fsub dword ptr ds:[_twoPi]
jmp short loc_5221a3
loc_522190:
fcomp dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jp short loc_5221a3
fadd dword ptr ds:[_twoPi]
loc_5221a3:
fld st(0)
fsub dword ptr [esi + 0BCh]
fst dword ptr [esp + 014h]
fabs
fcomp dword ptr [esp + 06Ch]
fnstsw ax
test ah, 5
jnp short loc_5221e5
fstp st(0)
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_5221db
fld dword ptr [esi + 0BCh]
fsub dword ptr [esp + 06Ch]
jmp short loc_5221e5
loc_5221db:
fld dword ptr [esp + 06Ch]
fadd dword ptr [esi + 0BCh]
loc_5221e5:
fstp dword ptr [esi + 0BCh]
mov dword ptr [esi + 0B0h], ebx
mov dword ptr [esi + 0C0h], ebx
jmp near ptr loc_5225e3
loc_5221fc:
mov al, byte ptr ds:[_ZN7CCamera20m_bUseMouse3rdPersonE]
test al, al
je near ptr loc_5222cf
push ebx
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr [eax + 010Eh], bx
jne near ptr loc_5222cf
push ebx
call near ptr _ZN4CPad6GetPadEi
fld dword ptr ds:[unk_b73424]
fcomp dword ptr ds:[fZero]
add esp, 4
fnstsw ax
test ah, 044h
jp short loc_522257
push ebx
call near ptr _ZN4CPad6GetPadEi
fld dword ptr ds:[unk_b73428]
fcomp dword ptr ds:[fZero]
add esp, 4
fnstsw ax
test ah, 044h
jnp short loc_5222cf
loc_522257:
push ebx
call near ptr _ZN4CPad6GetPadEi
fld dword ptr [esi + 0B4h]
fmul dword ptr ds:[unk_85a5c4]
mov edx, dword ptr ds:[unk_b73428]
mov ecx, dword ptr ds:[unk_b73424]
mov dword ptr [esp + 034h], edx
fld dword ptr [esp + 034h]
fmul dword ptr ds:[unk_858b90]
mov dword ptr [esp + 030h], ecx
add esp, 4
fmul st(0), st(1)
fmul dword ptr ds:[_ZN7CCamera21m_fMouseAccelVerticalE]
fld dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_8631b0]
fmul st(0), st(2)
fmul dword ptr ds:[_ZN7CCamera20m_fMouseAccelHorzntlE]
mov dword ptr [esi + 0C0h], ebx
mov dword ptr [esi + 0B0h], ebx
fadd dword ptr [esi + 0BCh]
fstp dword ptr [esi + 0BCh]
fadd dword ptr [esi + 0ACh]
fstp dword ptr [esi + 0ACh]
fstp st(0)
jmp near ptr loc_5225e3
loc_5222cf:
push edi
push ebx
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad18AimWeaponLeftRightEP4CPed
movsx eax, ax
neg eax
mov dword ptr [esp + 06Ch], eax
push edi
push ebx
fild dword ptr [esp + 074h]
fstp dword ptr [esp + 02Ch]
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad15AimWeaponUpDownEP4CPed
movsx ecx, ax
mov dword ptr [esp + 06Ch], ecx
mov edx, dword ptr ds:[unk_8cce5c]
fild dword ptr [esp + 06Ch]
mov dword ptr [esp + 06Ch], edx
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 024h]
fabs
fld dword ptr [esi + 0B4h]
fmul dword ptr ds:[unk_85a5c4]
fld dword ptr ds:[unk_859b50]
fmul st(0), st(1)
fmul st(0), st(2)
fmul dword ptr [esp + 024h]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_8cc4a0]
fmul dword ptr ds:[unk_8cc4a0]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 028h]
fabs
fstp dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_8631ac]
fmul dword ptr [esp + 02Ch]
fmul dword ptr [esp + 028h]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_8cc4a0]
fmul dword ptr ds:[unk_8cc4a0]
fstp dword ptr [esp + 020h]
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 5
jp short loc_5223a6
fld dword ptr [esp + 02Ch]
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 5
jp short loc_5223a6
mov eax, dword ptr ds:[unk_8cce58]
mov dword ptr [esp + 06Ch], eax
loc_5223a6:
fld dword ptr [esp + 06Ch]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
fstp dword ptr [esp + 06Ch]
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 06Ch]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 06Ch]
fmul dword ptr [esi + 0C0h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 014h]
faddp st(1), st(0)
fst dword ptr [esi + 0C0h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 020h]
fld dword ptr [esp + 06Ch]
fmul dword ptr [esi + 0B0h]
faddp st(1), st(0)
fst dword ptr [esi + 0B0h]
mov eax, dword ptr [edi + 046Ch]
fxch st(1)
shr eax, 8
and eax, 1
fstp dword ptr [esp + 014h]
fstp dword ptr [esp + 020h]
je short loc_52248b
mov ecx, dword ptr [edi + 058Ch]
cmp ecx, ebx
je short loc_52248b
cmp dword ptr [ecx + 0460h], edi
je short loc_52248b
push ebx
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad14TargetJustDownEv
test al, al
je near ptr loc_522634
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov eax, dword ptr ds:[unk_b6ec4c]
mov edx, ecx
sub edx, eax
test edx, edx
mov dword ptr [esp + 06Ch], edx
fild dword ptr [esp + 06Ch]
jge short loc_52245e
fadd dword ptr ds:[unk_858c54]
loc_52245e:
fcomp dword ptr ds:[unk_8cce54]
fnstsw ax
test ah, 5
jp short loc_522480
mov dword ptr [esp + 014h], 040490FDBh
mov dword ptr [esp + 020h], 0
jmp near ptr loc_522634
loc_522480:
mov dword ptr ds:[unk_b6ec4c], ecx
jmp near ptr loc_522634
loc_52248b:
cmp eax, ebx
je near ptr loc_522634
mov eax, dword ptr [edi + 058Ch]
cmp eax, ebx
je near ptr loc_522634
cmp dword ptr [eax + 0460h], edi
jne near ptr loc_522634
fld dword ptr [esp + 024h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_522503
fld dword ptr [esp + 028h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_522503
push edi
push ebx
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad9GetWeaponEP10CPlayerPed
test eax, eax
jne short loc_522509
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_858b38]
fmul dword ptr ds:[unk_858c4c]
call near ptr __ftol2
add dword ptr ds:[unk_b6ec48], eax
jmp short loc_522509
loc_522503:
mov dword ptr ds:[unk_b6ec48], ebx
loc_522509:
mov ecx, dword ptr ds:[unk_8cc534]
mov eax, dword ptr ds:[unk_b6ec48]
cmp eax, ecx
jle short loc_52253a
fld dword ptr [edi + 0558h]
mov byte ptr ds:[unk_b6ec44], 0
fsub dword ptr ds:[unk_858fe4]
fadd dword ptr [esp + 010h]
fstp dword ptr ds:[unk_8cc530]
jmp near ptr loc_522641
loc_52253a:
cmp eax, dword ptr ds:[unk_8cc538]
jle near ptr loc_522612
fld dword ptr [edi + 0558h]
fsub dword ptr ds:[unk_858fe4]
fld dword ptr [esp + 010h]
fsubr st(0), st(1)
fsub dword ptr [esi + 0BCh]
fcom dword ptr ds:[_twoPi]
fnstsw ax
test ah, 041h
jne short loc_522573
fsub dword ptr ds:[_twoPi]
jmp short loc_522586
loc_522573:
fcom dword ptr ds:[unk_863234]
fnstsw ax
test ah, 5
jp short loc_522586
fadd dword ptr ds:[_twoPi]
loc_522586:
fcomp dword ptr ds:[unk_858f20]
fnstsw ax
test ah, 5
jp short loc_5225b0
fadd dword ptr [esp + 010h]
inc ecx
mov byte ptr ds:[unk_b6ec44], 0
mov dword ptr ds:[unk_b6ec48], ecx
fstp dword ptr ds:[unk_8cc530]
jmp near ptr loc_522641
loc_5225b0:
fstp st(0)
mov byte ptr ds:[unk_b6ec44], 1
loc_5225b9:
fld dword ptr [esp + 014h]
mov dword ptr ds:[unk_8cc530], 0C47A4000h
fadd dword ptr [esi + 0BCh]
fstp dword ptr [esi + 0BCh]
loc_5225d3:
fld dword ptr [esp + 020h]
loc_5225d7:
fadd dword ptr [esi + 0ACh]
loc_5225dd:
fstp dword ptr [esi + 0ACh]
loc_5225e3:
mov ecx, esi
call near ptr sub_509c50
fld dword ptr [esi + 0ACh]
fcomp dword ptr [ebp + unk_8cc4d4]
fnstsw ax
test ah, 041h
jne near ptr loc_5228f6
mov ecx, dword ptr [ebp + unk_8cc4d4]
mov dword ptr [esi + 0ACh], ecx
jmp near ptr loc_522915
loc_522612:
push edi
push ebx
mov byte ptr ds:[unk_b6ec44], 1
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad9GetWeaponEP10CPlayerPed
test eax, eax
je short loc_522634
mov dword ptr ds:[unk_b6ec48], ebx
loc_522634:
mov al, byte ptr ds:[unk_b6ec44]
test al, al
jne near ptr loc_5225b9
loc_522641:
fld dword ptr [edi + 0558h]
fsub dword ptr ds:[unk_858fe4]
fstp dword ptr [esp + 06Ch]
fld dword ptr ds:[unk_8cc530]
fcomp dword ptr ds:[unk_859948]
fnstsw ax
test ah, 5
jp short loc_52266f
mov eax, dword ptr [esp + 06Ch]
mov dword ptr ds:[unk_8cc530], eax
jmp short loc_522679
loc_52266f:
mov ecx, dword ptr ds:[unk_8cc530]
mov dword ptr [esp + 06Ch], ecx
loc_522679:
mov eax, dword ptr [esp + 01Ch]
mov edx, dword ptr [eax + 018h]
shr edx, 1
test dl, 1
jne short loc_5226ba
cmp dword ptr [eax], ebx
je short loc_5226ba
fld dword ptr ds:[unk_8cc530]
mov ecx, edi
fadd dword ptr ds:[unk_858fe4]
fst dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 02Ch]
fst dword ptr [edi + 055Ch]
push eax
fstp dword ptr [edi + 0558h]
call near ptr _ZN10CPlaceable10SetHeadingEf
mov ecx, edi
call near ptr CEntity__updateRwMatrix
loc_5226ba:
fld dword ptr [esp + 06Ch]
mov eax, dword ptr [edi + 046Ch]
fsub dword ptr [esp + 010h]
mov ecx, 0100h
db 085h,0C1h ; test ecx, eax
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_8cc4a8]
mov dword ptr [esp + 06Ch], 0
fstp dword ptr [esp + 014h]
je short loc_522713
mov eax, dword ptr [edi + 058Ch]
cmp eax, ebx
je short loc_522713
cmp dword ptr [eax + 0460h], edi
jne short loc_522713
fld dword ptr [esp + 014h]
mov edx, dword ptr ds:[AIMWEAPON_DRIVE_CLOSE_ENOUGH]
fmul dword ptr ds:[unk_8cc4ac]
mov dword ptr [esp + 06Ch], edx
fstp dword ptr [esp + 014h]
loc_522713:
fld st(0)
fsub dword ptr [esi + 0BCh]
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
jne short loc_522732
fstp st(0)
fsub dword ptr ds:[_twoPi]
jmp short loc_522745
loc_522732:
fcomp dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jp short loc_522745
fadd dword ptr ds:[_twoPi]
loc_522745:
fsub dword ptr [esi + 0BCh]
fld dword ptr [esp + 06Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_52278c
fcom dword ptr [esp + 06Ch]
fnstsw ax
test ah, 041h
jne short loc_52276d
fsub dword ptr [esp + 06Ch]
jmp short loc_52278c
loc_52276d:
fld dword ptr [esp + 06Ch]
fchs
fld st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_522784
fadd dword ptr [esp + 06Ch]
jmp short loc_52278c
loc_522784:
fstp st(0)
fld dword ptr ds:[fZero]
loc_52278c:
fld st(0)
fabs
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 5
jp short loc_5227a4
mov byte ptr ds:[unk_b6ec44], 1
jmp short loc_5227c1
loc_5227a4:
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_5227bd
fld dword ptr [esi + 0BCh]
fsub dword ptr [esp + 014h]
jmp short loc_5227c7
loc_5227bd:
fld dword ptr [esp + 014h]
loc_5227c1:
fadd dword ptr [esi + 0BCh]
loc_5227c7:
fstp dword ptr [esi + 0BCh]
mov eax, dword ptr [edi + 046Ch]
db 085h,0C1h ; test ecx, eax
je near ptr loc_5225d3
mov eax, dword ptr [edi + 058Ch]
cmp eax, ebx
je near ptr loc_5225d3
cmp dword ptr [eax + 0460h], edi
jne near ptr loc_5225d3
mov ecx, dword ptr [eax + 014h]
fld dword ptr ds:[fOne]
fcomp dword ptr [ecx + 018h]
fnstsw ax
test ah, 5
jnp short loc_522826
fld dword ptr [ecx + 018h]
fld dword ptr ds:[fMinusOne]
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_522826
mov dword ptr [esp + 028h], 0BF800000h
jmp short loc_522847
loc_522826:
fld dword ptr ds:[fOne]
fcomp dword ptr [ecx + 018h]
fnstsw ax
test ah, 5
jp short loc_522840
mov dword ptr [esp + 028h], 03F800000h
jmp short loc_522847
loc_522840:
mov eax, dword ptr [ecx + 018h]
mov dword ptr [esp + 028h], eax
loc_522847:
fld dword ptr [esp + 028h]
call near ptr __CIasin
fadd dword ptr [ebp + unk_8cc4cc]
fld st(0)
fsub dword ptr [esi + 0ACh]
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
jne short loc_522875
fstp st(0)
fsub dword ptr ds:[_twoPi]
jmp short loc_522888
loc_522875:
fcomp dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jp short loc_522888
fadd dword ptr ds:[_twoPi]
loc_522888:
fsub dword ptr [esi + 0ACh]
fcom dword ptr [esp + 06Ch]
fnstsw ax
test ah, 041h
jne short loc_52289f
fsub dword ptr [esp + 06Ch]
jmp short loc_5228be
loc_52289f:
fld dword ptr [esp + 06Ch]
fchs
fld st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_5228b6
fadd dword ptr [esp + 06Ch]
jmp short loc_5228be
loc_5228b6:
fstp st(0)
fld dword ptr ds:[fZero]
loc_5228be:
fld st(0)
fabs
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 5
jnp near ptr loc_5225d7
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_5228ed
fld dword ptr [esi + 0ACh]
fsub dword ptr [esp + 014h]
jmp near ptr loc_5225dd
loc_5228ed:
fld dword ptr [esp + 014h]
jmp near ptr loc_5225d7
loc_5228f6:
fld dword ptr [ebp + unk_8cc4d8]
fchs
fcom dword ptr [esi + 0ACh]
fnstsw ax
test ah, 041h
jne short loc_522913
fstp dword ptr [esi + 0ACh]
jmp short loc_522915
loc_522913:
fstp st(0)
loc_522915:
fld dword ptr [ebp + unk_8cc4c0]
fld dword ptr [esi + 0ACh]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_522955
fld dword ptr [ebp + unk_8cc4c8]
fmul dword ptr [esi + 0ACh]
fld dword ptr ds:[unk_858fe4]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_522951
fstp st(0)
fld dword ptr ds:[unk_858fe4]
loc_522951:
fcos
jmp short loc_52295d
loc_522955:
fld dword ptr [esi + 0ACh]
fcos
loc_52295d:
fmul dword ptr [ebp + unk_8cc4c4]
lea ebp, [esi + 0190h]
mov edx, ebp
faddp st(1), st(0)
lea ebx, [esi + 019Ch]
fld dword ptr [esi + 0ACh]
push 0
fcos
fld dword ptr [esi + 0BCh]
fcos
fmul st(0), st(1)
fchs
fstp dword ptr [esp + 030h]
mov eax, dword ptr [esp + 030h]
fld dword ptr [esi + 0BCh]
mov dword ptr [edx], eax
fsin
fmul st(0), st(1)
fchs
fstp dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 034h]
mov dword ptr [edx + 4], ecx
fstp st(0)
mov ecx, ebx
fld dword ptr [esi + 0ACh]
fsin
fstp dword ptr [esp + 038h]
mov eax, dword ptr [esp + 038h]
fld st(0)
mov dword ptr [edx + 8], eax
fmul dword ptr [ebp]
fld st(1)
fmul dword ptr [ebp + 4]
fstp dword ptr [esp + 058h]
fxch st(1)
fmul dword ptr [ebp + 8]
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 03Ch]
fsub st(0), st(1)
fstp dword ptr [esp + 030h]
mov edx, dword ptr [esp + 030h]
mov dword ptr [ecx], edx
fstp st(0)
fld dword ptr [esp + 040h]
fsub dword ptr [esp + 058h]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 044h]
mov eax, dword ptr [esp + 034h]
fsub dword ptr [esp + 05Ch]
mov dword ptr [ecx + 4], eax
lea eax, [esp + 03Ch]
push eax
fstp dword ptr [esp + 03Ch]
mov edx, dword ptr [esp + 03Ch]
push ebx
mov dword ptr [ecx + 8], edx
push edi
mov ecx, offset TheCamera
call near ptr sub_50d090
mov edx, dword ptr [esp + 038h]
mov eax, dword ptr [esp + 03Ch]
lea ecx, [esi + 0148h]
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 040h]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 018h]
push eax
mov dword ptr [ecx + 8], edx
call near ptr sub_50cbf0
add esp, 4
cmp dword ptr ds:[unk_8cc384], 3
jne short loc_522a8a
push edi
mov ecx, offset TheCamera
call near ptr sub_50cd30
push edi
mov ecx, offset TheCamera
call near ptr sub_50cda0
lea ecx, [esp + 038h]
push ecx
push ebx
mov ecx, offset TheCamera
call near ptr sub_520190
lea edx, [esp + 038h]
push edx
push ebx
push edi
push 0
mov ecx, offset TheCamera
call near ptr sub_516b20
loc_522a8a:
fld dword ptr ds:[unk_b700f4]
mov byte ptr ds:[unk_b6f042], 0
fcomp dword ptr ds:[fZero]
mov byte ptr ds:[unk_b6f043], 0
fnstsw ax
test ah, 041h
jne near ptr loc_522b62
mov eax, dword ptr [edi + 071Ch]
test eax, eax
je near ptr loc_522b62
fld dword ptr ds:[unk_b700f4]
mov eax, ebp
fmul dword ptr ds:[unk_858b8c]
fld st(0)
fld dword ptr ds:[unk_b70104]
fmul st(0), st(1)
fstp dword ptr [esp + 050h]
fld dword ptr ds:[unk_b70108]
fmul st(0), st(1)
fstp dword ptr [esp + 054h]
fmul dword ptr ds:[unk_b7010c]
fld dword ptr ds:[fOne]
fsub st(0), st(2)
fld dword ptr [esp + 038h]
fmul st(0), st(1)
fld dword ptr [esp + 03Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 048h]
fxch st(1)
fmul dword ptr [esp + 040h]
fstp dword ptr [esp + 04Ch]
fadd dword ptr [esp + 050h]
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 048h]
fadd dword ptr [esp + 054h]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 04Ch]
fadd st(0), st(1)
fstp st(2)
fstp st(0)
fld dword ptr [esp + 05Ch]
fsub dword ptr [ebx]
fstp dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 02Ch]
fld dword ptr [esp + 060h]
fsub dword ptr [ebx + 4]
fstp dword ptr [esp + 030h]
mov edx, dword ptr [esp + 030h]
fsub dword ptr [ebx + 8]
mov dword ptr [eax], ecx
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 034h]
mov dword ptr [eax + 8], ecx
mov ecx, ebp
call near ptr _ZN7CVector9NormaliseEv
loc_522b62:
mov ecx, esi
call near ptr sub_509ce0
mov eax, dword ptr [esp + 01Ch]
mov edx, dword ptr [eax + 018h]
shr edx, 1
test dl, 1
pop ebx
je short loc_522b88
test dword ptr [edi + 046Ch], 04000000h
je near ptr loc_522c67
loc_522b88:
cmp dword ptr [eax], 0
je near ptr loc_522c67
mov eax, dword ptr [edi + 046Ch]
test ah, 1
jne near ptr loc_522c67
movsx eax, byte ptr [edi + 0718h]
imul eax, eax, 01Ch
cmp dword ptr [eax + edi*1 + 05A0h], 029h
je short loc_522c00
mov ecx, dword ptr [edi + 071Ch]
test ecx, ecx
je short loc_522bf7
mov eax, dword ptr [edi + 014h]
test eax, eax
lea edx, [eax + 030h]
jne short loc_522bcb
lea edx, [edi + 4]
loc_522bcb:
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_522bd7
add eax, 030h
jmp short loc_522bda
loc_522bd7:
lea eax, [ecx + 4]
loc_522bda:
push edx
push eax
lea ecx, [esp + 060h]
push ecx
call near ptr CVector__Sub
fld dword ptr [esp + 064h]
fchs
add esp, 0Ch
fld dword ptr [esp + 05Ch]
fpatan
jmp short loc_522c11
loc_522bf7:
mov al, byte ptr ds:[unk_b6ec44]
test al, al
je short loc_522c4f
loc_522c00:
fld dword ptr [ebp]
fchs
fld dword ptr [esi + 0194h]
fpatan
fsub dword ptr [esp + 0Ch]
loc_522c11:
fstp dword ptr [esp + 068h]
fld dword ptr [esp + 068h]
fcomp dword ptr ds:[unk_859014]
fnstsw ax
test ah, 041h
jne short loc_522c4f
fld dword ptr [esp + 068h]
mov edx, dword ptr [esp + 068h]
fadd dword ptr ds:[unk_862f18]
push edx
mov ecx, edi
fst dword ptr [edi + 0558h]
fstp dword ptr [edi + 055Ch]
call near ptr _ZN10CPlaceable10SetHeadingEf
mov ecx, edi
call near ptr CEntity__updateRwMatrix
loc_522c4f:
mov ecx, offset TheCamera
call near ptr CCamera__Find3rdPersonQuickAimPitch
mov eax, dword ptr ds:[unk_b6f980]
mov ecx, dword ptr [eax + 0480h]
fstp dword ptr [ecx + 054h]
loc_522c67:
pop edi
mov byte ptr [esi + 0Ah], 0
pop ebp
loc_522c6d:
pop esi
add esp, 058h
ret 010h
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
