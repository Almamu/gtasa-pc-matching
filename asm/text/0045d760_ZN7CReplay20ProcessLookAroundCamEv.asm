.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern Camera:byte
extern TheCamera:byte
extern _RwFrameOrthoNormalize:near
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z13FindPlayerPedi:near
extern _Z14RwMatrixUpdateP11RwMatrixTag:near
extern _Z15FindPlayerCoorsi:near
extern _Z17FindPlayerVehicleib:near
extern _Z20RwFrameUpdateObjectsP7RwFrame:near
extern _Z24RwCameraSetNearClipPlaneP8RwCameraf:near
extern _ZN4CPad23NewMouseControllerStateE:byte
extern _ZN4CPad6GetPadEi:near
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN7CCamera22CalculateDerivedValuesEbb:near
extern _ZN7CReplay19bAllowLookAroundCamE:byte
extern _ZN7CVector9NormaliseEv:near
extern fZero:byte
extern unk_858b1c:byte
extern unk_858b3c:byte
extern unk_858b48:byte
extern unk_858b4c:byte
extern unk_858c58:byte
extern unk_858c84:byte
extern unk_858ce8:byte
extern unk_97f66d:byte
extern unk_97f670:byte
extern unk_97f674:byte
extern unk_97f678:byte
extern unk_97fad0:byte
extern unk_97fad4:byte
extern unk_97fad8:byte
extern unk_97fadc:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b6f97c:byte
extern unk_b6f99c:byte
extern unk_b6f9a0:byte
extern unk_b6f9a4:byte
extern unk_b6f9ac:byte
extern unk_b6f9b0:byte
extern unk_b6f9b4:byte
extern unk_b6f9bc:byte
extern unk_b6f9c0:byte
extern unk_b6f9c4:byte
extern unk_b6f9cc:byte
extern unk_b6f9d0:byte
extern unk_b6f9d4:byte
extern unk_b73419:byte
extern unk_b73424:byte
extern unk_b73428:byte
public _ZN7CReplay20ProcessLookAroundCamEv
public loc_45d7bb
public loc_45d7e1
public loc_45d7f2
public loc_45d80e
public loc_45d813
public loc_45d87e
public loc_45d895
public loc_45d89d
public loc_45d8a4
public loc_45d8e1
public loc_45d8eb
public loc_45d903
public loc_45d97d
public loc_45d99c
public loc_45d9cb
public loc_45d9e8
public loc_45db7e
public loc_45dd5b
public loc_45dd5d
public loc_45dda0
public loc_45ddca
.text segment byte public use32 'CODE'
_ZN7CReplay20ProcessLookAroundCamEv:
mov al, byte ptr ds:[_ZN7CReplay19bAllowLookAroundCamE]
sub esp, 084h
test al, al
je near ptr loc_45dd5d
push 0
call near ptr _ZN4CPad6GetPadEi
fld dword ptr ds:[unk_b73424]
fmul dword ptr ds:[unk_858b4c]
push 0
fstp dword ptr [esp + 030h]
call near ptr _ZN4CPad6GetPadEi
fld dword ptr ds:[unk_b73428]
add esp, 8
fmul dword ptr ds:[unk_858b4c]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 028h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 028h]
fnstsw ax
test ah, 5
jp short loc_45d7bb
fchs
loc_45d7bb:
fcomp dword ptr ds:[unk_858c58]
push esi
push edi
fnstsw ax
test ah, 041h
je short loc_45d7f2
fld dword ptr [esp + 020h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 020h]
fnstsw ax
test ah, 5
jp short loc_45d7e1
fchs
loc_45d7e1:
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 041h
jne near ptr loc_45d8eb
loc_45d7f2:
mov eax, dword ptr ds:[unk_97fad0]
test eax, eax
jne near ptr loc_45d8e1
mov esi, dword ptr ds:[unk_b6f03c]
test esi, esi
je short loc_45d80e
add esi, 030h
jmp short loc_45d813
loc_45d80e:
mov esi, offset unk_b6f02c
loc_45d813:
lea eax, [esp + 8]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [eax]
fsub dword ptr [esi]
add esp, 8
fld dword ptr [eax + 4]
fsub dword ptr [esi + 4]
fld dword ptr [eax + 8]
fsub dword ptr [esi + 8]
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
fst dword ptr ds:[unk_97fad4]
fcomp dword ptr ds:[unk_858b48]
fnstsw ax
test ah, 5
jp short loc_45d895
fld dword ptr ds:[unk_97fad4]
fld dword ptr ds:[unk_97fad4]
fcomp dword ptr ds:[unk_858b3c]
fnstsw ax
test ah, 041h
je short loc_45d87e
fstp st(0)
fld dword ptr ds:[unk_858b3c]
loc_45d87e:
mov esi, dword ptr ds:[unk_b6f03c]
fstp dword ptr ds:[unk_97fad4]
test esi, esi
je short loc_45d89d
add esi, 030h
mov edi, esi
jmp short loc_45d8a4
loc_45d895:
fld dword ptr ds:[unk_858b48]
jmp short loc_45d87e
loc_45d89d:
mov esi, offset unk_b6f02c
mov edi, esi
loc_45d8a4:
lea ecx, [esp + 8]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [esi + 4]
fsub dword ptr [eax + 4]
mov edx, dword ptr [edi]
lea eax, [esp + 02Ch]
push -1
push eax
fstp dword ptr [esp + 044h]
mov dword ptr [esp + 06Ch], edx
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [esp + 06Ch]
fsub dword ptr [eax]
add esp, 010h
fld dword ptr [esp + 034h]
fpatan
fstp dword ptr ds:[unk_97fadc]
loc_45d8e1:
mov dword ptr ds:[unk_97fad0], 03Ch
loc_45d8eb:
mov al, byte ptr ds:[unk_97f66d]
test al, al
je short loc_45d903
mov dword ptr ds:[unk_97fad0], 0
jmp near ptr loc_45dd5b
loc_45d903:
mov eax, dword ptr ds:[unk_97fad0]
test eax, eax
je near ptr loc_45dd5b
fld dword ptr ds:[unk_97fadc]
mov esi, eax
fadd dword ptr [esp + 030h]
push ebx
mov bl, byte ptr ds:[_ZN4CPad23NewMouseControllerStateE]
dec esi
push 0
fstp dword ptr ds:[unk_97fadc]
mov dword ptr ds:[unk_97fad0], esi
call near ptr _ZN4CPad6GetPadEi
add esp, 4
test bl, bl
je short loc_45d99c
mov bl, byte ptr ds:[unk_b73419]
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
test bl, bl
je short loc_45d99c
fld dword ptr [esp + 024h]
db 0DCh,0C0h ; fadd st(0), st(0)
fadd dword ptr ds:[unk_97fad4]
fst dword ptr ds:[unk_97fad4]
fcomp dword ptr ds:[unk_858b48]
fnstsw ax
test ah, 5
jnp short loc_45d97d
mov dword ptr ds:[unk_97fad4], 041700000h
jmp short loc_45d9e8
loc_45d97d:
fld dword ptr ds:[unk_97fad4]
fcomp dword ptr ds:[unk_858b3c]
fnstsw ax
test ah, 041h
je short loc_45d9e8
mov dword ptr ds:[unk_97fad4], 040400000h
jmp short loc_45d9e8
loc_45d99c:
fld dword ptr ds:[unk_97fad8]
fadd dword ptr [esp + 024h]
fstp dword ptr ds:[unk_97fad8]
fld dword ptr ds:[unk_858b1c]
fcomp dword ptr ds:[unk_97fad8]
fnstsw ax
test ah, 041h
jne short loc_45d9cb
mov dword ptr ds:[unk_97fad8], 03DCCCCCDh
jmp short loc_45d9e8
loc_45d9cb:
fld dword ptr ds:[unk_858ce8]
fcomp dword ptr ds:[unk_97fad8]
fnstsw ax
test ah, 5
jp short loc_45d9e8
mov dword ptr ds:[unk_97fad8], 03FC00000h
loc_45d9e8:
fld dword ptr ds:[unk_97fad8]
mov ecx, dword ptr ds:[unk_b6f97c]
fcos
mov edi, dword ptr [ecx + 4]
push 0
push 1
push 1
push 0
push 0
push 0
push 0
push 1
lea esi, [edi + 010h]
mov dword ptr [esp + 058h], 0
fld dword ptr ds:[unk_97fadc]
fsin
fmul st(0), st(1)
fmul dword ptr ds:[unk_97fad4]
fstp dword ptr [esp + 048h]
mov edx, dword ptr [esp + 048h]
fld dword ptr ds:[unk_97fadc]
mov dword ptr [esp + 038h], edx
fcos
mov edx, dword ptr ds:[unk_97f678]
mov dword ptr [esp + 02Ch], edx
lea edx, [esp + 058h]
push edx
lea edx, [esp + 030h]
fmul st(0), st(1)
fmul dword ptr ds:[unk_97fad4]
fstp dword ptr [esp + 050h]
mov eax, dword ptr [esp + 050h]
fstp st(0)
mov dword ptr [esp + 040h], eax
fld dword ptr ds:[unk_97fad8]
mov eax, dword ptr ds:[unk_97f674]
fsin
mov dword ptr [esp + 034h], eax
lea eax, [esp + 088h]
push eax
fmul dword ptr ds:[unk_97fad4]
fstp dword ptr [esp + 058h]
fld dword ptr ds:[unk_97f674]
mov ecx, dword ptr [esp + 058h]
fld dword ptr ds:[unk_97f670]
mov dword ptr [esp + 048h], ecx
fld dword ptr [esp + 050h]
mov ecx, dword ptr ds:[unk_97f670]
fadd dword ptr ds:[unk_97f678]
mov dword ptr [esp + 03Ch], ecx
lea ecx, [esp + 040h]
push ecx
fstp dword ptr [esp + 044h]
push edx
fxch st(1)
fadd dword ptr [esp + 04Ch]
fstp dword ptr [esp + 04Ch]
fadd dword ptr [esp + 050h]
fstp dword ptr [esp + 050h]
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
pop ebx
je near ptr loc_45db7e
fld dword ptr ds:[unk_97f674]
mov ecx, dword ptr [esp + 064h]
fld dword ptr ds:[unk_97f670]
mov eax, dword ptr [esp + 060h]
fld dword ptr ds:[unk_97f678]
mov edx, dword ptr [esp + 068h]
fsub dword ptr [esp + 060h]
mov dword ptr [esp + 018h], ecx
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 01Ch], edx
fstp dword ptr [esp + 8]
mov eax, dword ptr [esp + 8]
fxch st(1)
mov dword ptr [esp + 024h], eax
fsub dword ptr [esp + 064h]
fstp dword ptr [esp + 0Ch]
mov ecx, dword ptr [esp + 0Ch]
fsub dword ptr [esp + 068h]
mov dword ptr [esp + 028h], ecx
lea ecx, [esp + 024h]
fstp dword ptr [esp + 010h]
mov edx, dword ptr [esp + 010h]
mov dword ptr [esp + 02Ch], edx
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858c84]
fld dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858c84]
fld dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_858c84]
fstp dword ptr [esp + 02Ch]
fxch st(1)
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 02Ch]
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 01Ch]
loc_45db7e:
fld dword ptr ds:[unk_97f674]
fld dword ptr ds:[unk_97f670]
fld dword ptr ds:[unk_97f678]
fsub dword ptr [esp + 014h]
fstp dword ptr [esp + 8]
mov eax, dword ptr [esp + 8]
fxch st(1)
mov dword ptr [esp + 044h], eax
fsub dword ptr [esp + 018h]
fstp dword ptr [esp + 0Ch]
mov ecx, dword ptr [esp + 0Ch]
fsub dword ptr [esp + 01Ch]
mov dword ptr [esp + 048h], ecx
lea ecx, [esp + 044h]
fstp dword ptr [esp + 010h]
mov edx, dword ptr [esp + 010h]
mov dword ptr [esp + 04Ch], edx
call near ptr _ZN7CVector9NormaliseEv
mov dword ptr [esp + 8], 0
mov eax, dword ptr [esp + 8]
mov dword ptr [esp + 0Ch], 0
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr [esp + 038h], eax
mov dword ptr [esp + 010h], 03F800000h
mov edx, dword ptr [esp + 010h]
lea eax, [esp + 044h]
mov dword ptr [esp + 03Ch], ecx
push eax
lea ecx, [esp + 03Ch]
mov dword ptr [esp + 044h], edx
push ecx
lea edx, [esp + 010h]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 05Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 060h], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 050h]
mov dword ptr [esp + 058h], eax
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 050h]
push ecx
lea edx, [esp + 048h]
push edx
lea eax, [esp + 010h]
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 044h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 048h], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 038h]
mov dword ptr [esp + 040h], eax
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [esp + 044h]
mov edx, dword ptr [esp + 048h]
mov eax, dword ptr [esp + 04Ch]
mov dword ptr ds:[unk_b6f9ac], ecx
mov ecx, dword ptr [esp + 038h]
mov dword ptr ds:[unk_b6f9b0], edx
mov edx, dword ptr [esp + 03Ch]
mov dword ptr ds:[unk_b6f9b4], eax
mov eax, dword ptr [esp + 040h]
mov dword ptr ds:[unk_b6f9bc], ecx
mov ecx, dword ptr [esp + 050h]
mov dword ptr ds:[unk_b6f9c0], edx
mov edx, dword ptr [esp + 054h]
mov dword ptr ds:[unk_b6f9c4], eax
mov eax, dword ptr [esp + 058h]
mov dword ptr ds:[unk_b6f99c], ecx
mov ecx, dword ptr [esp + 014h]
mov dword ptr ds:[unk_b6f9a0], edx
mov dword ptr ds:[unk_b6f9a4], eax
mov dword ptr ds:[unk_b6f9cc], ecx
mov edx, dword ptr [esp + 018h]
mov eax, dword ptr [esp + 01Ch]
mov dword ptr ds:[unk_b6f9d0], edx
mov dword ptr ds:[unk_b6f9d4], eax
mov dword ptr [esi + 030h], ecx
mov edx, dword ptr ds:[unk_b6f9d0]
mov dword ptr [esi + 034h], edx
mov eax, dword ptr ds:[unk_b6f9d4]
mov dword ptr [esi + 038h], eax
mov ecx, dword ptr ds:[unk_b6f9ac]
mov dword ptr [esi + 020h], ecx
mov edx, dword ptr ds:[unk_b6f9b0]
mov dword ptr [esi + 024h], edx
mov eax, dword ptr ds:[unk_b6f9b4]
mov dword ptr [esi + 028h], eax
mov ecx, dword ptr ds:[unk_b6f9bc]
mov dword ptr [esi + 010h], ecx
mov edx, dword ptr ds:[unk_b6f9c0]
mov dword ptr [esi + 014h], edx
mov eax, dword ptr ds:[unk_b6f9c4]
mov dword ptr [esi + 018h], eax
mov ecx, dword ptr ds:[unk_b6f99c]
mov dword ptr [esi], ecx
mov edx, dword ptr ds:[unk_b6f9a0]
mov dword ptr [esi + 4], edx
mov eax, dword ptr ds:[unk_b6f9a4]
push 1
push 0
mov ecx, offset TheCamera
mov dword ptr [esi + 8], eax
call near ptr _ZN7CCamera22CalculateDerivedValuesEbb
push esi
call near ptr _Z14RwMatrixUpdateP11RwMatrixTag
push edi
call near ptr _Z20RwFrameUpdateObjectsP7RwFrame
push edi
call near ptr _RwFrameOrthoNormalize
add esp, 0Ch
loc_45dd5b:
pop edi
pop esi
loc_45dd5d:
mov ecx, dword ptr ds:[Camera]
push 03F000000h
push ecx
call near ptr _Z24RwCameraSetNearClipPlaneP8RwCameraf
mov eax, dword ptr ds:[unk_97fad0]
add esp, 8
test eax, eax
je short loc_45ddca
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
test eax, eax
je short loc_45dda0
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 01Ch]
add eax, 01Ch
add esp, 4
or ecx, 080h
mov dword ptr [eax], ecx
loc_45dda0:
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_45ddca
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 01Ch]
add eax, 01Ch
add esp, 8
or ecx, 080h
mov dword ptr [eax], ecx
loc_45ddca:
add esp, 084h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
