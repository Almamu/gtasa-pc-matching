.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern fZero:byte
public _sub_535340
public loc_535361
public loc_53537d
public loc_535399
public loc_5353b5
public loc_5353e2
public loc_5353fe
public loc_53541a
public loc_535436
public loc_535464
public loc_535480
public loc_53549c
public loc_5354b8
public loc_5354f6
public loc_5354fa
public loc_535514
public loc_535518
public loc_535532
public loc_535536
public loc_535591
public loc_5355ad
public loc_535609
public loc_53564e
public loc_535651
public loc_5356ac
public loc_5356c8
public loc_5356fa
public loc_535716
public loc_53572d
public loc_535748
public loc_535764
public loc_535796
public loc_5357b0
public loc_5357cc
public loc_5357ce
public loc_5357f8
public loc_535814
public loc_535871
public loc_5358b6
public loc_5358b9
public loc_535914
public loc_535930
public loc_535961
public loc_53597d
public loc_535998
public loc_5359af
public loc_5359cb
public loc_535a28
public loc_535a6d
public loc_535a70
public loc_535acb
public loc_535ae7
public loc_535b18
public loc_535b34
public loc_535b65
public loc_535b81
public loc_535bb3
public loc_535bcd
public loc_535be4
public loc_535c05
public loc_535c1c
public loc_535c41
public loc_535c49
public loc_535c58
public loc_535e74
public loc_535e77
.text segment byte public use32 'CODE'
_sub_535340:
sub esp, 06Ch
push ebx
push ebp
push esi
mov esi, ecx
mov eax, dword ptr [esi + 014h]
test eax, eax
push edi
jne short loc_535361
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535361:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov ebp, eax
jne short loc_53537d
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_53537d:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov ebx, eax
jne short loc_535399
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535399:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov edi, eax
jne short loc_5353b5
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5353b5:
mov eax, dword ptr [esi + 014h]
test eax, eax
fld dword ptr [eax + 4]
fmul dword ptr [edi + 4]
fld dword ptr [ebx]
fmul dword ptr [ebp]
faddp st(1), st(0)
fsqrt
fstp dword ptr [esp + 020h]
jne short loc_5353e2
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5353e2:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov ebp, eax
jne short loc_5353fe
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5353fe:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov ebx, eax
jne short loc_53541a
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_53541a:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov edi, eax
jne short loc_535436
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535436:
mov eax, dword ptr [esi + 014h]
fld dword ptr [ebx + 010h]
test eax, eax
fmul dword ptr [ebp + 010h]
fld dword ptr [eax + 014h]
fmul dword ptr [edi + 014h]
faddp st(1), st(0)
fsqrt
fstp dword ptr [esp + 01Ch]
jne short loc_535464
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535464:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov ebp, eax
jne short loc_535480
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535480:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov ebx, eax
jne short loc_53549c
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_53549c:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov edi, eax
jne short loc_5354b8
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5354b8:
fld dword ptr [ebx + 020h]
mov edx, dword ptr [esi + 014h]
fmul dword ptr [ebp + 020h]
movsx eax, word ptr [esi + 022h]
fld dword ptr [edx + 024h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
fmul dword ptr [edi + 024h]
mov ecx, dword ptr [ecx + 014h]
faddp st(1), st(0)
fsqrt
fstp dword ptr [esp + 024h]
fld dword ptr [ecx]
fchs
fcom dword ptr [ecx + 0Ch]
fnstsw ax
test ah, 5
jp short loc_5354f6
mov eax, dword ptr [ecx + 0Ch]
fstp st(0)
mov dword ptr [esp + 014h], eax
jmp short loc_5354fa
loc_5354f6:
fstp dword ptr [esp + 014h]
loc_5354fa:
fld dword ptr [ecx + 4]
fchs
fcom dword ptr [ecx + 010h]
fnstsw ax
test ah, 5
jp short loc_535514
mov eax, dword ptr [ecx + 010h]
fstp st(0)
mov dword ptr [esp + 018h], eax
jmp short loc_535518
loc_535514:
fstp dword ptr [esp + 018h]
loc_535518:
fld dword ptr [ecx + 8]
fchs
fcom dword ptr [ecx + 014h]
fnstsw ax
test ah, 5
jp short loc_535532
mov ecx, dword ptr [ecx + 014h]
fstp st(0)
mov dword ptr [esp + 010h], ecx
jmp short loc_535536
loc_535532:
fstp dword ptr [esp + 010h]
loc_535536:
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 020h]
db 0DCh,0C0h ; fadd st(0), st(0)
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 01Ch]
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 024h]
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 01Ch]
fcom dword ptr [esp + 020h]
fnstsw ax
test ah, 041h
jne near ptr loc_5357cc
fcomp dword ptr [esp + 01Ch]
fnstsw ax
test ah, 041h
jne near ptr loc_5357ce
test edx, edx
jne short loc_535591
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535591:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov edi, eax
jne short loc_5355ad
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5355ad:
fld dword ptr [edi + 4]
mov eax, dword ptr [esi + 014h]
test eax, eax
mov ecx, dword ptr [eax]
mov dword ptr [esp + 040h], ecx
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 040h]
mov edx, ecx
fmul dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 044h]
mov dword ptr [esp + 048h], 0
mov dword ptr [esp + 028h], edx
mov edx, dword ptr [esp + 048h]
fst dword ptr [esp + 058h]
fld dword ptr [esp + 044h]
mov dword ptr [esp + 02Ch], ecx
fmul dword ptr [esp + 014h]
mov dword ptr [esp + 030h], edx
lea ecx, [eax + 030h]
fld st(0)
fld dword ptr [esp + 014h]
fmul dword ptr ds:[fZero]
fst dword ptr [esp + 024h]
jne short loc_535609
lea ecx, [esi + 4]
loc_535609:
test eax, eax
fld dword ptr [esp + 058h]
fadd dword ptr [ecx]
fstp dword ptr [esp + 040h]
fxch st(1)
fadd dword ptr [ecx + 4]
fstp dword ptr [esp + 044h]
mov edx, dword ptr [esp + 044h]
fadd dword ptr [ecx + 8]
mov ecx, dword ptr [esp + 040h]
mov dword ptr [esp + 034h], ecx
mov dword ptr [esp + 038h], edx
fstp dword ptr [esp + 048h]
mov ecx, dword ptr [esp + 048h]
fxch st(1)
fstp dword ptr [esp + 058h]
mov dword ptr [esp + 03Ch], ecx
fld dword ptr [esp + 024h]
je short loc_53564e
add eax, 030h
jmp short loc_535651
loc_53564e:
lea eax, [esi + 4]
loc_535651:
fld dword ptr [eax]
fsub dword ptr [esp + 058h]
fstp dword ptr [esp + 04Ch]
mov edx, dword ptr [esp + 04Ch]
fld dword ptr [eax + 4]
mov dword ptr [esp + 040h], edx
fsub st(0), st(2)
fstp dword ptr [esp + 050h]
fld dword ptr [eax + 8]
mov eax, dword ptr [esp + 050h]
fsub st(0), st(1)
mov dword ptr [esp + 044h], eax
fstp dword ptr [esp + 054h]
mov ecx, dword ptr [esp + 054h]
mov dword ptr [esp + 048h], ecx
fstp st(0)
lea ecx, [esp + 028h]
fstp st(0)
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_5356ac
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5356ac:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov edi, eax
jne short loc_5356c8
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5356c8:
mov eax, dword ptr [esi + 014h]
fld dword ptr [esp + 028h]
test eax, eax
fmul dword ptr [eax + 010h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [edi + 014h]
faddp st(1), st(0)
fmul dword ptr [esp + 018h]
fstp dword ptr [esp + 01Ch]
jne short loc_5356fa
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5356fa:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov edi, eax
jne short loc_535716
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535716:
fld dword ptr [esp + 028h]
mov eax, dword ptr [esi + 014h]
fmul dword ptr [edi + 014h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [eax + 010h]
fsubp st(1), st(0)
fmul dword ptr [esp + 018h]
loc_53572d:
test eax, eax
fstp dword ptr [esp + 020h]
jne short loc_535748
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
lea ecx, [esi + 4]
push eax
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535748:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov edi, eax
jne short loc_535764
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535764:
mov eax, dword ptr [esi + 014h]
fld dword ptr [esp + 028h]
test eax, eax
fmul dword ptr [eax + 020h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [edi + 024h]
faddp st(1), st(0)
fmul dword ptr [esp + 010h]
fstp dword ptr [esp + 014h]
jne short loc_535796
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535796:
mov edi, dword ptr [esi + 014h]
test edi, edi
jne short loc_5357b0
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5357b0:
fld dword ptr [esp + 028h]
mov ecx, dword ptr [esi + 014h]
fmul dword ptr [edi + 024h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [ecx + 020h]
fsubp st(1), st(0)
fmul dword ptr [esp + 010h]
jmp near ptr loc_535be4
loc_5357cc:
fstp st(0)
loc_5357ce:
fld dword ptr [esp + 020h]
fcomp dword ptr [esp + 01Ch]
fnstsw ax
test ah, 041h
jne near ptr loc_535998
test edx, edx
jne short loc_5357f8
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5357f8:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov edi, eax
jne short loc_535814
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535814:
fld dword ptr [edi + 014h]
mov eax, dword ptr [esi + 014h]
test eax, eax
mov ecx, dword ptr [eax + 010h]
mov dword ptr [esp + 040h], ecx
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 040h]
mov edx, ecx
fmul dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 044h]
mov dword ptr [esp + 048h], 0
mov dword ptr [esp + 028h], edx
mov edx, dword ptr [esp + 048h]
fst dword ptr [esp + 058h]
fld dword ptr [esp + 044h]
mov dword ptr [esp + 02Ch], ecx
fmul dword ptr [esp + 018h]
mov dword ptr [esp + 030h], edx
lea ecx, [eax + 030h]
fld st(0)
fld dword ptr [esp + 018h]
fmul dword ptr ds:[fZero]
fst dword ptr [esp + 024h]
jne short loc_535871
lea ecx, [esi + 4]
loc_535871:
test eax, eax
fld dword ptr [esp + 058h]
fadd dword ptr [ecx]
fstp dword ptr [esp + 04Ch]
fxch st(1)
fadd dword ptr [ecx + 4]
fstp dword ptr [esp + 050h]
mov edx, dword ptr [esp + 050h]
fadd dword ptr [ecx + 8]
mov ecx, dword ptr [esp + 04Ch]
mov dword ptr [esp + 034h], ecx
mov dword ptr [esp + 038h], edx
fstp dword ptr [esp + 054h]
mov ecx, dword ptr [esp + 054h]
fxch st(1)
fstp dword ptr [esp + 058h]
mov dword ptr [esp + 03Ch], ecx
fld dword ptr [esp + 024h]
je short loc_5358b6
add eax, 030h
jmp short loc_5358b9
loc_5358b6:
lea eax, [esi + 4]
loc_5358b9:
fld dword ptr [eax]
fsub dword ptr [esp + 058h]
fstp dword ptr [esp + 04Ch]
mov edx, dword ptr [esp + 04Ch]
fld dword ptr [eax + 4]
mov dword ptr [esp + 040h], edx
fsub st(0), st(2)
fstp dword ptr [esp + 050h]
fld dword ptr [eax + 8]
mov eax, dword ptr [esp + 050h]
fsub st(0), st(1)
mov dword ptr [esp + 044h], eax
fstp dword ptr [esp + 054h]
mov ecx, dword ptr [esp + 054h]
mov dword ptr [esp + 048h], ecx
fstp st(0)
lea ecx, [esp + 028h]
fstp st(0)
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_535914
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535914:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov edi, eax
jne short loc_535930
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535930:
fld dword ptr [esp + 02Ch]
mov eax, dword ptr [esi + 014h]
test eax, eax
fmul dword ptr [edi + 4]
fld dword ptr [esp + 028h]
fmul dword ptr [eax]
faddp st(1), st(0)
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 01Ch]
jne short loc_535961
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535961:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov edi, eax
jne short loc_53597d
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_53597d:
fld dword ptr [esp + 028h]
mov eax, dword ptr [esi + 014h]
fmul dword ptr [edi + 4]
fld dword ptr [esp + 02Ch]
fmul dword ptr [eax]
fsubp st(1), st(0)
fmul dword ptr [esp + 014h]
jmp near ptr loc_53572d
loc_535998:
test edx, edx
jne short loc_5359af
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5359af:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov edi, eax
jne short loc_5359cb
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5359cb:
fld dword ptr [edi + 024h]
mov eax, dword ptr [esi + 014h]
test eax, eax
mov ecx, dword ptr [eax + 020h]
mov dword ptr [esp + 040h], ecx
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 040h]
mov edx, ecx
fmul dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 044h]
mov dword ptr [esp + 048h], 0
mov dword ptr [esp + 028h], edx
mov edx, dword ptr [esp + 048h]
fst dword ptr [esp + 058h]
fld dword ptr [esp + 044h]
mov dword ptr [esp + 02Ch], ecx
fmul dword ptr [esp + 010h]
mov dword ptr [esp + 030h], edx
lea ecx, [eax + 030h]
fld st(0)
fld dword ptr [esp + 010h]
fmul dword ptr ds:[fZero]
fst dword ptr [esp + 024h]
jne short loc_535a28
lea ecx, [esi + 4]
loc_535a28:
test eax, eax
fld dword ptr [esp + 058h]
fadd dword ptr [ecx]
fstp dword ptr [esp + 04Ch]
fxch st(1)
fadd dword ptr [ecx + 4]
fstp dword ptr [esp + 050h]
mov edx, dword ptr [esp + 050h]
fadd dword ptr [ecx + 8]
mov ecx, dword ptr [esp + 04Ch]
mov dword ptr [esp + 034h], ecx
mov dword ptr [esp + 038h], edx
fstp dword ptr [esp + 054h]
mov ecx, dword ptr [esp + 054h]
fxch st(1)
fstp dword ptr [esp + 058h]
mov dword ptr [esp + 03Ch], ecx
fld dword ptr [esp + 024h]
je short loc_535a6d
add eax, 030h
jmp short loc_535a70
loc_535a6d:
lea eax, [esi + 4]
loc_535a70:
fld dword ptr [eax]
fsub dword ptr [esp + 058h]
fstp dword ptr [esp + 04Ch]
mov edx, dword ptr [esp + 04Ch]
fld dword ptr [eax + 4]
mov dword ptr [esp + 040h], edx
fsub st(0), st(2)
fstp dword ptr [esp + 050h]
fld dword ptr [eax + 8]
mov eax, dword ptr [esp + 050h]
fsub st(0), st(1)
mov dword ptr [esp + 044h], eax
fstp dword ptr [esp + 054h]
mov ecx, dword ptr [esp + 054h]
mov dword ptr [esp + 048h], ecx
fstp st(0)
lea ecx, [esp + 028h]
fstp st(0)
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_535acb
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535acb:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov edi, eax
jne short loc_535ae7
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535ae7:
fld dword ptr [esp + 02Ch]
mov eax, dword ptr [esi + 014h]
test eax, eax
fmul dword ptr [edi + 4]
fld dword ptr [esp + 028h]
fmul dword ptr [eax]
faddp st(1), st(0)
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 01Ch]
jne short loc_535b18
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535b18:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov edi, eax
jne short loc_535b34
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535b34:
fld dword ptr [esp + 028h]
mov eax, dword ptr [esi + 014h]
test eax, eax
fmul dword ptr [edi + 4]
fld dword ptr [esp + 02Ch]
fmul dword ptr [eax]
fsubp st(1), st(0)
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 020h]
jne short loc_535b65
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535b65:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov edi, eax
jne short loc_535b81
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535b81:
fld dword ptr [esp + 02Ch]
mov eax, dword ptr [esi + 014h]
test eax, eax
fmul dword ptr [edi + 014h]
fld dword ptr [esp + 028h]
fmul dword ptr [eax + 010h]
faddp st(1), st(0)
fmul dword ptr [esp + 018h]
fstp dword ptr [esp + 014h]
jne short loc_535bb3
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535bb3:
mov edi, dword ptr [esi + 014h]
test edi, edi
jne short loc_535bcd
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_535bcd:
fld dword ptr [esp + 028h]
mov ecx, dword ptr [esi + 014h]
fmul dword ptr [edi + 014h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [ecx + 010h]
fsubp st(1), st(0)
fmul dword ptr [esp + 018h]
loc_535be4:
fld dword ptr [esp + 028h]
fchs
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 01Ch]
fnstsw ax
test ah, 5
jp short loc_535c05
fchs
loc_535c05:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 014h]
fnstsw ax
test ah, 5
jp short loc_535c1c
fchs
loc_535c1c:
fadd st(0), st(1)
fstp dword ptr [esp + 01Ch]
fstp st(0)
fld dword ptr [esp + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_535c41
fld dword ptr [esp + 020h]
fchs
fstp dword ptr [esp + 020h]
jmp short loc_535c49
loc_535c41:
mov edx, dword ptr [esp + 020h]
mov dword ptr [esp + 020h], edx
loc_535c49:
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_535c58
fchs
loc_535c58:
fadd dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 080h]
mov eax, ecx
fst dword ptr [esp + 020h]
fmul dword ptr [esp + 02Ch]
fst dword ptr [esp + 064h]
fld dword ptr [esp + 05Ch]
fmul dword ptr [esp + 020h]
fld st(0)
fld dword ptr [esp + 020h]
fmul dword ptr ds:[fZero]
fst dword ptr [esp + 020h]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 028h]
fst dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 02Ch]
fst dword ptr [esp + 014h]
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 01Ch]
fst dword ptr [esp + 01Ch]
fstp dword ptr [esp + 054h]
fxch st(1)
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 038h]
fadd st(0), st(1)
fxch st(1)
fstp st(0)
fld dword ptr [esp + 03Ch]
fadd dword ptr [esp + 054h]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 058h]
fsub dword ptr [esp + 064h]
fstp dword ptr [esp + 04Ch]
mov edx, dword ptr [esp + 04Ch]
mov dword ptr [eax], edx
fsub st(0), st(2)
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 060h]
mov edx, dword ptr [esp + 050h]
fsub st(0), st(1)
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 054h]
mov edx, dword ptr [esp + 054h]
fstp st(0)
mov dword ptr [eax + 8], edx
fstp st(0)
mov edx, dword ptr [esp + 01Ch]
fld st(1)
mov eax, dword ptr [esp + 020h]
fld st(1)
mov dword ptr [esp + 06Ch], edx
fld dword ptr [esp + 018h]
mov dword ptr [esp + 078h], eax
fld dword ptr [esp + 014h]
fxch st(1)
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 058h]
fadd dword ptr [esp + 038h]
fld dword ptr [esp + 06Ch]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 058h]
fadd st(0), st(3)
fstp dword ptr [esp + 04Ch]
fadd st(0), st(1)
fstp dword ptr [esp + 050h]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 060h]
fadd dword ptr [esp + 078h]
fstp dword ptr [esp + 054h]
mov edi, dword ptr [esp + 04Ch]
fld st(1)
mov edx, dword ptr [esp + 084h]
fld st(1)
fld dword ptr [esp + 018h]
mov eax, edx
fld dword ptr [esp + 014h]
mov dword ptr [eax], edi
fld dword ptr [esp + 040h]
mov edi, dword ptr [esp + 050h]
fsub st(0), st(2)
mov dword ptr [eax + 4], edi
mov edi, dword ptr [esp + 054h]
mov dword ptr [eax + 8], edi
fstp dword ptr [esp + 058h]
mov eax, dword ptr [esp + 020h]
fld dword ptr [esp + 044h]
mov dword ptr [esp + 06Ch], eax
fsub st(0), st(1)
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [esp + 078h], eax
mov edi, dword ptr [esp + 088h]
fstp st(2)
fstp st(0)
mov eax, edi
fld dword ptr [esp + 048h]
fsub dword ptr [esp + 078h]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 058h]
fadd st(0), st(3)
fstp dword ptr [esp + 04Ch]
mov ebx, dword ptr [esp + 04Ch]
mov dword ptr [eax], ebx
fadd st(0), st(1)
fstp dword ptr [esp + 050h]
mov ebx, dword ptr [esp + 050h]
fstp st(0)
mov dword ptr [eax + 4], ebx
fstp st(0)
fld dword ptr [esp + 060h]
fadd dword ptr [esp + 06Ch]
fstp dword ptr [esp + 054h]
mov ebx, dword ptr [esp + 054h]
fxch st(1)
fstp dword ptr [esp + 064h]
mov dword ptr [eax + 8], ebx
fld dword ptr [esp + 020h]
mov eax, dword ptr [esp + 01Ch]
fld dword ptr [esp + 018h]
mov dword ptr [esp + 078h], eax
fld dword ptr [esp + 014h]
mov ebx, dword ptr [esp + 08Ch]
fld dword ptr [esp + 040h]
mov eax, ebx
fsub st(0), st(2)
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 044h]
fsub st(0), st(1)
fstp st(2)
fstp st(0)
fld dword ptr [esp + 048h]
fsub dword ptr [esp + 078h]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 058h]
fsub dword ptr [esp + 064h]
fstp dword ptr [esp + 04Ch]
fsub st(0), st(2)
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 060h]
fsub st(0), st(1)
fstp dword ptr [esp + 054h]
fstp st(0)
fstp st(0)
mov ebp, dword ptr [esp + 04Ch]
mov dword ptr [eax], ebp
mov ebp, dword ptr [esp + 050h]
mov dword ptr [eax + 4], ebp
mov ebp, dword ptr [esp + 054h]
mov dword ptr [eax + 8], ebp
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_535e74
add eax, 030h
jmp short loc_535e77
loc_535e74:
lea eax, [esi + 4]
loc_535e77:
fld dword ptr [eax + 8]
fst dword ptr [ebx + 8]
fst dword ptr [edi + 8]
pop edi
pop esi
fst dword ptr [edx + 8]
pop ebp
fstp dword ptr [ecx + 8]
pop ebx
add esp, 06Ch
ret 010h
.text ends
end
