.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AudioEngine:byte
extern CProjectileInfo__RemoveProjectile:near
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z13FindPlayerPedi:near
extern _Z17FindPlayerVehicleib:near
extern _ZN10FxSystem_c11AddParticleEP5RwV3dS1_fP11FxPrtMult_cfffh:near
extern _ZN10FxSystem_c4KillEv:near
extern _ZN11FxPrtMult_cC2Efffffff:near
extern _ZN12CAudioEngine24ReportFrontendAudioEventEiff:near
extern _ZN15CProjectileInfo15ms_apProjectileE:byte
extern _ZN4CPed13GetWeaponSlotE11eWeaponType:near
extern _ZN4CPed14IsPointerValidEv:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld13pIgnoreEntityE:byte
extern _ZN6CWorld14SetPedsChokingEffffP7CEntity:near
extern _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb:near
extern _ZN7CReplay4ModeE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN7CWeapon35EvaluateTargetForHeatSeekingMissileEP7CEntityR7CVectorS3_fbS1_:near
extern _ZN9CPhysical20AttachEntityToEntityEP7CEntityP7CVectorP6RtQuat:near
extern _ZNK4CPed8IsPlayerEv:near
extern __CIpow:near
extern __ftol2:near
extern _rand:near
extern fOne:byte
extern fZero:byte
extern g_blendDistInv_:byte
extern gaProjectileInfo:byte
extern gravity:byte
extern pSmokehugeFx:byte
extern random:near
extern unk_858628:byte
extern unk_858b1c:byte
extern unk_858b40:byte
extern unk_858c7c:byte
extern unk_858c84:byte
extern unk_858c98:byte
extern unk_858ca0:byte
extern unk_858ce8:byte
extern unk_858cec:byte
extern unk_858f08:byte
extern unk_859018:byte
extern unk_872bfc:byte
extern unk_872c00:byte
extern unk_8d6104:byte
extern unk_8d6108:byte
extern unk_c89190:byte
extern unk_c891b8:byte
public _ZN15CProjectileInfo6UpdateEv
public loc_738b40
public loc_738b7b
public loc_738b97
public loc_738bac
public loc_738bff
public loc_738c36
public loc_738c3f
public loc_738c44
public loc_738c47
public loc_738c63
public loc_738c73
public loc_738d00
public loc_738d20
public loc_738db2
public loc_738db5
public loc_738f22
public loc_738f8d
public loc_738f99
public loc_739041
public loc_739048
public loc_73904b
public loc_739090
public loc_7390b9
public loc_7390c8
public loc_7390ea
public loc_7390ed
public loc_73918d
public loc_73919b
public loc_7391e7
public loc_739213
public loc_739216
public loc_7392a0
public loc_7392e3
public loc_7392e5
public loc_73930a
public loc_739311
public loc_739347
public loc_739355
public loc_739387
public loc_7393b6
public loc_7393ca
public loc_7393d7
public loc_7393e1
public loc_739420
public loc_739426
public loc_739447
public loc_73944d
public loc_739472
public loc_73953c
public loc_73953e
public loc_73957f
public loc_739587
public loc_73958b
public loc_7395bf
public loc_7395ec
public loc_739697
public loc_739699
public loc_7396bb
public loc_7396f2
public loc_739745
public loc_739751
public loc_739754
public loc_739790
public loc_739793
public loc_7397c7
public loc_7397f5
public loc_7397ff
public loc_73980f
public loc_739812
public loc_73981e
public loc_739821
public loc_73983a
public loc_73984c
.text segment byte public use32 'CODE'
_ZN15CProjectileInfo6UpdateEv:
mov al, byte ptr ds:[_ZN7CReplay4ModeE]
sub esp, 0134h
cmp al, 1
je near ptr loc_73984c
push ebx
push ebp
push esi
push edi
xor edi, edi
xor eax, eax
mov dword ptr [esp + 07Ch], eax
nop
loc_738b40:
mov esi, dword ptr [eax*4 + _ZN15CProjectileInfo15ms_apProjectileE]
lea ebx, [eax + eax*8]
mov cl, byte ptr [ebx*4 + unk_c891b8]
test cl, cl
lea ebx, [ebx*4 + gaProjectileInfo]
mov dword ptr [esp + 030h], ebx
je near ptr loc_73983a
mov eax, dword ptr [esi + 040h]
test ah, 1
je short loc_738b7b
mov ecx, dword ptr [ebx + 020h]
cmp ecx, edi
je short loc_738b7b
call near ptr _ZN10FxSystem_c4KillEv
mov dword ptr [ebx + 020h], edi
loc_738b7b:
mov ecx, dword ptr [ebx + 4]
cmp ecx, edi
je short loc_738b97
mov al, byte ptr [ecx + 036h]
and al, 7
cmp al, 3
jne short loc_738b97
call near ptr _ZN4CPed14IsPointerValidEv
test al, al
jne short loc_738b97
mov dword ptr [ebx + 4], edi
loc_738b97:
mov eax, dword ptr [ebx]
cmp eax, 027h
je short loc_738bac
cmp eax, 010h
je short loc_738bac
cmp eax, 011h
jne near ptr loc_738c63
loc_738bac:
fld dword ptr [esi + 09Ch]
fcomp dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 041h
jne short loc_738bff
fld dword ptr [esi + 044h]
fabs
fcomp dword ptr ds:[g_blendDistInv_]
fnstsw ax
test ah, 5
jp short loc_738bff
fld dword ptr [esi + 048h]
fabs
fcomp dword ptr ds:[g_blendDistInv_]
fnstsw ax
test ah, 5
jp short loc_738bff
fld dword ptr [esi + 04Ch]
fabs
fcomp dword ptr ds:[g_blendDistInv_]
fnstsw ax
test ah, 5
jp short loc_738bff
mov dword ptr [esi + 09Ch], 03CF5C28Fh
loc_738bff:
cmp dword ptr [ebx], 011h
jne short loc_738c63
mov ecx, dword ptr [ebx + 0Ch]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
sub ecx, 0445Ch
cmp eax, ecx
jbe short loc_738c63
push 064h
push edi
call near ptr random
add esp, 8
cmp eax, 0Ah
jge short loc_738c63
mov eax, dword ptr [esi + 014h]
cmp eax, edi
lea edx, [eax + 030h]
jne short loc_738c3f
lea edx, [esi + 4]
lea ecx, [esi + 4]
loc_738c36:
cmp eax, edi
je short loc_738c44
add eax, 030h
jmp short loc_738c47
loc_738c3f:
lea ecx, [eax + 030h]
jmp short loc_738c36
loc_738c44:
lea eax, [esi + 4]
loc_738c47:
mov edi, dword ptr [ebx + 4]
mov edx, dword ptr [edx + 8]
mov ecx, dword ptr [ecx + 4]
push edi
push 040C00000h
push edx
mov edx, dword ptr [eax]
push ecx
push edx
call near ptr _ZN6CWorld14SetPedsChokingEffffP7CEntity
add esp, 014h
loc_738c63:
mov eax, dword ptr [ebx]
cmp eax, 013h
je short loc_738c73
cmp eax, 014h
jne near ptr loc_738f22
loc_738c73:
push 03DA3D70Ah
push 03F800000h
push 03F000000h
push 03E99999Ah
push 03E99999Ah
push 03E99999Ah
push 03E99999Ah
lea ecx, [esp + 0114h]
call near ptr _ZN11FxPrtMult_cC2Efffffff
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr [esi + 044h]
lea edi, [esi + 044h]
fstp dword ptr [esp + 044h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr [edi + 4]
fstp dword ptr [esp + 048h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr [edi + 8]
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 044h]
fmul dword ptr [esp + 044h]
fld dword ptr [esp + 04Ch]
fmul dword ptr [esp + 04Ch]
faddp st(1), st(0)
fld dword ptr [esp + 048h]
fmul dword ptr [esp + 048h]
faddp st(1), st(0)
fsqrt
call near ptr __ftol2
cmp eax, 1
mov dword ptr [esp + 014h], 1
jl short loc_738d00
mov dword ptr [esp + 014h], eax
loc_738d00:
mov eax, dword ptr [esp + 014h]
xor ebp, ebp
test eax, eax
mov dword ptr [esp + 01Ch], ebp
jle near ptr loc_738f22
fild dword ptr [esp + 014h]
fstp dword ptr [esp + 040h]
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_738d20:
call near ptr _rand
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_858c84]
fadd dword ptr ds:[unk_858c84]
fst dword ptr [esp + 0100h]
fst dword ptr [esp + 0FCh]
fstp dword ptr [esp + 0F8h]
call near ptr _rand
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
mov eax, dword ptr [esi + 014h]
test eax, eax
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_858cec]
fadd dword ptr ds:[unk_859018]
fstp dword ptr [esp + 0110h]
fild dword ptr [esp + 01Ch]
fdiv dword ptr [esp + 040h]
fsubr dword ptr ds:[fOne]
fld dword ptr [esp + 044h]
fmul st(0), st(1)
fstp dword ptr [esp + 0E0h]
fld dword ptr [esp + 048h]
fmul st(0), st(1)
fstp dword ptr [esp + 0E4h]
fmul dword ptr [esp + 04Ch]
je short loc_738db2
add eax, 030h
jmp short loc_738db5
loc_738db2:
lea eax, [esi + 4]
loc_738db5:
fsubr dword ptr [eax + 8]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 0E4h]
fld dword ptr [eax]
fsub dword ptr [esp + 0E0h]
fstp dword ptr [esp + 0ECh]
fstp dword ptr [esp + 0F0h]
fstp dword ptr [esp + 0F4h]
call near ptr _rand
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858c7c]
db 0DCh,0C0h ; fadd st(0), st(0)
fsub dword ptr ds:[fOne]
fstp dword ptr [esp + 098h]
call near ptr _rand
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858c7c]
db 0DCh,0C0h ; fadd st(0), st(0)
fsub dword ptr ds:[fOne]
fstp dword ptr [esp + 09Ch]
call near ptr _rand
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
lea ecx, [esp + 098h]
fmul dword ptr ds:[unk_858c7c]
db 0DCh,0C0h ; fadd st(0), st(0)
fsub dword ptr ds:[fOne]
fstp dword ptr [esp + 0A0h]
call near ptr _ZN7CVector9NormaliseEv
mov eax, edi
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 0A4h], ecx
lea ecx, [esp + 0A4h]
mov dword ptr [esp + 0A8h], edx
mov dword ptr [esp + 0ACh], eax
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 098h]
push ecx
lea edx, [esp + 0A8h]
push edx
lea eax, [esp + 0140h]
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 070h], ecx
fld dword ptr [esp + 070h]
mov edx, dword ptr [eax + 4]
fmul dword ptr ds:[unk_858ce8]
add esp, 0Ch
push 0
mov dword ptr [esp + 06Ch], edx
mov eax, dword ptr [eax + 8]
fstp dword ptr [esp + 068h]
fld dword ptr [esp + 06Ch]
push 03F19999Ah
fmul dword ptr ds:[unk_858ce8]
push 03F99999Ah
push 0BF800000h
mov dword ptr [esp + 07Ch], eax
fstp dword ptr [esp + 078h]
lea ecx, [esp + 0108h]
fld dword ptr [esp + 07Ch]
push ecx
fmul dword ptr ds:[unk_858ce8]
mov ecx, dword ptr ds:[pSmokehugeFx]
push 0
lea edx, [esp + 07Ch]
push edx
fstp dword ptr [esp + 088h]
lea eax, [esp + 0108h]
push eax
call near ptr _ZN10FxSystem_c11AddParticleEP5RwV3dS1_fP11FxPrtMult_cfffh
mov eax, dword ptr [esp + 014h]
inc ebp
cmp ebp, eax
mov dword ptr [esp + 01Ch], ebp
jl near ptr loc_738d20
loc_738f22:
mov eax, dword ptr [ebx + 0Ch]
cmp dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE], eax
jbe short loc_738f99
test eax, eax
jbe short loc_738f99
cmp dword ptr [ebx], 027h
jne near ptr loc_7390b9
mov ecx, dword ptr [ebx + 4]
mov dl, byte ptr [ecx + 036h]
and dl, 7
cmp dl, 3
jne near ptr loc_739812
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je near ptr loc_739812
mov edi, dword ptr [ebx + 4]
push 028h
mov ecx, edi
call near ptr _ZN4CPed13GetWeaponSlotE11eWeaponType
imul eax, eax, 01Ch
cmp dword ptr [eax + edi*1 + 05A0h], 028h
jne short loc_738f8d
push 028h
mov ecx, edi
call near ptr _ZN4CPed13GetWeaponSlotE11eWeaponType
imul eax, eax, 01Ch
mov ecx, dword ptr [eax + edi*1 + 05ACh]
test ecx, ecx
jne near ptr loc_739812
loc_738f8d:
mov dword ptr [ebx + 0Ch], 0
jmp near ptr loc_739812
loc_738f99:
mov eax, dword ptr [ebx]
cmp eax, 013h
jne near ptr loc_7390c8
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
mov eax, dword ptr [esi + 014h]
fmul dword ptr ds:[gravity]
add eax, 010h
fld st(0)
fmul dword ptr [eax]
fld st(1)
fmul dword ptr [eax + 4]
fstp dword ptr [esp + 0B4h]
fxch st(1)
fmul dword ptr [eax + 8]
fstp dword ptr [esp + 0B8h]
fadd dword ptr [esi + 044h]
fstp dword ptr [esi + 044h]
fld dword ptr [esp + 0B4h]
fadd dword ptr [esi + 048h]
fstp dword ptr [esi + 048h]
fld dword ptr [esp + 0B8h]
fadd dword ptr [esi + 04Ch]
fstp dword ptr [esi + 04Ch]
fld dword ptr [esi + 04Ch]
fld dword ptr [esi + 048h]
fld dword ptr [esi + 044h]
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
fcom dword ptr ds:[unk_872c00]
fnstsw ax
test ah, 041h
jne short loc_739041
fdivr dword ptr ds:[unk_872c00]
fld st(0)
fmul dword ptr [esi + 044h]
fstp dword ptr [esi + 044h]
fld st(0)
fmul dword ptr [esi + 048h]
fstp dword ptr [esi + 048h]
fmul dword ptr [esi + 04Ch]
fstp dword ptr [esi + 04Ch]
jmp near ptr loc_7396bb
loc_739041:
fstp st(0)
jmp near ptr loc_7396bb
loc_739048:
lea eax, [esi + 4]
loc_73904b:
push 0
push 0
push 0
push 1
push 1
push 1
push 1
lea edx, [ebx + 014h]
push eax
push edx
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], 0
mov edx, dword ptr [esi + 01Ch]
neg al
sbb al, al
or edx, 1
mov dword ptr [esi + 01Ch], edx
mov ecx, dword ptr [ebx + 4]
inc al
test al, al
mov dword ptr [esi + 0128h], ecx
je near ptr loc_739812
loc_739090:
mov al, byte ptr [esi + 0B9h]
test al, al
je short loc_7390b9
mov eax, dword ptr [esi + 0BCh]
test eax, eax
je short loc_7390b9
cmp eax, dword ptr [ebx + 4]
je near ptr loc_739812
cmp word ptr [eax + 022h], 0159h
je near ptr loc_739812
loc_7390b9:
push esi
push ebx
call near ptr CProjectileInfo__RemoveProjectile
add esp, 8
jmp near ptr loc_739812
loc_7390c8:
cmp eax, 03Ah
jne near ptr loc_73919b
and dword ptr [esi + 01Ch], 0FFFFFFFEh
mov edx, dword ptr [ebx + 4]
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], edx
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_7390ea
add eax, 030h
jmp short loc_7390ed
loc_7390ea:
lea eax, [esi + 4]
loc_7390ed:
push 0
push 0
push 0
push 1
push 1
push 1
push 1
push eax
lea edi, [ebx + 014h]
push edi
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
mov edx, dword ptr [esi + 01Ch]
add esp, 024h
neg al
sbb al, al
or edx, 1
inc al
test al, al
mov dword ptr [esi + 01Ch], edx
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], 0
je near ptr loc_739812
mov dword ptr [esp + 08Ch], 0
mov ecx, dword ptr [esp + 08Ch]
lea eax, [esi + 044h]
mov dword ptr [eax], ecx
mov dword ptr [esp + 090h], 0
mov edx, dword ptr [esp + 090h]
mov dword ptr [eax + 4], edx
mov dword ptr [esp + 094h], 0
mov ecx, dword ptr [esp + 094h]
mov dword ptr [eax + 8], ecx
fld dword ptr [edi + 8]
mov eax, dword ptr [esi + 014h]
fld dword ptr [edi + 4]
test eax, eax
fld dword ptr [edi]
je short loc_73918d
fstp dword ptr [eax + 030h]
mov edx, dword ptr [esi + 014h]
fstp dword ptr [edx + 034h]
mov eax, dword ptr [esi + 014h]
fstp dword ptr [eax + 038h]
jmp near ptr loc_739812
loc_73918d:
fstp dword ptr [esi + 4]
fstp dword ptr [esi + 8]
fstp dword ptr [esi + 0Ch]
jmp near ptr loc_739812
loc_73919b:
cmp eax, 012h
je near ptr loc_739745
cmp eax, 015h
je near ptr loc_739745
cmp eax, 014h
jne near ptr loc_7396f2
mov eax, dword ptr [ebx + 8]
test eax, eax
je near ptr loc_7396bb
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [ebx + 8]
add esp, 8
cmp ecx, eax
jne short loc_7391e7
push 03F800000h
push 0
push 065h
mov ecx, offset AudioEngine
call near ptr _ZN12CAudioEngine24ReportFrontendAudioEventEiff
loc_7391e7:
mov eax, dword ptr [esi + 014h]
test eax, eax
lea ecx, [eax + 010h]
mov edx, dword ptr [ecx]
mov dword ptr [esp + 080h], edx
mov edx, dword ptr [ecx + 4]
mov dword ptr [esp + 084h], edx
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 088h], ecx
je short loc_739213
add eax, 030h
jmp short loc_739216
loc_739213:
lea eax, [esi + 4]
loc_739216:
mov edx, dword ptr [eax]
fld dword ptr [esp + 084h]
fld dword ptr [esp + 088h]
mov dword ptr [esp + 058h], edx
mov ecx, dword ptr [eax + 4]
fld dword ptr [esp + 080h]
fadd dword ptr [esp + 058h]
mov dword ptr [esp + 05Ch], ecx
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 060h], edx
mov edx, dword ptr [ebx + 8]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 05Ch]
push 0
fadd st(0), st(2)
push 1
push 03F99999Ah
lea eax, [esp + 08Ch]
fstp dword ptr [esp + 068h]
push eax
fld dword ptr [esp + 070h]
lea ecx, [esp + 068h]
fadd st(0), st(1)
push ecx
push edx
fstp dword ptr [esp + 078h]
fstp st(0)
fstp st(0)
call near ptr _ZN7CWeapon35EvaluateTargetForHeatSeekingMissileEP7CEntityR7CVectorS3_fbS1_
fstp dword ptr [esp + 058h]
add esp, 018h
mov dword ptr [esp + 054h], 0
mov dword ptr [esp + 01Ch], 0
mov ebp, offset gaProjectileInfo
mov edi, offset _ZN15CProjectileInfo15ms_apProjectileE
nop
loc_7392a0:
cmp dword ptr [ebp], 03Ah
mov ebx, dword ptr [edi]
jne short loc_7392e5
mov al, byte ptr [ebp + 010h]
test al, al
je short loc_7392e5
push 0
push 1
push 03F99999Ah
lea eax, [esp + 08Ch]
push eax
lea ecx, [esp + 068h]
push ecx
push ebx
call near ptr _ZN7CWeapon35EvaluateTargetForHeatSeekingMissileEP7CEntityR7CVectorS3_fbS1_
fcom dword ptr [esp + 06Ch]
add esp, 018h
fnstsw ax
test ah, 1
jne short loc_7392e3
fstp dword ptr [esp + 054h]
mov dword ptr [esp + 01Ch], ebx
jmp short loc_7392e5
loc_7392e3:
fstp st(0)
loc_7392e5:
add edi, 4
add ebp, 024h
cmp edi, offset unk_c89190
jl short loc_7392a0
mov ebx, dword ptr [esp + 01Ch]
test ebx, ebx
je short loc_73930a
fld dword ptr [esp + 054h]
fcomp dword ptr [esp + 040h]
fnstsw ax
test ah, 041h
je short loc_739311
loc_73930a:
mov edx, dword ptr [esp + 030h]
mov ebx, dword ptr [edx + 8]
loc_739311:
mov al, byte ptr [ebx + 036h]
and al, 7
cmp al, 2
mov byte ptr [esp + 013h], 0
jne short loc_739355
push -1
call near ptr _Z13FindPlayerPedi
mov edi, dword ptr [esp + 034h]
mov ecx, dword ptr [edi + 4]
add esp, 4
cmp ecx, eax
je short loc_739347
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [edi + 4]
add esp, 8
cmp ecx, eax
jne short loc_739355
loc_739347:
cmp dword ptr [ebx + 0594h], 4
jne short loc_739355
mov byte ptr [esp + 013h], 1
loc_739355:
fld dword ptr [esi + 044h]
mov ecx, dword ptr [esi + 014h]
test ecx, ecx
fmul dword ptr ds:[unk_858628]
fld dword ptr [esi + 048h]
lea edi, [esi + 044h]
fmul dword ptr ds:[unk_858628]
lea eax, [ecx + 030h]
fld dword ptr [edi + 8]
fmul dword ptr ds:[unk_858628]
fstp dword ptr [esp + 011Ch]
jne short loc_739387
lea eax, [esi + 4]
loc_739387:
fxch st(1)
fadd dword ptr [eax]
fstp dword ptr [esp + 070h]
fadd dword ptr [eax + 4]
fstp dword ptr [esp + 074h]
fld dword ptr [esp + 011Ch]
fadd dword ptr [eax + 8]
mov al, byte ptr [esp + 013h]
test al, al
fstp dword ptr [esp + 078h]
je short loc_7393ca
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_7393b6
lea eax, [esi + 4]
loc_7393b6:
mov edx, dword ptr [eax]
mov dword ptr [esp + 070h], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 074h], edx
mov dword ptr [esp + 078h], eax
loc_7393ca:
mov ebp, dword ptr [ebx + 014h]
test ebp, ebp
lea edx, [ebp + 030h]
jne short loc_7393d7
lea edx, [ebx + 4]
loc_7393d7:
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_7393e1
lea eax, [esi + 4]
loc_7393e1:
fld dword ptr [eax]
fsub dword ptr [edx]
fld dword ptr [eax + 4]
fsub dword ptr [edx + 4]
fld dword ptr [eax + 8]
fsub dword ptr [edx + 8]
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
fst dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_858b40]
fnstsw ax
test ah, 5
jp short loc_739420
fld dword ptr [esp + 014h]
jmp short loc_739426
loc_739420:
fld dword ptr ds:[unk_858b40]
loc_739426:
mov al, byte ptr [esp + 013h]
test al, al
je short loc_73944d
fstp st(0)
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_858ce8]
fnstsw ax
test ah, 5
jp short loc_739447
fld dword ptr [esp + 014h]
jmp short loc_73944d
loc_739447:
fld dword ptr ds:[unk_858ce8]
loc_73944d:
test ebp, ebp
fld st(0)
fmul dword ptr [ebx + 044h]
lea eax, [ebp + 030h]
fstp dword ptr [esp + 0D4h]
fld st(0)
fmul dword ptr [ebx + 048h]
fstp dword ptr [esp + 0D8h]
fmul dword ptr [ebx + 04Ch]
jne short loc_739472
lea eax, [ebx + 4]
loc_739472:
fld dword ptr [esp + 0D4h]
mov ecx, edi
fadd dword ptr [eax]
mov edx, dword ptr [ecx]
fld dword ptr [esp + 0D8h]
fadd dword ptr [eax + 4]
fxch st(2)
fadd dword ptr [eax + 8]
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 03Ch], ecx
fstp dword ptr [esp + 0128h]
lea ecx, [esp + 034h]
fsub dword ptr [esp + 070h]
mov dword ptr [esp + 034h], edx
mov dword ptr [esp + 038h], eax
fstp dword ptr [esp + 020h]
fsub dword ptr [esp + 074h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 0128h]
fsub dword ptr [esp + 078h]
fstp dword ptr [esp + 028h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 03Ch]
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 038h]
faddp st(1), st(0)
fld dword ptr [esp + 020h]
fmul dword ptr [esp + 034h]
faddp st(1), st(0)
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_73953c
fld dword ptr [esp + 034h]
fmul st(0), st(1)
fld dword ptr [esp + 038h]
fmul st(0), st(2)
fld dword ptr [esp + 03Ch]
fmul st(0), st(3)
fstp dword ptr [esp + 0134h]
fld dword ptr [esp + 020h]
fsub st(0), st(2)
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 024h]
fsub st(0), st(1)
fstp dword ptr [esp + 024h]
fstp st(0)
fstp st(0)
fstp st(0)
fld dword ptr [esp + 028h]
fsub dword ptr [esp + 0134h]
fstp dword ptr [esp + 028h]
jmp short loc_73953e
loc_73953c:
fstp st(0)
loc_73953e:
lea ecx, [esp + 020h]
call near ptr _ZN7CVector9NormaliseEv
push -1
mov dword ptr [esp + 054h], 03C1374BCh
mov dword ptr [esp + 030h], 03F800000h
call near ptr _Z13FindPlayerPedi
mov ebp, dword ptr [esp + 034h]
mov ecx, dword ptr [ebp + 4]
add esp, 4
cmp ecx, eax
je short loc_73957f
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [ebp + 4]
add esp, 8
cmp ecx, eax
jne short loc_739587
loc_73957f:
fld dword ptr ds:[unk_872bfc]
jmp short loc_73958b
loc_739587:
fld dword ptr [esp + 050h]
loc_73958b:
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
fsqrt
fstp st(3)
fstp st(0)
fstp st(0)
fcomp dword ptr ds:[unk_858c98]
fnstsw ax
test ah, 041h
jne short loc_7395bf
fmul dword ptr ds:[unk_858f08]
loc_7395bf:
mov al, byte ptr [esp + 013h]
test al, al
je short loc_7395ec
mov edx, dword ptr ds:[unk_8d6108]
fstp st(0)
fld dword ptr ds:[unk_8d6104]
mov dword ptr [esp + 050h], edx
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 050h]
loc_7395ec:
fld dword ptr [esp + 02Ch]
fmul dword ptr [edi]
fstp dword ptr [edi]
fld dword ptr [esp + 02Ch]
fmul dword ptr [edi + 4]
fstp dword ptr [edi + 4]
fld dword ptr [esp + 02Ch]
fmul dword ptr [edi + 8]
fstp dword ptr [edi + 8]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fld dword ptr [esp + 020h]
fmul st(0), st(1)
fld dword ptr [esp + 024h]
fmul st(0), st(2)
fstp dword ptr [esp + 0CCh]
fld dword ptr [esp + 028h]
fmul st(0), st(2)
fstp dword ptr [esp + 0D0h]
fadd dword ptr [edi]
fstp dword ptr [edi]
fstp st(0)
fld dword ptr [esp + 0CCh]
fadd dword ptr [edi + 4]
fstp dword ptr [edi + 4]
fld dword ptr [esp + 0D0h]
fadd dword ptr [edi + 8]
fstp dword ptr [edi + 8]
fld dword ptr [edi + 8]
fld dword ptr [edi + 4]
fld dword ptr [edi]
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
fcom dword ptr ds:[unk_872c00]
fnstsw ax
test ah, 041h
jne short loc_739697
fdivr dword ptr ds:[unk_872c00]
fld st(0)
fmul dword ptr [edi]
fstp dword ptr [edi]
fld st(0)
fmul dword ptr [edi + 4]
fstp dword ptr [edi + 4]
fmul dword ptr [edi + 8]
fstp dword ptr [edi + 8]
jmp short loc_739699
loc_739697:
fstp st(0)
loc_739699:
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [esp + 034h]
mov ebx, dword ptr [esp + 030h]
mov dword ptr [eax + 010h], ecx
mov edx, dword ptr [esi + 014h]
mov eax, dword ptr [esp + 038h]
mov dword ptr [edx + 014h], eax
mov ecx, dword ptr [esi + 014h]
mov edx, dword ptr [esp + 03Ch]
mov dword ptr [ecx + 018h], edx
loc_7396bb:
mov eax, dword ptr [esi + 040h]
shr eax, 9
and al, 1
mov byte ptr [esp + 013h], al
jne near ptr loc_739090
mov ecx, dword ptr [ebx + 4]
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], ecx
mov edx, dword ptr [esi + 01Ch]
mov eax, dword ptr [esi + 014h]
and edx, 0FFFFFFFEh
test eax, eax
mov dword ptr [esi + 01Ch], edx
je near ptr loc_739048
add eax, 030h
jmp near ptr loc_73904b
loc_7396f2:
cmp eax, 027h
jne near ptr loc_739812
fld dword ptr [esi + 0D8h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_739812
mov eax, dword ptr [esi + 0DCh]
test eax, eax
je near ptr loc_739812
mov ecx, dword ptr [esi + 0FCh]
test ecx, ecx
jne near ptr loc_739812
push 0
push 0
push eax
mov ecx, esi
call near ptr _ZN9CPhysical20AttachEntityToEntityEP7CEntityP7CVectorP6RtQuat
mov eax, dword ptr [esi + 01Ch]
and eax, 0FFFFFFFEh
jmp near ptr loc_73980f
loc_739745:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_739751
add eax, 030h
jmp short loc_739754
loc_739751:
lea eax, [esi + 4]
loc_739754:
mov edx, dword ptr [eax]
mov dword ptr [esp + 0BCh], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 0C0h], ecx
mov edx, dword ptr [eax + 8]
mov eax, dword ptr [ebx + 4]
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], eax
mov dword ptr [esp + 0C4h], edx
and dword ptr [esi + 01Ch], 0FFFFFFFEh
mov eax, dword ptr [ebx + 4]
test eax, eax
je short loc_7397c7
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_739790
lea eax, [ecx + 030h]
jmp short loc_739793
loc_739790:
add eax, 4
loc_739793:
fld dword ptr [ebx + 014h]
fsub dword ptr [eax]
fld dword ptr [ebx + 018h]
fsub dword ptr [eax + 4]
fld dword ptr [ebx + 01Ch]
fsub dword ptr [eax + 8]
fld st(2)
fmul st(0), st(3)
fld st(1)
fmul st(0), st(2)
faddp st(1), st(0)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fcomp dword ptr ds:[unk_858ca0]
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 5
fstp st(0)
jnp short loc_7397ff
loc_7397c7:
mov eax, dword ptr [esi + 040h]
test ah, 2
jne short loc_7397f5
push 0
push 0
push 0
push 1
push 1
push 1
push 1
lea ecx, [esp + 0D8h]
push ecx
lea edx, [ebx + 014h]
push edx
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
jne short loc_7397ff
loc_7397f5:
push esi
push ebx
call near ptr CProjectileInfo__RemoveProjectile
add esp, 8
loc_7397ff:
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], 0
mov eax, dword ptr [esi + 01Ch]
or eax, 1
loc_73980f:
mov dword ptr [esi + 01Ch], eax
loc_739812:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_73981e
lea esi, [eax + 030h]
jmp short loc_739821
loc_73981e:
add esi, 4
loc_739821:
mov eax, dword ptr [esi]
add ebx, 014h
mov dword ptr [ebx], eax
mov ecx, dword ptr [esi + 4]
mov eax, dword ptr [esp + 07Ch]
mov dword ptr [ebx + 4], ecx
mov edx, dword ptr [esi + 8]
mov dword ptr [ebx + 8], edx
xor edi, edi
loc_73983a:
inc eax
cmp eax, 020h
mov dword ptr [esp + 07Ch], eax
jl near ptr loc_738b40
pop edi
pop esi
pop ebp
pop ebx
loc_73984c:
add esp, 0134h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
