.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__Add:near
extern CVector__Magnitude:near
extern CVector__Scale_0:near
extern CVector__Sub:near
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN7CVector9NormaliseEv:near
extern fOne:byte
extern fZero:byte
extern sub_411590:near
extern unk_858b88:byte
extern unk_858bfc:byte
public sub_416ba0
public loc_416e4e
public loc_416e8a
public loc_416ed8
public loc_416f50
public loc_416f96
public loc_416fde
public loc_41705d
public loc_4170dc
public loc_41711b
public loc_417186
public loc_4171aa
public loc_417234
public loc_417273
public loc_4172e7
public loc_417322
public loc_41735d
public loc_417364
public loc_417386
public loc_417392
public loc_417396
public loc_417462
.text segment byte public use32 'CODE'
sub_416ba0:
sub esp, 0138h
mov eax, dword ptr [esp + 0148h]
movsx ecx, word ptr [eax]
movsx edx, word ptr [eax + 2]
mov dword ptr [esp + 8], ecx
movsx ecx, word ptr [eax + 4]
fild dword ptr [esp + 8]
mov dword ptr [esp + 8], edx
movsx edx, word ptr [eax + 6]
fmul dword ptr ds:[unk_858bfc]
push ebx
fstp dword ptr [esp + 06Ch]
push ebp
fild dword ptr [esp + 010h]
mov dword ptr [esp + 010h], ecx
push esi
mov esi, dword ptr [esp + 0148h]
fmul dword ptr ds:[unk_858bfc]
push edi
fstp dword ptr [esp + 07Ch]
fild dword ptr [esp + 018h]
mov dword ptr [esp + 018h], edx
fmul dword ptr ds:[unk_858bfc]
fstp dword ptr [esp + 080h]
fld dword ptr [esp + 080h]
fmul dword ptr [esi + 8]
fld dword ptr [esp + 07Ch]
fmul dword ptr [esi + 4]
faddp st(1), st(0)
fld dword ptr [esp + 078h]
fmul dword ptr [esi]
faddp st(1), st(0)
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858b88]
fsubp st(1), st(0)
fst dword ptr [esp + 058h]
fabs
fst dword ptr [esp + 0B0h]
fcomp dword ptr [esi + 0Ch]
fnstsw ax
test ah, 041h
je near ptr loc_417462
fld dword ptr [esp + 058h]
mov eax, dword ptr [esp + 0160h]
fmul dword ptr [esp + 058h]
fst dword ptr [esp + 064h]
fcomp dword ptr [eax]
fnstsw ax
test ah, 041h
je near ptr loc_417462
mov ebp, dword ptr [esp + 0154h]
movzx eax, word ptr [ebp]
mov edi, dword ptr [esp + 0150h]
lea ecx, [eax + eax*2]
lea edx, [edi + ecx*2]
push edx
lea eax, [esp + 040h]
push eax
call near ptr sub_411590
movzx eax, word ptr [ebp + 2]
lea ecx, [eax + eax*2]
lea edx, [edi + ecx*2]
push edx
lea eax, [esp + 054h]
push eax
call near ptr sub_411590
movzx eax, word ptr [ebp + 4]
lea ecx, [eax + eax*2]
lea edx, [edi + ecx*2]
push edx
lea eax, [esp + 03Ch]
push eax
call near ptr sub_411590
lea ecx, [esp + 090h]
fld dword ptr [esp + 060h]
push ecx
fsub dword ptr [esp + 058h]
lea edx, [esp + 084h]
push edx
lea eax, [esp + 0BCh]
fst dword ptr [esp + 0D4h]
push eax
fld dword ptr [esp + 070h]
fsub dword ptr [esp + 064h]
fst dword ptr [esp + 0CCh]
fld dword ptr [esp + 074h]
fsub dword ptr [esp + 068h]
fst dword ptr [esp + 0D0h]
fstp dword ptr [esp + 094h]
fld st(1)
fmul st(0), st(2)
fld dword ptr [esp + 094h]
fmul dword ptr [esp + 094h]
faddp st(1), st(0)
fld st(1)
fmul st(0), st(2)
faddp st(1), st(0)
fsqrt
fstp dword ptr [esp + 034h]
fld dword ptr ds:[fOne]
fdiv dword ptr [esp + 034h]
fstp dword ptr [esp + 038h]
fxch st(1)
fmul dword ptr [esp + 038h]
fstp dword ptr [esp + 08Ch]
fmul dword ptr [esp + 038h]
fstp dword ptr [esp + 090h]
fld dword ptr [esp + 094h]
fmul dword ptr [esp + 038h]
fstp dword ptr [esp + 094h]
call near ptr _Z12CrossProductRK7CVectorS1_
fld dword ptr [esp + 04Ch]
add esp, 024h
fsub dword ptr [esp + 03Ch]
fst dword ptr [esp + 098h]
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 040h]
fst dword ptr [esp + 090h]
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 044h]
fst dword ptr [esp + 088h]
fld st(2)
fmul dword ptr [esp + 068h]
fld st(1)
fmul dword ptr [esp + 070h]
faddp st(1), st(0)
fld st(2)
fmul dword ptr [esp + 06Ch]
faddp st(1), st(0)
xor ecx, ecx
xor dl, dl
xor bl, bl
fstp dword ptr [esp + 014h]
fxch st(2)
fmul dword ptr [esp + 09Ch]
fld dword ptr [esp + 0A4h]
fmul st(0), st(3)
faddp st(1), st(0)
fld dword ptr [esp + 0A0h]
fmul st(0), st(2)
faddp st(1), st(0)
fstp dword ptr [esp + 038h]
fstp st(1)
fstp st(0)
fld dword ptr [esi]
fsub dword ptr [esp + 03Ch]
fld dword ptr [esi + 4]
fsub dword ptr [esp + 040h]
fld dword ptr [esi + 8]
fsub dword ptr [esp + 044h]
fld st(2)
fmul dword ptr [esp + 068h]
fld st(1)
fmul dword ptr [esp + 070h]
faddp st(1), st(0)
fld st(2)
fmul dword ptr [esp + 06Ch]
faddp st(1), st(0)
fstp dword ptr [esp + 034h]
fxch st(2)
fmul dword ptr [esp + 09Ch]
fxch st(2)
fmul dword ptr [esp + 0A4h]
faddp st(2), st(0)
fmul dword ptr [esp + 0A0h]
faddp st(1), st(0)
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 060h]
fmul dword ptr [esp + 010h]
fld dword ptr [esp + 034h]
fmul dword ptr ds:[fZero]
fsubp st(1), st(0)
fst dword ptr [esp + 05Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 1
jne short loc_416e4e
mov ecx, 1
mov dl, cl
loc_416e4e:
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 038h]
fstp dword ptr [esp + 084h]
fld dword ptr [esp + 060h]
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 094h]
fld dword ptr [esp + 084h]
fsub dword ptr [esp + 094h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 1
jne short loc_416e8a
inc ecx
mov bl, 1
loc_416e8a:
fld dword ptr [esp + 014h]
mov eax, dword ptr [esp + 060h]
fsub dword ptr [esp + 010h]
mov dword ptr [esp + 074h], eax
mov eax, dword ptr [esp + 038h]
mov dword ptr [esp + 018h], eax
fstp dword ptr [esp + 08Ch]
fld dword ptr [esp + 034h]
fsub dword ptr [esp + 010h]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 08Ch]
fmul dword ptr [esp + 074h]
fld dword ptr [esp + 054h]
fmul dword ptr [esp + 018h]
fsubp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 1
jne short loc_416ed8
inc ecx
loc_416ed8:
dec ecx
je near ptr loc_4172e7
dec ecx
je short loc_416f50
dec ecx
jne near ptr loc_417396
fld dword ptr [esp + 078h]
mov ecx, dword ptr [esp + 0B0h]
fmul dword ptr [esp + 058h]
mov dword ptr [esp + 010h], ecx
fld dword ptr [esp + 07Ch]
fmul dword ptr [esp + 058h]
fld dword ptr [esp + 080h]
fmul dword ptr [esp + 058h]
fstp dword ptr [esp + 050h]
fld dword ptr [esi]
fsub st(0), st(2)
fstp dword ptr [esp + 028h]
mov edx, dword ptr [esp + 028h]
fld dword ptr [esi + 4]
mov dword ptr [esp + 01Ch], edx
fsub st(0), st(1)
fstp dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 02Ch]
fstp st(0)
mov dword ptr [esp + 020h], eax
fstp st(0)
fld dword ptr [esi + 8]
fsub dword ptr [esp + 050h]
fstp dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 030h]
mov dword ptr [esp + 024h], ecx
jmp near ptr loc_417396
loc_416f50:
test dl, dl
jne near ptr loc_41705d
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 010h]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 010h]
fld dword ptr [esp + 060h]
fmul dword ptr ds:[fZero]
faddp st(1), st(0)
fdiv dword ptr [esp + 054h]
fst dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp short loc_416f96
lea eax, [esp + 048h]
jmp near ptr loc_417364
loc_416f96:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 1
jne short loc_416fde
lea ecx, [esp + 048h]
push ecx
lea edx, [esp + 020h]
push esi
push edx
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
mov eax, dword ptr [esp + 048h]
mov ecx, dword ptr [esp + 04Ch]
mov edx, dword ptr [esp + 050h]
mov dword ptr [esp + 01Ch], eax
mov dword ptr [esp + 020h], ecx
mov dword ptr [esp + 024h], edx
jmp near ptr loc_417392
loc_416fde:
fld dword ptr [esp + 054h]
mov eax, dword ptr [esp + 0B4h]
fsqrt
mov ecx, dword ptr [esp + 0A8h]
mov edx, dword ptr [esp + 0ACh]
mov dword ptr [esp + 028h], eax
mov eax, dword ptr [esp + 014h]
mov dword ptr [esp + 02Ch], ecx
push eax
lea ecx, [esp + 02Ch]
mov dword ptr [esp + 034h], edx
push ecx
lea edx, [esp + 0120h]
push edx
fdivr dword ptr [esp + 068h]
fld st(0)
fmulp st(1), st(0)
fadd dword ptr [esp + 070h]
fsqrt
fstp dword ptr [esp + 01Ch]
call near ptr CVector__Scale_0
push eax
lea eax, [esp + 04Ch]
push eax
lea ecx, [esp + 0E4h]
push ecx
call near ptr CVector__Add
mov edx, dword ptr [eax]
mov dword ptr [esp + 034h], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 038h], ecx
mov edx, dword ptr [eax + 8]
add esp, 018h
mov dword ptr [esp + 024h], edx
jmp near ptr loc_417396
loc_41705d:
test bl, bl
jne near ptr loc_4171aa
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 038h]
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
faddp st(1), st(0)
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 060h]
fmul dword ptr [esp + 038h]
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 014h]
faddp st(1), st(0)
fdiv dword ptr [esp + 05Ch]
fst dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp short loc_4170dc
lea eax, [esp + 03Ch]
push eax
lea ecx, [esp + 0134h]
push esi
push ecx
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
mov edx, dword ptr [esp + 03Ch]
mov eax, dword ptr [esp + 040h]
mov ecx, dword ptr [esp + 044h]
mov dword ptr [esp + 01Ch], edx
mov dword ptr [esp + 020h], eax
mov dword ptr [esp + 024h], ecx
jmp near ptr loc_417392
loc_4170dc:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 1
jne short loc_41711b
lea edx, [esp + 028h]
push edx
lea eax, [esp + 0ECh]
push esi
push eax
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
mov ecx, dword ptr [esp + 028h]
mov edx, dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 030h]
jmp near ptr loc_417386
loc_41711b:
fld dword ptr [esp + 094h]
mov ecx, dword ptr [esp + 098h]
fsub dword ptr [esp + 084h]
mov edx, dword ptr [esp + 090h]
fld dword ptr [esp + 05Ch]
mov eax, dword ptr [esp + 088h]
fsqrt
mov dword ptr [esp + 028h], ecx
mov ecx, dword ptr [esp + 014h]
mov dword ptr [esp + 02Ch], edx
push ecx
lea edx, [esp + 02Ch]
mov dword ptr [esp + 034h], eax
push edx
lea eax, [esp + 0C0h]
push eax
fxch st(1)
fxch st(1)
fdivp st(1), st(0)
fld st(0)
fmulp st(1), st(0)
fadd dword ptr [esp + 070h]
fsqrt
fstp dword ptr [esp + 01Ch]
call near ptr CVector__Scale_0
lea ecx, [esp + 048h]
lea edx, [esp + 010Ch]
loc_417186:
push eax
push ecx
push edx
call near ptr CVector__Add
mov ecx, dword ptr [eax]
mov dword ptr [esp + 034h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 038h], edx
mov eax, dword ptr [eax + 8]
add esp, 018h
mov dword ptr [esp + 024h], eax
jmp near ptr loc_417396
loc_4171aa:
mov edx, dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 08Ch]
mov dword ptr [esp + 034h], edx
fld dword ptr [esp + 034h]
mov dword ptr [esp + 014h], ecx
fmul dword ptr [esp + 034h]
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
faddp st(1), st(0)
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 054h]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 074h]
fmul dword ptr [esp + 034h]
faddp st(1), st(0)
fdiv dword ptr [esp + 018h]
fst dword ptr [esp + 038h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp short loc_417234
lea eax, [esp + 048h]
push eax
lea ecx, [esp + 0C8h]
push esi
push ecx
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
mov edx, dword ptr [esp + 048h]
mov eax, dword ptr [esp + 04Ch]
mov ecx, dword ptr [esp + 050h]
mov dword ptr [esp + 01Ch], edx
mov dword ptr [esp + 020h], eax
mov dword ptr [esp + 024h], ecx
jmp near ptr loc_417392
loc_417234:
fld dword ptr [esp + 038h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 1
jne short loc_417273
lea edx, [esp + 028h]
push edx
lea eax, [esp + 0E0h]
push esi
push eax
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
mov ecx, dword ptr [esp + 028h]
mov edx, dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 030h]
jmp near ptr loc_417386
loc_417273:
fld dword ptr [esp + 074h]
mov ecx, dword ptr [esp + 038h]
fmul dword ptr [esp + 014h]
push ecx
fld dword ptr [esp + 058h]
lea edx, [esp + 040h]
fmul dword ptr [esp + 038h]
push edx
lea eax, [esp + 0FCh]
push eax
fsubp st(1), st(0)
fld dword ptr [esp + 024h]
fsqrt
fxch st(1)
fxch st(1)
fdivp st(1), st(0)
fld st(0)
fmulp st(1), st(0)
fadd dword ptr [esp + 070h]
fsqrt
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 034h]
fsub dword ptr [esp + 054h]
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 038h]
fsub dword ptr [esp + 058h]
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 03Ch]
fsub dword ptr [esp + 05Ch]
fstp dword ptr [esp + 050h]
call near ptr CVector__Scale_0
lea ecx, [esp + 054h]
lea edx, [esp + 048h]
jmp near ptr loc_417186
loc_4172e7:
test dl, dl
je short loc_417322
lea ecx, [esp + 028h]
push ecx
lea edx, [esp + 0110h]
push esi
push edx
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
mov eax, dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 030h]
mov dword ptr [esp + 01Ch], eax
mov dword ptr [esp + 020h], ecx
mov dword ptr [esp + 024h], edx
jmp short loc_417392
loc_417322:
test bl, bl
je short loc_41735d
lea eax, [esp + 048h]
push eax
lea ecx, [esp + 0128h]
push esi
push ecx
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
mov edx, dword ptr [esp + 048h]
mov eax, dword ptr [esp + 04Ch]
mov ecx, dword ptr [esp + 050h]
mov dword ptr [esp + 01Ch], edx
mov dword ptr [esp + 020h], eax
mov dword ptr [esp + 024h], ecx
jmp short loc_417392
loc_41735d:
lea eax, [esp + 013Ch]
loc_417364:
lea edx, [esp + 03Ch]
push edx
push esi
push eax
call near ptr CVector__Sub
mov ecx, eax
add esp, 0Ch
call near ptr CVector__Magnitude
mov ecx, dword ptr [esp + 03Ch]
mov edx, dword ptr [esp + 040h]
mov eax, dword ptr [esp + 044h]
loc_417386:
mov dword ptr [esp + 01Ch], ecx
mov dword ptr [esp + 020h], edx
mov dword ptr [esp + 024h], eax
loc_417392:
fstp dword ptr [esp + 010h]
loc_417396:
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 010h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 010h]
fcomp dword ptr [esi + 0Ch]
fnstsw ax
test ah, 5
jp near ptr loc_417462
fld dword ptr [esp + 018h]
mov edi, dword ptr [esp + 0160h]
fcomp dword ptr [edi]
fnstsw ax
test ah, 5
jp near ptr loc_417462
fld dword ptr [esi]
lea ecx, [esp + 028h]
fsub dword ptr [esp + 01Ch]
fstp dword ptr [esp + 028h]
fld dword ptr [esi + 4]
fsub dword ptr [esp + 020h]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esi + 8]
fsub dword ptr [esp + 024h]
fstp dword ptr [esp + 030h]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esp + 015Ch]
mov edx, dword ptr [esp + 01Ch]
mov ecx, eax
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 020h]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 024h]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 028h]
lea ecx, [eax + 010h]
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 030h]
mov dword ptr [ecx + 8], edx
lea ecx, [esi + 010h]
mov bx, word ptr [ecx]
lea edx, [eax + 020h]
mov word ptr [edx], bx
mov cl, byte ptr [ecx + 2]
mov byte ptr [edx + 2], cl
mov dl, byte ptr [ebp + 6]
mov byte ptr [eax + 023h], dl
mov byte ptr [eax + 024h], 0
fld dword ptr [esi + 0Ch]
fsub dword ptr [esp + 010h]
fstp dword ptr [eax + 028h]
mov eax, dword ptr [esp + 018h]
mov dword ptr [edi], eax
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 0138h
ret
loc_417462:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 0138h
ret
db 090h
.text ends
end
