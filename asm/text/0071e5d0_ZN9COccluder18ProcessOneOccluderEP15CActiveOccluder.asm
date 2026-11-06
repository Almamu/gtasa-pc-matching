.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z15CalcScreenCoorsRK7CVectorPS_PfS3_:near
extern _ZN7CMatrix10SetRotateXEf:near
extern _ZN7CMatrix10SetRotateYEf:near
extern _ZN7CMatrix10SetRotateZEf:near
extern _ZN7CMatrixD2Ev:near
extern _ZN7CMatrixaSERKS_:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN9COccluder18ProcessLineSegmentEiiP15CActiveOccluder:near
extern _ZmlRK7CMatrixRK7CVector:near
extern _ZmlRK7CMatrixS1_:near
extern __ftol2:near
extern _eh_handler_71e5d0:near
extern fZero:byte
extern unk_858b1c:byte
extern unk_858c48:byte
extern unk_858c84:byte
extern unk_858ca8:byte
extern unk_858fcc:byte
extern unk_858fd8:byte
extern unk_859bbc:byte
extern unk_86d1d8:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_c17044:byte
extern unk_c17048:byte
extern unk_c73ca0:byte
extern unk_c73ca4:byte
extern unk_c73ca8:byte
extern unk_c73cac:byte
extern unk_c73cb0:byte
extern unk_c798e0:byte
extern unk_c798e4:byte
extern unk_c798e8:byte
extern unk_c798ec:byte
extern unk_c798f0:byte
extern unk_c798f4:byte
extern unk_c798f8:byte
extern unk_c798fc:byte
extern unk_c79900:byte
extern unk_c79904:byte
extern unk_c79908:byte
extern unk_c7990c:byte
extern unk_c79910:byte
extern unk_c79914:byte
extern unk_c79918:byte
extern unk_c7991c:byte
extern unk_c79920:byte
extern unk_c79924:byte
extern unk_c79928:byte
extern unk_c7992c:byte
extern unk_c79930:byte
extern unk_c79934:byte
extern unk_c79938:byte
extern unk_c7993c:byte
extern unk_c79940:byte
extern unk_c79948:byte
extern unk_c79950:byte
public _ZN9COccluder18ProcessOneOccluderEP15CActiveOccluder
public loc_71e69c
public loc_71e6a3
public loc_71eaff
public loc_71eb6b
public loc_71eb6d
public loc_71eb7d
public loc_71ebef
public loc_71ebf1
public loc_71ec01
public loc_71ec5f
public loc_71ec61
public loc_71ec71
public loc_71ece3
public loc_71ece5
public loc_71ecf5
public loc_71ed6b
public loc_71ed6d
public loc_71ed7a
public loc_71ed7f
public loc_71eddb
public loc_71eddd
public loc_71f173
public loc_71f1dd
public loc_71f1f9
public loc_71f215
public loc_71f231
public loc_71f253
public loc_71f271
public loc_71f28f
public loc_71f2a9
public loc_71f2cb
public loc_71f2e5
public loc_71f307
public loc_71f321
public loc_71f380
public loc_71f418
public loc_71f42a
public loc_71f48b
public loc_71f4f0
public loc_71f511
public loc_71f59a
public loc_71f5d7
public loc_71f751
public loc_71f892
public loc_71f8e9
public loc_71f93e
public loc_71f940
.text segment byte public use32 'CODE'
_ZN9COccluder18ProcessOneOccluderEP15CActiveOccluder:
push -1
push offset _eh_handler_71e5d0
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 0244h
push esi
push edi
mov edi, dword ptr [esp + 025Ch]
mov esi, ecx
mov byte ptr [edi + 07Ah], 0
movsx eax, word ptr [esi + 4]
movsx ecx, word ptr [esi + 2]
movsx edx, word ptr [esi]
mov dword ptr [esp + 068h], eax
fild dword ptr [esp + 068h]
mov dword ptr [esp + 068h], ecx
fmul dword ptr ds:[unk_858c84]
fild dword ptr [esp + 068h]
mov dword ptr [esp + 068h], edx
fmul dword ptr ds:[unk_858c84]
fild dword ptr [esp + 068h]
fmul dword ptr ds:[unk_858c84]
fstp dword ptr [esp + 8]
mov eax, dword ptr [esp + 8]
mov dword ptr [esp + 04Ch], eax
fstp dword ptr [esp + 0Ch]
mov ecx, dword ptr [esp + 0Ch]
lea eax, [esp + 098h]
push eax
fstp dword ptr [esp + 014h]
mov edx, dword ptr [esp + 014h]
mov dword ptr [esp + 054h], ecx
lea ecx, [esp + 06Ch]
push ecx
mov dword ptr [esp + 05Ch], edx
lea edx, [esp + 054h]
push offset unk_c79940
push edx
call near ptr _Z15CalcScreenCoorsRK7CVectorPS_PfS3_
add esp, 010h
test al, al
je short loc_71e69c
fld dword ptr ds:[unk_c79948]
fcomp dword ptr ds:[unk_86d1d8]
fnstsw ax
test ah, 5
jnp short loc_71e69c
fld dword ptr ds:[unk_c79948]
fcomp dword ptr ds:[unk_858fd8]
fnstsw ax
test ah, 041h
jne short loc_71e6a3
loc_71e69c:
xor al, al
jmp near ptr loc_71f940
loc_71e6a3:
movsx eax, word ptr [esi + 0Ah]
movsx ecx, word ptr [esi + 8]
movsx edx, word ptr [esi + 6]
mov dword ptr [esp + 01Ch], eax
push ebx
push ebp
fild dword ptr [esp + 024h]
mov dword ptr [esp + 024h], ecx
fmul dword ptr ds:[unk_858c84]
fild dword ptr [esp + 024h]
mov dword ptr [esp + 024h], edx
fmul dword ptr ds:[unk_858c84]
fild dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858c84]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fstp st(3)
fstp st(0)
fstp st(0)
fsqrt
fsubr dword ptr ds:[unk_c79948]
call near ptr __ftol2
xor ebx, ebx
mov word ptr [edi + 078h], ax
mov dword ptr [esp + 01BCh], ebx
mov dword ptr [esp + 01C0h], ebx
mov dword ptr [esp + 025Ch], ebx
mov dword ptr [esp + 0204h], ebx
mov dword ptr [esp + 0208h], ebx
mov dword ptr [esp + 0174h], ebx
mov dword ptr [esp + 0178h], ebx
mov dword ptr [esp + 0E4h], ebx
mov dword ptr [esp + 0E8h], ebx
movzx eax, byte ptr [esi + 0Eh]
mov dword ptr [esp + 024h], eax
push ecx
lea ecx, [esp + 0180h]
fild dword ptr [esp + 028h]
mov byte ptr [esp + 0260h], 3
fmul dword ptr ds:[unk_859bbc]
fstp dword ptr [esp]
call near ptr _ZN7CMatrix10SetRotateXEf
movzx ecx, byte ptr [esi + 0Dh]
mov dword ptr [esp + 024h], ecx
push ecx
lea ecx, [esp + 01C8h]
fild dword ptr [esp + 028h]
fmul dword ptr ds:[unk_859bbc]
fstp dword ptr [esp]
call near ptr _ZN7CMatrix10SetRotateYEf
movzx edx, byte ptr [esi + 0Ch]
mov dword ptr [esp + 024h], edx
push ecx
lea ecx, [esp + 0138h]
fild dword ptr [esp + 028h]
fmul dword ptr ds:[unk_859bbc]
fstp dword ptr [esp]
call near ptr _ZN7CMatrix10SetRotateZEf
lea eax, [esp + 017Ch]
push eax
lea ecx, [esp + 01C8h]
push ecx
lea edx, [esp + 0214h]
push edx
call near ptr _ZmlRK7CMatrixS1_
lea ecx, [esp + 0140h]
mov byte ptr [esp + 0268h], 4
push ecx
push eax
lea edx, [esp + 0100h]
push edx
call near ptr _ZmlRK7CMatrixS1_
add esp, 018h
push eax
lea ecx, [esp + 0A8h]
mov byte ptr [esp + 0260h], 5
call near ptr _ZN7CMatrixaSERKS_
lea ecx, [esp + 0ECh]
mov byte ptr [esp + 025Ch], 4
call near ptr _ZN7CMatrixD2Ev
lea ecx, [esp + 020Ch]
mov byte ptr [esp + 025Ch], 3
call near ptr _ZN7CMatrixD2Ev
mov dword ptr ds:[unk_c73ca4], 0497423FEh
mov dword ptr ds:[unk_c73cac], 0497423FEh
mov dword ptr ds:[unk_c73ca0], 0C97423FEh
mov dword ptr ds:[unk_c73ca8], 0C97423FEh
movsx eax, word ptr [esi + 6]
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
fst dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858c84]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_71f42a
movsx ecx, word ptr [esi + 8]
mov dword ptr [esp + 074h], ecx
fild dword ptr [esp + 074h]
fmul dword ptr ds:[unk_858c84]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_71f42a
movsx edx, word ptr [esi + 0Ah]
mov dword ptr [esp + 074h], edx
fild dword ptr [esp + 074h]
fmul dword ptr ds:[unk_858c84]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_71f42a
fstp st(0)
lea eax, [esp + 010h]
fld dword ptr [esp + 024h]
push eax
fmul dword ptr ds:[unk_858c48]
lea ecx, [esp + 0A8h]
push ecx
lea edx, [esp + 030h]
push edx
fstp dword ptr [esp + 020h]
mov dword ptr [esp + 01Ch], ebx
mov dword ptr [esp + 024h], ebx
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 06Ch], ecx
mov edx, dword ptr [eax + 4]
movsx ecx, word ptr [esi + 8]
mov dword ptr [esp + 030h], ecx
mov dword ptr [esp + 070h], edx
mov eax, dword ptr [eax + 8]
fild dword ptr [esp + 030h]
lea edx, [esp + 01Ch]
mov dword ptr [esp + 074h], eax
push edx
fmul dword ptr ds:[unk_858c48]
lea eax, [esp + 0B4h]
push eax
lea ecx, [esp + 03Ch]
push ecx
fstp dword ptr [esp + 028h]
mov dword ptr [esp + 02Ch], ebx
mov dword ptr [esp + 030h], ebx
call near ptr _ZmlRK7CMatrixRK7CVector
mov edx, dword ptr [eax]
mov dword ptr [esp + 04Ch], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 050h], ecx
mov edx, dword ptr [eax + 8]
movsx eax, word ptr [esi + 0Ah]
mov dword ptr [esp + 03Ch], eax
lea ecx, [esp + 028h]
mov dword ptr [esp + 054h], edx
fild dword ptr [esp + 03Ch]
push ecx
lea edx, [esp + 0C0h]
push edx
fmul dword ptr ds:[unk_858c48]
lea eax, [esp + 048h]
push eax
mov dword ptr [esp + 034h], ebx
fstp dword ptr [esp + 03Ch]
mov dword ptr [esp + 038h], ebx
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, eax
mov edx, dword ptr [ecx]
fld dword ptr [esp + 08Ch]
fchs
mov dword ptr [esp + 06Ch], edx
mov edx, dword ptr [ecx + 4]
fld dword ptr [esp + 088h]
mov ecx, dword ptr [ecx + 8]
fchs
fld dword ptr [esp + 084h]
mov dword ptr [esp + 070h], edx
mov edx, dword ptr [esp + 084h]
fchs
fstp dword ptr [esp + 0ACh]
mov dword ptr [esp + 074h], ecx
mov ecx, dword ptr [esp + 088h]
mov dword ptr [esp + 0110h], edx
fstp dword ptr [esp + 0B0h]
mov edx, dword ptr [esp + 08Ch]
mov dword ptr [esp + 0114h], ecx
fstp dword ptr [esp + 0B4h]
mov ecx, dword ptr [esp + 0ACh]
mov dword ptr [esp + 0118h], edx
mov edx, dword ptr [esp + 0B0h]
mov dword ptr [esp + 011Ch], ecx
mov ecx, dword ptr [esp + 0B4h]
add esp, 024h
mov dword ptr [esp + 0FCh], edx
fld dword ptr [esp + 03Ch]
mov edx, dword ptr [esp + 034h]
fchs
mov dword ptr [esp + 0100h], ecx
fld dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 038h]
fchs
mov dword ptr [esp + 0104h], edx
fld dword ptr [esp + 034h]
mov edx, dword ptr [esp + 03Ch]
fchs
mov dword ptr [esp + 0108h], ecx
fstp dword ptr [esp + 094h]
mov ecx, dword ptr [esp + 094h]
mov dword ptr [esp + 010Ch], edx
fstp dword ptr [esp + 098h]
mov edx, dword ptr [esp + 098h]
mov dword ptr [esp + 0110h], ecx
fstp dword ptr [esp + 09Ch]
mov ecx, dword ptr [esp + 09Ch]
fld dword ptr [esp + 050h]
mov dword ptr [esp + 0114h], edx
mov edx, dword ptr [eax]
fchs
fld dword ptr [esp + 04Ch]
mov dword ptr [esp + 0118h], ecx
mov ecx, dword ptr [eax + 4]
fchs
fld dword ptr [esp + 048h]
mov dword ptr [esp + 011Ch], edx
mov edx, dword ptr [eax + 8]
fchs
fstp dword ptr [esp + 028h]
mov eax, dword ptr [esp + 028h]
mov dword ptr [esp + 0120h], ecx
fstp dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [esp + 012Ch], ecx
mov ecx, dword ptr ds:[unk_b6f03c]
fstp dword ptr [esp + 030h]
cmp ecx, ebx
mov dword ptr [esp + 0124h], edx
mov edx, dword ptr [esp + 030h]
mov dword ptr [esp + 0128h], eax
mov dword ptr [esp + 0130h], edx
lea eax, [ecx + 030h]
jne short loc_71eaff
mov eax, offset unk_b6f02c
loc_71eaff:
fld dword ptr [esp + 060h]
fadd dword ptr [esp + 054h]
fst dword ptr [esp + 078h]
fld st(0)
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 064h]
fst dword ptr [esp + 024h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 068h]
fst dword ptr [esp + 074h]
fstp dword ptr [esp + 084h]
fxch st(1)
fsub dword ptr [eax]
fstp dword ptr [esp + 010h]
fsub dword ptr [eax + 4]
fld dword ptr [esp + 084h]
fsub dword ptr [eax + 8]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 060h]
fxch st(2)
fmul dword ptr [esp + 064h]
faddp st(2), st(0)
fmul dword ptr [esp + 068h]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_71eb6b
mov eax, 1
jmp short loc_71eb6d
loc_71eb6b:
xor eax, eax
loc_71eb6d:
cmp ecx, ebx
mov byte ptr [esp + 040h], al
lea eax, [ecx + 030h]
jne short loc_71eb7d
mov eax, offset unk_b6f02c
loc_71eb7d:
fld dword ptr [esp + 088h]
fadd dword ptr [esp + 054h]
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 08Ch]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 090h]
fstp dword ptr [esp + 084h]
fxch st(1)
fsub dword ptr [eax]
fstp dword ptr [esp + 010h]
fsub dword ptr [eax + 4]
fld dword ptr [esp + 084h]
fsub dword ptr [eax + 8]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 088h]
fxch st(1)
fmul dword ptr [esp + 090h]
faddp st(1), st(0)
fxch st(1)
fmul dword ptr [esp + 08Ch]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_71ebef
mov eax, 1
jmp short loc_71ebf1
loc_71ebef:
xor eax, eax
loc_71ebf1:
cmp ecx, ebx
mov byte ptr [esp + 041h], al
lea eax, [ecx + 030h]
jne short loc_71ec01
mov eax, offset unk_b6f02c
loc_71ec01:
fld dword ptr [esp + 034h]
fadd dword ptr [esp + 054h]
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 038h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 084h]
fxch st(1)
fsub dword ptr [eax]
fstp dword ptr [esp + 010h]
fsub dword ptr [eax + 4]
fld dword ptr [esp + 084h]
fsub dword ptr [eax + 8]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 034h]
fxch st(2)
fmul dword ptr [esp + 038h]
faddp st(2), st(0)
fmul dword ptr [esp + 03Ch]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_71ec5f
mov eax, 1
jmp short loc_71ec61
loc_71ec5f:
xor eax, eax
loc_71ec61:
cmp ecx, ebx
mov byte ptr [esp + 042h], al
lea eax, [ecx + 030h]
jne short loc_71ec71
mov eax, offset unk_b6f02c
loc_71ec71:
fld dword ptr [esp + 094h]
fadd dword ptr [esp + 054h]
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 098h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 09Ch]
fstp dword ptr [esp + 084h]
fxch st(1)
fsub dword ptr [eax]
fstp dword ptr [esp + 010h]
fsub dword ptr [eax + 4]
fld dword ptr [esp + 084h]
fsub dword ptr [eax + 8]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 094h]
fxch st(1)
fmul dword ptr [esp + 09Ch]
faddp st(1), st(0)
fxch st(1)
fmul dword ptr [esp + 098h]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_71ece3
mov eax, 1
jmp short loc_71ece5
loc_71ece3:
xor eax, eax
loc_71ece5:
cmp ecx, ebx
mov byte ptr [esp + 043h], al
lea eax, [ecx + 030h]
jne short loc_71ecf5
mov eax, offset unk_b6f02c
loc_71ecf5:
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 011Ch]
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 0120h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 0124h]
fstp dword ptr [esp + 084h]
fxch st(1)
fsub dword ptr [eax]
fstp dword ptr [esp + 010h]
fsub dword ptr [eax + 4]
fld dword ptr [esp + 084h]
fsub dword ptr [eax + 8]
fld dword ptr [esp + 0124h]
fmul st(0), st(1)
fxch st(2)
fmul dword ptr [esp + 0120h]
faddp st(2), st(0)
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 011Ch]
faddp st(2), st(0)
fxch st(1)
fcomp dword ptr ds:[fZero]
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_71ed6b
mov eax, 1
jmp short loc_71ed6d
loc_71ed6b:
xor eax, eax
loc_71ed6d:
cmp ecx, ebx
mov byte ptr [esp + 044h], al
je short loc_71ed7a
add ecx, 030h
jmp short loc_71ed7f
loc_71ed7a:
mov ecx, offset unk_b6f02c
loc_71ed7f:
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 030h]
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 02Ch]
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 054h]
fstp dword ptr [esp + 07Ch]
fxch st(1)
fsub dword ptr [ecx + 8]
fstp dword ptr [esp + 06Ch]
fsub dword ptr [ecx + 4]
fld dword ptr [esp + 07Ch]
fsub dword ptr [ecx]
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 06Ch]
fld dword ptr [esp + 02Ch]
fmul st(0), st(3)
faddp st(1), st(0)
fxch st(1)
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_71eddb
mov eax, 1
jmp short loc_71eddd
loc_71eddb:
xor eax, eax
loc_71eddd:
fld dword ptr [esp + 074h]
mov byte ptr [esp + 045h], al
fld dword ptr [esp + 024h]
fxch st(2)
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 03Ch]
fadd st(0), st(1)
fstp dword ptr [esp + 06Ch]
fld dword ptr [esp + 038h]
fadd st(0), st(2)
fstp dword ptr [esp + 020h]
fstp st(1)
fstp st(0)
fld dword ptr [esp + 010h]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 06Ch]
fld dword ptr [esp + 04Ch]
fadd dword ptr [esp + 020h]
fld dword ptr [esp + 010h]
fadd dword ptr [esp + 048h]
fstp dword ptr [esp + 010h]
mov eax, dword ptr [esp + 010h]
mov dword ptr ds:[unk_c798e0], eax
fstp dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 014h]
mov dword ptr ds:[unk_c798e4], ecx
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
fld dword ptr [esp + 05Ch]
mov dword ptr ds:[unk_c798e8], edx
fsub dword ptr [esp + 068h]
fst dword ptr [esp + 020h]
fld dword ptr [esp + 058h]
fsub dword ptr [esp + 064h]
fld st(0)
fld dword ptr [esp + 054h]
fsub dword ptr [esp + 060h]
fst dword ptr [esp + 06Ch]
fld dword ptr [esp + 03Ch]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 038h]
fadd st(0), st(2)
fstp dword ptr [esp + 01Ch]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 010h]
fstp st(0)
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 020h]
fld dword ptr [esp + 04Ch]
fadd dword ptr [esp + 01Ch]
fld dword ptr [esp + 010h]
fadd dword ptr [esp + 048h]
fstp dword ptr [esp + 010h]
mov eax, dword ptr [esp + 010h]
mov dword ptr ds:[unk_c798ec], eax
fstp dword ptr [esp + 014h]
mov eax, dword ptr [esp + 078h]
mov ecx, dword ptr [esp + 014h]
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
fld dword ptr [esp + 074h]
mov dword ptr [esp + 010h], eax
fld dword ptr [esp + 024h]
mov dword ptr ds:[unk_c798f0], ecx
fxch st(1)
mov dword ptr ds:[unk_c798f4], edx
fsub dword ptr [esp + 03Ch]
fstp dword ptr [esp + 01Ch]
fsub dword ptr [esp + 038h]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 034h]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 01Ch]
fld dword ptr [esp + 04Ch]
fadd dword ptr [esp + 020h]
fld dword ptr [esp + 010h]
fadd dword ptr [esp + 048h]
fstp dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 010h]
mov dword ptr ds:[unk_c798f8], ecx
fstp dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 06Ch]
mov edx, dword ptr [esp + 014h]
fstp dword ptr [esp + 018h]
mov eax, dword ptr [esp + 018h]
fld st(1)
mov dword ptr [esp + 010h], ecx
fld st(1)
mov dword ptr ds:[unk_c798fc], edx
fxch st(1)
mov dword ptr ds:[unk_c79900], eax
fsub dword ptr [esp + 03Ch]
fstp dword ptr [esp + 01Ch]
fsub dword ptr [esp + 038h]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 034h]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 01Ch]
fld dword ptr [esp + 04Ch]
fadd dword ptr [esp + 020h]
fld dword ptr [esp + 010h]
fadd dword ptr [esp + 048h]
fstp dword ptr [esp + 010h]
mov edx, dword ptr [esp + 010h]
mov dword ptr ds:[unk_c79904], edx
fstp dword ptr [esp + 014h]
mov edx, dword ptr [esp + 078h]
mov eax, dword ptr [esp + 014h]
fstp dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 018h]
fld dword ptr [esp + 074h]
mov dword ptr [esp + 010h], edx
fld dword ptr [esp + 024h]
mov dword ptr ds:[unk_c79908], eax
fld dword ptr [esp + 03Ch]
mov dword ptr ds:[unk_c7990c], ecx
fadd st(0), st(2)
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 038h]
fadd st(0), st(1)
fstp dword ptr [esp + 020h]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 010h]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 050h]
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 04Ch]
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 048h]
fstp dword ptr [esp + 010h]
mov eax, dword ptr [esp + 010h]
mov dword ptr ds:[unk_c79910], eax
fstp dword ptr [esp + 014h]
mov eax, dword ptr [esp + 06Ch]
mov ecx, dword ptr [esp + 014h]
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
fld st(1)
mov dword ptr [esp + 010h], eax
fld st(1)
mov dword ptr ds:[unk_c79914], ecx
fld dword ptr [esp + 03Ch]
mov dword ptr ds:[unk_c79918], edx
fadd st(0), st(2)
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 038h]
fadd st(0), st(1)
fstp dword ptr [esp + 020h]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 010h]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 010h]
xor ebx, ebx
fld dword ptr [esp + 01Ch]
xor ebp, ebp
fsub dword ptr [esp + 050h]
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 04Ch]
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 048h]
fstp dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 010h]
mov dword ptr ds:[unk_c7991c], ecx
fstp dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 078h]
mov edx, dword ptr [esp + 014h]
fstp dword ptr [esp + 018h]
mov eax, dword ptr [esp + 018h]
fld dword ptr [esp + 074h]
mov dword ptr [esp + 010h], ecx
fld dword ptr [esp + 024h]
mov dword ptr ds:[unk_c79920], edx
fxch st(1)
mov dword ptr ds:[unk_c79924], eax
fsub dword ptr [esp + 03Ch]
fstp dword ptr [esp + 01Ch]
fsub dword ptr [esp + 038h]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 034h]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 050h]
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 04Ch]
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 048h]
fstp dword ptr [esp + 010h]
mov edx, dword ptr [esp + 010h]
mov dword ptr ds:[unk_c79928], edx
fstp dword ptr [esp + 014h]
mov eax, dword ptr [esp + 014h]
mov dword ptr ds:[unk_c7992c], eax
fstp dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 018h]
fxch st(1)
mov dword ptr ds:[unk_c79930], ecx
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 06Ch]
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 03Ch]
fstp dword ptr [esp + 01Ch]
fxch st(1)
fsub dword ptr [esp + 038h]
fstp dword ptr [esp + 020h]
fsub dword ptr [esp + 034h]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 050h]
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 04Ch]
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 048h]
fstp dword ptr [esp + 010h]
mov edx, dword ptr [esp + 010h]
mov dword ptr ds:[unk_c79934], edx
fstp dword ptr [esp + 014h]
mov eax, dword ptr [esp + 014h]
mov dword ptr ds:[unk_c79938], eax
fstp dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 018h]
mov dword ptr ds:[unk_c7993c], ecx
loc_71f173:
lea edx, [ebp + unk_c798e0]
mov eax, dword ptr [edx]
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 010h], eax
lea eax, [esp + 0A0h]
push eax
mov dword ptr [esp + 018h], ecx
lea ecx, [esp + 074h]
mov dword ptr [esp + 01Ch], edx
push ecx
lea edx, [ebp + unk_c79950]
push edx
lea eax, [esp + 01Ch]
push eax
call near ptr _Z15CalcScreenCoorsRK7CVectorPS_PfS3_
add esp, 010h
mov byte ptr [ebx + unk_c73cb0], al
add ebp, 0Ch
inc ebx
cmp ebp, 060h
jl short loc_71f173
mov cl, byte ptr [esp + 042h]
mov bl, byte ptr [esp + 040h]
xor cl, bl
je short loc_71f1dd
push edi
push 4
push 0
mov ecx, esi
call near ptr _ZN9COccluder18ProcessLineSegmentEiiP15CActiveOccluder
test al, al
jne near ptr loc_71f8e9
loc_71f1dd:
mov dl, byte ptr [esp + 043h]
xor dl, bl
je short loc_71f1f9
push edi
push 6
push 2
mov ecx, esi
call near ptr _ZN9COccluder18ProcessLineSegmentEiiP15CActiveOccluder
test al, al
jne near ptr loc_71f8e9
loc_71f1f9:
mov al, byte ptr [esp + 044h]
xor al, bl
je short loc_71f215
push edi
push 2
push 0
mov ecx, esi
call near ptr _ZN9COccluder18ProcessLineSegmentEiiP15CActiveOccluder
test al, al
jne near ptr loc_71f8e9
loc_71f215:
mov cl, byte ptr [esp + 045h]
xor cl, bl
je short loc_71f231
push edi
push 6
push 4
mov ecx, esi
call near ptr _ZN9COccluder18ProcessLineSegmentEiiP15CActiveOccluder
test al, al
jne near ptr loc_71f8e9
loc_71f231:
mov bl, byte ptr [esp + 041h]
mov al, byte ptr [esp + 042h]
mov dl, bl
xor dl, al
je short loc_71f253
push edi
push 5
push 1
mov ecx, esi
call near ptr _ZN9COccluder18ProcessLineSegmentEiiP15CActiveOccluder
test al, al
jne near ptr loc_71f8e9
loc_71f253:
mov cl, byte ptr [esp + 043h]
mov al, bl
xor al, cl
je short loc_71f271
push edi
push 7
push 3
mov ecx, esi
call near ptr _ZN9COccluder18ProcessLineSegmentEiiP15CActiveOccluder
test al, al
jne near ptr loc_71f8e9
loc_71f271:
mov al, byte ptr [esp + 044h]
mov cl, bl
xor cl, al
je short loc_71f28f
push edi
push 3
push 1
mov ecx, esi
call near ptr _ZN9COccluder18ProcessLineSegmentEiiP15CActiveOccluder
test al, al
jne near ptr loc_71f8e9
loc_71f28f:
xor bl, byte ptr [esp + 045h]
je short loc_71f2a9
push edi
push 7
push 5
mov ecx, esi
call near ptr _ZN9COccluder18ProcessLineSegmentEiiP15CActiveOccluder
test al, al
jne near ptr loc_71f8e9
loc_71f2a9:
mov bl, byte ptr [esp + 044h]
mov al, byte ptr [esp + 042h]
mov dl, bl
xor dl, al
je short loc_71f2cb
push edi
push 1
push 0
mov ecx, esi
call near ptr _ZN9COccluder18ProcessLineSegmentEiiP15CActiveOccluder
test al, al
jne near ptr loc_71f8e9
loc_71f2cb:
xor bl, byte ptr [esp + 043h]
je short loc_71f2e5
push edi
push 3
push 2
mov ecx, esi
call near ptr _ZN9COccluder18ProcessLineSegmentEiiP15CActiveOccluder
test al, al
jne near ptr loc_71f8e9
loc_71f2e5:
mov bl, byte ptr [esp + 045h]
mov cl, byte ptr [esp + 043h]
mov al, bl
xor al, cl
je short loc_71f307
push edi
push 7
push 6
mov ecx, esi
call near ptr _ZN9COccluder18ProcessLineSegmentEiiP15CActiveOccluder
test al, al
jne near ptr loc_71f8e9
loc_71f307:
xor bl, byte ptr [esp + 042h]
je short loc_71f321
push edi
push 5
push 4
mov ecx, esi
call near ptr _ZN9COccluder18ProcessLineSegmentEiiP15CActiveOccluder
test al, al
jne near ptr loc_71f8e9
loc_71f321:
fld dword ptr ds:[unk_c73ca8]
fsub dword ptr ds:[unk_c73cac]
fild dword ptr ds:[unk_c17044]
fmul dword ptr ds:[unk_858fcc]
fcompp
fnstsw ax
test ah, 041h
je near ptr loc_71f8e9
fld dword ptr ds:[unk_c73ca0]
fsub dword ptr ds:[unk_c73ca4]
fild dword ptr ds:[unk_c17048]
fmul dword ptr ds:[unk_858b1c]
fcompp
fnstsw ax
test ah, 041h
je near ptr loc_71f8e9
mov byte ptr [edi + 07Bh], 0
xor esi, esi
lea ebp, [esp + 0ECh]
jmp short loc_71f380
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_71f380:
mov al, byte ptr [esp + esi*1 + 040h]
test al, al
je near ptr loc_71f418
mov ecx, ebp
mov edx, dword ptr [ecx]
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 050h], ecx
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 05Ch]
mov dword ptr [esp + 04Ch], eax
mov dword ptr [esp + 048h], edx
lea ecx, [esp + 048h]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 04Ch]
fadd dword ptr [esp + 058h]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 048h]
fadd dword ptr [esp + 054h]
fstp dword ptr [esp + 010h]
call near ptr _ZN7CVector9NormaliseEv
movsx eax, byte ptr [edi + 07Bh]
fld dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 048h]
lea edx, [eax + eax*2]
lea eax, [edi + edx*4 + 07Ch]
mov dword ptr [eax], ecx
mov edx, dword ptr [esp + 04Ch]
mov dword ptr [eax + 4], edx
mov ecx, dword ptr [esp + 050h]
mov dword ptr [eax + 8], ecx
movsx edx, byte ptr [edi + 07Bh]
fmul dword ptr [esp + 048h]
fld dword ptr [esp + 04Ch]
fmul dword ptr [esp + 01Ch]
faddp st(1), st(0)
fld dword ptr [esp + 050h]
fmul dword ptr [esp + 020h]
faddp st(1), st(0)
fstp dword ptr [edi + edx*4 + 0A0h]
inc byte ptr [edi + 07Bh]
loc_71f418:
inc esi
add ebp, 0Ch
cmp esi, 6
jl near ptr loc_71f380
jmp near ptr loc_71f892
loc_71f42a:
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
movsx eax, word ptr [esi + 8]
jp short loc_71f48b
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
lea ecx, [esp + 028h]
push ecx
lea edx, [esp + 0A8h]
fmul dword ptr ds:[unk_858c48]
push edx
lea eax, [esp + 084h]
push eax
fstp dword ptr [esp + 034h]
mov dword ptr [esp + 038h], 0
mov dword ptr [esp + 03Ch], 0
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 06Ch], ecx
movsx ecx, word ptr [esi + 0Ah]
mov dword ptr [esp + 028h], ecx
fild dword ptr [esp + 028h]
jmp short loc_71f4f0
loc_71f48b:
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858c84]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_71f511
fld dword ptr [esp + 024h]
lea ecx, [esp + 028h]
fmul dword ptr ds:[unk_858c48]
push ecx
lea edx, [esp + 0A8h]
push edx
lea eax, [esp + 084h]
fstp dword ptr [esp + 034h]
push eax
mov dword ptr [esp + 034h], 0
mov dword ptr [esp + 03Ch], 0
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 06Ch], ecx
movsx ecx, word ptr [esi + 0Ah]
mov dword ptr [esp + 028h], ecx
fild dword ptr [esp + 028h]
loc_71f4f0:
mov edx, dword ptr [eax + 4]
fmul dword ptr ds:[unk_858c48]
mov dword ptr [esp + 070h], edx
mov eax, dword ptr [eax + 8]
fstp dword ptr [esp + 03Ch]
mov dword ptr [esp + 034h], 0
jmp near ptr loc_71f59a
loc_71f511:
movsx eax, word ptr [esi + 0Ah]
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858c84]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp near ptr loc_71f5d7
fld dword ptr [esp + 024h]
lea ecx, [esp + 028h]
fmul dword ptr ds:[unk_858c48]
push ecx
lea edx, [esp + 0A8h]
push edx
lea eax, [esp + 084h]
fstp dword ptr [esp + 034h]
push eax
mov dword ptr [esp + 034h], 0
mov dword ptr [esp + 03Ch], 0
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 06Ch], ecx
movsx ecx, word ptr [esi + 8]
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 028h], ecx
mov dword ptr [esp + 070h], edx
mov eax, dword ptr [eax + 8]
fild dword ptr [esp + 028h]
mov dword ptr [esp + 03Ch], 0
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 034h]
loc_71f59a:
lea edx, [esp + 034h]
mov dword ptr [esp + 074h], eax
push edx
lea eax, [esp + 0B4h]
lea ecx, [esp + 08Ch]
push eax
push ecx
mov dword ptr [esp + 044h], 0
call near ptr _ZmlRK7CMatrixRK7CVector
mov edx, dword ptr [eax]
mov dword ptr [esp + 04Ch], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 050h], ecx
mov edx, dword ptr [eax + 8]
add esp, 018h
mov dword ptr [esp + 03Ch], edx
loc_71f5d7:
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 068h]
fst dword ptr [esp + 01Ch]
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 064h]
fst dword ptr [esp + 020h]
fld dword ptr [esp + 060h]
fadd dword ptr [esp + 054h]
fst dword ptr [esp + 078h]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 03Ch]
fadd dword ptr [esp + 01Ch]
fld dword ptr [esp + 038h]
fadd dword ptr [esp + 020h]
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 028h]
mov eax, dword ptr [esp + 028h]
mov dword ptr ds:[unk_c798e0], eax
fstp dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr ds:[unk_c798e4], ecx
fstp dword ptr [esp + 030h]
mov edx, dword ptr [esp + 030h]
fld dword ptr [esp + 05Ch]
mov dword ptr ds:[unk_c798e8], edx
fsub dword ptr [esp + 068h]
fst dword ptr [esp + 01Ch]
fld dword ptr [esp + 058h]
fsub dword ptr [esp + 064h]
fst dword ptr [esp + 020h]
fld dword ptr [esp + 054h]
fsub dword ptr [esp + 060h]
fst dword ptr [esp + 06Ch]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 03Ch]
fadd dword ptr [esp + 01Ch]
fld dword ptr [esp + 038h]
fadd dword ptr [esp + 020h]
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 028h]
mov eax, dword ptr [esp + 028h]
mov dword ptr ds:[unk_c798ec], eax
fstp dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 06Ch]
mov ecx, dword ptr [esp + 02Ch]
fstp dword ptr [esp + 030h]
mov edx, dword ptr [esp + 030h]
fxch st(1)
mov dword ptr [esp + 028h], eax
fstp dword ptr [esp + 01Ch]
mov dword ptr ds:[unk_c798f0], ecx
mov dword ptr ds:[unk_c798f4], edx
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 03Ch]
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 038h]
fld dword ptr [esp + 028h]
fsub dword ptr [esp + 034h]
fstp dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 028h]
mov dword ptr ds:[unk_c798f8], ecx
mov ecx, dword ptr [esp + 078h]
fstp dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 02Ch]
fstp dword ptr [esp + 030h]
mov eax, dword ptr [esp + 030h]
fxch st(1)
mov dword ptr [esp + 028h], ecx
fstp dword ptr [esp + 01Ch]
mov dword ptr ds:[unk_c798fc], edx
mov dword ptr ds:[unk_c79900], eax
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 03Ch]
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 038h]
fld dword ptr [esp + 028h]
fsub dword ptr [esp + 034h]
fstp dword ptr [esp + 028h]
mov edx, dword ptr [esp + 028h]
mov dword ptr ds:[unk_c79904], edx
fstp dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 02Ch]
mov dword ptr ds:[unk_c79908], eax
fstp dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 030h]
mov dword ptr ds:[unk_c7990c], ecx
xor ebp, ebp
loc_71f751:
lea edx, [ebp + unk_c798e0]
mov eax, dword ptr [edx]
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 028h], eax
lea eax, [esp + 0A0h]
push eax
mov dword ptr [esp + 030h], ecx
lea ecx, [esp + 074h]
mov dword ptr [esp + 034h], edx
push ecx
lea edx, [ebp + unk_c79950]
push edx
lea eax, [esp + 034h]
push eax
call near ptr _Z15CalcScreenCoorsRK7CVectorPS_PfS3_
add esp, 010h
mov byte ptr [ebx + unk_c73cb0], al
add ebp, 0Ch
inc ebx
cmp ebp, 030h
jl short loc_71f751
push edi
push 1
push 0
mov ecx, esi
call near ptr _ZN9COccluder18ProcessLineSegmentEiiP15CActiveOccluder
test al, al
jne near ptr loc_71f8e9
push edi
push 2
push 1
mov ecx, esi
call near ptr _ZN9COccluder18ProcessLineSegmentEiiP15CActiveOccluder
test al, al
jne near ptr loc_71f8e9
push edi
push 3
push 2
mov ecx, esi
call near ptr _ZN9COccluder18ProcessLineSegmentEiiP15CActiveOccluder
test al, al
jne near ptr loc_71f8e9
push edi
push 0
push 3
mov ecx, esi
call near ptr _ZN9COccluder18ProcessLineSegmentEiiP15CActiveOccluder
test al, al
jne near ptr loc_71f8e9
fld dword ptr ds:[unk_c73ca8]
fsub dword ptr ds:[unk_c73cac]
fild dword ptr ds:[unk_c17044]
fmul dword ptr ds:[unk_858b1c]
fcompp
fnstsw ax
test ah, 041h
je near ptr loc_71f8e9
fld dword ptr ds:[unk_c73ca0]
fsub dword ptr ds:[unk_c73ca4]
fild dword ptr ds:[unk_c17048]
fmul dword ptr ds:[unk_858ca8]
fcompp
fnstsw ax
test ah, 041h
je near ptr loc_71f8e9
lea ecx, [esp + 034h]
push ecx
lea edx, [esp + 064h]
push edx
lea eax, [esp + 018h]
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 010h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 054h]
mov edx, dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
mov eax, dword ptr [esp + 014h]
fmul dword ptr [esp + 058h]
lea ecx, [edi + 07Ch]
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 018h]
faddp st(1), st(0)
mov dword ptr [ecx + 4], eax
fld dword ptr [esp + 018h]
mov dword ptr [ecx + 8], edx
fmul dword ptr [esp + 05Ch]
mov byte ptr [edi + 07Bh], 1
faddp st(1), st(0)
fstp dword ptr [edi + 0A0h]
loc_71f892:
lea ecx, [esp + 0A4h]
mov byte ptr [esp + 025Ch], 2
call near ptr _ZN7CMatrixD2Ev
lea ecx, [esp + 0134h]
mov byte ptr [esp + 025Ch], 1
call near ptr _ZN7CMatrixD2Ev
lea ecx, [esp + 01C4h]
mov byte ptr [esp + 025Ch], 0
call near ptr _ZN7CMatrixD2Ev
lea ecx, [esp + 017Ch]
mov dword ptr [esp + 025Ch], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
mov al, 1
jmp short loc_71f93e
loc_71f8e9:
lea ecx, [esp + 0A4h]
mov byte ptr [esp + 025Ch], 2
call near ptr _ZN7CMatrixD2Ev
lea ecx, [esp + 0134h]
mov byte ptr [esp + 025Ch], 1
call near ptr _ZN7CMatrixD2Ev
lea ecx, [esp + 01C4h]
mov byte ptr [esp + 025Ch], 0
call near ptr _ZN7CMatrixD2Ev
lea ecx, [esp + 017Ch]
mov dword ptr [esp + 025Ch], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
xor al, al
loc_71f93e:
pop ebp
pop ebx
loc_71f940:
mov ecx, dword ptr [esp + 024Ch]
pop edi
pop esi
mov dword ptr fs:[0], ecx
add esp, 0250h
ret 4
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
