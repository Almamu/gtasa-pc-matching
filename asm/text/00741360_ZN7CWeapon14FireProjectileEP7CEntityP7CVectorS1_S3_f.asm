.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CEventGunShot__ctor:near
extern CEventGunShot__dtor:near
extern CPlaceable__GetMatrix:near
extern _Z19GetEventGlobalGroupv:near
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN14CWeaponEffects10IsLockedOnEi:near
extern _ZN15CProjectileInfo13AddProjectileEP7CEntity11eWeaponType7CVectorfPS3_S1_:near
extern _ZN18CInterestingEvents3AddENS_5ETypeEP7CEntity:near
extern _ZN6CCrime11ReportCrimeE10eCrimeTypeP7CEntityP4CPed:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld13pIgnoreEntityE:byte
extern _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb:near
extern _ZN6CWorld22TestSphereAgainstWorldE7CVectorfP7CEntitybbbbbb:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN7CWeapon31PickTargetForHeatSeekingMissileE7CVectorS0_fP7CEntitybS2_:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _ZNK4CPed8IsPlayerEv:near
extern _eh_handler_741360:near
extern cProjectileInfo__createExplosion:near
extern fZero:byte
extern g_InterestingEvents:byte
extern unk_858c24:byte
extern unk_858cc8:byte
extern unk_858ee8:byte
extern unk_859000:byte
extern unk_b6f081:byte
extern unk_b6f1a8:byte
extern unk_b6f32c:byte
extern unk_b6f330:byte
extern unk_b6f334:byte
extern unk_c8a83c:byte
extern unk_c8a84c:byte
extern unk_c8a84d:byte
extern unk_c8a84e:byte
extern unk_c8a85c:byte
public _ZN7CWeapon14FireProjectileEP7CEntityP7CVectorS1_S3_f
public loc_7413b5
public loc_7413c2
public loc_741415
public loc_741446
public loc_741469
public loc_741493
public loc_7414d1
public loc_7414db
public loc_741526
public loc_741560
public loc_7415cf
public loc_741665
public loc_741683
public loc_74169d
public loc_7416b3
public loc_74171b
public loc_74171e
public loc_7417bb
public loc_7417c7
public loc_7417e5
public loc_74189c
public loc_7418a3
public loc_7418b2
public loc_7418ba
public loc_7418c1
public loc_7418d7
public loc_741935
public loc_74195e
public loc_74196b
public loc_7419f8
public loc_741a1b
public loc_741a2f
public loc_741a51
public loc_741a52
public loc_741a5b
public loc_741a82
public loc_741a8e
public loc_741a91
public loc_741afe
public loc_741b1f
public loc_741b2b
public loc_741b41
public loc_741b4c
public loc_741b5e
public loc_741b65
public loc_741b7c
public loc_741b80
public loc_741bdc
.text segment byte public use32 'CODE'
_ZN7CWeapon14FireProjectileEP7CEntityP7CVectorS1_S3_f:
push -1
push offset _eh_handler_741360
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 068h
push ebx
mov ebx, dword ptr [ecx]
cmp ebx, 023h
push ebp
push esi
push edi
mov dword ptr [esp + 010h], ecx
je near ptr loc_7415cf
cmp ebx, 024h
je near ptr loc_7415cf
mov esi, dword ptr [esp + 088h]
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_7413b5
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_7413b5:
mov ecx, dword ptr [esi + 014h]
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_7413c2
lea eax, [esi + 4]
loc_7413c2:
mov edi, dword ptr [esp + 08Ch]
fld dword ptr [edi + 8]
fsub dword ptr [eax + 8]
fld dword ptr [edi + 4]
fsub dword ptr [eax + 4]
fld dword ptr [edi]
fsub dword ptr [eax]
fxch st(1)
fmul dword ptr [ecx + 014h]
fxch st(2)
fmul dword ptr [ecx + 018h]
faddp st(2), st(0)
fmul dword ptr [ecx + 010h]
faddp st(1), st(0)
fst dword ptr [esp + 08Ch]
fcomp dword ptr ds:[unk_858c24]
fnstsw ax
test ah, 5
jp short loc_741446
test ecx, ecx
jne short loc_741415
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_741415:
fld dword ptr ds:[unk_858c24]
mov eax, dword ptr [esi + 014h]
fsub dword ptr [esp + 08Ch]
fld st(0)
fmul dword ptr [eax + 018h]
fld st(1)
fmul dword ptr [eax + 014h]
fxch st(2)
fmul dword ptr [eax + 010h]
fadd dword ptr [edi]
fstp dword ptr [edi]
fxch st(1)
fadd dword ptr [edi + 4]
fstp dword ptr [edi + 4]
fadd dword ptr [edi + 8]
fstp dword ptr [edi + 8]
loc_741446:
mov edx, edi
mov eax, dword ptr [edx]
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 030h], ecx
mov ecx, dword ptr [esi + 014h]
test ecx, ecx
mov dword ptr [esp + 02Ch], eax
mov dword ptr [esp + 034h], edx
lea eax, [ecx + 030h]
jne short loc_741469
lea eax, [esi + 4]
loc_741469:
fld dword ptr [edi + 8]
fsub dword ptr [eax + 8]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_7414d1
test ecx, ecx
jne short loc_741493
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_741493:
mov ecx, dword ptr [esi + 014h]
fld dword ptr [ecx + 018h]
fmul dword ptr ds:[unk_858cc8]
fld dword ptr [ecx + 014h]
fmul dword ptr ds:[unk_858cc8]
fld dword ptr [ecx + 010h]
fmul dword ptr ds:[unk_858cc8]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 030h]
fadd st(0), st(1)
fstp dword ptr [esp + 030h]
fstp st(0)
fld dword ptr [esp + 034h]
fadd st(0), st(1)
fstp dword ptr [esp + 034h]
fstp st(0)
loc_7414d1:
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_7414db
lea eax, [esi + 4]
loc_7414db:
test ecx, ecx
fld dword ptr [edi + 8]
fsub dword ptr [eax + 8]
fld dword ptr [edi + 4]
fsub dword ptr [eax + 4]
fld dword ptr [edi]
fsub dword ptr [eax]
fstp dword ptr [esp + 038h]
mov edx, dword ptr [esp + 038h]
mov dword ptr [esp + 014h], edx
fstp dword ptr [esp + 03Ch]
mov eax, dword ptr [esp + 03Ch]
mov dword ptr [esp + 018h], eax
fstp dword ptr [esp + 040h]
mov edx, dword ptr [esp + 040h]
mov dword ptr [esp + 01Ch], edx
jne short loc_741526
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_741526:
mov eax, dword ptr [esi + 014h]
fld dword ptr [esp + 01Ch]
test eax, eax
fmul dword ptr [eax + 018h]
fld dword ptr [esp + 018h]
fmul dword ptr [eax + 014h]
faddp st(1), st(0)
fld dword ptr [esp + 014h]
fmul dword ptr [eax + 010h]
faddp st(1), st(0)
fstp dword ptr [esp + 08Ch]
jne short loc_741560
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_741560:
mov eax, dword ptr [esi + 014h]
fld dword ptr [esp + 08Ch]
fmul dword ptr [eax + 018h]
mov ebp, dword ptr [esp + 090h]
fld dword ptr [esp + 08Ch]
fmul dword ptr [eax + 014h]
fstp dword ptr [esp + 088h]
fld dword ptr [esp + 08Ch]
fmul dword ptr [eax + 010h]
fstp dword ptr [esp + 038h]
fsubr dword ptr [edi + 8]
fld dword ptr [edi + 4]
fsub dword ptr [esp + 088h]
fld dword ptr [edi]
fsub dword ptr [esp + 038h]
fstp dword ptr [esp + 038h]
mov edx, dword ptr [esp + 038h]
mov dword ptr [esp + 014h], edx
fstp dword ptr [esp + 03Ch]
mov eax, dword ptr [esp + 03Ch]
mov dword ptr [esp + 018h], eax
fstp dword ptr [esp + 040h]
mov ecx, dword ptr [esp + 040h]
mov dword ptr [esp + 01Ch], ecx
jmp near ptr loc_7418d7
loc_7415cf:
mov edi, dword ptr [esp + 08Ch]
mov esi, dword ptr [esp + 088h]
mov edx, edi
mov eax, dword ptr [edx]
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 014h], eax
xor eax, eax
cmp ebx, 024h
sete al
mov dword ptr [esp + 018h], ecx
mov cl, byte ptr [esi + 036h]
and cl, 7
mov dword ptr [esp + 01Ch], edx
add eax, 013h
cmp cl, 3
mov ebx, eax
mov dword ptr [esp + 08Ch], ebx
jne short loc_741683
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_741683
movzx ecx, byte ptr ds:[unk_b6f081]
imul ecx, ecx, 0238h
mov ax, word ptr [ecx + unk_b6f1a8]
db 066h,03Dh,022h,00h ; cmp ax, 0x22
je short loc_741665
db 066h,03Dh,07h,00h ; cmp ax, 7
je short loc_741665
db 066h,03Dh,08h,00h ; cmp ax, 8
je short loc_741665
db 066h,03Dh,033h,00h ; cmp ax, 0x33
je short loc_741665
db 066h,03Dh,02Ah,00h ; cmp ax, 0x2a
je short loc_741665
db 066h,03Dh,027h,00h ; cmp ax, 0x27
je short loc_741665
db 066h,03Dh,028h,00h ; cmp ax, 0x28
je short loc_741665
db 066h,03Dh,034h,00h ; cmp ax, 0x34
jne near ptr loc_74189c
loc_741665:
fld dword ptr [edi]
fadd dword ptr [ecx + unk_b6f32c]
fstp dword ptr [edi]
fld dword ptr [ecx + unk_b6f330]
fadd dword ptr [edi + 4]
fstp dword ptr [edi + 4]
fld dword ptr [ecx + unk_b6f334]
jmp short loc_7416b3
loc_741683:
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_74169d
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_74169d:
mov eax, dword ptr [esi + 014h]
fld dword ptr [edi]
fadd dword ptr [eax + 010h]
fstp dword ptr [edi]
fld dword ptr [eax + 014h]
fadd dword ptr [edi + 4]
fstp dword ptr [edi + 4]
fld dword ptr [eax + 018h]
loc_7416b3:
fadd dword ptr [edi + 8]
fstp dword ptr [edi + 8]
mov al, byte ptr [esi + 036h]
and al, 7
cmp al, 3
jne near ptr loc_7418ba
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je near ptr loc_7417c7
mov ecx, dword ptr [esp + 010h]
cmp dword ptr [ecx], 024h
mov ebp, dword ptr [esi + 0480h]
jne near ptr loc_7417bb
push 0
call near ptr _ZN14CWeaponEffects10IsLockedOnEi
add esp, 4
test al, al
je near ptr loc_7417bb
mov eax, dword ptr [ebp + 094h]
test eax, eax
je near ptr loc_7417bb
mov ecx, esi
call near ptr CPlaceable__GetMatrix
mov ecx, dword ptr [esi + 014h]
test ecx, ecx
je short loc_74171b
add ecx, 030h
jmp short loc_74171e
loc_74171b:
lea ecx, [esi + 4]
loc_74171e:
mov edx, dword ptr [ebp + 098h]
push edx
push 0
push esi
add eax, 010h
mov ebx, dword ptr [eax]
push 03F99999Ah
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ebx
mov ebx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 4], ebx
mov dword ptr [edx + 8], eax
mov eax, dword ptr [ecx]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [edx + 4], eax
mov dword ptr [edx + 8], ecx
call near ptr _ZN7CWeapon31PickTargetForHeatSeekingMissileE7CVectorS0_fP7CEntitybS2_
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov ebx, dword ptr [ebp + 094h]
add esp, 028h
sub ecx, ebx
test eax, eax
je short loc_7417bb
cmp eax, dword ptr [ebp + 098h]
jne short loc_7417bb
cmp ecx, 05DCh
jbe short loc_7417bb
mov ebx, dword ptr [esp + 08Ch]
mov byte ptr ds:[unk_c8a84c], 0FFh
mov byte ptr ds:[unk_c8a84d], 0
mov byte ptr ds:[unk_c8a84e], 0
mov dword ptr ds:[unk_c8a85c], 03F800000h
mov dword ptr ds:[unk_c8a83c], 0
mov ebp, eax
jmp near ptr loc_7418c1
loc_7417bb:
mov ebx, 013h
xor ebp, ebp
jmp near ptr loc_7418c1
loc_7417c7:
mov ebp, dword ptr [esp + 090h]
test ebp, ebp
jne near ptr loc_7418a3
mov eax, dword ptr [esp + 094h]
test eax, eax
je near ptr loc_7418c1
loc_7417e5:
fld dword ptr [eax + 8]
fsub dword ptr [esp + 01Ch]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 018h]
fld dword ptr [eax]
fsub dword ptr [esp + 014h]
fstp dword ptr [esp + 038h]
mov edx, dword ptr [esp + 038h]
mov dword ptr [esp + 020h], edx
fstp dword ptr [esp + 03Ch]
mov eax, dword ptr [esp + 03Ch]
mov dword ptr [esp + 024h], eax
fstp dword ptr [esp + 040h]
mov ecx, dword ptr [esp + 040h]
mov dword ptr [esp + 028h], ecx
lea ecx, [esp + 020h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_859000]
push 0
fld dword ptr [esp + 028h]
push 0
fmul dword ptr ds:[unk_859000]
push 0
fld dword ptr [esp + 034h]
push 0
fmul dword ptr ds:[unk_859000]
push 0
push 0
push 1
fstp dword ptr [esp + 044h]
lea edx, [esp + 03Ch]
fld dword ptr [esp + 030h]
push edx
fadd st(0), st(2)
lea eax, [esp + 034h]
push eax
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], esi
fstp dword ptr [esp + 044h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 048h]
fstp st(0)
fld dword ptr [esp + 04Ch]
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 04Ch]
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], 0
jne short loc_7418c1
loc_74189c:
xor al, al
jmp near ptr loc_741bdc
loc_7418a3:
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_7418b2
add eax, 030h
jmp near ptr loc_7417e5
loc_7418b2:
lea eax, [ebp + 4]
jmp near ptr loc_7417e5
loc_7418ba:
mov ebp, dword ptr [esp + 090h]
loc_7418c1:
mov ecx, edi
mov edx, dword ptr [ecx]
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 02Ch], edx
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 034h], ecx
loc_7418d7:
push 0
push 0
push 0
push 1
push 0
push 1
push 1
lea edx, [esp + 048h]
push edx
lea eax, [esp + 034h]
push eax
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], esi
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
jne near ptr loc_741a1b
cmp ebx, 010h
je short loc_741935
cmp ebx, 027h
je short loc_741935
sub esp, 0Ch
mov ecx, edi
mov eax, dword ptr [ecx]
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [edx + 4], eax
push ebx
push esi
mov dword ptr [edx + 8], ecx
call near ptr cProjectileInfo__createExplosion
add esp, 014h
jmp near ptr loc_741a5b
loc_741935:
mov dl, byte ptr [esi + 036h]
and dl, 7
cmp dl, 3
jne near ptr loc_741a5b
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_74195e
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_74195e:
mov eax, dword ptr [esi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_74196b
lea ecx, [esi + 4]
loc_74196b:
fld dword ptr [ecx + 8]
push 0
fsub dword ptr [eax + 018h]
push 0
fld dword ptr [ecx + 4]
push 0
fsub dword ptr [eax + 014h]
push 1
fld dword ptr [ecx]
push 0
fsub dword ptr [eax + 010h]
push 0
push 0
push 03E99999Ah
fstp dword ptr [esp + 040h]
mov eax, dword ptr [esp + 040h]
sub esp, 0Ch
fstp dword ptr [esp + 050h]
mov ecx, dword ptr [esp + 050h]
mov dword ptr [esp + 040h], eax
fst dword ptr [esp + 054h]
mov edx, dword ptr [esp + 054h]
fsub dword ptr ds:[unk_858ee8]
mov dword ptr [esp + 048h], edx
mov edx, esp
mov dword ptr [edx], eax
fstp dword ptr [esp + 048h]
mov eax, dword ptr [esp + 048h]
mov dword ptr [edx + 4], ecx
mov dword ptr [esp + 044h], ecx
mov dword ptr [edx + 8], eax
call near ptr _ZN6CWorld22TestSphereAgainstWorldE7CVectorfP7CEntitybbbbbb
add esp, 02Ch
test eax, eax
jne short loc_7419f8
mov edx, dword ptr [esp + 014h]
push ebp
push eax
push eax
mov eax, dword ptr [esp + 024h]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 034h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
jmp short loc_741a51
loc_7419f8:
sub esp, 0Ch
mov eax, edi
mov edx, dword ptr [eax]
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
push ebx
push esi
mov dword ptr [ecx + 8], eax
call near ptr cProjectileInfo__createExplosion
add esp, 014h
jmp short loc_741a5b
loc_741a1b:
cmp ebx, 013h
jne short loc_741a2f
test ebp, ebp
jne short loc_741a82
mov eax, dword ptr [esp + 094h]
test eax, eax
jne short loc_741a91
loc_741a2f:
mov ecx, dword ptr [esp + 098h]
push ebp
push 0
push ecx
sub esp, 0Ch
mov edx, edi
mov ecx, dword ptr [edx]
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [eax + 4], ecx
mov dword ptr [eax + 8], edx
loc_741a51:
push ebx
loc_741a52:
push esi
call near ptr _ZN15CProjectileInfo13AddProjectileEP7CEntity11eWeaponType7CVectorfPS3_S1_
add esp, 020h
loc_741a5b:
xor ebx, ebx
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], ebx
mov al, byte ptr [esi + 036h]
and al, 7
cmp al, 3
jne near ptr loc_741afe
push esi
push esi
push 011h
call near ptr _ZN6CCrime11ReportCrimeE10eCrimeTypeP7CEntityP4CPed
add esp, 0Ch
push esi
jmp near ptr loc_741b1f
loc_741a82:
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_741a8e
add eax, 030h
jmp short loc_741a91
loc_741a8e:
lea eax, [ebp + 4]
loc_741a91:
fld dword ptr [eax + 8]
fsub dword ptr [esp + 01Ch]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 018h]
fld dword ptr [eax]
fsub dword ptr [esp + 014h]
fstp dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 020h]
mov dword ptr [esp + 038h], ecx
fstp dword ptr [esp + 024h]
mov edx, dword ptr [esp + 024h]
lea ecx, [esp + 038h]
fstp dword ptr [esp + 028h]
mov eax, dword ptr [esp + 028h]
mov dword ptr [esp + 03Ch], edx
mov dword ptr [esp + 040h], eax
call near ptr _ZN7CVector9NormaliseEv
mov edx, dword ptr [esp + 098h]
push ebp
lea ecx, [esp + 03Ch]
push ecx
push edx
sub esp, 0Ch
mov eax, edi
mov edx, dword ptr [eax]
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
push 013h
jmp near ptr loc_741a52
loc_741afe:
cmp al, 2
jne short loc_741b2b
mov eax, dword ptr [esi + 0460h]
cmp eax, ebx
je short loc_741b2b
push eax
push esi
push 1
call near ptr _ZN6CCrime11ReportCrimeE10eCrimeTypeP7CEntityP4CPed
mov eax, dword ptr [esi + 0460h]
add esp, 0Ch
push eax
loc_741b1f:
mov ecx, offset g_InterestingEvents
push 016h
call near ptr _ZN18CInterestingEvents3AddENS_5ETypeEP7CEntity
loc_741b2b:
cmp ebp, ebx
je short loc_741b4c
mov edx, dword ptr [ebp + 014h]
cmp edx, ebx
je short loc_741b41
mov eax, dword ptr [edx + 030h]
mov ecx, dword ptr [edx + 034h]
add edx, 030h
jmp short loc_741b65
loc_741b41:
mov eax, dword ptr [ebp + 4]
mov ecx, dword ptr [ebp + 8]
lea edx, [ebp + 4]
jmp short loc_741b65
loc_741b4c:
mov edx, dword ptr [esp + 094h]
cmp edx, ebx
je short loc_741b5e
mov eax, dword ptr [edx]
mov ecx, dword ptr [edx + 4]
jmp short loc_741b65
loc_741b5e:
mov edx, edi
mov eax, dword ptr [edx]
mov ecx, dword ptr [edx + 4]
loc_741b65:
mov ebp, dword ptr [edx + 8]
mov edx, dword ptr [esp + 010h]
mov edx, dword ptr [edx]
cmp edx, 017h
je short loc_741b7c
cmp edx, 011h
je short loc_741b7c
xor dl, dl
jmp short loc_741b80
loc_741b7c:
xor edx, edx
mov dl, 1
loc_741b80:
push edx
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [edi]
sub esp, 0Ch
mov dword ptr [edx + 8], ebp
mov edx, dword ptr [edi + 4]
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [edi + 8]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
push esi
lea ecx, [esp + 064h]
call near ptr CEventGunShot__ctor
lea edx, [esp + 044h]
push ebx
push edx
mov dword ptr [esp + 088h], ebx
call near ptr _Z19GetEventGlobalGroupv
mov ecx, eax
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 044h]
mov dword ptr [esp + 080h], 0FFFFFFFFh
call near ptr CEventGunShot__dtor
mov al, 1
loc_741bdc:
mov ecx, dword ptr [esp + 078h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 074h
ret 014h
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
