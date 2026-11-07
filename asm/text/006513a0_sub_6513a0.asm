.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPlaceable14SetOrientationEfff:near
extern _Pi:byte
extern _RtQuatConvertFromMatrix:near
extern _Z11Multiply3x3RK7CMatrixRK7CVector:near
extern _ZN10CPlaceable9SetMatrixERK7CMatrix:near
extern _ZN17CVehicleAnimGroup8GetGroupEi:near
extern _ZN21CVehicleAnimGroupData19m_vehicleAnimGroupsE:byte
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CMatrix10SetRotateZEf:near
extern _ZN7CMatrix12UpdateMatrixEP11RwMatrixTag:near
extern _ZN7CMatrix14SetRotateZOnlyEf:near
extern _ZN7CMatrixC2ERKS_:near
extern _ZN7CMatrixD2Ev:near
extern _ZN8CGeneral16LimitRadianAngleEf:near
extern _ZNK7CMatrix14CopyToRwMatrixEP11RwMatrixTag:near
extern _ZNK8CVehicle12IsUpsideDownEv:near
extern _eh_handler_6513a0:near
extern _twoPi:byte
extern fOne:byte
extern fZero:byte
extern gravity:byte
extern sub_411a80:near
extern sub_616920:near
extern sub_64e4b0:near
extern sub_64fc10:near
extern sub_650a80:near
extern sub_6e3c80:near
extern sub_7ec220:near
extern unk_85862c:byte
extern unk_858b8c:byte
extern unk_858c54:byte
extern unk_858c9c:byte
extern unk_858ca0:byte
extern unk_858cc4:byte
extern unk_858fbc:byte
extern unk_85f0a0:byte
extern unk_864e0c:byte
extern unk_865060:byte
extern unk_86d2a4:byte
extern unk_86d2a8:byte
extern unk_86d2ac:byte
extern unk_86d2b0:byte
extern unk_c1cdc8:byte
public sub_6513a0
public loc_651407
public loc_651445
public loc_65145d
public loc_651468
public loc_651486
public loc_651491
public loc_6514a9
public loc_6514ac
public loc_6514b2
public loc_65151f
public loc_65155f
public loc_6515ac
public loc_6515b6
public loc_6515c5
public loc_6515d9
public loc_6515dd
public loc_6515f6
public loc_651634
public loc_65164d
public loc_65166d
public loc_6516ef
public loc_6516fe
public loc_651718
public loc_65171a
public loc_651722
public loc_65173b
public loc_651757
public loc_651773
public loc_65177b
public loc_651788
public loc_6517be
public loc_6517d3
public loc_651858
public loc_651867
public loc_65187b
public def_651518
public loc_6518a4
public loc_6518a9
public loc_6518bc
public loc_651911
public loc_651944
public loc_651962
public loc_65196c
public loc_6519b0
public loc_651a05
public loc_651a1b
public loc_651a3d
public loc_651a55
public loc_651a69
public loc_651ac7
public loc_651ad8
public loc_651ae1
public loc_651ae8
public loc_651b57
public loc_651b81
public loc_651b93
public loc_651ba1
public loc_651bae
public loc_651bd1
public loc_651bd8
public loc_651be3
public loc_651bea
public loc_651c35
public loc_651c55
public loc_651cca
public loc_651ce5
public loc_651ce7
public loc_651d09
public loc_651d15
public loc_651d43
public loc_651db3
public loc_651e80
public loc_651ebc
public loc_651f69
public loc_651fd7
public loc_6521d0
public loc_6521f2
public loc_652301
public loc_652337
public loc_6523e4
public loc_652452
public loc_652640
public loc_652746
public loc_65276a
public loc_65277f
public loc_652791
public jpt_651518
public loc_6527c0
public jpt_651750
public loc_6528c4
public jpt_65176C
public loc_6528e0
.text segment byte public use32 'CODE'
sub_6513a0:
push -1
push offset _eh_handler_6513a0
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 028Ch
mov edx, dword ptr [esp + 029Ch]
push ebx
mov ebx, ecx
mov eax, dword ptr [ebx + 014h]
test eax, eax
push ebp
push esi
push edi
mov dword ptr [esp + 018h], ebx
mov byte ptr [esp + 05Bh], 0
jne short loc_651407
mov dword ptr [esp + 020h], 0
mov ecx, dword ptr [esp + 020h]
lea eax, [edx + 044h]
mov dword ptr [eax], ecx
mov dword ptr [esp + 024h], 0
mov ecx, dword ptr [esp + 024h]
mov dword ptr [eax + 4], ecx
mov dword ptr [esp + 028h], 0
mov ecx, dword ptr [esp + 028h]
mov dword ptr [eax + 8], ecx
loc_651407:
mov esi, dword ptr [esp + 02B0h]
mov ecx, dword ptr [esi + 014h]
fld dword ptr [ecx + 028h]
fcomp dword ptr ds:[unk_858c9c]
fnstsw ax
test ah, 041h
jp short loc_651468
mov eax, dword ptr [ebx + 018h]
cmp eax, 8
mov byte ptr [esp + 05Bh], 1
je short loc_651445
cmp eax, 9
je short loc_651445
test ecx, ecx
je short loc_6514a9
fld dword ptr [ecx + 014h]
fld dword ptr [ecx + 010h]
fchs
fxch st(1)
fpatan
jmp short loc_6514ac
loc_651445:
test ecx, ecx
je short loc_65145d
fld dword ptr [ecx + 014h]
fld dword ptr [ecx + 010h]
fchs
fxch st(1)
fpatan
fsub dword ptr ds:[_Pi]
jmp short loc_6514ac
loc_65145d:
fld dword ptr [esi + 010h]
fsub dword ptr ds:[_Pi]
jmp short loc_6514ac
loc_651468:
cmp dword ptr [ebx + 018h], 012h
jne short loc_651491
test ecx, ecx
je short loc_651486
fld dword ptr [ecx + 014h]
fld dword ptr [ecx + 010h]
fchs
fxch st(1)
fpatan
fadd dword ptr ds:[_Pi]
jmp short loc_6514ac
loc_651486:
fld dword ptr [esi + 010h]
fadd dword ptr ds:[_Pi]
jmp short loc_6514ac
loc_651491:
cmp dword ptr [ebx + 014h], 2
je short loc_6514b2
test ecx, ecx
je short loc_6514a9
fld dword ptr [ecx + 014h]
fld dword ptr [ecx + 010h]
fchs
fxch st(1)
fpatan
jmp short loc_6514ac
loc_6514a9:
fld dword ptr [esi + 010h]
loc_6514ac:
fstp dword ptr [edx + 055Ch]
loc_6514b2:
mov ebp, dword ptr [esp + 02B4h]
test ebp, ebp
mov dword ptr [esp + 03Ch], 0
mov dword ptr [esp + 014h], 0
db 0Fh,084h,0B4h,03h,00h,00h ; je 0x651885
movsx edi, word ptr [ebp + 02Ch]
mov eax, edi
cmp eax, 0178h
db 0Fh,08Fh,075h,02h,00h,00h ; jg 0x651757
cmp eax, 0175h
db 0Fh,08Dh,0E6h,02h,00h,00h ; jge 0x6517d3
cmp eax, 016Bh
db 0Fh,08Fh,043h,02h,00h,00h ; jg 0x65173b
cmp eax, 0167h
db 0Fh,08Dh,06Ah,01h,00h,00h ; jge 0x65166d
sub eax, 06Ch
cmp eax, 0FAh
db 0Fh,087h,074h,03h,00h,00h ; ja 0x651885
db 0Fh,0B6h,090h ; movzx edx, byte ptr [eax + 0x6527c0]
dd offset loc_6527c0
db 0FFh,024h,095h ; jmp dword ptr [edx*4 + 0x6527b0]
dd offset jpt_651518
loc_65151f:
mov eax, dword ptr [esi + 0384h]
movzx ecx, byte ptr [eax + 0DEh]
push edi
push ecx
mov dword ptr [esp + 044h], 03F800000h
call near ptr sub_64e4b0
add esp, 8
fld st(0)
fabs
fst dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_85862c]
fnstsw ax
test ah, 5
jp short loc_65155f
fstp st(0)
mov dword ptr [esp + 014h], 0
jmp short loc_6515dd
loc_65155f:
fsub dword ptr ds:[unk_858fbc]
mov edx, dword ptr [ebp + 014h]
fld dword ptr [esp + 010h]
fsub dword ptr ds:[unk_858fbc]
fstp dword ptr [esp + 010h]
fld dword ptr [ebp + 020h]
fld dword ptr [edx + 010h]
fxch st(1)
fdiv st(0), st(1)
fstp dword ptr [esp + 01Ch]
fstp st(0)
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 01Ch]
fnstsw ax
fcomp dword ptr [esp + 010h]
test ah, 041h
fnstsw ax
jne short loc_6515b6
test ah, 5
jp short loc_6515ac
fld dword ptr [esp + 01Ch]
fdiv dword ptr [esp + 010h]
jmp short loc_6515d9
loc_6515ac:
mov dword ptr [esp + 014h], 03F800000h
jmp short loc_6515dd
loc_6515b6:
test ah, 5
jp short loc_6515c5
mov dword ptr [esp + 014h], 0
jmp short loc_6515dd
loc_6515c5:
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 010h]
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 010h]
fdivp st(1), st(0)
loc_6515d9:
fstp dword ptr [esp + 014h]
loc_6515dd:
cmp word ptr [esi + 022h], 0241h
db 0Fh,085h,09Ch,02h,00h,00h ; jne 0x651885
mov dword ptr [esp + 014h], 03F800000h
db 0E9h,08Fh,02h,00h,00h ; jmp 0x651885
loc_6515f6:
mov eax, dword ptr [esi + 0384h]
movzx ecx, byte ptr [eax + 0DEh]
push edi
push ecx
mov dword ptr [esp + 044h], 03F800000h
call near ptr sub_64e4b0
add esp, 8
fabs
fcomp dword ptr ds:[unk_85862c]
mov dword ptr [esp + 014h], 0
fnstsw ax
test ah, 5
jnp short loc_651634
mov dword ptr [esp + 014h], 03F800000h
loc_651634:
cmp word ptr [esi + 022h], 0241h
db 0Fh,085h,045h,02h,00h,00h ; jne 0x651885
mov dword ptr [esp + 014h], 03F800000h
db 0E9h,038h,02h,00h,00h ; jmp 0x651885
loc_65164d:
mov edx, dword ptr [ebp + 014h]
fld dword ptr [ebp + 020h]
fld dword ptr [edx + 010h]
mov dword ptr [esp + 014h], 0
fxch st(1)
fdiv st(0), st(1)
fstp dword ptr [esp + 03Ch]
fstp st(0)
db 0E9h,018h,02h,00h,00h ; jmp 0x651885
loc_65166d:
mov eax, dword ptr [ebp + 014h]
fld dword ptr [ebp + 020h]
fld dword ptr [eax + 010h]
mov ecx, dword ptr [esi + 0384h]
fxch st(1)
movzx edx, byte ptr [ecx + 0DEh]
fdiv st(0), st(1)
push edi
push edx
fsubr dword ptr ds:[fOne]
fstp dword ptr [esp + 044h]
fstp st(0)
call near ptr sub_64e4b0
fld st(0)
add esp, 8
fabs
fst dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_85862c]
fnstsw ax
test ah, 5
jp short loc_651718
mov eax, dword ptr [ebp + 014h]
fld dword ptr [ebp + 020h]
fld dword ptr [eax + 010h]
fxch st(1)
fdiv st(0), st(1)
fstp dword ptr [esp + 01Ch]
fstp st(0)
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 01Ch]
fnstsw ax
fcomp dword ptr [esp + 010h]
test ah, 041h
fnstsw ax
jne short loc_6516ef
test ah, 5
jp short loc_65171a
fld dword ptr [esp + 01Ch]
fdiv dword ptr [esp + 010h]
fstp dword ptr [esp + 014h]
jmp short loc_651722
loc_6516ef:
test ah, 5
jp short loc_6516fe
mov dword ptr [esp + 014h], 0
jmp short loc_651722
loc_6516fe:
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 010h]
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 010h]
fdivp st(1), st(0)
fstp dword ptr [esp + 014h]
jmp short loc_651722
loc_651718:
fstp st(0)
loc_65171a:
mov dword ptr [esp + 014h], 03F800000h
loc_651722:
cmp word ptr [esi + 022h], 0241h
db 0Fh,085h,057h,01h,00h,00h ; jne 0x651885
mov dword ptr [esp + 014h], 03F800000h
db 0E9h,04Ah,01h,00h,00h ; jmp 0x651885
loc_65173b:
sub eax, 016Ch
cmp eax, 8
db 0Fh,087h,03Ch,01h,00h,00h ; ja 0x651885
db 0Fh,0B6h,088h ; movzx ecx, byte ptr [eax + 0x6528c4]
dd offset loc_6528c4
db 0FFh,024h,08Dh ; jmp dword ptr [ecx*4 + 0x6528bc]
dd offset jpt_651750
loc_651757:
sub eax, 017Ah
cmp eax, 0Ch
db 0Fh,087h,020h,01h,00h,00h ; ja 0x651885
db 0Fh,0B6h,090h ; movzx edx, byte ptr [eax + 0x6528e0]
dd offset loc_6528e0
db 0FFh,024h,095h ; jmp dword ptr [edx*4 + 0x6528d0]
dd offset jpt_65176C
loc_651773:
mov dword ptr [esp + 03Ch], 03F800000h
loc_65177b:
mov dword ptr [esp + 014h], 0
jmp near ptr def_651518
loc_651788:
mov eax, dword ptr [esi + 0384h]
movzx ecx, byte ptr [eax + 0DEh]
imul ecx, ecx, 094h
mov edx, dword ptr [ecx + unk_c1cdc8]
shr edx, 5
test dl, 1
mov dword ptr [esp + 03Ch], 03F800000h
je short loc_65177b
mov dword ptr [esp + 014h], 03F800000h
jmp near ptr def_651518
loc_6517be:
mov dword ptr [esp + 03Ch], 0
mov dword ptr [esp + 014h], 03F800000h
jmp near ptr def_651518
loc_6517d3:
mov eax, dword ptr [ebp + 014h]
fld dword ptr [ebp + 020h]
fld dword ptr [eax + 010h]
mov ecx, dword ptr [esi + 0384h]
movzx eax, byte ptr [ecx + 0DEh]
fxch st(1)
fdiv st(0), st(1)
imul eax, eax, 094h
lea ebx, [eax + _ZN21CVehicleAnimGroupData19m_vehicleAnimGroupsE]
push edi
mov ecx, ebx
fstp dword ptr [esp + 040h]
fstp st(0)
call near ptr _ZN17CVehicleAnimGroup8GetGroupEi
push edi
mov ecx, ebx
call near ptr sub_6e3c80
fld st(0)
mov edx, dword ptr [ebp + 014h]
fabs
fstp dword ptr [esp + 010h]
fld dword ptr [ebp + 020h]
mov ebx, dword ptr [esp + 018h]
fld dword ptr [edx + 010h]
fxch st(1)
fdiv st(0), st(1)
fstp dword ptr [esp + 01Ch]
fstp st(0)
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 01Ch]
fnstsw ax
fcomp dword ptr [esp + 010h]
test ah, 041h
fnstsw ax
jne short loc_651858
test ah, 5
jp near ptr loc_65177b
fld dword ptr [esp + 01Ch]
fdiv dword ptr [esp + 010h]
jmp short loc_65187b
loc_651858:
test ah, 5
jp short loc_651867
mov dword ptr [esp + 014h], 03F800000h
jmp short def_651518
loc_651867:
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 010h]
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 010h]
fdivp st(1), st(0)
loc_65187b:
fsubr dword ptr ds:[fOne]
fstp dword ptr [esp + 014h]
def_651518:
mov eax, dword ptr [ebx + 014h]
mov edi, 2
cmp eax, edi
jne short loc_6518a9
mov ecx, dword ptr [esp + 02ACh]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_6518a4
add eax, 030h
jmp short loc_6518bc
loc_6518a4:
lea eax, [ecx + 4]
jmp short loc_6518bc
loc_6518a9:
mov eax, dword ptr [esp + 03Ch]
push ebp
push eax
push esi
lea ecx, [esp + 068h]
push ecx
mov ecx, ebx
call near ptr sub_650a80
loc_6518bc:
mov edx, dword ptr [eax + 4]
mov ecx, dword ptr [eax]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 048h], eax
mov dword ptr [esp + 054h], eax
cmp dword ptr [esi + 0590h], 9
mov dword ptr [esp + 040h], ecx
mov dword ptr [esp + 044h], edx
mov dword ptr [esp + 04Ch], ecx
mov dword ptr [esp + 050h], edx
je short loc_651911
cmp dword ptr [ebx + 014h], edi
je short loc_651911
push ebp
push 03F800000h
push esi
lea edx, [esp + 068h]
push edx
mov ecx, ebx
call near ptr sub_650a80
mov ecx, dword ptr [eax]
mov dword ptr [esp + 04Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 050h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 054h], eax
loc_651911:
mov eax, dword ptr [esi + 040h]
test ah, 1
jne near ptr loc_651a1b
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_651944
mov ecx, eax
mov edx, dword ptr [ecx]
mov dword ptr [esp + 020h], edx
mov edx, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 024h], edx
fld dword ptr [esp + 024h]
mov dword ptr [esp + 028h], ecx
fld dword ptr [esp + 028h]
jmp short loc_651962
loc_651944:
mov edx, dword ptr [esi + 010h]
fld dword ptr [esi + 010h]
fcos
mov dword ptr [esp + 018h], edx
fld dword ptr [esp + 018h]
fsin
fxch st(1)
fstp dword ptr [esp + 020h]
fld dword ptr ds:[fZero]
loc_651962:
test eax, eax
lea ecx, [eax + 030h]
jne short loc_65196c
lea ecx, [esi + 4]
loc_65196c:
test eax, eax
fld dword ptr [esp + 054h]
fsub dword ptr [ecx + 8]
lea edi, [eax + 030h]
fld dword ptr [esp + 050h]
fsub dword ptr [ecx + 4]
fld dword ptr [esp + 04Ch]
fsub dword ptr [ecx]
fxch st(3)
fmul st(0), st(2)
fxch st(4)
fmul st(0), st(1)
faddp st(4), st(0)
fxch st(2)
fmul dword ptr [esp + 020h]
faddp st(3), st(0)
fxch st(2)
fstp dword ptr [esp + 018h]
fxch st(1)
fstp st(1)
fstp st(0)
jne short loc_651a05
lea edi, [esi + 4]
mov dword ptr [esp + 028h], 0
loc_6519b0:
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 0D4h]
fsubr dword ptr [edi + 8]
fld dword ptr [esp + 028h]
mov eax, dword ptr [esp + 054h]
fmul dword ptr [esp + 018h]
lea ecx, [esp + 04Ch]
push ecx
mov dword ptr [esp + 020h], eax
faddp st(1), st(0)
fadd dword ptr ds:[fOne]
fstp dword ptr [esp + 01Ch]
call near ptr sub_616920
fld dword ptr [esp + 01Ch]
add esp, 4
fsub dword ptr ds:[unk_858b8c]
fcomp dword ptr [esp + 054h]
fnstsw ax
test ah, 041h
jne short loc_651a3d
mov edx, dword ptr [esp + 01Ch]
mov dword ptr [esp + 054h], edx
jmp short loc_651a3d
loc_651a05:
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 020h], ecx
mov dword ptr [esp + 024h], edx
mov dword ptr [esp + 028h], eax
jmp short loc_6519b0
loc_651a1b:
cmp dword ptr [esi + 0590h], 5
jne short loc_651a3d
mov ecx, esi
call near ptr _ZNK8CVehicle12IsUpsideDownEv
test al, al
je short loc_651a3d
fld dword ptr [esp + 054h]
fadd dword ptr ds:[fOne]
fstp dword ptr [esp + 054h]
loc_651a3d:
mov eax, dword ptr [esp + 054h]
mov dword ptr [ebx + 0Ch], eax
mov eax, dword ptr [ebx + 014h]
cmp eax, 1
je short loc_651a55
cmp eax, 2
jne near ptr loc_651ae1
loc_651a55:
mov edx, dword ptr [esp + 02ACh]
mov ecx, dword ptr [edx + 014h]
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_651a69
lea eax, [edx + 4]
loc_651a69:
fld dword ptr [eax + 8]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[gravity]
fsubr dword ptr [edx + 04Ch]
fst dword ptr [esp + 018h]
fadd st(0), st(1)
fcomp dword ptr [esp + 054h]
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_651ac7
mov ecx, dword ptr [esp + 054h]
mov dword ptr [esp + 048h], ecx
mov dword ptr [esp + 020h], 0
mov ecx, dword ptr [esp + 020h]
lea eax, [edx + 044h]
mov dword ptr [eax], ecx
mov dword ptr [esp + 024h], 0
mov ecx, dword ptr [esp + 024h]
mov dword ptr [eax + 4], ecx
mov dword ptr [esp + 028h], 0
mov ecx, dword ptr [esp + 028h]
mov dword ptr [eax + 8], ecx
jmp short loc_651ae8
loc_651ac7:
test ecx, ecx
mov eax, dword ptr [esp + 018h]
mov dword ptr [edx + 04Ch], eax
lea eax, [ecx + 030h]
jne short loc_651ad8
lea eax, [edx + 4]
loc_651ad8:
mov ecx, dword ptr [eax + 8]
mov dword ptr [esp + 048h], ecx
jmp short loc_651ae8
loc_651ae1:
mov edx, dword ptr [esp + 02ACh]
loc_651ae8:
fld dword ptr [ebx + 0Ch]
fcomp dword ptr [esp + 048h]
fnstsw ax
test ah, 041h
jne near ptr loc_651bd1
cmp dword ptr [esi + 0590h], 9
jne near ptr loc_651bd8
test ebp, ebp
je near ptr loc_651bd8
mov ax, word ptr [ebp + 02Ch]
cmp ax, 016Bh
je near ptr loc_651bd8
cmp ax, 0175h
je short loc_651b93
cmp ax, 0176h
je short loc_651b93
cmp ax, 0177h
je short loc_651b93
cmp ax, 0178h
je short loc_651b93
cmp ax, 0167h
je short loc_651b57
cmp ax, 0168h
je short loc_651b57
cmp ax, 0169h
je short loc_651b57
cmp ax, 016Ah
je short loc_651b57
mov dword ptr [esp + 018h], 0
jmp short loc_651ba1
loc_651b57:
mov ecx, dword ptr [ebp + 014h]
fld dword ptr [ebp + 020h]
fld dword ptr [ecx + 010h]
fxch st(1)
fdiv st(0), st(1)
db 0DCh,0C0h ; fadd st(0), st(0)
fld dword ptr ds:[fOne]
fcompp
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_651b81
mov dword ptr [esp + 018h], 03F800000h
jmp short loc_651ba1
loc_651b81:
fld dword ptr [ecx + 010h]
fld dword ptr [ebp + 020h]
fdiv st(0), st(1)
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 018h]
fstp st(0)
jmp short loc_651ba1
loc_651b93:
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 03Ch]
fstp dword ptr [esp + 018h]
loc_651ba1:
mov eax, dword ptr [esi + 014h]
test eax, eax
lea edi, [eax + 030h]
jne short loc_651bae
lea edi, [esi + 4]
loc_651bae:
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 0D4h]
fsubr dword ptr [edi + 8]
mov edx, dword ptr [esp + 02ACh]
fadd dword ptr ds:[fOne]
fsub dword ptr [ebx + 0Ch]
fmul dword ptr [esp + 018h]
jmp short loc_651be3
loc_651bd1:
mov eax, dword ptr [ebx + 014h]
test eax, eax
jne short loc_651bea
loc_651bd8:
fld dword ptr [esp + 048h]
fsub dword ptr [ebx + 0Ch]
fmul dword ptr [esp + 014h]
loc_651be3:
fadd dword ptr [ebx + 0Ch]
fstp dword ptr [esp + 048h]
loc_651bea:
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
cmp eax, dword ptr [ebx + 010h]
mov edi, dword ptr [esp + 02ACh]
jae near ptr loc_651d09
mov ecx, dword ptr [edi + 055Ch]
push ecx
call near ptr _ZN8CGeneral16LimitRadianAngleEf
mov eax, dword ptr [ebx + 010h]
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov edx, dword ptr [edi + 0558h]
sub eax, ecx
add esp, 4
test eax, eax
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
mov dword ptr [esp + 018h], edx
jge short loc_651c35
fadd dword ptr ds:[unk_858c54]
loc_651c35:
fmul dword ptr ds:[unk_865060]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp short loc_651c55
mov dword ptr [ebx], 0
mov dword ptr [ebx + 4], 0
loc_651c55:
fld dword ptr ds:[fZero]
mov dword ptr [ebx + 8], 0
fmul st(0), st(1)
fld st(1)
fmul dword ptr [ebx + 4]
fstp dword ptr [esp + 01Ch]
fld st(1)
fmul dword ptr [ebx]
fstp dword ptr [esp + 05Ch]
fsubr dword ptr [esp + 048h]
fld dword ptr [esp + 044h]
fsub dword ptr [esp + 01Ch]
fld dword ptr [esp + 040h]
fsub dword ptr [esp + 05Ch]
fstp dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 020h]
mov dword ptr [esp + 040h], ecx
fstp dword ptr [esp + 024h]
mov edx, dword ptr [esp + 024h]
mov dword ptr [esp + 044h], edx
fstp dword ptr [esp + 028h]
mov eax, dword ptr [esp + 028h]
fld dword ptr [esp + 018h]
mov dword ptr [esp + 048h], eax
fadd dword ptr ds:[_Pi]
fcomp st(2)
fnstsw ax
test ah, 5
jp short loc_651cca
fxch st(1)
fsub dword ptr ds:[_twoPi]
jmp short loc_651ce5
loc_651cca:
fld dword ptr [esp + 018h]
fsub dword ptr ds:[_Pi]
fcomp st(2)
fnstsw ax
test ah, 041h
jne short loc_651ce7
fxch st(1)
fadd dword ptr ds:[_twoPi]
loc_651ce5:
fxch st(1)
loc_651ce7:
fld dword ptr [esp + 018h]
fsubrp st(2), st(0)
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fmulp st(2), st(0)
fstp st(0)
fld dword ptr [esp + 018h]
fsub st(0), st(1)
fstp dword ptr [edi + 0558h]
fstp st(0)
jmp short loc_651d15
loc_651d09:
mov ecx, dword ptr [edx + 055Ch]
mov dword ptr [edx + 0558h], ecx
loc_651d15:
test ebp, ebp
je near ptr loc_652640
mov ax, word ptr [ebp + 02Ch]
cmp ax, 0167h
je short loc_651d43
cmp ax, 0168h
je short loc_651d43
cmp ax, 0169h
je short loc_651d43
cmp ax, 016Ah
je short loc_651d43
cmp ax, 016Bh
jne near ptr loc_6521d0
loc_651d43:
mov esi, dword ptr [esi + 014h]
push esi
lea ecx, [esp + 0190h]
call near ptr _ZN7CMatrixC2ERKS_
xor esi, esi
cmp word ptr [ebp + 02Ch], 016Bh
mov dword ptr [esp + 02A4h], esi
jne short loc_651db3
mov dword ptr [esp + 0184h], esi
mov dword ptr [esp + 0188h], esi
push 040490FDBh
lea ecx, [esp + 0148h]
mov byte ptr [esp + 02A8h], 1
call near ptr _ZN7CMatrix10SetRotateZEf
lea edx, [esp + 0144h]
push edx
lea ecx, [esp + 0190h]
call near ptr sub_411a80
lea ecx, [esp + 0144h]
mov byte ptr [esp + 02A4h], 0
call near ptr _ZN7CMatrixD2Ev
loc_651db3:
lea eax, [esp + 021Ch]
push eax
lea ecx, [esp + 0190h]
call near ptr _ZNK7CMatrix14CopyToRwMatrixEP11RwMatrixTag
lea ecx, [esp + 021Ch]
push ecx
lea edx, [esp + 07Ch]
push edx
call near ptr _RtQuatConvertFromMatrix
mov eax, dword ptr [edi + 014h]
add esp, 8
push eax
lea ecx, [esp + 01D8h]
call near ptr _ZN7CMatrixC2ERKS_
lea eax, [esp + 025Ch]
push eax
lea ecx, [esp + 01D8h]
mov byte ptr [esp + 02A8h], 2
call near ptr _ZNK7CMatrix14CopyToRwMatrixEP11RwMatrixTag
lea ecx, [esp + 025Ch]
push ecx
lea edx, [esp + 06Ch]
push edx
call near ptr _RtQuatConvertFromMatrix
fld dword ptr [ebp + 020h]
mov eax, dword ptr [ebp + 014h]
fld dword ptr [eax + 010h]
lea ecx, [esp + 09Ch]
fxch st(1)
push ecx
fdiv st(0), st(1)
lea edx, [esp + 084h]
push edx
lea eax, [esp + 078h]
push eax
fstp dword ptr [esp + 024h]
fstp st(0)
call near ptr sub_7ec220
fld dword ptr [esp + 024h]
add esp, 014h
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp short loc_651e80
mov ecx, dword ptr [esp + 068h]
mov edx, dword ptr [esp + 06Ch]
mov eax, dword ptr [esp + 070h]
mov dword ptr [esp + 02Ch], ecx
mov ecx, dword ptr [esp + 074h]
mov dword ptr [esp + 030h], edx
mov dword ptr [esp + 034h], eax
mov dword ptr [esp + 038h], ecx
jmp near ptr loc_651fd7
loc_651e80:
fld dword ptr ds:[fOne]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jp short loc_651ebc
mov edx, dword ptr [esp + 078h]
mov eax, dword ptr [esp + 07Ch]
mov ecx, dword ptr [esp + 080h]
mov dword ptr [esp + 02Ch], edx
mov edx, dword ptr [esp + 084h]
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 034h], ecx
mov dword ptr [esp + 038h], edx
jmp near ptr loc_651fd7
loc_651ebc:
fld dword ptr ds:[fOne]
mov eax, dword ptr [esp + 0B8h]
cmp eax, esi
fsub dword ptr [esp + 010h]
fld dword ptr [esp + 010h]
jne near ptr loc_651f69
fstp st(0)
fmul dword ptr [esp + 0B4h]
fld st(0)
fmul st(0), st(1)
fld st(0)
fmul st(0), st(2)
fld st(1)
fmul dword ptr ds:[unk_86d2b0]
fsub dword ptr ds:[unk_86d2ac]
fmul st(0), st(2)
fadd dword ptr ds:[unk_86d2a8]
fmul st(0), st(2)
fsub dword ptr ds:[unk_86d2a4]
fmul st(0), st(2)
fadd dword ptr ds:[unk_864e0c]
fmul st(0), st(2)
fsub dword ptr ds:[unk_85f0a0]
fmul st(0), st(1)
faddp st(3), st(0)
fstp st(0)
fstp st(0)
fld dword ptr [esp + 0B4h]
fmul dword ptr [esp + 010h]
fld st(0)
fmul st(0), st(1)
fld st(0)
fmul st(0), st(2)
fld st(1)
fmul dword ptr ds:[unk_86d2b0]
fsub dword ptr ds:[unk_86d2ac]
fmul st(0), st(2)
fadd dword ptr ds:[unk_86d2a8]
fmul st(0), st(2)
fsub dword ptr ds:[unk_86d2a4]
fmul st(0), st(2)
fadd dword ptr ds:[unk_864e0c]
fmul st(0), st(2)
fsub dword ptr ds:[unk_85f0a0]
fmul st(0), st(1)
faddp st(3), st(0)
fstp st(0)
fstp st(0)
loc_651f69:
fld dword ptr [esp + 094h]
fmul st(0), st(2)
fld dword ptr [esp + 098h]
fmul st(0), st(3)
fld dword ptr [esp + 09Ch]
fmul st(0), st(4)
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 0A4h]
fmul st(0), st(3)
fadd st(0), st(2)
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 0A8h]
fmul st(0), st(3)
fadd st(0), st(1)
fstp dword ptr [esp + 030h]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 0ACh]
fmul st(0), st(1)
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 0B0h]
fmul st(0), st(1)
fld dword ptr [esp + 0A0h]
fmul st(0), st(3)
faddp st(1), st(0)
fstp dword ptr [esp + 038h]
fstp st(0)
fstp st(0)
loc_651fd7:
mov dword ptr [esp + 013Ch], esi
mov dword ptr [esp + 0140h], esi
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 030h]
mov eax, 3
mov byte ptr [esp + 02A4h], al
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 02Ch]
faddp st(1), st(0)
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 034h]
faddp st(1), st(0)
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 038h]
faddp st(1), st(0)
fdivr dword ptr ds:[unk_858ca0]
fld dword ptr [esp + 02Ch]
fmul st(0), st(1)
fld st(1)
fmul dword ptr [esp + 030h]
fstp dword ptr [esp + 08Ch]
fxch st(1)
fmul dword ptr [esp + 034h]
fld st(1)
fmul dword ptr [esp + 038h]
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 08Ch]
fmul dword ptr [esp + 038h]
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 038h]
fmul st(0), st(1)
fstp dword ptr [esp + 054h]
fld st(1)
fmul dword ptr [esp + 02Ch]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 08Ch]
fmul dword ptr [esp + 030h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 034h]
fmul st(0), st(1)
fstp dword ptr [esp + 028h]
fmul dword ptr [esp + 030h]
fstp dword ptr [esp + 05Ch]
fmul dword ptr [esp + 034h]
fld dword ptr [esp + 08Ch]
fmul dword ptr [esp + 02Ch]
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 024h]
fsubr dword ptr ds:[fOne]
fstp dword ptr [esp + 0BCh]
fld dword ptr [esp + 054h]
fadd st(0), st(1)
fstp dword ptr [esp + 0C0h]
fld st(1)
fsub dword ptr [esp + 050h]
fstp dword ptr [esp + 0C4h]
fsub dword ptr [esp + 054h]
fstp dword ptr [esp + 0CCh]
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 020h]
fsubr dword ptr ds:[fOne]
fstp dword ptr [esp + 0D0h]
mov dword ptr [esp + 0C8h], eax
fld dword ptr [esp + 05Ch]
lea eax, [esp + 0BCh]
fadd dword ptr [esp + 04Ch]
push eax
lea ecx, [esp + 0100h]
mov dword ptr [esp + 0F0h], 0
fstp dword ptr [esp + 0D8h]
mov dword ptr [esp + 0F4h], 0
mov dword ptr [esp + 0F8h], 0
fadd dword ptr [esp + 054h]
fstp dword ptr [esp + 0E0h]
fld dword ptr [esp + 060h]
fsub dword ptr [esp + 050h]
fstp dword ptr [esp + 0E4h]
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 024h]
fsubr dword ptr ds:[fOne]
fstp dword ptr [esp + 0E8h]
call near ptr _ZN7CMatrix12UpdateMatrixEP11RwMatrixTag
mov ecx, dword ptr [esp + 040h]
mov edx, dword ptr [esp + 044h]
mov eax, dword ptr [esp + 048h]
mov dword ptr [esp + 012Ch], ecx
lea ecx, [esp + 0FCh]
push ecx
mov ecx, edi
mov dword ptr [esp + 0134h], edx
mov dword ptr [esp + 0138h], eax
call near ptr _ZN10CPlaceable9SetMatrixERK7CMatrix
lea ecx, [esp + 0FCh]
mov byte ptr [esp + 02A4h], 2
call near ptr _ZN7CMatrixD2Ev
lea ecx, [esp + 01D4h]
mov byte ptr [esp + 02A4h], 0
call near ptr _ZN7CMatrixD2Ev
lea ecx, [esp + 018Ch]
mov dword ptr [esp + 02A4h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
jmp near ptr loc_652791
loc_6521d0:
cmp ax, 0175h
je short loc_6521f2
cmp ax, 0176h
je short loc_6521f2
cmp ax, 0177h
je short loc_6521f2
cmp ax, 0178h
je short loc_6521f2
cmp ax, 0179h
jne near ptr loc_652640
loc_6521f2:
mov esi, dword ptr [esi + 014h]
push esi
lea ecx, [esp + 01D8h]
call near ptr _ZN7CMatrixC2ERKS_
lea edx, [esp + 025Ch]
mov ebx, 4
push edx
lea ecx, [esp + 01D8h]
mov dword ptr [esp + 02A8h], ebx
call near ptr _ZNK7CMatrix14CopyToRwMatrixEP11RwMatrixTag
lea eax, [esp + 025Ch]
push eax
lea ecx, [esp + 07Ch]
push ecx
call near ptr _RtQuatConvertFromMatrix
mov esi, dword ptr [esp + 02B4h]
mov eax, dword ptr [esi + 014h]
add esp, 8
push eax
lea ecx, [esp + 0190h]
call near ptr _ZN7CMatrixC2ERKS_
mov edx, dword ptr [esi + 0558h]
mov eax, edx
push eax
lea ecx, [esp + 0190h]
mov byte ptr [esp + 02A8h], 5
mov dword ptr [esp + 01Ch], edx
call near ptr _ZN7CMatrix14SetRotateZOnlyEf
lea ecx, [esp + 021Ch]
push ecx
lea ecx, [esp + 0190h]
call near ptr _ZNK7CMatrix14CopyToRwMatrixEP11RwMatrixTag
lea edx, [esp + 021Ch]
push edx
lea eax, [esp + 06Ch]
push eax
call near ptr _RtQuatConvertFromMatrix
fld dword ptr [ebp + 020h]
mov ecx, dword ptr [ebp + 014h]
fld dword ptr [ecx + 010h]
lea edx, [esp + 09Ch]
fxch st(1)
push edx
fdiv st(0), st(1)
lea eax, [esp + 074h]
push eax
lea ecx, [esp + 088h]
push ecx
fstp dword ptr [esp + 024h]
fstp st(0)
call near ptr sub_7ec220
fld dword ptr [esp + 024h]
add esp, 014h
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp short loc_652301
mov edx, dword ptr [esp + 078h]
mov eax, dword ptr [esp + 07Ch]
mov ecx, dword ptr [esp + 080h]
mov dword ptr [esp + 02Ch], edx
mov edx, dword ptr [esp + 084h]
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 034h], ecx
mov dword ptr [esp + 038h], edx
jmp near ptr loc_652452
loc_652301:
fld dword ptr ds:[fOne]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jp short loc_652337
mov eax, dword ptr [esp + 068h]
mov ecx, dword ptr [esp + 06Ch]
mov edx, dword ptr [esp + 070h]
mov dword ptr [esp + 02Ch], eax
mov eax, dword ptr [esp + 074h]
mov dword ptr [esp + 030h], ecx
mov dword ptr [esp + 034h], edx
mov dword ptr [esp + 038h], eax
jmp near ptr loc_652452
loc_652337:
fld dword ptr ds:[fOne]
mov eax, dword ptr [esp + 0B8h]
test eax, eax
fsub dword ptr [esp + 010h]
fld dword ptr [esp + 010h]
jne near ptr loc_6523e4
fstp st(0)
fmul dword ptr [esp + 0B4h]
fld st(0)
fmul st(0), st(1)
fld st(0)
fmul st(0), st(2)
fld st(1)
fmul dword ptr ds:[unk_86d2b0]
fsub dword ptr ds:[unk_86d2ac]
fmul st(0), st(2)
fadd dword ptr ds:[unk_86d2a8]
fmul st(0), st(2)
fsub dword ptr ds:[unk_86d2a4]
fmul st(0), st(2)
fadd dword ptr ds:[unk_864e0c]
fmul st(0), st(2)
fsub dword ptr ds:[unk_85f0a0]
fmul st(0), st(1)
faddp st(3), st(0)
fstp st(0)
fstp st(0)
fld dword ptr [esp + 0B4h]
fmul dword ptr [esp + 010h]
fld st(0)
fmul st(0), st(1)
fld st(0)
fmul st(0), st(2)
fld st(1)
fmul dword ptr ds:[unk_86d2b0]
fsub dword ptr ds:[unk_86d2ac]
fmul st(0), st(2)
fadd dword ptr ds:[unk_86d2a8]
fmul st(0), st(2)
fsub dword ptr ds:[unk_86d2a4]
fmul st(0), st(2)
fadd dword ptr ds:[unk_864e0c]
fmul st(0), st(2)
fsub dword ptr ds:[unk_85f0a0]
fmul st(0), st(1)
faddp st(3), st(0)
fstp st(0)
fstp st(0)
loc_6523e4:
fld dword ptr [esp + 094h]
fmul st(0), st(2)
fld dword ptr [esp + 098h]
fmul st(0), st(3)
fld dword ptr [esp + 09Ch]
fmul st(0), st(4)
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 0A4h]
fmul st(0), st(3)
fadd st(0), st(2)
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 0A8h]
fmul st(0), st(3)
fadd st(0), st(1)
fstp dword ptr [esp + 030h]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 0ACh]
fmul st(0), st(1)
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 0B0h]
fmul st(0), st(1)
fld dword ptr [esp + 0A0h]
fmul st(0), st(3)
faddp st(1), st(0)
fstp dword ptr [esp + 038h]
fstp st(0)
fstp st(0)
loc_652452:
xor eax, eax
mov dword ptr [esp + 013Ch], eax
mov dword ptr [esp + 0140h], eax
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 030h]
mov byte ptr [esp + 02A4h], 6
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 02Ch]
faddp st(1), st(0)
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 034h]
faddp st(1), st(0)
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 038h]
faddp st(1), st(0)
fdivr dword ptr ds:[unk_858ca0]
fld dword ptr [esp + 02Ch]
fmul st(0), st(1)
fld st(1)
fmul dword ptr [esp + 030h]
fstp dword ptr [esp + 08Ch]
fxch st(1)
fmul dword ptr [esp + 034h]
fld st(1)
fmul dword ptr [esp + 038h]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 08Ch]
fmul dword ptr [esp + 038h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 038h]
fmul st(0), st(1)
fstp dword ptr [esp + 028h]
fld st(1)
fmul dword ptr [esp + 02Ch]
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 08Ch]
fmul dword ptr [esp + 030h]
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 034h]
fmul st(0), st(1)
fstp dword ptr [esp + 054h]
fmul dword ptr [esp + 030h]
fstp dword ptr [esp + 05Ch]
fmul dword ptr [esp + 034h]
fld dword ptr [esp + 08Ch]
fmul dword ptr [esp + 02Ch]
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 050h]
fsubr dword ptr ds:[fOne]
fstp dword ptr [esp + 0BCh]
fld dword ptr [esp + 028h]
fadd st(0), st(1)
fstp dword ptr [esp + 0C0h]
fld st(1)
fsub dword ptr [esp + 024h]
fstp dword ptr [esp + 0C4h]
fsub dword ptr [esp + 028h]
fstp dword ptr [esp + 0CCh]
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 04Ch]
fsubr dword ptr ds:[fOne]
fstp dword ptr [esp + 0D0h]
lea ecx, [esp + 0BCh]
fld dword ptr [esp + 05Ch]
push ecx
fadd dword ptr [esp + 024h]
lea ecx, [esp + 0100h]
mov dword ptr [esp + 0F0h], eax
mov dword ptr [esp + 0F4h], eax
fstp dword ptr [esp + 0D8h]
mov dword ptr [esp + 0F8h], eax
mov dword ptr [esp + 0CCh], 3
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 0E0h]
fld dword ptr [esp + 060h]
fsub dword ptr [esp + 024h]
fstp dword ptr [esp + 0E4h]
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 050h]
fsubr dword ptr ds:[fOne]
fstp dword ptr [esp + 0E8h]
call near ptr _ZN7CMatrix12UpdateMatrixEP11RwMatrixTag
mov edx, dword ptr [esp + 040h]
mov ecx, dword ptr [esp + 048h]
mov eax, dword ptr [esp + 044h]
mov dword ptr [esp + 012Ch], edx
lea edx, [esp + 0FCh]
mov dword ptr [esp + 0134h], ecx
push edx
mov ecx, esi
mov dword ptr [esp + 0134h], eax
call near ptr _ZN10CPlaceable9SetMatrixERK7CMatrix
lea ecx, [esp + 0FCh]
mov byte ptr [esp + 02A4h], 5
call near ptr _ZN7CMatrixD2Ev
lea ecx, [esp + 018Ch]
mov byte ptr [esp + 02A4h], bl
call near ptr _ZN7CMatrixD2Ev
lea ecx, [esp + 01D4h]
mov dword ptr [esp + 02A4h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
jmp near ptr loc_652791
loc_652640:
fld dword ptr [esp + 03Ch]
fcomp dword ptr ds:[unk_858cc4]
fnstsw ax
test ah, 041h
jp near ptr loc_652746
mov al, byte ptr [esp + 05Bh]
test al, al
jne near ptr loc_652746
cmp dword ptr [esi + 0590h], 9
je near ptr loc_652746
cmp dword ptr [esi + 0594h], 2
je near ptr loc_652746
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esp + 0148h]
call near ptr _ZN7CMatrixC2ERKS_
push ebp
push 0
push esi
lea eax, [esp + 068h]
push eax
mov ecx, ebx
mov dword ptr [esp + 02B4h], 7
call near ptr sub_64fc10
mov ecx, dword ptr [eax]
mov dword ptr [esp + 040h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 044h], edx
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 040h]
push ecx
lea edx, [esp + 0148h]
mov dword ptr [esp + 04Ch], eax
push edx
lea eax, [esp + 034h]
push eax
call near ptr _Z11Multiply3x3RK7CMatrixRK7CVector
fld dword ptr [esp + 0180h]
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 02Ch], ecx
fadd dword ptr [esp + 02Ch]
mov dword ptr [esp + 030h], edx
mov dword ptr [esp + 034h], eax
fstp dword ptr [esp + 0180h]
add esp, 0Ch
fld dword ptr [esp + 0178h]
lea ecx, [esp + 0144h]
fadd dword ptr [esp + 024h]
push ecx
mov ecx, edi
fstp dword ptr [esp + 017Ch]
fld dword ptr [esp + 0180h]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 0180h]
call near ptr _ZN10CPlaceable9SetMatrixERK7CMatrix
lea ecx, [esp + 0144h]
mov dword ptr [esp + 02A4h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
jmp short loc_652791
loc_652746:
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_65276a
mov edx, dword ptr [esp + 040h]
mov ecx, dword ptr [esp + 044h]
mov dword ptr [eax + 030h], edx
mov eax, dword ptr [edi + 014h]
mov dword ptr [eax + 034h], ecx
mov edx, dword ptr [edi + 014h]
mov eax, dword ptr [esp + 048h]
mov dword ptr [edx + 038h], eax
jmp short loc_65277f
loc_65276a:
mov ecx, dword ptr [esp + 040h]
mov edx, dword ptr [esp + 044h]
mov eax, dword ptr [esp + 048h]
mov dword ptr [edi + 4], ecx
mov dword ptr [edi + 8], edx
mov dword ptr [edi + 0Ch], eax
loc_65277f:
mov ecx, dword ptr [edi + 0558h]
push ecx
push 0
push 0
mov ecx, edi
call near ptr _ZN10CPlaceable14SetOrientationEfff
loc_652791:
mov ecx, dword ptr [esp + 029Ch]
pop edi
pop esi
pop ebp
xor al, al
pop ebx
mov dword ptr fs:[0], ecx
add esp, 0298h
ret 0Ch
mov edi, edi
jpt_651518:
dd offset loc_65164d
dd offset loc_65151f
dd offset loc_6515f6
dd offset def_651518
loc_6527c0:
db 00h,00h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h
db 03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h
db 03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h
db 03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h
db 03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h
db 03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h
db 03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h
db 03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h
db 03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h
db 03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h
db 03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h
db 03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h
db 03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h
db 03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h
db 03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h
db 03h,03h,03h,01h,01h,01h,01h,02h,02h,02h,02h,090h
jpt_651750:
dd offset loc_651773
dd offset loc_6517be
loc_6528c4:
db 00h,00h,00h,01h,01h,01h,01h,01h,01h,08Dh,049h,00h
jpt_65176C:
dd offset loc_6517d3
dd offset loc_651773
dd offset loc_6517be
dd offset loc_651788
loc_6528e0:
db 00h,00h,01h,01h,01h,01h,00h,00h,02h,00h,00h,03h,03h,090h,090h,090h
.text ends
end
