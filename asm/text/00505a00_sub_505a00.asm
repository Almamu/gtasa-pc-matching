.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CPlaceable8GetRightEv:near
extern CPlaceable__getTopVector:near
extern CVector__Magnitude:near
extern CVector__Scale:near
extern CVector__Sub:near
extern TheCamera:byte
extern _Z13FindPlayerPedi:near
extern _ZN14CAEAudioEntity20m_pAudioEventVolumesE:byte
extern _ZN15CAEAudioUtility18GetPiecewiseLinearEfsPA2_f:near
extern _ZN15CAEAudioUtility18ResolveProbabilityEf:near
extern _ZN5CGame8currAreaE:byte
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CAESound18StopSoundAndForgetEv:near
extern __CIpow:near
extern fMinusOne:byte
extern fOne:byte
extern fZero:byte
extern g_blendDistInv_:byte
extern g_blendDist_:byte
extern sub_4da030:near
extern sub_4dc670:near
extern unk_858b44:byte
extern unk_858b4c:byte
extern unk_858b90:byte
extern unk_858c24:byte
extern unk_858c54:byte
extern unk_858ca4:byte
extern unk_858f44:byte
extern unk_858f9c:byte
extern unk_859918:byte
extern unk_859b60:byte
extern unk_859ea8:byte
extern unk_85f0a0:byte
extern unk_862e2c:byte
extern unk_862e30:byte
extern unk_862e38:byte
extern unk_862e40:byte
extern unk_8cc2a4:byte
extern unk_8cc2a8:byte
extern unk_8cc2ac:byte
extern unk_8cc2b0:byte
extern unk_8cc2b4:byte
extern unk_8cc2b8:byte
extern unk_8cc2bc:byte
extern unk_8cc2c0:byte
extern unk_8cc2c4:byte
extern unk_8cc2cc:byte
extern unk_8cc2d0:byte
extern unk_8cc2e8:byte
extern unk_b6baf8:byte
extern unk_b6bafc:byte
extern unk_b6bc68:byte
extern unk_b6bc6c:byte
extern unk_b6bc70:byte
extern unk_b6bc74:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_c812c4:byte
extern unk_c812ec:byte
public sub_505a00
public loc_505a9b
public loc_505b03
public loc_505b24
public loc_505b68
public loc_505b97
public loc_505bbb
public loc_505bd0
public loc_505c1f
public loc_505c24
public loc_505c54
public loc_505c57
public loc_505c5e
public loc_505d64
public loc_505d69
public loc_505db3
public loc_505dd5
public loc_505f22
public loc_505f28
public loc_505f2c
public loc_505f6d
public loc_505f8f
public loc_505fd0
public loc_505fd6
public loc_505ff1
public loc_505ff7
public loc_506039
public loc_506045
public loc_506052
public loc_506058
public loc_50605c
public loc_50607a
public loc_506080
public loc_5060a5
public loc_5060c0
public loc_5060c3
public loc_5060d8
public loc_5061b3
public loc_5061b8
public loc_506202
public loc_506224
public loc_506371
public loc_506377
public loc_50637b
public loc_5063bc
public loc_5063de
public loc_50641f
public loc_506425
public loc_506440
public loc_506446
public loc_506488
public loc_506494
public loc_5064a1
public loc_5064a7
public loc_5064ab
public loc_5064c9
public loc_5064cf
public loc_5064f4
public loc_50650f
public loc_506512
public loc_506527
public loc_506539
public loc_50655b
public loc_50657f
public loc_50658b
public loc_5065ab
public loc_5065b7
public loc_5065c4
public loc_50661b
public loc_506623
public loc_506629
public loc_50665c
public loc_5066d4
public loc_5066f6
public loc_5066fb
public loc_5066fd
public loc_506729
public loc_506744
public loc_506763
public loc_50679b
public loc_5067b0
public loc_5067db
public loc_5067ea
public loc_5067f3
public loc_5067f5
.text segment byte public use32 'CODE'
sub_505a00:
sub esp, 094h
push edi
mov di, word ptr [esp + 0A0h]
test di, di
mov dword ptr [esp + 4], 0
mov dword ptr [esp + 0Ch], 03F800000h
mov dword ptr [esp + 03Ch], 0BF67EF9Eh
mov dword ptr [esp + 040h], 03ED89375h
mov dword ptr [esp + 044h], 0
mov dword ptr [esp + 054h], 0
mov dword ptr [esp + 058h], 0
mov dword ptr [esp + 05Ch], 0
mov dword ptr [esp + 030h], 0
mov dword ptr [esp + 034h], 0
mov dword ptr [esp + 038h], 0
jle near ptr loc_5067f5
push ebx
mov ebx, dword ptr [esp + 0A0h]
mov eax, dword ptr [ebx + 0Ch]
cmp eax, 1
push esi
jne near ptr loc_505bd0
mov ecx, dword ptr ds:[unk_c812c4]
fild dword ptr ds:[unk_c812c4]
test ecx, ecx
jge short loc_505a9b
fadd dword ptr ds:[unk_858c54]
loc_505a9b:
fmul dword ptr ds:[unk_862e40]
mov eax, dword ptr ds:[_ZN14CAEAudioEntity20m_pAudioEventVolumesE]
movsx edx, byte ptr [eax + 08Dh]
mov dword ptr [esp + 0Ch], edx
fadd qword ptr ds:[unk_862e38]
mov eax, 0CCCCCCCDh
mul ecx
shr edx, 4
fldlg2
imul edx, edx, 01F4h
fxch st(1)
fyl2x
movsx edi, di
mov esi, 0258h
sub esi, edx
cmp edi, esi
mov dword ptr [esp + 010h], edi
fmul dword ptr ds:[g_blendDist_]
fiadd dword ptr [esp + 0Ch]
fstp dword ptr [esp + 0Ch]
ja short loc_505b24
test esi, esi
fild dword ptr [esp + 010h]
mov dword ptr [esp + 028h], esi
fild dword ptr [esp + 028h]
jge short loc_505b03
fadd dword ptr ds:[unk_858c54]
loc_505b03:
fdivp st(1), st(0)
pop esi
fldlg2
fxch st(1)
fyl2x
fmul dword ptr ds:[g_blendDist_]
fadd dword ptr [esp + 8]
fstp dword ptr [ebx + 014h]
pop ebx
pop edi
add esp, 094h
ret 8
loc_505b24:
lea eax, [esi + 0C8h]
cmp edi, eax
ja short loc_505b97
fld dword ptr [esp + 0Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_505b97
fld qword ptr ds:[unk_859ea8]
fld dword ptr [esp + 0Ch]
fmul dword ptr ds:[g_blendDistInv_]
call near ptr __CIpow
sub edi, esi
test edi, edi
mov dword ptr [esp + 028h], edi
fild dword ptr [esp + 028h]
jge short loc_505b68
fadd dword ptr ds:[unk_858c54]
loc_505b68:
fld dword ptr ds:[fOne]
pop esi
fsub st(0), st(2)
fmulp st(1), st(0)
fmul dword ptr ds:[unk_858b4c]
fadd st(0), st(1)
fldlg2
fxch st(1)
fyl2x
fstp st(1)
fmul dword ptr ds:[g_blendDist_]
fstp dword ptr [ebx + 014h]
pop ebx
pop edi
add esp, 094h
ret 8
loc_505b97:
fld dword ptr [esp + 0Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_505bbb
fld dword ptr [esp + 0Ch]
pop esi
fstp dword ptr [ebx + 014h]
pop ebx
pop edi
add esp, 094h
ret 8
loc_505bbb:
fld dword ptr ds:[fZero]
pop esi
fstp dword ptr [ebx + 014h]
pop ebx
pop edi
add esp, 094h
ret 8
loc_505bd0:
cmp eax, 4
je near ptr loc_506527
cmp eax, 5
je near ptr loc_506527
cmp eax, 3
jne near ptr loc_5067f3
mov eax, dword ptr ds:[_ZN5CGame8currAreaE]
test eax, eax
jne near ptr loc_5067b0
mov ecx, dword ptr ds:[_ZN14CAEAudioEntity20m_pAudioEventVolumesE]
movsx edx, byte ptr [ecx + 090h]
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
mov dword ptr [esp + 010h], edx
fild dword ptr [esp + 010h]
fstp dword ptr [esp + 024h]
je short loc_505c1f
add eax, 030h
jmp short loc_505c24
loc_505c1f:
mov eax, offset unk_b6f02c
loc_505c24:
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
push -1
mov dword ptr [esp + 030h], ecx
mov dword ptr [esp + 034h], edx
mov dword ptr [esp + 038h], eax
call near ptr _Z13FindPlayerPedi
mov esi, eax
add esp, 4
test esi, esi
je short loc_505c5e
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_505c54
add eax, 030h
jmp short loc_505c57
loc_505c54:
lea eax, [esi + 4]
loc_505c57:
mov ecx, dword ptr [eax + 8]
mov dword ptr [esp + 034h], ecx
loc_505c5e:
lea edx, [esp + 050h]
push edx
mov ecx, offset TheCamera
call near ptr _ZNK10CPlaceable8GetRightEv
lea ecx, [esp + 050h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 050h]
fmul dword ptr ds:[unk_858b90]
lea eax, [esp + 044h]
push eax
lea ecx, [ebx + 024h]
fstp dword ptr [esp + 01Ch]
push ecx
fld dword ptr [esp + 05Ch]
mov dword ptr [esp + 018h], 0
fmul dword ptr ds:[unk_858b90]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 060h]
fmul dword ptr ds:[unk_858b90]
fstp dword ptr [esp + 028h]
call near ptr sub_4dc670
add esp, 8
test al, al
je near ptr loc_5060d8
fld dword ptr [esp + 018h]
push 0
fadd dword ptr [esp + 030h]
push 0
push 0
push 1
fstp dword ptr [esp + 054h]
push 1
fld dword ptr [esp + 044h]
push 0
fadd dword ptr [esp + 034h]
push 1
push 1
lea edx, [esp + 030h]
fstp dword ptr [esp + 068h]
fld dword ptr [esp + 040h]
push edx
fadd dword ptr [esp + 058h]
lea eax, [esp + 098h]
push eax
lea ecx, [esp + 06Ch]
fstp dword ptr [esp + 074h]
fld dword ptr [esp + 078h]
push ecx
fadd dword ptr [esp + 058h]
lea edx, [esp + 044h]
push edx
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 060h]
fadd dword ptr [esp + 084h]
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 088h]
fadd dword ptr [esp + 064h]
fstp dword ptr [esp + 050h]
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
mov edi, dword ptr [esp + 040h]
add esp, 030h
test edi, edi
je near ptr loc_505f28
cmp edi, dword ptr ds:[unk_b6bc74]
je near ptr loc_505f28
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_505d64
add eax, 030h
jmp short loc_505d69
loc_505d64:
mov eax, offset unk_b6f02c
loc_505d69:
fld dword ptr [eax + 8]
fsub dword ptr [esp + 034h]
fabs
fcomp dword ptr ds:[unk_858b44]
fnstsw ax
test ah, 5
jp near ptr loc_505f28
test esi, esi
je short loc_505db3
mov eax, dword ptr [esi + 046Ch]
test ah, 1
je short loc_505db3
mov esi, dword ptr [esi + 058Ch]
test esi, esi
je short loc_505db3
add esi, 044h
mov eax, dword ptr [esi]
mov ecx, dword ptr [esi + 4]
mov edx, dword ptr [esi + 8]
mov dword ptr [esp + 05Ch], eax
mov dword ptr [esp + 060h], ecx
mov dword ptr [esp + 064h], edx
loc_505db3:
mov ecx, edi
call near ptr sub_4da030
test al, al
je short loc_505dd5
add edi, 044h
mov eax, dword ptr [edi]
mov ecx, dword ptr [edi + 4]
mov edx, dword ptr [edi + 8]
mov dword ptr [esp + 038h], eax
mov dword ptr [esp + 03Ch], ecx
mov dword ptr [esp + 040h], edx
loc_505dd5:
lea eax, [esp + 018h]
push eax
mov ecx, offset TheCamera
call near ptr CPlaceable__getTopVector
lea ecx, [esp + 018h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 020h]
fmul dword ptr [esp + 064h]
lea ecx, [esp + 018h]
fld dword ptr [esp + 01Ch]
push ecx
fmul dword ptr [esp + 064h]
push ecx
lea edx, [esp + 070h]
faddp st(1), st(0)
fld dword ptr [esp + 020h]
fmul dword ptr [esp + 064h]
faddp st(1), st(0)
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 048h]
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 044h]
faddp st(1), st(0)
fld dword ptr [esp + 020h]
fmul dword ptr [esp + 040h]
faddp st(1), st(0)
fstp dword ptr [esp]
push edx
call near ptr CVector__Scale
mov ecx, dword ptr [esp + 034h]
add esp, 0Ch
push eax
lea eax, [esp + 01Ch]
push eax
push ecx
lea edx, [esp + 050h]
push edx
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea eax, [esp + 064h]
push eax
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 044h], ecx
add esp, 0Ch
lea ecx, [esp + 038h]
mov dword ptr [esp + 03Ch], edx
mov dword ptr [esp + 040h], eax
call near ptr CVector__Magnitude
fcom dword ptr ds:[unk_858f9c]
fnstsw ax
test ah, 041h
jne near ptr loc_505f22
fsub dword ptr ds:[unk_858f9c]
lea ecx, [esp + 044h]
fmul dword ptr ds:[unk_862e30]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 02Ch]
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 054h]
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 020h]
fxch st(1)
fsub dword ptr [esp + 074h]
fstp dword ptr [esp + 044h]
fsub dword ptr [esp + 078h]
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 07Ch]
fstp dword ptr [esp + 04Ch]
call near ptr CVector__Magnitude
fmul dword ptr ds:[unk_85f0a0]
mov edi, dword ptr [esp + 010h]
fsubr dword ptr ds:[fOne]
fmul dword ptr [esp + 014h]
fldlg2
fxch st(1)
fyl2x
fmul dword ptr ds:[g_blendDist_]
fadd dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 014h]
fmul dword ptr ds:[unk_862e2c]
fadd dword ptr ds:[unk_862e2c]
jmp short loc_505f2c
loc_505f22:
mov edi, dword ptr [esp + 010h]
fstp st(0)
loc_505f28:
fld dword ptr [esp + 014h]
loc_505f2c:
fld dword ptr [esp + 024h]
mov ecx, dword ptr [ebx + 014h]
fadd dword ptr [esp + 0Ch]
mov dword ptr [esp + 014h], ecx
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fcomp dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fnstsw ax
test ah, 5
jp short loc_505f8f
fadd dword ptr [esp + 0Ch]
fadd dword ptr ds:[unk_858c24]
fcom dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jnp short loc_505f6d
fstp st(0)
fld dword ptr [esp + 010h]
loc_505f6d:
mov edx, dword ptr [esp + 0Ch]
fstp dword ptr [ebx + 014h]
pop esi
fstp dword ptr [ebx + 01Ch]
pop ebx
mov dword ptr ds:[unk_b6bc74], edi
mov dword ptr ds:[unk_b6bc70], edx
pop edi
add esp, 094h
ret 8
loc_505f8f:
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne near ptr loc_5060c3
fld dword ptr ds:[unk_b6bc70]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_5060a5
fld dword ptr ds:[unk_859918]
fcomp dword ptr ds:[unk_b6bc70]
fnstsw ax
test ah, 5
jp short loc_505fd0
fld dword ptr ds:[unk_859918]
jmp short loc_505fd6
loc_505fd0:
fld dword ptr ds:[unk_b6bc70]
loc_505fd6:
fld dword ptr ds:[unk_859918]
fcomp dword ptr ds:[unk_b6bc70]
fnstsw ax
test ah, 5
jp short loc_505ff1
fld dword ptr ds:[unk_859918]
jmp short loc_505ff7
loc_505ff1:
fld dword ptr ds:[unk_b6bc70]
loc_505ff7:
fld dword ptr [esp + 014h]
fsub dword ptr ds:[unk_858c24]
fst dword ptr [esp + 0Ch]
fsub st(0), st(2)
fld dword ptr [esp + 024h]
fsub st(0), st(2)
fcompp
fstp st(0)
fstp st(0)
fld dword ptr ds:[unk_859918]
fnstsw ax
fcomp dword ptr ds:[unk_b6bc70]
test ah, 5
fnstsw ax
jp short loc_506045
test ah, 5
jp short loc_506039
fld dword ptr ds:[unk_859918]
fsubr dword ptr [esp + 0Ch]
jmp short loc_50605c
loc_506039:
fld dword ptr ds:[unk_b6bc70]
fsubr dword ptr [esp + 0Ch]
jmp short loc_50605c
loc_506045:
test ah, 5
jp short loc_506052
fld dword ptr ds:[unk_859918]
jmp short loc_506058
loc_506052:
fld dword ptr ds:[unk_b6bc70]
loc_506058:
fsubr dword ptr [esp + 024h]
loc_50605c:
fstp dword ptr [ebx + 014h]
fld dword ptr ds:[unk_859918]
fcomp dword ptr ds:[unk_b6bc70]
fnstsw ax
test ah, 5
jp short loc_50607a
fld dword ptr ds:[unk_859918]
jmp short loc_506080
loc_50607a:
fld dword ptr ds:[unk_b6bc70]
loc_506080:
fld dword ptr ds:[unk_b6bc70]
pop esi
fsub st(0), st(1)
mov dword ptr ds:[unk_b6bc74], edi
fstp dword ptr ds:[unk_b6bc70]
fstp st(0)
fstp dword ptr [ebx + 01Ch]
pop ebx
pop edi
add esp, 094h
ret 8
loc_5060a5:
fld dword ptr [esp + 014h]
fsub dword ptr ds:[unk_858c24]
fcom dword ptr [esp + 024h]
fnstsw ax
test ah, 041h
je short loc_5060c0
fstp st(0)
fld dword ptr [esp + 024h]
loc_5060c0:
fstp dword ptr [ebx + 014h]
loc_5060c3:
pop esi
fstp dword ptr [ebx + 01Ch]
pop ebx
mov dword ptr ds:[unk_b6bc74], edi
pop edi
add esp, 094h
ret 8
loc_5060d8:
fld dword ptr [esp + 050h]
push 0
fmul dword ptr ds:[fMinusOne]
push 0
fld dword ptr [esp + 05Ch]
push 0
fmul dword ptr ds:[fMinusOne]
push 1
fld dword ptr [esp + 068h]
push 1
fmul dword ptr ds:[fMinusOne]
push 0
push 1
push 1
fstp dword ptr [esp + 090h]
fld dword ptr [esp + 038h]
lea eax, [esp + 030h]
fmul dword ptr ds:[fMinusOne]
push eax
fld dword ptr [esp + 040h]
lea ecx, [esp + 098h]
fmul dword ptr ds:[fMinusOne]
push ecx
fld dword ptr [esp + 048h]
lea edx, [esp + 06Ch]
fmul dword ptr ds:[fMinusOne]
push edx
lea eax, [esp + 044h]
push eax
fstp dword ptr [esp + 050h]
fxch st(1)
fadd dword ptr [esp + 05Ch]
fstp dword ptr [esp + 074h]
fadd dword ptr [esp + 060h]
fstp dword ptr [esp + 078h]
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 064h]
fstp dword ptr [esp + 07Ch]
fxch st(1)
fadd dword ptr [esp + 05Ch]
fstp dword ptr [esp + 048h]
fadd dword ptr [esp + 060h]
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 0A0h]
fadd dword ptr [esp + 064h]
fstp dword ptr [esp + 050h]
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
mov edi, dword ptr [esp + 040h]
add esp, 030h
test edi, edi
je near ptr loc_506377
cmp edi, dword ptr ds:[unk_b6bc6c]
je near ptr loc_506377
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_5061b3
add eax, 030h
jmp short loc_5061b8
loc_5061b3:
mov eax, offset unk_b6f02c
loc_5061b8:
fld dword ptr [eax + 8]
fsub dword ptr [esp + 034h]
fabs
fcomp dword ptr ds:[unk_858b44]
fnstsw ax
test ah, 5
jp near ptr loc_506377
test esi, esi
je short loc_506202
mov eax, dword ptr [esi + 046Ch]
test ah, 1
je short loc_506202
mov esi, dword ptr [esi + 058Ch]
test esi, esi
je short loc_506202
add esi, 044h
mov ecx, dword ptr [esi]
mov edx, dword ptr [esi + 4]
mov eax, dword ptr [esi + 8]
mov dword ptr [esp + 05Ch], ecx
mov dword ptr [esp + 060h], edx
mov dword ptr [esp + 064h], eax
loc_506202:
mov ecx, edi
call near ptr sub_4da030
test al, al
je short loc_506224
add edi, 044h
mov ecx, dword ptr [edi]
mov edx, dword ptr [edi + 4]
mov eax, dword ptr [edi + 8]
mov dword ptr [esp + 038h], ecx
mov dword ptr [esp + 03Ch], edx
mov dword ptr [esp + 040h], eax
loc_506224:
lea ecx, [esp + 018h]
push ecx
mov ecx, offset TheCamera
call near ptr CPlaceable__getTopVector
lea ecx, [esp + 018h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 020h]
fmul dword ptr [esp + 064h]
lea edx, [esp + 018h]
fld dword ptr [esp + 01Ch]
push edx
fmul dword ptr [esp + 064h]
push ecx
lea eax, [esp + 070h]
faddp st(1), st(0)
fld dword ptr [esp + 020h]
fmul dword ptr [esp + 064h]
faddp st(1), st(0)
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 048h]
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 044h]
faddp st(1), st(0)
fld dword ptr [esp + 020h]
fmul dword ptr [esp + 040h]
faddp st(1), st(0)
fstp dword ptr [esp]
push eax
call near ptr CVector__Scale
mov edx, dword ptr [esp + 034h]
add esp, 0Ch
push eax
lea ecx, [esp + 01Ch]
push ecx
push edx
lea eax, [esp + 050h]
push eax
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea ecx, [esp + 064h]
push ecx
call near ptr CVector__Sub
mov edx, dword ptr [eax]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 044h], edx
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 048h], ecx
add esp, 0Ch
lea ecx, [esp + 038h]
mov dword ptr [esp + 040h], edx
call near ptr CVector__Magnitude
fcom dword ptr ds:[unk_858f9c]
fnstsw ax
test ah, 041h
jne near ptr loc_506371
fsub dword ptr ds:[unk_858f9c]
lea ecx, [esp + 044h]
fmul dword ptr ds:[unk_862e30]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 02Ch]
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 054h]
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 070h]
fxch st(1)
fsub dword ptr [esp + 074h]
fstp dword ptr [esp + 044h]
fsub dword ptr [esp + 078h]
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 070h]
fsub dword ptr [esp + 07Ch]
fstp dword ptr [esp + 04Ch]
call near ptr CVector__Magnitude
fmul dword ptr ds:[unk_85f0a0]
mov edi, dword ptr [esp + 010h]
fsubr dword ptr ds:[fOne]
fmul dword ptr [esp + 014h]
fldlg2
fxch st(1)
fyl2x
fmul dword ptr ds:[g_blendDist_]
fadd dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 014h]
fmul dword ptr ds:[unk_862e2c]
fadd dword ptr ds:[unk_862e2c]
jmp short loc_50637b
loc_506371:
mov edi, dword ptr [esp + 010h]
fstp st(0)
loc_506377:
fld dword ptr [esp + 014h]
loc_50637b:
fld dword ptr [esp + 024h]
mov eax, dword ptr [ebx + 014h]
fadd dword ptr [esp + 0Ch]
mov dword ptr [esp + 014h], eax
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fcomp dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fnstsw ax
test ah, 5
jp short loc_5063de
fadd dword ptr [esp + 0Ch]
fadd dword ptr ds:[unk_858c24]
fcom dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jnp short loc_5063bc
fstp st(0)
fld dword ptr [esp + 010h]
loc_5063bc:
mov ecx, dword ptr [esp + 0Ch]
fstp dword ptr [ebx + 014h]
pop esi
fstp dword ptr [ebx + 01Ch]
pop ebx
mov dword ptr ds:[unk_b6bc6c], edi
mov dword ptr ds:[unk_b6bc68], ecx
pop edi
add esp, 094h
ret 8
loc_5063de:
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne near ptr loc_506512
fld dword ptr ds:[unk_b6bc68]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_5064f4
fld dword ptr ds:[unk_859918]
fcomp dword ptr ds:[unk_b6bc68]
fnstsw ax
test ah, 5
jp short loc_50641f
fld dword ptr ds:[unk_859918]
jmp short loc_506425
loc_50641f:
fld dword ptr ds:[unk_b6bc68]
loc_506425:
fld dword ptr ds:[unk_859918]
fcomp dword ptr ds:[unk_b6bc68]
fnstsw ax
test ah, 5
jp short loc_506440
fld dword ptr ds:[unk_859918]
jmp short loc_506446
loc_506440:
fld dword ptr ds:[unk_b6bc68]
loc_506446:
fld dword ptr [esp + 014h]
fsub dword ptr ds:[unk_858c24]
fst dword ptr [esp + 0Ch]
fsub st(0), st(2)
fld dword ptr [esp + 024h]
fsub st(0), st(2)
fcompp
fstp st(0)
fstp st(0)
fld dword ptr ds:[unk_859918]
fnstsw ax
fcomp dword ptr ds:[unk_b6bc68]
test ah, 5
fnstsw ax
jp short loc_506494
test ah, 5
jp short loc_506488
fld dword ptr ds:[unk_859918]
fsubr dword ptr [esp + 0Ch]
jmp short loc_5064ab
loc_506488:
fld dword ptr ds:[unk_b6bc68]
fsubr dword ptr [esp + 0Ch]
jmp short loc_5064ab
loc_506494:
test ah, 5
jp short loc_5064a1
fld dword ptr ds:[unk_859918]
jmp short loc_5064a7
loc_5064a1:
fld dword ptr ds:[unk_b6bc68]
loc_5064a7:
fsubr dword ptr [esp + 024h]
loc_5064ab:
fstp dword ptr [ebx + 014h]
fld dword ptr ds:[unk_859918]
fcomp dword ptr ds:[unk_b6bc68]
fnstsw ax
test ah, 5
jp short loc_5064c9
fld dword ptr ds:[unk_859918]
jmp short loc_5064cf
loc_5064c9:
fld dword ptr ds:[unk_b6bc68]
loc_5064cf:
fld dword ptr ds:[unk_b6bc68]
pop esi
fsub st(0), st(1)
mov dword ptr ds:[unk_b6bc6c], edi
fstp dword ptr ds:[unk_b6bc68]
fstp st(0)
fstp dword ptr [ebx + 01Ch]
pop ebx
pop edi
add esp, 094h
ret 8
loc_5064f4:
fld dword ptr [esp + 014h]
fsub dword ptr ds:[unk_858c24]
fcom dword ptr [esp + 024h]
fnstsw ax
test ah, 041h
je short loc_50650f
fstp st(0)
fld dword ptr [esp + 024h]
loc_50650f:
fstp dword ptr [ebx + 014h]
loc_506512:
pop esi
fstp dword ptr [ebx + 01Ch]
pop ebx
mov dword ptr ds:[unk_b6bc6c], edi
pop edi
add esp, 094h
ret 8
loc_506527:
mov ecx, dword ptr ds:[unk_b6f03c]
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_506539
mov eax, offset unk_b6f02c
loc_506539:
fld dword ptr [eax + 8]
fmul dword ptr ds:[unk_858f44]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
je short loc_50657f
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_50655b
mov eax, offset unk_b6f02c
loc_50655b:
fld dword ptr [eax + 8]
fmul dword ptr ds:[unk_858f44]
fld dword ptr ds:[fZero]
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_50657f
mov dword ptr [esp + 0Ch], 0
jmp short loc_5065c4
loc_50657f:
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_50658b
mov eax, offset unk_b6f02c
loc_50658b:
fld dword ptr [eax + 8]
fmul dword ptr ds:[unk_858f44]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_5065ab
mov dword ptr [esp + 0Ch], 03F800000h
jmp short loc_5065c4
loc_5065ab:
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_5065b7
mov eax, offset unk_b6f02c
loc_5065b7:
fld dword ptr [eax + 8]
fmul dword ptr ds:[unk_858f44]
fstp dword ptr [esp + 0Ch]
loc_5065c4:
mov esi, dword ptr [esp + 0Ch]
push offset unk_8cc2d0
push 3
push esi
call near ptr _ZN15CAEAudioUtility18GetPiecewiseLinearEfsPA2_f
fstp dword ptr [esp + 018h]
push offset unk_8cc2e8
push 3
push esi
call near ptr _ZN15CAEAudioUtility18GetPiecewiseLinearEfsPA2_f
fld dword ptr ds:[fOne]
fcomp dword ptr ds:[unk_c812ec]
add esp, 018h
fnstsw ax
test ah, 5
jnp short loc_50661b
fld dword ptr ds:[unk_c812ec]
fld dword ptr ds:[fZero]
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_506623
fld dword ptr ds:[fZero]
jmp short loc_506629
loc_50661b:
fld dword ptr ds:[fOne]
jmp short loc_506629
loc_506623:
fld dword ptr ds:[unk_c812ec]
loc_506629:
mov edx, dword ptr ds:[unk_8cc2cc]
fxch st(1)
fsub dword ptr [esp + 0Ch]
push edx
fmul st(0), st(1)
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
fstp st(0)
call near ptr _ZN15CAEAudioUtility18ResolveProbabilityEf
add esp, 4
test al, al
je short loc_50665c
mov al, byte ptr ds:[unk_8cc2c0]
test al, al
sete byte ptr ds:[unk_8cc2c0]
loc_50665c:
movzx eax, byte ptr ds:[unk_8cc2c0]
mov dword ptr [esp + 028h], eax
mov eax, dword ptr ds:[_ZN5CGame8currAreaE]
test eax, eax
fild dword ptr [esp + 028h]
fld dword ptr ds:[unk_8cc2b0]
fmul st(0), st(1)
fmul dword ptr [esp + 0Ch]
fstp dword ptr ds:[unk_b6bafc]
fmul dword ptr ds:[unk_8cc2b4]
fmul dword ptr [esp + 0Ch]
fstp dword ptr ds:[unk_b6baf8]
jne near ptr loc_5067b0
fld dword ptr ds:[unk_8cc2a4]
fadd dword ptr ds:[unk_b6bafc]
fstp dword ptr [esp + 0Ch]
fld dword ptr [ebx + 014h]
fcom dword ptr [esp + 0Ch]
fnstsw ax
test ah, 5
jp short loc_5066d4
fadd dword ptr ds:[unk_8cc2a8]
fcom dword ptr [esp + 0Ch]
fnstsw ax
test ah, 5
jnp short loc_5066f6
fstp st(0)
fld dword ptr [esp + 0Ch]
fstp dword ptr [ebx + 014h]
jmp short loc_5066fd
loc_5066d4:
fcom dword ptr [esp + 0Ch]
fnstsw ax
test ah, 041h
jne short loc_5066fb
fsub dword ptr ds:[unk_8cc2ac]
fcom dword ptr [esp + 0Ch]
fnstsw ax
test ah, 041h
je short loc_5066f6
fstp st(0)
fld dword ptr [esp + 0Ch]
loc_5066f6:
fstp dword ptr [ebx + 014h]
jmp short loc_5066fd
loc_5066fb:
fstp st(0)
loc_5066fd:
fld dword ptr ds:[unk_8cc2c4]
fcomp dword ptr ds:[unk_b6baf8]
fnstsw ax
test ah, 5
jp short loc_506763
fld dword ptr ds:[unk_8cc2b8]
fadd dword ptr ds:[unk_8cc2c4]
fcom dword ptr ds:[unk_b6baf8]
fnstsw ax
test ah, 5
jp short loc_506744
loc_506729:
fstp dword ptr ds:[unk_8cc2c4]
mov edx, dword ptr ds:[unk_8cc2c4]
pop esi
mov dword ptr [ebx + 01Ch], edx
pop ebx
pop edi
add esp, 094h
ret 8
loc_506744:
mov ecx, dword ptr ds:[unk_b6baf8]
fstp st(0)
mov edx, ecx
pop esi
mov dword ptr [ebx + 01Ch], edx
pop ebx
mov dword ptr ds:[unk_8cc2c4], ecx
pop edi
add esp, 094h
ret 8
loc_506763:
fld dword ptr ds:[unk_8cc2c4]
fcomp dword ptr ds:[unk_b6baf8]
fnstsw ax
test ah, 041h
jne short loc_50679b
fld dword ptr ds:[unk_8cc2c4]
fsub dword ptr ds:[unk_8cc2bc]
fcom dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
je short loc_506729
mov dword ptr ds:[unk_8cc2c4], 03F800000h
fstp st(0)
loc_50679b:
mov edx, dword ptr ds:[unk_8cc2c4]
pop esi
mov dword ptr [ebx + 01Ch], edx
pop ebx
pop edi
add esp, 094h
ret 8
loc_5067b0:
fld dword ptr [ebx + 014h]
fcom dword ptr ds:[unk_859b60]
fnstsw ax
test ah, 041h
jne short loc_5067ea
fsub dword ptr ds:[unk_8cc2ac]
fcom dword ptr ds:[unk_859b60]
fnstsw ax
test ah, 041h
je short loc_5067db
fstp st(0)
fld dword ptr ds:[unk_859b60]
loc_5067db:
pop esi
fstp dword ptr [ebx + 014h]
pop ebx
pop edi
add esp, 094h
ret 8
loc_5067ea:
mov ecx, ebx
fstp st(0)
call near ptr _ZN8CAESound18StopSoundAndForgetEv
loc_5067f3:
pop esi
pop ebx
loc_5067f5:
pop edi
add esp, 094h
ret 8
db 090h
.text ends
end
