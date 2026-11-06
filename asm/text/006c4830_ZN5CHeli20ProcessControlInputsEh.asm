.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z13FindPlayerPedi:near
extern _ZN10CPlayerPed25KeepAreaAroundPlayerClearEv:near
extern _ZN4CPad11GetLookLeftEv:near
extern _ZN4CPad12GetLookRightEv:near
extern _ZN4CPad13GetAccelerateEv:near
extern _ZN4CPad17GetSteeringUpDownEv:near
extern _ZN4CPad20GetSteeringLeftRightEv:near
extern _ZN4CPad6GetPadEi:near
extern _ZN4CPad7GetHornEv:near
extern _ZN4CPad8GetBrakeEv:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN7CCamera20m_bUseMouse3rdPersonE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CVehicle20m_bEnableMouseFlyingE:byte
extern __CIpow:near
extern fMinusOne:byte
extern fOne:byte
extern fZero:byte
extern unk_858b18:byte
extern unk_858b88:byte
extern unk_858b8c:byte
extern unk_858ca0:byte
extern unk_859a3c:byte
extern unk_859f80:byte
extern unk_871254:byte
extern unk_871674:byte
extern unk_871678:byte
extern unk_87167c:byte
extern unk_b73424:byte
extern unk_b73428:byte
extern unk_c1cc04:byte
public _ZN5CHeli20ProcessControlInputsEh
public loc_6c48fc
public loc_6c492e
public loc_6c4952
public loc_6c4993
public loc_6c49e8
public loc_6c4a1a
public loc_6c4a4e
public loc_6c4a8a
public loc_6c4a96
public loc_6c4ab9
public loc_6c4ad6
public loc_6c4aff
public loc_6c4b1c
public loc_6c4b4f
public loc_6c4c0d
public loc_6c4c3e
public loc_6c4c5a
public loc_6c4d18
public loc_6c4d4f
public loc_6c4d73
public loc_6c4d75
public loc_6c4e18
public loc_6c4e1a
public loc_6c4e49
.text segment byte public use32 'CODE'
_ZN5CHeli20ProcessControlInputsEh:
sub esp, 024h
push ebx
push ebp
push esi
push edi
movzx edi, byte ptr [esp + 038h]
push edi
mov esi, ecx
call near ptr _ZN4CPad6GetPadEi
mov ebp, eax
add esp, 4
mov ecx, ebp
call near ptr _ZN4CPad13GetAccelerateEv
mov ecx, ebp
movsx ebx, ax
call near ptr _ZN4CPad8GetBrakeEv
movsx eax, ax
sub ebx, eax
mov dword ptr [esp + 038h], ebx
fild dword ptr [esp + 038h]
fmul dword ptr ds:[unk_859a3c]
fstp dword ptr [esi + 0998h]
mov al, byte ptr ds:[_ZN7CCamera20m_bUseMouse3rdPersonE]
test al, al
je near ptr loc_6c4a4e
mov al, byte ptr ds:[_ZN8CVehicle20m_bEnableMouseFlyingE]
test al, al
je near ptr loc_6c4a4e
push edi
call near ptr _ZN4CPad6GetPadEi
fld dword ptr ds:[unk_b73424]
fcomp dword ptr ds:[fZero]
add esp, 4
mov ebx, 2
fnstsw ax
test ah, 044h
jp near ptr loc_6c4993
push edi
call near ptr _ZN4CPad6GetPadEi
fld dword ptr ds:[unk_b73428]
fcomp dword ptr ds:[fZero]
add esp, 4
fnstsw ax
test ah, 044h
jp near ptr loc_6c4993
fld dword ptr [esi + 0994h]
fabs
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_6c48fc
fld dword ptr [esi + 0990h]
fabs
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6c492e
loc_6c48fc:
cmp dword ptr ds:[unk_c1cc04], ebx
jne short loc_6c492e
push edi
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad20GetSteeringLeftRightEv
test ax, ax
jne short loc_6c492e
push edi
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad17GetSteeringUpDownEv
test ax, ax
je short loc_6c4993
loc_6c492e:
mov ecx, ebp
call near ptr _ZN4CPad20GetSteeringLeftRightEv
test ax, ax
jne short loc_6c4952
mov ecx, ebp
call near ptr _ZN4CPad17GetSteeringUpDownEv
test ax, ax
jne short loc_6c4952
cmp dword ptr ds:[unk_c1cc04], ebx
je near ptr loc_6c4a96
loc_6c4952:
mov ecx, ebp
mov dword ptr ds:[unk_c1cc04], 0
call near ptr _ZN4CPad17GetSteeringUpDownEv
movsx ecx, ax
mov dword ptr [esp + 038h], ecx
mov ecx, ebp
fild dword ptr [esp + 038h]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esi + 0990h]
call near ptr _ZN4CPad20GetSteeringLeftRightEv
movsx edx, ax
neg edx
mov dword ptr [esp + 038h], edx
fild dword ptr [esp + 038h]
jmp near ptr loc_6c4a8a
loc_6c4993:
push edi
mov dword ptr ds:[unk_c1cc04], ebx
call near ptr _ZN4CPad6GetPadEi
add esp, 4
cmp word ptr [eax + 02Ch], 0
jne short loc_6c49e8
push edi
call near ptr _ZN4CPad6GetPadEi
fld dword ptr ds:[unk_b73424]
fmul dword ptr ds:[unk_871674]
push edi
fsubr dword ptr [esi + 0994h]
fstp dword ptr [esi + 0994h]
call near ptr _ZN4CPad6GetPadEi
fld dword ptr ds:[unk_b73428]
add esp, 8
fmul dword ptr ds:[unk_871674]
fadd dword ptr [esi + 0990h]
fstp dword ptr [esi + 0990h]
loc_6c49e8:
fld dword ptr [esi + 0994h]
fabs
fcomp dword ptr ds:[unk_871678]
fnstsw ax
test ah, 5
jp short loc_6c4a1a
fld dword ptr ds:[unk_87167c]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
fmul dword ptr [esi + 0994h]
fstp dword ptr [esi + 0994h]
loc_6c4a1a:
fld dword ptr [esi + 0990h]
fabs
fcomp dword ptr ds:[unk_871678]
fnstsw ax
test ah, 5
jp short loc_6c4a96
fld dword ptr ds:[unk_87167c]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
fmul dword ptr [esi + 0990h]
fstp dword ptr [esi + 0990h]
jmp short loc_6c4a96
loc_6c4a4e:
mov ecx, ebp
mov dword ptr ds:[unk_c1cc04], 0
call near ptr _ZN4CPad17GetSteeringUpDownEv
movsx eax, ax
mov dword ptr [esp + 038h], eax
mov ecx, ebp
fild dword ptr [esp + 038h]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esi + 0990h]
call near ptr _ZN4CPad20GetSteeringLeftRightEv
movsx ecx, ax
neg ecx
mov dword ptr [esp + 038h], ecx
fild dword ptr [esp + 038h]
loc_6c4a8a:
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esi + 0994h]
loc_6c4a96:
mov edx, dword ptr [esi + 0990h]
fld dword ptr ds:[fOne]
mov dword ptr [esp + 038h], edx
fcomp dword ptr [esp + 038h]
fnstsw ax
test ah, 5
jp short loc_6c4ab9
fld dword ptr ds:[fOne]
jmp short loc_6c4ad6
loc_6c4ab9:
fld dword ptr [esp + 038h]
fld dword ptr ds:[fMinusOne]
fcomp dword ptr [esp + 038h]
fnstsw ax
test ah, 041h
jne short loc_6c4ad6
fstp st(0)
fld dword ptr ds:[fMinusOne]
loc_6c4ad6:
mov eax, dword ptr [esi + 0994h]
fstp dword ptr [esi + 0990h]
fld dword ptr ds:[fOne]
mov dword ptr [esp + 038h], eax
fcomp dword ptr [esp + 038h]
fnstsw ax
test ah, 5
jp short loc_6c4aff
fld dword ptr ds:[fOne]
jmp short loc_6c4b1c
loc_6c4aff:
fld dword ptr [esp + 038h]
fld dword ptr ds:[fMinusOne]
fcomp dword ptr [esp + 038h]
fnstsw ax
test ah, 041h
jne short loc_6c4b1c
fstp st(0)
fld dword ptr ds:[fMinusOne]
loc_6c4b1c:
mov ecx, ebp
fstp dword ptr [esi + 0994h]
call near ptr _ZN4CPad12GetLookRightEv
movzx ecx, al
mov dword ptr [esp + 038h], ecx
mov ecx, ebp
fild dword ptr [esp + 038h]
fstp dword ptr [esi + 098Ch]
call near ptr _ZN4CPad11GetLookLeftEv
test al, al
je short loc_6c4b4f
mov dword ptr [esi + 098Ch], 0BF800000h
loc_6c4b4f:
mov ecx, ebp
call near ptr _ZN4CPad7GetHornEv
test al, al
je near ptr loc_6c4d73
mov ecx, dword ptr [esi + 014h]
fld dword ptr [ecx + 028h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_6c4d73
push ecx
lea edx, [esp + 020h]
xor edi, edi
push edx
lea eax, [esp + 018h]
push eax
mov dword ptr [esi + 098Ch], edi
mov dword ptr [esp + 028h], edi
mov dword ptr [esp + 02Ch], edi
mov dword ptr [esp + 030h], 03F800000h
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 010h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 014h]
fmul dword ptr [esi + 048h]
mov ecx, dword ptr [esi + 0388h]
fld dword ptr [esp + 018h]
fmul dword ptr [esi + 04Ch]
faddp st(1), st(0)
fld dword ptr [esp + 010h]
fmul dword ptr [esi + 044h]
faddp st(1), st(0)
fmul dword ptr [ecx + 024h]
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 041h
je short loc_6c4c0d
fld dword ptr [esp + 014h]
fmul dword ptr [esi + 048h]
fld dword ptr [esp + 018h]
fmul dword ptr [esi + 04Ch]
faddp st(1), st(0)
fld dword ptr [esp + 010h]
fmul dword ptr [esi + 044h]
faddp st(1), st(0)
fmul dword ptr [ecx + 024h]
fld dword ptr ds:[unk_858b18]
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_6c4c0d
fld dword ptr ds:[unk_858b18]
jmp short loc_6c4c5a
loc_6c4c0d:
fld dword ptr [esp + 014h]
fmul dword ptr [esi + 048h]
fld dword ptr [esp + 018h]
fmul dword ptr [esi + 04Ch]
faddp st(1), st(0)
fld dword ptr [esp + 010h]
fmul dword ptr [esi + 044h]
faddp st(1), st(0)
fmul dword ptr [ecx + 024h]
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 041h
jne short loc_6c4c3e
fld dword ptr ds:[unk_858ca0]
jmp short loc_6c4c5a
loc_6c4c3e:
fld dword ptr [esp + 014h]
fmul dword ptr [esi + 048h]
fld dword ptr [esp + 018h]
fmul dword ptr [esi + 04Ch]
faddp st(1), st(0)
fld dword ptr [esp + 010h]
fmul dword ptr [esi + 044h]
faddp st(1), st(0)
fmul dword ptr [ecx + 024h]
loc_6c4c5a:
mov eax, dword ptr [esi + 014h]
fstp dword ptr [esi + 0990h]
lea ecx, [esp + 01Ch]
push ecx
add eax, 010h
push eax
lea edx, [esp + 030h]
push edx
mov dword ptr [esp + 028h], 0
mov dword ptr [esp + 02Ch], 0
mov dword ptr [esp + 030h], 03F800000h
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 01Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 020h], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 010h]
mov dword ptr [esp + 018h], eax
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 014h]
fmul dword ptr [esi + 048h]
mov ecx, dword ptr [esi + 0388h]
fld dword ptr [esp + 018h]
fmul dword ptr [esi + 04Ch]
faddp st(1), st(0)
fld dword ptr [esp + 010h]
fmul dword ptr [esi + 044h]
faddp st(1), st(0)
fmul dword ptr [ecx + 01Ch]
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 041h
je short loc_6c4d18
fld dword ptr [esp + 014h]
fmul dword ptr [esi + 048h]
fld dword ptr [esp + 018h]
fmul dword ptr [esi + 04Ch]
faddp st(1), st(0)
fld dword ptr [esp + 010h]
fmul dword ptr [esi + 044h]
faddp st(1), st(0)
fmul dword ptr [ecx + 01Ch]
fld dword ptr ds:[unk_858b18]
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_6c4d18
fld dword ptr ds:[unk_858b18]
fstp dword ptr [esi + 0994h]
jmp short loc_6c4d75
loc_6c4d18:
fld dword ptr [esp + 014h]
fmul dword ptr [esi + 048h]
fld dword ptr [esp + 018h]
fmul dword ptr [esi + 04Ch]
faddp st(1), st(0)
fld dword ptr [esp + 010h]
fmul dword ptr [esi + 044h]
faddp st(1), st(0)
fmul dword ptr [ecx + 01Ch]
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 041h
jne short loc_6c4d4f
fld dword ptr ds:[unk_858ca0]
fstp dword ptr [esi + 0994h]
jmp short loc_6c4d75
loc_6c4d4f:
fld dword ptr [esp + 014h]
fmul dword ptr [esi + 048h]
fld dword ptr [esp + 018h]
fmul dword ptr [esi + 04Ch]
faddp st(1), st(0)
fld dword ptr [esp + 010h]
fmul dword ptr [esi + 044h]
faddp st(1), st(0)
fmul dword ptr [ecx + 01Ch]
fstp dword ptr [esi + 0994h]
jmp short loc_6c4d75
loc_6c4d73:
xor edi, edi
loc_6c4d75:
mov cl, byte ptr [esi + 0428h]
and cl, 0DFh
mov dword ptr [esi + 0494h], edi
mov dword ptr [esi + 04A0h], 03F800000h
mov dword ptr [esi + 049Ch], edi
mov byte ptr [esi + 0428h], cl
cmp word ptr [ebp + 010Eh], di
je short loc_6c4e1a
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
mov ecx, eax
call near ptr _ZN10CPlayerPed25KeepAreaAroundPlayerClearEv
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
fcom dword ptr ds:[unk_871254]
fnstsw ax
test ah, 041h
jne short loc_6c4e18
fdivr dword ptr ds:[unk_871254]
fld st(0)
fmul dword ptr [esi + 044h]
fstp dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 010h]
fld st(0)
fmul dword ptr [esi + 048h]
fstp dword ptr [esp + 014h]
mov edx, dword ptr [esp + 014h]
fmul dword ptr [esi + 04Ch]
mov dword ptr [esi + 044h], ecx
mov dword ptr [esi + 048h], edx
fstp dword ptr [esp + 018h]
mov eax, dword ptr [esp + 018h]
mov dword ptr [esi + 04Ch], eax
jmp short loc_6c4e1a
loc_6c4e18:
fstp st(0)
loc_6c4e1a:
fld dword ptr [esi + 04C0h]
fcomp dword ptr ds:[unk_859f80]
fnstsw ax
test ah, 5
jp short loc_6c4e49
fld dword ptr [esi + 098Ch]
mov dword ptr [esi + 0998h], 0BDCCCCCDh
fadd dword ptr ds:[unk_858b8c]
fstp dword ptr [esi + 098Ch]
loc_6c4e49:
pop edi
pop esi
pop ebp
pop ebx
add esp, 024h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
