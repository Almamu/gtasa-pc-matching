.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CPedDamageResponseCalculator__dtor:near
extern CVector__Add:near
extern CVector__Magnitude:near
extern CVector__MagnitudeSqr:near
extern CVector__Scale:near
extern CVector__Scale_0:near
extern CVector__Sub:near
extern _Z17FindPlayerVehicleib:near
extern _ZN11CAutomobile26RemoveBonnetInPedCollisionEv:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf:near
extern _ZN12CEventDamageC2EP7CEntityj11eWeaponType14ePedPieceTypeshbb:near
extern _ZN12CEventDamageD2Ev:near
extern _ZN13CLocalisation13KnockDownPedsEv:near
extern _ZN21CAEVehicleAudioEntity13AddAudioEventEif:near
extern _ZN28CPedDamageResponseCalculator21ComputeDamageResponseEP4CPedR18CPedDamageResponseb:near
extern _ZN28CPedDamageResponseCalculatorC2EPK7CEntityf11eWeaponType14ePedPieceTypesb:near
extern _ZN4CPad10StartShakeEshj:near
extern _ZN4CPad6GetPadEi:near
extern _ZN4CPed17GetLocalDirectionERK9CVector2D:near
extern _ZN4CPed3SayEtjfhhh:near
extern _ZN6CCrime11ReportCrimeE10eCrimeTypeP7CEntityP4CPed:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CEntity11GetColModelEv:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN9CPhysical10ApplyForceE7CVectorS0_b:near
extern _ZN9CPhysical14ApplyTurnForceE7CVectorS0_:near
extern _ZNK12CEventDamage10AffectsPedEP4CPed:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern _ZNK12CTaskManager21GetSimplestActiveTaskEv:near
extern _ZNK4CPed8IsPlayerEv:near
extern __ftol2:near
extern _eh_handler_5f0360:near
extern _max:near
extern _rand:near
extern _vectorOpPlus:near
extern dotProduct:near
extern dummy_406D70:near
extern fOne:byte
extern fZero:byte
extern unk_85862c:byte
extern unk_858a14:byte
extern unk_858b1c:byte
extern unk_858b3c:byte
extern unk_858b44:byte
extern unk_858b8c:byte
extern unk_858b90:byte
extern unk_858c84:byte
extern unk_858c9c:byte
extern unk_858cc4:byte
extern unk_858ccc:byte
extern unk_858fdc:byte
extern unk_859000:byte
extern unk_8599d0:byte
extern unk_859f80:byte
extern unk_85a310:byte
extern unk_862cd0:byte
extern unk_862e1c:byte
extern unk_8631f8:byte
extern unk_866fc0:byte
extern unk_86c680:byte
extern unk_86c688:byte
extern unk_8d22a0:byte
extern unk_8d22a4:byte
extern unk_8d22a8:byte
extern unk_8d22ac:byte
public _ZN4CPed14KillPedWithCarEP8CVehiclefb
public loc_5f03c9
public loc_5f0403
public loc_5f042b
public loc_5f0478
public loc_5f0485
public loc_5f0491
public loc_5f0494
public loc_5f0551
public loc_5f0568
public loc_5f0595
public loc_5f062e
public loc_5f0663
public loc_5f0693
public loc_5f06e3
public loc_5f0709
public loc_5f076b
public loc_5f0772
public loc_5f07d8
public loc_5f07f9
public loc_5f0800
public loc_5f086a
public loc_5f088c
public loc_5f08ab
public loc_5f08ae
public loc_5f08c5
public loc_5f08d2
public loc_5f08d9
public loc_5f0917
public loc_5f092e
public loc_5f0931
public loc_5f09eb
public loc_5f0a6f
public loc_5f0ac6
public loc_5f0b11
public loc_5f0b1e
public loc_5f0b2a
public loc_5f0b2d
public loc_5f0b5f
public loc_5f0b6a
public loc_5f0b6f
public loc_5f0ba7
public loc_5f0baf
public loc_5f0bbc
public loc_5f0bc7
public loc_5f0be0
public loc_5f0be2
public loc_5f0bea
public loc_5f0c59
public loc_5f0c6d
public loc_5f0c7d
public loc_5f0c84
public loc_5f0c91
public loc_5f0c98
public loc_5f0ca1
public loc_5f0ca8
public def_5F0C52
public loc_5f0cb3
public loc_5f0ce7
public loc_5f0d18
public loc_5f0d8e
public loc_5f0db6
public loc_5f0dc8
public loc_5f0dcb
public loc_5f0de0
public loc_5f0de7
public loc_5f0e0d
public loc_5f0e34
public loc_5f0e6f
public loc_5f0ec4
public loc_5f0fa7
public loc_5f0fee
public loc_5f0ff4
public loc_5f1001
public loc_5f1051
public loc_5f10c7
public loc_5f10f2
public loc_5f1111
public loc_5f1132
public loc_5f11f7
public loc_5f1208
public loc_5f120e
public loc_5f12d1
public loc_5f12e8
public loc_5f12ee
public jpt_5F0C52
.text segment byte public use32 'CODE'
_ZN4CPed14KillPedWithCarEP8CVehiclefb:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_5f0360
push eax
mov dword ptr fs:[0], esp
sub esp, 0C8h
push ebx
push ebp
push esi
mov esi, ecx
mov eax, dword ptr [esi + 047Ch]
push edi
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager21GetSimplestActiveTaskEv
test eax, eax
je short loc_5f03c9
mov eax, dword ptr [esi + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager21GetSimplestActiveTaskEv
mov edx, dword ptr [eax]
mov ecx, eax
call dword ptr [edx + 010h]
cmp eax, 0CFh
db 0Fh,084h,01Eh,0Fh,00h,00h ; je 0x5f12d1
cmp eax, 0D4h
db 0Fh,084h,013h,0Fh,00h,00h ; je 0x5f12d1
cmp eax, 0DAh
db 0Fh,084h,025h,0Fh,00h,00h ; je 0x5f12ee
loc_5f03c9:
mov eax, dword ptr [esi + 0584h]
test eax, eax
mov edi, dword ptr [esp + 0E8h]
je short loc_5f0403
mov cl, byte ptr [eax + 036h]
and cl, 7
cmp cl, 2
jne short loc_5f0403
cmp dword ptr [eax + 0590h], 5
db 0Fh,084h,0FCh,0Eh,00h,00h ; je 0x5f12ee
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
db 0Fh,085h,0EDh,0Eh,00h,00h ; jne 0x5f12ee
jmp short loc_5f042b
loc_5f0403:
mov eax, dword ptr [esi + 058Ch]
test eax, eax
je short loc_5f042b
cmp eax, edi
jne short loc_5f042b
cmp dword ptr [edi + 0590h], 5
db 0Fh,084h,0D0h,0Eh,00h,00h ; je 0x5f12ee
cmp dword ptr [edi + 0594h], 4
db 0Fh,084h,0C3h,0Eh,00h,00h ; je 0x5f12ee
loc_5f042b:
mov eax, dword ptr [esi + 047Ch]
push 03ECh
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
je short loc_5f0478
cmp dword ptr [eax + 010h], edi
jne short loc_5f0478
lea edx, [edi + 044h]
mov eax, dword ptr [edx]
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 048h], ecx
lea ecx, [esp + 044h]
mov dword ptr [esp + 044h], eax
mov dword ptr [esp + 04Ch], edx
call near ptr CVector__MagnitudeSqr
fcomp dword ptr ds:[unk_866fc0]
fnstsw ax
test ah, 5
db 0Fh,08Bh,076h,0Eh,00h,00h ; jnp 0x5f12ee
loc_5f0478:
mov eax, dword ptr [edi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_5f0485
lea ecx, [edi + 4]
loc_5f0485:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_5f0491
add eax, 030h
jmp short loc_5f0494
loc_5f0491:
lea eax, [esi + 4]
loc_5f0494:
fld dword ptr [eax + 8]
mov dword ptr [esp + 060h], 0BFh
fsub dword ptr [ecx + 8]
mov dword ptr [esp + 070h], 03F800000h
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
fsub dword ptr [ecx]
fstp dword ptr [esp + 01Ch]
fstp dword ptr [esp + 020h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 0ECh]
fcomp dword ptr ds:[unk_858ccc]
fnstsw ax
test ah, 041h
db 0Fh,085h,035h,09h,00h,00h ; jne 0x5f0e0d
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
db 0Fh,085h,026h,09h,00h,00h ; jne 0x5f0e0d
mov byte ptr [esp + 013h], al
call near ptr _rand
and al, 3
push 0
push -1
mov byte ptr [esp + 04Bh], al
mov dword ptr [esp + 058h], 031h
call near ptr _Z17FindPlayerVehicleib
add esp, 8
cmp edi, eax
jne near ptr loc_5f0595
fld dword ptr ds:[fOne]
lea ebp, [edi + 044h]
fdiv dword ptr [edi + 08Ch]
mov ecx, ebp
fstp dword ptr [esp + 028h]
call near ptr CVector__Magnitude
fmul dword ptr [esp + 028h]
fmul dword ptr ds:[unk_86c688]
fadd dword ptr ds:[unk_858a14]
fcomp dword ptr ds:[unk_859f80]
fnstsw ax
test ah, 041h
jne short loc_5f0551
fld dword ptr ds:[unk_859f80]
jmp short loc_5f0568
loc_5f0551:
mov ecx, ebp
call near ptr CVector__Magnitude
fmul dword ptr [esp + 028h]
fmul dword ptr ds:[unk_86c688]
fadd dword ptr ds:[unk_858a14]
loc_5f0568:
call near ptr __ftol2
mov byte ptr [esp + 014h], al
movzx ecx, al
mov eax, 09C40h
cdq
idiv ecx
mov edx, dword ptr [esp + 014h]
push 0
push edx
push eax
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad10StartShakeEshj
loc_5f0595:
mov ebx, dword ptr [esi + 046Ch]
and ebx, 0FFFFFFFEh
mov dword ptr [esi + 046Ch], ebx
fld dword ptr [edi + 048h]
fchs
lea ebx, [edi + 044h]
fld dword ptr [ebx]
lea eax, [esp + 064h]
fchs
push eax
fstp dword ptr [esp + 068h]
mov ecx, esi
fstp dword ptr [esp + 06Ch]
call near ptr _ZN4CPed17GetLocalDirectionERK9CVector2D
mov ecx, edi
mov dword ptr [esp + 030h], eax
call near ptr _ZN7CEntity11GetColModelEv
fld dword ptr [esp + 024h]
mov ebp, dword ptr [edi + 014h]
fmul dword ptr [ebp + 8]
mov ecx, dword ptr [eax + 0Ch]
fld dword ptr [esp + 020h]
mov eax, dword ptr [edi + 0594h]
cmp eax, 6
fmul dword ptr [ebp + 4]
mov dword ptr [esp + 014h], ecx
faddp st(1), st(0)
fld dword ptr [esp + 01Ch]
fmul dword ptr [ebp]
faddp st(1), st(0)
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 024h]
fmul dword ptr [ebp + 028h]
fld dword ptr [esp + 020h]
fmul dword ptr [ebp + 024h]
faddp st(1), st(0)
fld dword ptr [esp + 01Ch]
fmul dword ptr [ebp + 020h]
faddp st(1), st(0)
fstp dword ptr [esp + 028h]
jne short loc_5f062e
push 03F666666h
push ebx
lea edx, [esp + 04Ch]
push edx
jmp near ptr loc_5f0b6a
loc_5f062e:
lea ecx, [ebp + 010h]
push ecx
push ebx
call near ptr dotProduct
fcomp dword ptr ds:[fZero]
add esp, 8
fnstsw ax
test ah, 5
jnp near ptr loc_5f0baf
fld dword ptr [esp + 018h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 018h]
fnstsw ax
test ah, 5
jp short loc_5f0663
fchs
loc_5f0663:
fld dword ptr [esp + 014h]
fmul dword ptr ds:[unk_862cd0]
fxch st(1)
fcompp
fnstsw ax
test ah, 041h
jne short loc_5f06e3
fld dword ptr [esp + 018h]
mov byte ptr [esp + 013h], 4
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_5f0693
mov byte ptr [esp + 013h], 3
loc_5f0693:
fld dword ptr [esp + 024h]
mov ecx, edi
fmul dword ptr [ebp + 018h]
fld dword ptr [esp + 020h]
fmul dword ptr [ebp + 014h]
faddp st(1), st(0)
fld dword ptr [esp + 01Ch]
fmul dword ptr [ebp + 010h]
faddp st(1), st(0)
fstp dword ptr [esp + 014h]
call near ptr _ZN7CEntity11GetColModelEv
fld dword ptr [esp + 014h]
fabs
fld dword ptr [eax + 010h]
fmul dword ptr ds:[unk_862e1c]
fcompp
fnstsw ax
test ah, 041h
jne near ptr loc_5f0baf
push 03F666666h
push ebx
lea edx, [esp + 04Ch]
push edx
jmp near ptr loc_5f0b6f
loc_5f06e3:
mov cl, byte ptr [esp + 043h]
test cl, cl
je short loc_5f0709
fld dword ptr [esp + 028h]
fcomp dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 041h
jne near ptr loc_5f0b5f
cmp cl, 1
jbe near ptr loc_5f0b5f
loc_5f0709:
mov ecx, dword ptr [edi + 0384h]
test byte ptr [ecx + 0CCh], 8
jne near ptr loc_5f0b5f
mov ecx, edi
mov byte ptr [esp + 013h], 1
call near ptr _ZN7CEntity11GetColModelEv
mov edx, dword ptr [eax + 010h]
mov ecx, edi
mov dword ptr [esp + 028h], edx
call near ptr _ZN7CEntity11GetColModelEv
mov eax, dword ptr [eax + 4]
mov ecx, edi
mov dword ptr [esp + 018h], eax
call near ptr _ZN7CEntity11GetColModelEv
mov ebp, dword ptr [edi + 014h]
fld dword ptr [ebp + 018h]
mov ecx, dword ptr [eax + 014h]
fcomp dword ptr ds:[unk_858fdc]
mov dword ptr [esp + 02Ch], ecx
fnstsw ax
test ah, 5
jp short loc_5f07d8
test ebp, ebp
je short loc_5f076b
lea edx, [ebp + 030h]
mov dword ptr [esp + 014h], edx
jmp short loc_5f0772
loc_5f076b:
lea eax, [edi + 4]
mov dword ptr [esp + 014h], eax
loc_5f0772:
mov edx, dword ptr [esp + 018h]
lea ecx, [ebp + 010h]
push ecx
push edx
lea eax, [esp + 04Ch]
push eax
call near ptr CVector__Scale
mov ecx, dword ptr [esp + 038h]
add esp, 0Ch
push eax
add ebp, 020h
push ebp
push ecx
lea edx, [esp + 040h]
push edx
call near ptr CVector__Scale
push eax
mov eax, dword ptr [esp + 028h]
push eax
lea ecx, [esp + 08Ch]
push ecx
call near ptr CVector__Add
add esp, 018h
push eax
lea edx, [esp + 05Ch]
push edx
call near ptr CVector__Add
fld dword ptr [esp + 034h]
fsub dword ptr [esp + 024h]
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [esp + 02Ch], eax
fstp dword ptr [esp + 018h]
jmp near ptr loc_5f0917
loc_5f07d8:
fld dword ptr [ebp + 018h]
fcomp dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 041h
jne near ptr loc_5f08c5
test ebp, ebp
je short loc_5f07f9
lea ecx, [ebp + 030h]
mov dword ptr [esp + 014h], ecx
jmp short loc_5f0800
loc_5f07f9:
lea edx, [edi + 4]
mov dword ptr [esp + 014h], edx
loc_5f0800:
mov ecx, dword ptr [esp + 028h]
lea eax, [ebp + 010h]
push eax
push ecx
lea edx, [esp + 05Ch]
push edx
call near ptr CVector__Scale
add esp, 0Ch
push eax
mov eax, dword ptr [esp + 030h]
add ebp, 020h
push ebp
push eax
lea ecx, [esp + 080h]
push ecx
call near ptr CVector__Scale
mov edx, dword ptr [esp + 024h]
push eax
push edx
lea eax, [esp + 05Ch]
push eax
call near ptr CVector__Add
add esp, 018h
push eax
lea ecx, [esp + 03Ch]
push ecx
call near ptr CVector__Add
mov edx, dword ptr [eax + 8]
mov eax, dword ptr [esp + 034h]
mov ecx, dword ptr [esi + 014h]
add esp, 0Ch
test ecx, ecx
mov dword ptr [esp + 018h], eax
mov dword ptr [esp + 02Ch], edx
lea eax, [ecx + 030h]
jne short loc_5f086a
lea eax, [esi + 4]
loc_5f086a:
fld dword ptr [esp + 02Ch]
fsub dword ptr [eax + 8]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_5f0917
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_5f088c
lea eax, [esi + 4]
loc_5f088c:
fld dword ptr [esp + 02Ch]
fsub dword ptr [eax + 8]
fmul dword ptr ds:[unk_858b8c]
fadd dword ptr [ecx + 038h]
fstp dword ptr [ecx + 038h]
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_5f08ab
add eax, 030h
jmp short loc_5f08ae
loc_5f08ab:
lea eax, [esi + 4]
loc_5f08ae:
fld dword ptr [esp + 02Ch]
fsub dword ptr [eax + 8]
fmul dword ptr ds:[unk_858c84]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 02Ch]
jmp short loc_5f0917
loc_5f08c5:
test ebp, ebp
je short loc_5f08d2
lea ecx, [ebp + 030h]
mov dword ptr [esp + 014h], ecx
jmp short loc_5f08d9
loc_5f08d2:
lea edx, [edi + 4]
mov dword ptr [esp + 014h], edx
loc_5f08d9:
mov eax, dword ptr [esp + 02Ch]
add ebp, 020h
push ebp
push eax
lea ecx, [esp + 05Ch]
push ecx
call near ptr CVector__Scale
mov edx, dword ptr [esp + 020h]
push eax
push edx
lea eax, [esp + 088h]
push eax
call near ptr CVector__Add
mov ecx, dword ptr [eax + 8]
mov dword ptr [esp + 044h], ecx
add esp, 018h
mov ecx, edi
call near ptr _ZN7CEntity11GetColModelEv
mov edx, dword ptr [eax + 010h]
mov dword ptr [esp + 018h], edx
loc_5f0917:
mov ecx, ebx
call near ptr CVector__Magnitude
fdivr dword ptr [esp + 018h]
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_5f092e
add eax, 030h
jmp short loc_5f0931
loc_5f092e:
lea eax, [esi + 4]
loc_5f0931:
fld dword ptr [esp + 02Ch]
fsub dword ptr [eax + 8]
fdiv st(0), st(1)
fstp dword ptr [esp + 018h]
fstp st(0)
call near ptr _rand
and eax, 0FFh
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
mov eax, dword ptr [ebx]
mov ecx, dword ptr [ebx + 4]
mov edx, dword ptr [ebx + 8]
fmul qword ptr ds:[unk_8631f8]
mov dword ptr [esp + 020h], ecx
lea ecx, [esp + 01Ch]
mov dword ptr [esp + 01Ch], eax
fadd qword ptr ds:[unk_86c680]
mov dword ptr [esp + 024h], edx
fmul dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 018h]
lea eax, [esp + 01Ch]
fmul dword ptr ds:[unk_858cc4]
push eax
push ecx
lea ecx, [esp + 05Ch]
fstp dword ptr [esp]
push ecx
call near ptr CVector__Scale
mov ecx, dword ptr [eax]
mov dword ptr [esp + 028h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 02Ch], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 030h], eax
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 024h]
lea ebp, [esi + 044h]
mov eax, ebp
mov dword ptr [eax], ecx
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 030h]
mov dword ptr [eax + 8], ecx
mov eax, dword ptr [esp + 03Ch]
add eax, 2
add esp, 0Ch
cmp eax, 3
mov dword ptr [esp + 030h], eax
jle short loc_5f09eb
sub eax, 4
mov dword ptr [esp + 030h], eax
loc_5f09eb:
mov eax, dword ptr [edi + 0590h]
test eax, eax
jne near ptr loc_5f0b11
mov ecx, edi
call near ptr _ZN11CAutomobile26RemoveBonnetInPedCollisionEv
mov ebx, eax
test ebx, ebx
je near ptr loc_5f0b11
call near ptr _rand
test al, 1
mov eax, dword ptr [edi + 014h]
je short loc_5f0a6f
add eax, 020h
push eax
lea edx, [esp + 058h]
push 03F000000h
push edx
call near ptr CVector__Scale
add esp, 0Ch
push eax
mov eax, dword ptr [edi + 014h]
push eax
lea eax, [esp + 07Ch]
push 03DCCCCCDh
push eax
call near ptr CVector__Scale
push eax
lea ecx, [esp + 058h]
push ebp
push ecx
call near ptr CVector__Add
add esp, 018h
push eax
lea edx, [esp + 03Ch]
push edx
call near ptr CVector__Add
mov edx, dword ptr [eax]
lea ecx, [ebx + 044h]
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
jmp short loc_5f0ac6
loc_5f0a6f:
add eax, 020h
push eax
lea ecx, [esp + 058h]
push 03F000000h
push ecx
call near ptr CVector__Scale
add esp, 0Ch
push eax
mov eax, dword ptr [edi + 014h]
push eax
lea edx, [esp + 07Ch]
push 03DCCCCCDh
push edx
call near ptr CVector__Scale
push eax
lea eax, [esp + 058h]
push ebp
push eax
call near ptr CVector__Sub
add esp, 018h
push eax
lea ecx, [esp + 03Ch]
push ecx
call near ptr CVector__Add
mov ecx, dword ptr [eax]
lea edx, [ebx + 044h]
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 8], eax
loc_5f0ac6:
mov ebp, dword ptr [edi + 014h]
add esp, 0Ch
lea ecx, [ebp + 020h]
push ecx
lea edx, [esp + 058h]
push 041200000h
push edx
call near ptr CVector__Scale
add ebp, 010h
mov edx, dword ptr [ebp]
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [ebp + 4]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [ebp + 8]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [eax]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
mov ecx, ebx
call near ptr _ZN9CPhysical14ApplyTurnForceE7CVectorS0_
loc_5f0b11:
mov eax, dword ptr [edi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_5f0b1e
lea ecx, [edi + 4]
loc_5f0b1e:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_5f0b2a
add eax, 030h
jmp short loc_5f0b2d
loc_5f0b2a:
lea eax, [esi + 4]
loc_5f0b2d:
push ecx
push eax
lea ecx, [esp + 05Ch]
push ecx
call near ptr CVector__Sub
mov edx, dword ptr [eax]
mov dword ptr [esp + 028h], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 02Ch], ecx
mov edx, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [esp + 024h], edx
call near ptr _ZN13CLocalisation13KnockDownPedsEv
test al, al
je short loc_5f0bc7
push 0
push 07Ah
jmp short loc_5f0bbc
loc_5f0b5f:
push 03F666666h
push ebx
lea eax, [esp + 05Ch]
push eax
loc_5f0b6a:
mov byte ptr [esp + 01Fh], 2
loc_5f0b6f:
mov dword ptr [esp + 05Ch], 032h
call near ptr CVector__Scale_0
mov edx, dword ptr [eax]
lea ecx, [esi + 044h]
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
mov eax, dword ptr [esp + 03Ch]
add esp, 0Ch
cmp eax, 1
mov dword ptr [esi + 04Ch], 0
je short loc_5f0ba7
cmp eax, 3
jne short loc_5f0baf
loc_5f0ba7:
mov dword ptr [esp + 030h], 2
loc_5f0baf:
call near ptr _ZN13CLocalisation13KnockDownPedsEv
test al, al
je short loc_5f0bc7
push 0
push 077h
loc_5f0bbc:
lea ecx, [edi + 0138h]
call near ptr _ZN21CAEVehicleAudioEntity13AddAudioEventEif
loc_5f0bc7:
mov eax, dword ptr [edi + 0460h]
test eax, eax
je short loc_5f0bea
cmp dword ptr [esi + 0598h], 6
push eax
push esi
jne short loc_5f0be0
push 0Bh
jmp short loc_5f0be2
loc_5f0be0:
push 0Ah
loc_5f0be2:
call near ptr _ZN6CCrime11ReportCrimeE10eCrimeTypeP7CEntityP4CPed
add esp, 0Ch
loc_5f0bea:
mov ebp, dword ptr [esp + 050h]
push 0
push 3
push ebp
push 0447A0000h
push edi
lea ecx, [esp + 0D8h]
call near ptr _ZN28CPedDamageResponseCalculatorC2EPK7CEntityf11eWeaponType14ePedPieceTypesb
mov ecx, dword ptr [esi + 046Ch]
mov ebx, dword ptr [esp + 030h]
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
shr ecx, 8
and ecx, 0FFFFFF01h
push ecx
push 0
push ebx
push 3
push ebp
push edx
push edi
lea ecx, [esp + 09Ch]
mov dword ptr [esp + 0FCh], 0
call near ptr _ZN12CEventDamageC2EP7CEntityj11eWeaponType14ePedPieceTypeshbb
mov byte ptr [esp + 0E0h], 1
call near ptr _rand
and al, 3
cmp ebx, 3
db 077h,05Dh ; ja 0x5f0caf
db 0FFh,024h,09Dh ; jmp dword ptr [ebx*4 + 0x5f130c]
dd offset jpt_5F0C52
loc_5f0c59:
mov cl, byte ptr [esp + 013h]
cmp cl, 3
jne short loc_5f0c6d
cmp al, 1
jbe short loc_5f0c7d
mov ebx, 019h
jmp short loc_5f0cb3
loc_5f0c6d:
cmp cl, 4
jne short loc_5f0c7d
cmp al, 1
jbe short loc_5f0c7d
mov ebx, 01Bh
jmp short loc_5f0cb3
loc_5f0c7d:
mov ebx, 018h
jmp short loc_5f0cb3
loc_5f0c84:
mov cl, byte ptr [esp + 013h]
cmp cl, 3
jne short loc_5f0c98
cmp al, 1
jbe short loc_5f0ca8
loc_5f0c91:
mov ebx, 016h
jmp short loc_5f0cb3
loc_5f0c98:
cmp cl, 4
jne short loc_5f0ca8
cmp al, 1
jbe short loc_5f0ca8
loc_5f0ca1:
mov ebx, 017h
jmp short loc_5f0cb3
loc_5f0ca8:
mov ebx, 01Ah
jmp short loc_5f0cb3
def_5F0C52:
mov ebx, dword ptr [esp + 060h]
loc_5f0cb3:
push esi
lea ecx, [esp + 084h]
call near ptr _ZNK12CEventDamage10AffectsPedEP4CPed
test al, al
je near ptr loc_5f0de0
cmp ebp, 031h
jne short loc_5f0ce7
lea ecx, [edi + 044h]
call near ptr CVector__Magnitude
fmul dword ptr ds:[unk_859000]
fadd dword ptr ds:[unk_858b90]
fstp dword ptr [esp + 028h]
jmp short loc_5f0d18
loc_5f0ce7:
lea ebp, [edi + 044h]
mov ecx, ebp
call near ptr CVector__Magnitude
fmul dword ptr ds:[unk_858ccc]
mov ecx, ebp
fadd dword ptr ds:[unk_858b90]
fstp dword ptr [esp + 028h]
call near ptr CVector__Magnitude
fmul dword ptr ds:[unk_8599d0]
fadd qword ptr ds:[unk_85a310]
fstp dword ptr [esp + 070h]
loc_5f0d18:
push 1
lea eax, [esp + 0BCh]
push eax
push esi
lea ecx, [esp + 0D0h]
call near ptr _ZN28CPedDamageResponseCalculator21ComputeDamageResponseEP4CPedR18CPedDamageResponseb
mov al, byte ptr [esp + 0F0h]
test al, al
mov ecx, dword ptr [esp + 028h]
mov edx, dword ptr [esp + 070h]
mov dword ptr [esp + 0A8h], 0
mov dword ptr [esp + 0ACh], ebx
mov dword ptr [esp + 0B0h], ecx
mov dword ptr [esp + 0B4h], edx
je short loc_5f0d8e
mov eax, ecx
mov ecx, dword ptr [esi + 018h]
push eax
push ebx
push 0
push ecx
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
mov edx, dword ptr [esp + 080h]
mov dword ptr [eax + 024h], edx
mov al, byte ptr [esp + 0B5h]
add esp, 010h
or al, 4
mov byte ptr [esp + 0A5h], al
loc_5f0d8e:
mov eax, dword ptr [esi + 047Ch]
push 0
lea ecx, [esp + 084h]
push ecx
lea ecx, [eax + 068h]
call near ptr _ZN11CEventGroup3AddER6CEventb
mov eax, dword ptr [esi + 0128h]
test eax, eax
jne short loc_5f0db6
mov dword ptr [esi + 0128h], edi
loc_5f0db6:
cmp byte ptr [esp + 013h], 1
mov eax, dword ptr [esi + 0470h]
jne short loc_5f0dc8
or eax, 010h
jmp short loc_5f0dcb
loc_5f0dc8:
and eax, 0FFFFFFEFh
loc_5f0dcb:
mov dword ptr [esi + 0470h], eax
mov eax, dword ptr [esi + 047Ch]
mov byte ptr [eax + 0260h], 1
jmp short loc_5f0de7
loc_5f0de0:
and dword ptr [esi + 0470h], 0FFFFFFEFh
loc_5f0de7:
push 0
push 0
push 0
push 03F800000h
push 0
push 0156h
mov ecx, esi
call near ptr _ZN4CPed3SayEtjfhhh
mov byte ptr [esp + 0E0h], 0
jmp near ptr loc_5f1132
loc_5f0e0d:
fld dword ptr [esi + 0E8h]
fcomp dword ptr ds:[unk_858c9c]
fnstsw ax
test ah, 5
jp short loc_5f0e34
fld dword ptr [esp + 0ECh]
fcomp dword ptr ds:[unk_858b3c]
fnstsw ax
test ah, 041h
je short loc_5f0e6f
loc_5f0e34:
fld dword ptr [esp + 0ECh]
fcomp dword ptr ds:[unk_858b44]
fnstsw ax
test ah, 041h
jne near ptr loc_5f12ee
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_5f0e6f
fld dword ptr [esp + 0ECh]
fcomp dword ptr ds:[unk_85862c]
fnstsw ax
test ah, 041h
jne near ptr loc_5f12ee
loc_5f0e6f:
mov eax, dword ptr [esi + 046Ch]
and eax, 0FFFFFFFEh
mov dword ptr [esi + 046Ch], eax
fld dword ptr [edi + 048h]
fchs
lea ebx, [edi + 044h]
fld dword ptr [ebx]
lea edx, [esp + 064h]
fchs
push edx
fstp dword ptr [esp + 068h]
mov ecx, esi
fstp dword ptr [esp + 06Ch]
call near ptr _ZN4CPed17GetLocalDirectionERK9CVector2D
mov ecx, esi
mov ebp, eax
mov dword ptr [esp + 014h], 041F00000h
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_5f0ec4
cmp dword ptr [edi + 0594h], 6
jne short loc_5f0ec4
mov dword ptr [esp + 014h], 043160000h
loc_5f0ec4:
mov eax, dword ptr [esp + 014h]
push 0
push 3
push 031h
push eax
push edi
lea ecx, [esp + 0D8h]
call near ptr _ZN28CPedDamageResponseCalculatorC2EPK7CEntityf11eWeaponType14ePedPieceTypesb
mov ecx, dword ptr [esi + 046Ch]
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
shr ecx, 8
and ecx, 0FFFFFF01h
push ecx
push 0
push ebp
push 3
push 031h
push edx
push edi
lea ecx, [esp + 09Ch]
mov dword ptr [esp + 0FCh], 2
call near ptr _ZN12CEventDamageC2EP7CEntityj11eWeaponType14ePedPieceTypeshbb
push esi
lea ecx, [esp + 084h]
mov byte ptr [esp + 0E4h], 3
add ebp, 018h
call near ptr _ZNK12CEventDamage10AffectsPedEP4CPed
test al, al
je near ptr loc_5f1001
push 1
lea eax, [esp + 0BCh]
push eax
push esi
lea ecx, [esp + 0D0h]
call near ptr _ZN28CPedDamageResponseCalculator21ComputeDamageResponseEP4CPedR18CPedDamageResponseb
mov al, byte ptr [esp + 0F0h]
test al, al
mov dword ptr [esp + 0A8h], 0
mov dword ptr [esp + 0ACh], ebp
mov dword ptr [esp + 0B0h], 041000000h
mov dword ptr [esp + 0B4h], 03F800000h
je short loc_5f0fa7
mov ecx, dword ptr [esi + 018h]
push 041000000h
push ebp
push 0
push ecx
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
mov dword ptr [eax + 024h], 03F800000h
mov al, byte ptr [esp + 0B5h]
add esp, 010h
or al, 4
mov byte ptr [esp + 0A5h], al
loc_5f0fa7:
mov eax, dword ptr [esi + 047Ch]
push 0
lea edx, [esp + 084h]
push edx
lea ecx, [eax + 068h]
call near ptr _ZN11CEventGroup3AddER6CEventb
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_5f0fee
mov eax, dword ptr [esi + 01Ch]
test ah, 010h
jne short loc_5f0fee
cmp dword ptr [edi + 0594h], 6
je short loc_5f0fee
fld dword ptr [esi + 0E8h]
fcomp dword ptr ds:[unk_858c9c]
fnstsw ax
test ah, 5
jp short loc_5f0ff4
loc_5f0fee:
mov dword ptr [esi + 0128h], edi
loc_5f0ff4:
mov eax, dword ptr [esi + 047Ch]
mov byte ptr [eax + 0260h], 1
loc_5f1001:
and dword ptr [esi + 0470h], 0FFFFFFEFh
cmp dword ptr [edi + 0594h], 6
mov eax, dword ptr [esi + 01Ch]
jne near ptr loc_5f10c7
test ah, 010h
je short loc_5f1051
mov dword ptr [esp + 034h], 0
mov ecx, dword ptr [esp + 034h]
lea eax, [esi + 044h]
mov dword ptr [eax], ecx
mov dword ptr [esp + 038h], 0
mov edx, dword ptr [esp + 038h]
mov dword ptr [esp + 03Ch], 0
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
jmp near ptr loc_5f10f2
loc_5f1051:
mov edx, ebx
mov eax, dword ptr [edx]
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 038h], ecx
lea ecx, [esp + 034h]
mov dword ptr [esp + 034h], eax
mov dword ptr [esp + 03Ch], edx
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 038h]
fmul dword ptr [esi + 048h]
lea ebp, [esi + 044h]
fld dword ptr [esp + 03Ch]
push ecx
fmul dword ptr [ebp + 8]
lea eax, [esp + 038h]
lea ecx, [esp + 058h]
faddp st(1), st(0)
fld dword ptr [esp + 038h]
fmul dword ptr [ebp]
faddp st(1), st(0)
fstp dword ptr [esp]
push eax
push ecx
call near ptr CVector__Scale_0
add esp, 0Ch
push eax
mov ecx, ebp
call near ptr dummy_406D70
push 03E99999Ah
lea edx, [esp + 058h]
push ebx
push edx
call near ptr CVector__Scale_0
add esp, 0Ch
push eax
mov ecx, ebp
call near ptr _vectorOpPlus
jmp short loc_5f10f2
loc_5f10c7:
test ah, 010h
jne short loc_5f10f2
push 03F400000h
lea eax, [esp + 058h]
push ebx
push eax
call near ptr CVector__Scale_0
mov edx, dword ptr [eax]
lea ecx, [esi + 044h]
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [ecx + 8], eax
loc_5f10f2:
mov dword ptr [esi + 04Ch], 0
call near ptr _ZN13CLocalisation13KnockDownPedsEv
test al, al
je short loc_5f1111
push 0
push 079h
lea ecx, [edi + 0138h]
call near ptr _ZN21CAEVehicleAudioEntity13AddAudioEventEif
loc_5f1111:
push 0
push 0
push 0
push 03F800000h
push 0
push 0159h
mov ecx, esi
call near ptr _ZN4CPed3SayEtjfhhh
mov byte ptr [esp + 0E0h], 2
loc_5f1132:
lea ecx, [esp + 080h]
call near ptr _ZN12CEventDamageD2Ev
lea ecx, [esp + 0C4h]
mov dword ptr [esp + 0E0h], 0FFFFFFFFh
call near ptr CPedDamageResponseCalculator__dtor
fld dword ptr [esp + 020h]
mov eax, dword ptr [edi + 014h]
fmul dword ptr [eax + 024h]
add eax, 020h
fld dword ptr [esp + 024h]
push eax
fmul dword ptr [eax + 8]
push ecx
lea ecx, [esp + 05Ch]
faddp st(1), st(0)
fld dword ptr [esp + 024h]
fmul dword ptr [eax]
faddp st(1), st(0)
fstp dword ptr [esp]
push ecx
call near ptr CVector__Scale
fld dword ptr [esp + 028h]
fsub dword ptr [eax]
add esp, 0Ch
fstp dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 01Ch]
fld dword ptr [esp + 020h]
fsub dword ptr [eax + 4]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 024h]
fsub dword ptr [eax + 8]
mov eax, dword ptr [esp + 020h]
mov dword ptr [esp + 034h], edx
mov dword ptr [esp + 038h], eax
fstp dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 024h]
mov dword ptr [esp + 03Ch], ecx
lea ecx, [esp + 034h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 038h]
fmul dword ptr [edi + 048h]
mov al, byte ptr [esi + 0470h]
test al, 010h
fld dword ptr [esp + 03Ch]
fmul dword ptr [edi + 04Ch]
faddp st(1), st(0)
fld dword ptr [esp + 034h]
fmul dword ptr [edi + 044h]
faddp st(1), st(0)
jne short loc_5f11f7
fld dword ptr [esp + 03Ch]
fsub dword ptr ds:[unk_858cc4]
fstp dword ptr [esp + 03Ch]
loc_5f11f7:
cmp dword ptr [edi + 0590h], 9
jne short loc_5f1208
fmul dword ptr ds:[unk_8d22ac]
jmp short loc_5f120e
loc_5f1208:
fmul dword ptr ds:[unk_8d22a8]
loc_5f120e:
fstp dword ptr [esp + 014h]
push ecx
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_8d22a4]
fstp dword ptr [esp + 068h]
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_8d22a4]
fstp dword ptr [esp + 06Ch]
fld dword ptr [esp + 028h]
fmul dword ptr ds:[unk_8d22a4]
fstp dword ptr [esp + 070h]
fld dword ptr [edi + 08Ch]
fdiv dword ptr ds:[unk_8d22a0]
fstp dword ptr [esp]
push 03F800000h
call near ptr _max
fstp dword ptr [esp + 068h]
mov edx, dword ptr ds:[unk_8d22a0]
mov eax, dword ptr [edi + 08Ch]
push edx
push eax
call near ptr _max
fmul dword ptr [esp + 070h]
mov edx, dword ptr [esp + 074h]
mov eax, dword ptr [esp + 078h]
fmul dword ptr [esp + 024h]
add esp, 010h
fld dword ptr [esp + 034h]
push 1
sub esp, 0Ch
fmul st(0), st(1)
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 07Ch]
fstp dword ptr [esp + 054h]
mov dword ptr [ecx + 4], eax
fld dword ptr [esp + 048h]
mov dword ptr [ecx + 8], edx
mov ecx, dword ptr [esp + 054h]
fmul st(0), st(1)
sub esp, 0Ch
mov eax, esp
fstp dword ptr [esp + 064h]
mov edx, dword ptr [esp + 064h]
fmul dword ptr [esp + 058h]
mov dword ptr [eax], ecx
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 068h]
mov ecx, dword ptr [esp + 068h]
mov dword ptr [eax + 8], ecx
mov ecx, edi
call near ptr _ZN9CPhysical10ApplyForceE7CVectorS0_b
jmp short loc_5f12ee
loc_5f12d1:
mov eax, dword ptr [esi + 0128h]
test eax, eax
mov eax, dword ptr [esp + 0E8h]
je short loc_5f12e8
test byte ptr [eax + 036h], 0F8h
jne short loc_5f12ee
loc_5f12e8:
mov dword ptr [esi + 0128h], eax
loc_5f12ee:
mov ecx, dword ptr [esp + 0D8h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0D4h
ret 0Ch
db 08Dh,049h,00h ; lea ecx, [ecx]
jpt_5F0C52:
dd offset loc_5f0c59
dd offset loc_5f0c91
dd offset loc_5f0c84
dd offset loc_5f0ca1
nop
nop
nop
nop
.text ends
end
