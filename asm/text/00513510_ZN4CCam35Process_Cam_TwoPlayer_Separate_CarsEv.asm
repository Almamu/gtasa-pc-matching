.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Pi:byte
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CWorld7PlayersE:byte
extern _ZN7CVector9NormaliseEv:near
extern fOne:byte
extern fZero:byte
extern unk_858b44:byte
extern unk_858b8c:byte
extern unk_858f34:byte
extern unk_8631cc:byte
extern unk_8cccb4:byte
extern unk_b7cf28:byte
public _ZN4CCam35Process_Cam_TwoPlayer_Separate_CarsEv
public loc_513548
public loc_51354b
public loc_513557
public loc_51355a
public loc_51358b
public loc_51358e
public loc_51361a
public loc_51367e
public loc_513681
public loc_5136d1
public loc_5136d4
public loc_51378d
public loc_513790
public loc_51379c
public loc_51379f
public loc_5139ca
public loc_5139cf
public loc_5139db
public loc_5139de
public loc_513b72
public loc_513b74
public loc_513bb5
public loc_513bd0
.text segment byte public use32 'CODE'
_ZN4CCam35Process_Cam_TwoPlayer_Separate_CarsEv:
sub esp, 094h
push ebx
mov ebx, ecx
mov dword ptr [ebx + 0B4h], 042A00000h
mov eax, dword ptr ds:[_ZN6CWorld7PlayersE]
mov ecx, dword ptr ds:[unk_b7cf28]
push ebp
mov ebp, dword ptr [ecx + 058Ch]
push esi
mov esi, dword ptr [eax + 058Ch]
mov ecx, dword ptr [esi + 014h]
test ecx, ecx
je short loc_513548
add ecx, 030h
jmp short loc_51354b
loc_513548:
lea ecx, [esi + 4]
loc_51354b:
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_513557
add eax, 030h
jmp short loc_51355a
loc_513557:
lea eax, [ebp + 4]
loc_51355a:
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
fsub dword ptr [ecx]
lea ecx, [esp + 06Ch]
fstp dword ptr [esp + 06Ch]
fstp dword ptr [esp + 070h]
fstp dword ptr [esp + 074h]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_51358b
add eax, 030h
jmp short loc_51358e
loc_51358b:
lea eax, [esi + 4]
loc_51358e:
mov edx, dword ptr [eax]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], edx
mov edx, dword ptr [eax + 8]
movsx eax, word ptr [esi + 022h]
mov dword ptr [esp + 020h], ecx
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov dword ptr [esp + 024h], edx
mov edx, dword ptr [ecx + 014h]
fld dword ptr [esp + 024h]
mov eax, dword ptr [ebp + 014h]
test eax, eax
fadd dword ptr [edx + 014h]
lea ecx, [eax + 030h]
fadd dword ptr ds:[fOne]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 06Ch]
fmul dword ptr ds:[unk_858b44]
fst dword ptr [esp + 038h]
fld dword ptr [esp + 070h]
fmul dword ptr ds:[unk_858b44]
fld st(0)
fld dword ptr [esp + 074h]
fmul dword ptr ds:[unk_858b44]
fst dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 038h]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 020h]
fsub st(0), st(2)
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 024h]
fsub st(0), st(1)
fstp dword ptr [esp + 024h]
fstp st(0)
fstp st(0)
jne short loc_51361a
lea ecx, [ebp + 4]
loc_51361a:
test eax, eax
mov edx, dword ptr [ecx]
mov dword ptr [esp + 02Ch], edx
mov edx, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 030h], edx
movsx edx, word ptr [ebp + 022h]
mov dword ptr [esp + 034h], ecx
mov ecx, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
fld dword ptr [esp + 034h]
mov edx, dword ptr [ecx + 014h]
fadd dword ptr [edx + 014h]
fadd dword ptr ds:[fOne]
fstp dword ptr [esp + 034h]
fxch st(1)
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 018h]
fld dword ptr [esp + 038h]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 02Ch]
fxch st(1)
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 030h]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 034h]
je short loc_51367e
add eax, 030h
jmp short loc_513681
loc_51367e:
lea eax, [ebp + 4]
loc_513681:
fld dword ptr [eax]
fsub dword ptr [esp + 01Ch]
fstp dword ptr [esp + 0Ch]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 020h]
fstp dword ptr [esp + 010h]
fld dword ptr [eax + 8]
mov ecx, dword ptr [esp + 010h]
fsub dword ptr [esp + 024h]
mov eax, dword ptr [esp + 0Ch]
mov dword ptr [esp + 07Ch], ecx
lea ecx, [esp + 078h]
fstp dword ptr [esp + 014h]
mov edx, dword ptr [esp + 014h]
mov dword ptr [esp + 078h], eax
mov dword ptr [esp + 080h], edx
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_5136d1
add eax, 030h
jmp short loc_5136d4
loc_5136d1:
lea eax, [esi + 4]
loc_5136d4:
fld dword ptr [eax]
fsub dword ptr [esp + 02Ch]
fstp dword ptr [esp + 0Ch]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 030h]
fstp dword ptr [esp + 010h]
fld dword ptr [eax + 8]
mov ecx, dword ptr [esp + 010h]
fsub dword ptr [esp + 034h]
mov eax, dword ptr [esp + 0Ch]
mov dword ptr [esp + 088h], ecx
lea ecx, [esp + 084h]
fstp dword ptr [esp + 014h]
mov edx, dword ptr [esp + 014h]
mov dword ptr [esp + 084h], eax
mov dword ptr [esp + 08Ch], edx
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 030h]
lea ecx, [esp + 060h]
mov dword ptr [esp + 068h], 0
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 01Ch]
fstp dword ptr [esp + 064h]
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 060h]
mov dword ptr [esp + 068h], 0BDCCCCCDh
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [ebx + 0114h]
fmul dword ptr ds:[_Pi]
mov ecx, dword ptr [ebp + 014h]
test ecx, ecx
fld st(0)
fsin
fstp dword ptr [esp + 044h]
fcos
fadd dword ptr ds:[fOne]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 028h]
je short loc_51378d
add ecx, 030h
jmp short loc_513790
loc_51378d:
lea ecx, [ebp + 4]
loc_513790:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_51379c
add eax, 030h
jmp short loc_51379f
loc_51379c:
lea eax, [esi + 4]
loc_51379f:
fld dword ptr [eax]
push edi
fsub dword ptr [ecx]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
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
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 048h]
fmul dword ptr [esp + 064h]
fst dword ptr [esp + 03Ch]
fld dword ptr [esp + 048h]
fmul dword ptr [esp + 068h]
fld st(0)
fld dword ptr [esp + 048h]
fmul dword ptr [esp + 06Ch]
fst dword ptr [esp + 094h]
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 01Ch]
fstp dword ptr [esp + 010h]
fxch st(1)
fmul dword ptr [esp + 01Ch]
fstp dword ptr [esp + 014h]
fmul dword ptr [esp + 01Ch]
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858f34]
fld dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858f34]
fstp dword ptr [esp + 040h]
fxch st(1)
fmul dword ptr ds:[unk_858f34]
fstp dword ptr [esp + 044h]
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 02Ch]
fst dword ptr [esp + 01Ch]
fld dword ptr [esp + 030h]
fmul st(0), st(1)
fld st(1)
fmul dword ptr [esp + 034h]
fstp dword ptr [esp + 05Ch]
fxch st(1)
fmul dword ptr [esp + 038h]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 020h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 024h]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 028h]
fstp dword ptr [esp + 038h]
fadd st(0), st(1)
fstp dword ptr [esp + 010h]
fstp st(0)
fld dword ptr [esp + 034h]
fadd dword ptr [esp + 05Ch]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 038h]
lea eax, [ebx + 019Ch]
fadd dword ptr [esp + 060h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 010h]
fsub st(0), st(1)
fstp dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 020h]
mov dword ptr [eax], ecx
fstp st(0)
fld dword ptr [esp + 014h]
fsub dword ptr [esp + 040h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 018h]
mov edx, dword ptr [esp + 024h]
fsub dword ptr [esp + 044h]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 028h]
fxch st(1)
mov ecx, dword ptr [esp + 028h]
fstp dword ptr [esp + 010h]
mov dword ptr [eax + 8], ecx
fld dword ptr [esp + 094h]
fld dword ptr [esp + 01Ch]
fld dword ptr [esp + 088h]
fmul st(0), st(1)
fld dword ptr [esp + 08Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 090h]
fmul st(0), st(2)
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 07Ch]
fmul dword ptr [esp + 02Ch]
fld dword ptr [esp + 080h]
fmul dword ptr [esp + 02Ch]
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 084h]
fmul dword ptr [esp + 02Ch]
fstp dword ptr [esp + 044h]
fadd st(0), st(1)
fstp st(2)
fstp st(0)
fld dword ptr [esp + 040h]
fadd dword ptr [esp + 05Ch]
fld dword ptr [esp + 044h]
fadd dword ptr [esp + 060h]
fstp dword ptr [esp + 060h]
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 048h]
fstp dword ptr [esp + 01Ch]
fxch st(1)
fmul dword ptr [esp + 01Ch]
fstp dword ptr [esp + 03Ch]
fmul dword ptr [esp + 01Ch]
fld dword ptr [esp + 060h]
fmul dword ptr [esp + 01Ch]
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 03Ch]
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
fadd st(0), st(2)
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 044h]
fadd st(0), st(1)
mov eax, dword ptr [esp + 010h]
fstp dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 014h]
lea edi, [ebx + 0190h]
fstp st(0)
mov edx, edi
fstp st(0)
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 018h]
mov dword ptr [edx + 4], ecx
mov ecx, edi
mov dword ptr [edx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [ebx + 0110h]
test eax, eax
je short loc_5139cf
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_5139ca
add eax, 030h
jmp short loc_5139de
loc_5139ca:
lea eax, [esi + 4]
jmp short loc_5139de
loc_5139cf:
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_5139db
add eax, 030h
jmp short loc_5139de
loc_5139db:
lea eax, [ebp + 4]
loc_5139de:
mov edx, dword ptr [eax]
lea ecx, [ebx + 0148h]
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
lea esi, [ebx + 01B4h]
mov dword ptr [esp + 010h], 0
mov edx, dword ptr [esp + 010h]
mov ecx, esi
mov dword ptr [ecx], edx
mov dword ptr [esp + 014h], 0
mov eax, dword ptr [esp + 014h]
mov dword ptr [esp + 018h], 03F800000h
mov edx, dword ptr [esp + 018h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
call near ptr _ZN7CVector9NormaliseEv
push edi
lea eax, [esp + 09Ch]
push esi
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 098h]
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 098h]
push ecx
lea edx, [esp + 040h]
push edi
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov ecx, esi
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [ecx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [ebx + 0110h]
mov ecx, eax
imul ecx, ecx, 0190h
mov edx, dword ptr [ecx + _ZN6CWorld7PlayersE]
mov ecx, dword ptr [edx + 058Ch]
dec eax
and eax, 1
imul eax, eax, 0190h
mov eax, dword ptr [eax + _ZN6CWorld7PlayersE]
mov esi, dword ptr [eax + 058Ch]
add ecx, 044h
mov edx, dword ptr [ecx]
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 018h], ecx
mov ecx, dword ptr [edi + 8]
mov dword ptr [esp + 010h], edx
mov edx, dword ptr [edi]
mov dword ptr [esp + 014h], eax
mov eax, dword ptr [edi + 4]
mov dword ptr [esp + 054h], ecx
lea ecx, [esp + 04Ch]
mov dword ptr [esp + 04Ch], edx
mov dword ptr [esp + 050h], eax
mov dword ptr [esp + 054h], 0
call near ptr _ZN7CVector9NormaliseEv
pop edi
fld dword ptr [esp + 0Ch]
fmul dword ptr [esp + 048h]
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 050h]
faddp st(1), st(0)
fld dword ptr [esp + 04Ch]
fmul dword ptr [esp + 010h]
faddp st(1), st(0)
fcom dword ptr ds:[unk_8631cc]
fnstsw ax
test ah, 5
jp short loc_513b72
fld dword ptr [esp + 048h]
add esi, 044h
mov edx, dword ptr [esi]
fchs
mov eax, dword ptr [esi + 4]
fld dword ptr [esp + 04Ch]
mov ecx, dword ptr [esi + 8]
fchs
fld dword ptr [esp + 050h]
mov dword ptr [esp + 014h], ecx
fchs
mov dword ptr [esp + 010h], eax
fld dword ptr [esp + 014h]
mov dword ptr [esp + 0Ch], edx
fmul st(0), st(1)
fld dword ptr [esp + 010h]
fmul st(0), st(3)
faddp st(1), st(0)
fxch st(3)
fmul dword ptr [esp + 0Ch]
faddp st(3), st(0)
fxch st(2)
fxch st(1)
fxch st(3)
fcompp
fnstsw ax
fstp st(0)
test ah, 5
fstp st(0)
jp short loc_513b74
mov edx, dword ptr [ebx + 0110h]
dec edx
and edx, 1
mov dword ptr [ebx + 0110h], edx
jmp short loc_513b74
loc_513b72:
fstp st(0)
loc_513b74:
mov eax, dword ptr [ebx + 0110h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
test eax, eax
fmul dword ptr ds:[unk_8cccb4]
je short loc_513bb5
fadd dword ptr [ebx + 0114h]
fcom dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jnp short loc_513bd0
fstp st(0)
pop esi
fld dword ptr ds:[fOne]
pop ebp
fstp dword ptr [ebx + 0114h]
pop ebx
add esp, 094h
ret
loc_513bb5:
fsubr dword ptr [ebx + 0114h]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_513bd0
fstp st(0)
fld dword ptr ds:[fZero]
loc_513bd0:
pop esi
fstp dword ptr [ebx + 0114h]
pop ebp
pop ebx
add esp, 094h
ret
.text ends
end
