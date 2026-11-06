.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CCreepingFire__TryToStartFireAtCoors:near
extern CPlaceable__GetMatrix:near
extern CVector__Add:near
extern CVector__Magnitude:near
extern CVector__Scale:near
extern CVector__Sub:near
extern _Z13FindPlayerPedi:near
extern _Z17FindPlayerVehicleib:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CPlayerPed17DoStuffToGoOnFireEv:near
extern _ZN10FxSystem_c12SetConstTimeEhf:near
extern _ZN10FxSystem_c12SetOffsetPosEP5RwV3d:near
extern _ZN12CFireManager9StartFireEP7CEntityS1_fhja:near
extern _ZN12CPointLights8AddLightEh7CVectorS0_ffffhbP7CEntity:near
extern _ZN5CFire10ExtinguishEv:near
extern _ZN5CFire22CreateFxSysForStrengthEP5RwV3dP11RwMatrixTag:near
extern _ZN6CPools14ms_pObjectPoolE:byte
extern _ZN6CPools15ms_pVehiclePoolE:byte
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CVehicle13InflictDamageEP7CEntity11eWeaponTypef7CVector:near
extern _ZNK4CPed7IsAliveEv:near
extern _ZNK4CPed8IsPlayerEv:near
extern _ZmlRK7CMatrixRK7CVector:near
extern __ftol2:near
extern _rand:near
extern fOne:byte
extern gFireManager:byte
extern sub_5a1580:near
extern sub_6d7bc0:near
extern unk_858b14:byte
extern unk_858b34:byte
extern unk_858b3c:byte
extern unk_858c54:byte
extern unk_858c7c:byte
extern unk_858ca0:byte
extern unk_858f08:byte
extern unk_858f44:byte
extern unk_858fcc:byte
extern unk_859000:byte
extern unk_859028:byte
extern unk_863a44:byte
extern unk_863a48:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b71f84:byte
extern unk_b71f9c:byte
extern unk_b71fa0:byte
extern unk_b71fa8:byte
extern unk_b72908:byte
public _ZN5CFire11ProcessFireEv
public loc_53a5a2
public loc_53a5bc
public loc_53a5be
public loc_53a5d5
public loc_53a5d8
public loc_53a616
public loc_53a622
public loc_53a660
public loc_53a68a
public loc_53a69a
public loc_53a69c
public loc_53a6a9
public loc_53a6fc
public loc_53a763
public loc_53a7b4
public loc_53a7c8
public loc_53a83b
public loc_53a83e
public loc_53a8c5
public loc_53a8f0
public loc_53a93e
public loc_53a941
public loc_53a9e0
public loc_53a9fd
public loc_53aa05
public loc_53aa30
public loc_53aa55
public loc_53aa58
public loc_53aaa7
public loc_53aaab
public loc_53aad0
public loc_53aad7
public loc_53aadd
public loc_53aae4
public loc_53aaeb
public loc_53aaf2
public loc_53aafc
public loc_53ab06
public loc_53ab10
public loc_53ab1a
public loc_53ab24
public loc_53ac22
public loc_53ad4a
public loc_53ad66
public loc_53ad72
public loc_53ada7
public loc_53adc2
public loc_53adcc
public loc_53adda
public loc_53adf3
public loc_53adf8
public loc_53ae28
public loc_53ae31
public loc_53aebc
.text segment byte public use32 'CODE'
_ZN5CFire11ProcessFireEv:
sub esp, 02Ch
push ebx
push ebp
push esi
mov esi, ecx
fld dword ptr [esi + 01Ch]
push edi
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_858f44]
fadd dword ptr [esi + 01Ch]
fld dword ptr ds:[unk_858b3c]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_53a5a2
fstp st(0)
fld dword ptr ds:[unk_858b3c]
loc_53a5a2:
fst dword ptr [esi + 01Ch]
call near ptr __ftol2
fld st(0)
mov edi, eax
call near ptr __ftol2
cmp eax, edi
je short loc_53a5bc
fstp dword ptr [esi + 01Ch]
jmp short loc_53a5be
loc_53a5bc:
fstp st(0)
loc_53a5be:
mov edi, dword ptr [esi + 010h]
test edi, edi
je near ptr loc_53a7b4
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_53a5d5
add eax, 030h
jmp short loc_53a5d8
loc_53a5d5:
lea eax, [edi + 4]
loc_53a5d8:
mov edx, dword ptr [eax]
lea ebx, [esi + 4]
mov ecx, ebx
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
mov al, byte ptr [edi + 036h]
and al, 7
cmp al, 3
jne near ptr loc_53a68a
cmp dword ptr [edi + 0730h], esi
jne near ptr loc_53a69a
mov eax, dword ptr [edi + 0530h]
cmp eax, 036h
je short loc_53a616
cmp eax, 037h
jne short loc_53a622
loc_53a616:
fld dword ptr [esi + 0Ch]
fsub dword ptr ds:[fOne]
fstp dword ptr [esi + 0Ch]
loc_53a622:
mov eax, dword ptr [edi + 046Ch]
test ah, 1
je short loc_53a660
mov eax, dword ptr [edi + 058Ch]
test eax, eax
je short loc_53a660
cmp word ptr [eax + 022h], 0197h
je near ptr loc_53a763
mov ecx, dword ptr [eax + 0590h]
test ecx, ecx
jne near ptr loc_53a763
mov dword ptr [eax + 04C0h], 042960000h
jmp near ptr loc_53a763
loc_53a660:
mov ecx, edi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne near ptr loc_53a763
mov ecx, edi
call near ptr _ZNK4CPed7IsAliveEv
test al, al
jne near ptr loc_53a763
or dword ptr [edi + 040h], 020000000h
jmp near ptr loc_53a763
loc_53a68a:
cmp al, 2
jne near ptr loc_53a763
cmp dword ptr [edi + 0490h], esi
je short loc_53a6a9
loc_53a69a:
mov ecx, esi
loc_53a69c:
call near ptr _ZN5CFire10ExtinguishEv
pop edi
pop esi
pop ebp
pop ebx
add esp, 02Ch
ret
loc_53a6a9:
test byte ptr [esi], 2
jne short loc_53a6fc
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
sub esp, 0Ch
fmul dword ptr ds:[unk_858f08]
mov ecx, esp
mov dword ptr [esp + 024h], 0
mov edx, dword ptr [esp + 024h]
mov dword ptr [ecx], edx
mov dword ptr [esp + 028h], 0
mov eax, dword ptr [esp + 028h]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esi + 014h]
push ecx
mov dword ptr [esp + 030h], 0
mov edx, dword ptr [esp + 030h]
mov dword ptr [ecx + 8], edx
fstp dword ptr [esp]
push 025h
push eax
mov ecx, edi
call near ptr _ZN8CVehicle13InflictDamageEP7CEntity11eWeaponTypef7CVector
loc_53a6fc:
mov ecx, dword ptr [esi + 010h]
mov eax, dword ptr [ecx + 0590h]
test eax, eax
jne short loc_53a763
movsx edx, word ptr [ecx + 022h]
mov eax, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [eax + 05Ch]
mov edx, dword ptr [eax]
mov dword ptr [esp + 018h], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 020h], eax
lea edx, [esp + 018h]
fld dword ptr [esp + 020h]
push edx
fadd dword ptr ds:[unk_858fcc]
fstp dword ptr [esp + 024h]
call near ptr CPlaceable__GetMatrix
push eax
lea eax, [esp + 02Ch]
push eax
call near ptr _ZmlRK7CMatrixRK7CVector
mov edx, dword ptr [eax]
mov ecx, ebx
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [ecx + 8], eax
loc_53a763:
mov ecx, dword ptr [esi + 024h]
test ecx, ecx
je short loc_53a7b4
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
mov eax, dword ptr [esi + 010h]
db 0DCh,0C0h ; fadd st(0), st(0)
add eax, 044h
lea edx, [esp + 024h]
push edx
fld st(0)
fmul dword ptr [eax]
fld st(1)
fmul dword ptr [eax + 4]
fstp dword ptr [esp + 020h]
fxch st(1)
fmul dword ptr [eax + 8]
fstp dword ptr [esp + 024h]
fadd dword ptr [ebx]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 020h]
fadd dword ptr [ebx + 4]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 024h]
fadd dword ptr [ebx + 8]
fstp dword ptr [esp + 030h]
call near ptr _ZN10FxSystem_c12SetOffsetPosEP5RwV3d
loc_53a7b4:
mov eax, dword ptr [esi + 010h]
test eax, eax
je short loc_53a7c8
mov al, byte ptr [eax + 036h]
and al, 7
cmp al, 2
je near ptr loc_53a8c5
loc_53a7c8:
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
jne near ptr loc_53a8c5
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 0730h]
add esp, 4
test ecx, ecx
jne near ptr loc_53a8c5
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 040h]
add esp, 4
test ecx, 080000h
jne near ptr loc_53a8c5
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 0FCh]
add esp, 4
test ecx, ecx
jne near ptr loc_53a8c5
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 014h]
add esp, 4
test ecx, ecx
je short loc_53a83b
lea eax, [ecx + 030h]
jmp short loc_53a83e
loc_53a83b:
add eax, 4
loc_53a83e:
lea ecx, [esi + 4]
push ecx
push eax
lea edx, [esp + 02Ch]
push edx
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 024h], ecx
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 024h]
mov dword ptr [esp + 02Ch], eax
fld dword ptr [esp + 02Ch]
mov dword ptr [esp + 028h], edx
fmul dword ptr [esp + 02Ch]
add esp, 0Ch
faddp st(1), st(0)
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 01Ch]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_858f08]
fnstsw ax
test ah, 5
jp short loc_53a8c5
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
mov ecx, eax
call near ptr _ZN10CPlayerPed17DoStuffToGoOnFireEv
mov ecx, dword ptr [esi + 014h]
push 064h
push 01B58h
push 1
push 03F4CCCCDh
push ecx
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
push eax
mov ecx, offset gFireManager
call near ptr _ZN12CFireManager9StartFireEP7CEntityS1_fhja
loc_53a8c5:
call near ptr _rand
test al, 01Fh
jne near ptr loc_53aa05
mov eax, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
mov ebx, dword ptr [eax + 8]
test ebx, ebx
mov dword ptr [esp + 010h], eax
je near ptr loc_53aa05
mov ebp, ebx
imul ebp, ebp, 0A18h
mov edi, edi
loc_53a8f0:
mov eax, dword ptr [esp + 010h]
mov edx, dword ptr [eax + 4]
mov cl, byte ptr [ebx + edx*1 - 1]
dec ebx
sub ebp, 0A18h
test cl, cl
mov dword ptr [esp + 014h], ebp
js near ptr loc_53a9fd
mov edi, dword ptr [eax]
add edi, ebp
je near ptr loc_53a9fd
mov eax, dword ptr [edi + 0490h]
test eax, eax
jne near ptr loc_53a9fd
cmp word ptr [edi + 022h], 0197h
je near ptr loc_53a9fd
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_53a93e
add eax, 030h
jmp short loc_53a941
loc_53a93e:
lea eax, [edi + 4]
loc_53a941:
fld dword ptr [eax]
fsub dword ptr [esi + 4]
fld dword ptr [eax + 4]
fsub dword ptr [esi + 8]
fld dword ptr [eax + 8]
fsub dword ptr [esi + 0Ch]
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
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 5
jp near ptr loc_53a9fd
cmp dword ptr [edi + 0594h], 0Ah
jne short loc_53a9e0
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
mov ecx, eax
call near ptr _ZN10CPlayerPed17DoStuffToGoOnFireEv
mov eax, dword ptr [esi + 014h]
push 064h
push 01B58h
push 1
push 03F4CCCCDh
push eax
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
push eax
mov ecx, offset gFireManager
call near ptr _ZN12CFireManager9StartFireEP7CEntityS1_fhja
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [esi + 4]
mov ebp, dword ptr [edi]
push 0
push ecx
push edx
mov ecx, edi
call near ptr sub_6d7bc0
add al, 0Dh
mov ecx, edi
push eax
call dword ptr [ebp + 0B0h]
mov ebp, dword ptr [esp + 014h]
jmp short loc_53a9fd
loc_53a9e0:
mov eax, dword ptr [esi + 014h]
push 0
push 01B58h
push 1
push 03F4CCCCDh
push eax
push edi
mov ecx, offset gFireManager
call near ptr _ZN12CFireManager9StartFireEP7CEntityS1_fhja
loc_53a9fd:
test ebx, ebx
jne near ptr loc_53a8f0
loc_53aa05:
call near ptr _rand
test al, 3
jne near ptr loc_53aaab
mov ebp, dword ptr ds:[_ZN6CPools14ms_pObjectPoolE]
mov edi, dword ptr [ebp + 8]
test edi, edi
je near ptr loc_53aaab
mov ebx, edi
imul ebx, ebx, 019Ch
jmp short loc_53aa30
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_53aa30:
mov ecx, dword ptr [ebp + 4]
mov al, byte ptr [edi + ecx*1 - 1]
dec edi
sub ebx, 019Ch
test al, al
js short loc_53aaa7
mov ecx, dword ptr [ebp]
add ecx, ebx
je short loc_53aaa7
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_53aa55
add eax, 030h
jmp short loc_53aa58
loc_53aa55:
lea eax, [ecx + 4]
loc_53aa58:
fld dword ptr [eax]
fsub dword ptr [esi + 4]
fld dword ptr [eax + 4]
fsub dword ptr [esi + 8]
fld dword ptr [eax + 8]
fsub dword ptr [esi + 0Ch]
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
fcomp dword ptr ds:[unk_858b3c]
fnstsw ax
test ah, 5
jp short loc_53aaa7
mov edx, dword ptr [esi + 014h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_859000]
push edx
push ecx
fstp dword ptr [esp]
call near ptr sub_5a1580
loc_53aaa7:
test edi, edi
jne short loc_53aa30
loc_53aaab:
mov al, byte ptr [esi + 020h]
test al, al
jle near ptr loc_53ac22
call near ptr _rand
test al, 07Fh
jne near ptr loc_53ac22
xor ecx, ecx
mov eax, offset unk_b71fa8
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_53aad0:
test byte ptr [eax - 028h], 1
je short loc_53aad7
inc ecx
loc_53aad7:
test byte ptr [eax], 1
je short loc_53aadd
inc ecx
loc_53aadd:
test byte ptr [eax + 028h], 1
je short loc_53aae4
inc ecx
loc_53aae4:
test byte ptr [eax + 050h], 1
je short loc_53aaeb
inc ecx
loc_53aaeb:
test byte ptr [eax + 078h], 1
je short loc_53aaf2
inc ecx
loc_53aaf2:
test byte ptr [eax + 0A0h], 1
je short loc_53aafc
inc ecx
loc_53aafc:
test byte ptr [eax + 0C8h], 1
je short loc_53ab06
inc ecx
loc_53ab06:
test byte ptr [eax + 0F0h], 1
je short loc_53ab10
inc ecx
loc_53ab10:
test byte ptr [eax + 0118h], 1
je short loc_53ab1a
inc ecx
loc_53ab1a:
test byte ptr [eax + 0140h], 1
je short loc_53ab24
inc ecx
loc_53ab24:
add eax, 0190h
cmp eax, offset unk_b72908
jl short loc_53aad0
cmp ecx, 019h
jge near ptr loc_53ac22
call near ptr _rand
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858c7c]
fstp dword ptr [esp + 010h]
call near ptr _rand
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
lea ecx, [esp + 018h]
mov dword ptr [esp + 020h], 0
fmul dword ptr ds:[unk_858c7c]
db 0DCh,0C0h ; fadd st(0), st(0)
fsub dword ptr ds:[fOne]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 010h]
db 0DCh,0C0h ; fadd st(0), st(0)
fsub dword ptr ds:[fOne]
fstp dword ptr [esp + 01Ch]
call near ptr _ZN7CVector9NormaliseEv
call near ptr _rand
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
xor eax, eax
mov al, byte ptr [esi]
shr al, 1
fmul dword ptr ds:[unk_858c7c]
xor ecx, ecx
mov cl, byte ptr [esi + 020h]
push 041200000h
fadd dword ptr ds:[unk_858ca0]
fld dword ptr [esp + 01Ch]
and eax, 0FFFFFF01h
fmul st(0), st(1)
dec cl
fld dword ptr [esp + 020h]
push eax
fmul st(0), st(2)
push 0
fstp dword ptr [esp + 028h]
fxch st(1)
fmul dword ptr [esp + 02Ch]
push ecx
sub esp, 0Ch
mov edx, esp
fstp dword ptr [esp + 03Ch]
fadd dword ptr [esi + 4]
fstp dword ptr [esp + 034h]
mov eax, dword ptr [esp + 034h]
fld dword ptr [esp + 038h]
mov dword ptr [edx], eax
fadd dword ptr [esi + 8]
fstp dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 038h]
fld dword ptr [esp + 03Ch]
mov dword ptr [edx + 4], ecx
fadd dword ptr [esi + 0Ch]
fadd dword ptr ds:[unk_858ca0]
fstp dword ptr [esp + 03Ch]
mov eax, dword ptr [esp + 03Ch]
mov dword ptr [edx + 8], eax
call near ptr CCreepingFire__TryToStartFireAtCoors
add esp, 01Ch
loc_53ac22:
fld dword ptr [esi + 01Ch]
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 041h
jp near ptr loc_53ad72
mov al, byte ptr [esi + 020h]
test al, al
je near ptr loc_53ad72
call near ptr _rand
test al, 0Fh
jne near ptr loc_53ad72
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_858b34]
call near ptr __ftol2
lea ebp, [eax + eax*4]
shl ebp, 3
lea eax, [ebp + gFireManager]
cmp eax, esi
mov dword ptr [esp + 014h], eax
je near ptr loc_53ad72
mov al, byte ptr [eax]
test al, 1
je near ptr loc_53ad72
test al, 2
jne near ptr loc_53ad72
fld dword ptr [ebp + unk_b71f9c]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jp near ptr loc_53ad72
lea ebx, [ebp + unk_b71f84]
push ebx
lea edi, [esi + 4]
lea ecx, [esp + 028h]
push edi
push ecx
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_859028]
fnstsw ax
test ah, 5
jp near ptr loc_53ad72
push ebx
lea edx, [esp + 028h]
push 03E99999Ah
push edx
call near ptr CVector__Scale
add esp, 0Ch
push eax
push edi
lea eax, [esp + 020h]
push 03F333333h
push eax
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea ecx, [esp + 038h]
push ecx
call near ptr CVector__Add
fld dword ptr [esi + 01Ch]
mov ecx, dword ptr [eax]
fadd dword ptr ds:[fOne]
mov edx, edi
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
fstp dword ptr [esi + 01Ch]
mov dword ptr [edx + 8], eax
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov eax, dword ptr [esi + 018h]
add ecx, 01B58h
add esp, 0Ch
cmp eax, ecx
ja short loc_53ad4a
mov eax, ecx
loc_53ad4a:
push 0
push edi
mov ecx, esi
mov dword ptr [esi + 018h], eax
call near ptr _ZN5CFire22CreateFxSysForStrengthEP5RwV3dP11RwMatrixTag
mov al, byte ptr [ebp + unk_b71fa0]
mov cl, byte ptr [esi + 020h]
db 03Ah,0C8h ; cmp cl, al
jge short loc_53ad66
mov al, cl
loc_53ad66:
mov ecx, dword ptr [esp + 014h]
mov byte ptr [esi + 020h], al
call near ptr _ZN5CFire10ExtinguishEv
loc_53ad72:
mov edi, dword ptr [esi + 024h]
test edi, edi
je short loc_53adda
fld dword ptr [esi + 01Ch]
fld st(0)
call near ptr __ftol2
mov ecx, dword ptr [esi + 018h]
mov dword ptr [esp + 014h], eax
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
fisub dword ptr [esp + 014h]
sub ecx, eax
test ecx, ecx
mov dword ptr [esp + 014h], ecx
fild dword ptr [esp + 014h]
jge short loc_53ada7
fadd dword ptr ds:[unk_858c54]
loc_53ada7:
fmul dword ptr ds:[unk_863a48]
fstp dword ptr [esp + 010h]
fcom dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jp short loc_53adc2
fstp dword ptr [esp + 010h]
jmp short loc_53adcc
loc_53adc2:
mov edx, dword ptr [esp + 010h]
fstp st(0)
mov dword ptr [esp + 010h], edx
loc_53adcc:
mov eax, dword ptr [esp + 010h]
push eax
push 1
mov ecx, edi
call near ptr _ZN10FxSystem_c12SetConstTimeEhf
loc_53adda:
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
cmp ecx, dword ptr [esi + 018h]
jae short loc_53ae28
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_53adf3
add eax, 030h
jmp short loc_53adf8
loc_53adf3:
mov eax, offset unk_b6f02c
loc_53adf8:
fld dword ptr [eax]
movzx edx, byte ptr [esi + 021h]
fsub dword ptr [esi + 4]
mov dword ptr [esp + 014h], edx
fld dword ptr [eax + 4]
fsub dword ptr [esi + 8]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fild dword ptr [esp + 014h]
fcompp
fnstsw ax
test ah, 041h
je short loc_53ae31
loc_53ae28:
test byte ptr [esi], 2
je near ptr loc_53aebc
loc_53ae31:
call near ptr _rand
and eax, 07Fh
movsx eax, ax
mov dword ptr [esp + 014h], eax
push 0
push 0
fild dword ptr [esp + 01Ch]
push 0
push 0
mov dword ptr [esp + 028h], 0
fmul dword ptr ds:[unk_863a44]
mov edx, dword ptr [esp + 028h]
mov dword ptr [esp + 02Ch], 0
mov dword ptr [esp + 030h], 0
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
push eax
push eax
mov eax, dword ptr [esp + 034h]
push 041000000h
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 048h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
add esi, 4
mov ecx, dword ptr [esi]
mov edx, dword ptr [esi + 4]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esi + 8]
mov dword ptr [eax + 4], edx
push 0
mov dword ptr [eax + 8], ecx
call near ptr _ZN12CPointLights8AddLightEh7CVectorS0_ffffhbP7CEntity
add esp, 038h
pop edi
pop esi
pop ebp
pop ebx
add esp, 02Ch
ret
loc_53aebc:
fld dword ptr [esi + 01Ch]
mov ecx, esi
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jnp near ptr loc_53a69c
fld dword ptr [esi + 01Ch]
push 0
fsub dword ptr ds:[fOne]
lea eax, [esi + 4]
push eax
fstp dword ptr [esi + 01Ch]
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add edx, 01B58h
mov dword ptr [esi + 018h], edx
call near ptr _ZN5CFire22CreateFxSysForStrengthEP5RwV3dP11RwMatrixTag
pop edi
pop esi
pop ebp
pop ebx
add esp, 02Ch
ret
.text ends
end
