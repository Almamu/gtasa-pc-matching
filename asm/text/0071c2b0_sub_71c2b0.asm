.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AudioEngine:byte
extern _CSurfaceData__isGlass:near
extern _Z11Multiply3x3RK7CMatrixRK7CVector:near
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN10CCollision23CalculateTrianglePlanesEP9CColModel:near
extern _ZN7CEntity11GetColModelEv:near
extern _ZN7CVector9NormaliseEv:near
extern _ZmlRK7CMatrixRK7CVector:near
extern g_surfaceInfos:byte
extern sub_506ee0:near
extern sub_71b620:near
extern unk_858b88:byte
extern unk_858b8c:byte
extern unk_858bfc:byte
public sub_71c2b0
public loc_71c300
public loc_71c32b
public loc_71c33f
public loc_71c910
public loc_71c92e
public loc_71c930
public loc_71c94d
public loc_71c95e
public loc_71c98e
public loc_71c991
public loc_71cb5a
.text segment byte public use32 'CODE'
sub_71c2b0:
sub esp, 0BCh
push ebx
push ebp
push esi
mov esi, dword ptr [esp + 0CCh]
push edi
mov ecx, esi
call near ptr _ZN7CEntity11GetColModelEv
mov edi, dword ptr [eax + 02Ch]
test edi, edi
mov dword ptr [esp + 014h], eax
je near ptr loc_71cb5a
mov ax, word ptr [edi + 4]
db 066h,03Dh,02h,00h ; cmp ax, 2
jl near ptr loc_71cb5a
xor ebx, ebx
xor ebp, ebp
test ax, ax
mov dword ptr [esp + 010h], 0FFFFFFFFh
jle near ptr loc_71cb5a
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_71c300:
mov eax, dword ptr [edi + 018h]
movzx ecx, byte ptr [eax + ebp*8 + 6]
push ecx
mov ecx, offset g_surfaceInfos
call near ptr _CSurfaceData__isGlass
test al, al
je short loc_71c32b
test ebx, ebx
jne short loc_71c33f
mov ebx, dword ptr [edi + 018h]
lea eax, [ebp*8]
add ebx, eax
mov dword ptr [esp + 010h], ebp
loc_71c32b:
movsx edx, word ptr [edi + 4]
inc ebp
cmp ebp, edx
jl short loc_71c300
pop edi
pop esi
pop ebp
pop ebx
add esp, 0BCh
ret
loc_71c33f:
mov eax, dword ptr [edi + 018h]
lea ebp, [eax + ebp*8]
test ebp, ebp
je near ptr loc_71cb5a
mov ecx, dword ptr [esp + 014h]
push ecx
call near ptr _ZN10CCollision23CalculateTrianglePlanesEP9CColModel
mov eax, dword ptr [edi + 01Ch]
add esp, 4
test eax, eax
je near ptr loc_71cb5a
movsx ecx, word ptr [esp + 010h]
lea edx, [ecx + ecx*4]
movsx ecx, word ptr [eax + edx*2]
lea eax, [eax + edx*2]
mov dword ptr [esp + 010h], ecx
lea ecx, [esp + 0B4h]
push ecx
fild dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858bfc]
fstp dword ptr [esp + 0B8h]
movsx edx, word ptr [eax + 2]
mov dword ptr [esp + 014h], edx
lea edx, [esp + 07Ch]
fild dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858bfc]
fstp dword ptr [esp + 0BCh]
movsx eax, word ptr [eax + 4]
mov dword ptr [esp + 014h], eax
mov eax, dword ptr [esi + 014h]
push eax
fild dword ptr [esp + 018h]
push edx
fmul dword ptr ds:[unk_858bfc]
fstp dword ptr [esp + 0C8h]
call near ptr _Z11Multiply3x3RK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 0C0h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 0C4h], edx
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 0C0h]
mov dword ptr [esp + 0C8h], eax
mov eax, dword ptr [esi + 014h]
push ecx
push eax
lea edx, [esp + 08Ch]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 030h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 034h], edx
mov eax, dword ptr [eax + 8]
add esp, 018h
lea ecx, [esp + 018h]
mov dword ptr [esp + 020h], eax
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esi + 014h]
add eax, 020h
push eax
lea ecx, [esp + 0B8h]
push ecx
lea edx, [esp + 080h]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 030h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 034h], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 024h]
mov dword ptr [esp + 02Ch], eax
call near ptr _ZN7CVector9NormaliseEv
movzx eax, word ptr [ebx]
mov edx, dword ptr [edi + 014h]
lea ecx, [eax + eax*2]
lea eax, [edx + ecx*2]
movsx ecx, word ptr [eax]
mov dword ptr [esp + 010h], ecx
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 030h]
movsx edx, word ptr [eax + 2]
mov dword ptr [esp + 010h], edx
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 034h]
movsx eax, word ptr [eax + 4]
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 038h]
movzx eax, word ptr [ebx + 2]
mov edx, dword ptr [edi + 014h]
lea ecx, [eax + eax*2]
lea eax, [edx + ecx*2]
movsx ecx, word ptr [eax]
mov dword ptr [esp + 010h], ecx
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 03Ch]
movsx edx, word ptr [eax + 2]
mov dword ptr [esp + 010h], edx
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 040h]
movsx eax, word ptr [eax + 4]
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 044h]
movzx eax, word ptr [ebx + 4]
mov edx, dword ptr [edi + 014h]
lea ecx, [eax + eax*2]
lea eax, [edx + ecx*2]
movsx ecx, word ptr [eax]
mov dword ptr [esp + 010h], ecx
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 048h]
movsx edx, word ptr [eax + 2]
mov dword ptr [esp + 010h], edx
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 04Ch]
movsx eax, word ptr [eax + 4]
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 050h]
movzx eax, word ptr [ebp]
mov edx, dword ptr [edi + 014h]
lea ecx, [eax + eax*2]
lea eax, [edx + ecx*2]
movsx ecx, word ptr [eax]
mov dword ptr [esp + 010h], ecx
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 054h]
movsx edx, word ptr [eax + 2]
mov dword ptr [esp + 010h], edx
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 058h]
movsx eax, word ptr [eax + 4]
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 05Ch]
movzx eax, word ptr [ebp + 2]
mov edx, dword ptr [edi + 014h]
lea ecx, [eax + eax*2]
lea eax, [edx + ecx*2]
movsx ecx, word ptr [eax]
mov dword ptr [esp + 010h], ecx
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 060h]
movsx edx, word ptr [eax + 2]
mov dword ptr [esp + 010h], edx
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 064h]
movsx eax, word ptr [eax + 4]
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 068h]
movzx eax, word ptr [ebp + 4]
mov edx, dword ptr [edi + 014h]
lea ecx, [eax + eax*2]
lea eax, [edx + ecx*2]
movsx ecx, word ptr [eax]
mov dword ptr [esp + 010h], ecx
lea ecx, [esp + 030h]
push ecx
fild dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 070h]
movsx edx, word ptr [eax + 2]
mov dword ptr [esp + 014h], edx
lea edx, [esp + 07Ch]
fild dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 074h]
movsx eax, word ptr [eax + 4]
mov dword ptr [esp + 014h], eax
mov eax, dword ptr [esi + 014h]
push eax
fild dword ptr [esp + 018h]
push edx
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 080h]
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 03Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 040h], edx
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 048h]
mov dword ptr [esp + 044h], eax
mov eax, dword ptr [esi + 014h]
push ecx
push eax
lea edx, [esp + 08Ch]
push edx
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 054h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 058h], edx
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 060h]
mov dword ptr [esp + 05Ch], eax
mov eax, dword ptr [esi + 014h]
push ecx
push eax
lea edx, [esp + 098h]
push edx
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 06Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 070h], edx
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 078h]
mov dword ptr [esp + 074h], eax
mov eax, dword ptr [esi + 014h]
push ecx
push eax
lea edx, [esp + 0A4h]
push edx
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 084h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 088h], edx
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 090h]
mov dword ptr [esp + 08Ch], eax
mov eax, dword ptr [esi + 014h]
push ecx
push eax
lea edx, [esp + 0B0h]
push edx
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 09Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 0A0h], edx
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 0A8h]
mov dword ptr [esp + 0A4h], eax
mov eax, dword ptr [esi + 014h]
push ecx
push eax
lea edx, [esp + 0BCh]
push edx
call near ptr _ZmlRK7CMatrixRK7CVector
fld dword ptr [esp + 060h]
fmul dword ptr [esp + 078h]
mov ecx, dword ptr [eax]
fld dword ptr [esp + 068h]
mov dword ptr [esp + 0B4h], ecx
fmul dword ptr [esp + 080h]
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 0B8h], edx
mov eax, dword ptr [eax + 8]
faddp st(1), st(0)
add esp, 048h
fld dword ptr [esp + 01Ch]
mov dword ptr [esp + 074h], eax
fmul dword ptr [esp + 034h]
faddp st(1), st(0)
fst dword ptr [esp + 09Ch]
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 030h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 038h]
faddp st(1), st(0)
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 034h]
faddp st(1), st(0)
fstp dword ptr [esp + 078h]
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 018h]
fld dword ptr [esp + 044h]
fmul dword ptr [esp + 020h]
faddp st(1), st(0)
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 01Ch]
faddp st(1), st(0)
fstp dword ptr [esp + 0A0h]
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 044h]
fmul dword ptr [esp + 02Ch]
faddp st(1), st(0)
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fstp dword ptr [esp + 07Ch]
fld dword ptr [esp + 048h]
fmul dword ptr [esp + 018h]
fld dword ptr [esp + 050h]
fmul dword ptr [esp + 020h]
faddp st(1), st(0)
fld dword ptr [esp + 04Ch]
fmul dword ptr [esp + 01Ch]
xor edi, edi
mov edx, 1
faddp st(1), st(0)
fstp dword ptr [esp + 0A4h]
fld dword ptr [esp + 048h]
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 050h]
fmul dword ptr [esp + 02Ch]
faddp st(1), st(0)
fld dword ptr [esp + 04Ch]
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fstp dword ptr [esp + 080h]
fld dword ptr [esp + 054h]
fmul dword ptr [esp + 018h]
fld dword ptr [esp + 05Ch]
fmul dword ptr [esp + 020h]
faddp st(1), st(0)
fld dword ptr [esp + 058h]
fmul dword ptr [esp + 01Ch]
faddp st(1), st(0)
fstp dword ptr [esp + 0A8h]
fld dword ptr [esp + 054h]
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 05Ch]
fmul dword ptr [esp + 02Ch]
faddp st(1), st(0)
fld dword ptr [esp + 058h]
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fstp dword ptr [esp + 084h]
fld dword ptr [esp + 060h]
fmul dword ptr [esp + 018h]
fld dword ptr [esp + 068h]
fmul dword ptr [esp + 020h]
faddp st(1), st(0)
fld dword ptr [esp + 064h]
fmul dword ptr [esp + 01Ch]
faddp st(1), st(0)
fstp dword ptr [esp + 0ACh]
fld dword ptr [esp + 060h]
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 068h]
fmul dword ptr [esp + 02Ch]
faddp st(1), st(0)
fld dword ptr [esp + 064h]
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fstp dword ptr [esp + 088h]
fld dword ptr [esp + 06Ch]
fmul dword ptr [esp + 018h]
fld dword ptr [esp + 074h]
fmul dword ptr [esp + 020h]
faddp st(1), st(0)
fld dword ptr [esp + 070h]
fmul dword ptr [esp + 01Ch]
faddp st(1), st(0)
fstp dword ptr [esp + 0B0h]
fld dword ptr [esp + 06Ch]
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 074h]
fmul dword ptr [esp + 02Ch]
faddp st(1), st(0)
fld dword ptr [esp + 070h]
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fstp dword ptr [esp + 08Ch]
fld dword ptr [esp + 078h]
fadd st(0), st(1)
fstp dword ptr [esp + 010h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 078h]
xor ecx, ecx
nop
loc_71c910:
fld dword ptr [esp + ecx*1 + 07Ch]
fadd dword ptr [esp + ecx*1 + 0A0h]
fcom dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jp short loc_71c92e
fstp dword ptr [esp + 010h]
mov edi, edx
jmp short loc_71c930
loc_71c92e:
fstp st(0)
loc_71c930:
fld dword ptr [esp + ecx*1 + 0A0h]
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 041h
jne short loc_71c94d
mov eax, dword ptr [esp + ecx*1 + 0A0h]
mov dword ptr [esp + 014h], eax
loc_71c94d:
fcom dword ptr [esp + ecx*1 + 07Ch]
fnstsw ax
test ah, 5
jp short loc_71c95e
fstp st(0)
fld dword ptr [esp + ecx*1 + 07Ch]
loc_71c95e:
inc edx
add ecx, 4
cmp dx, 6
jl short loc_71c910
fld dword ptr [esp + 014h]
mov eax, dword ptr [esi + 014h]
test eax, eax
movsx edi, di
fsub dword ptr [esp + edi*4 + 09Ch]
fstp dword ptr [esp + 014h]
fsub dword ptr [esp + edi*4 + 078h]
fstp dword ptr [esp + 010h]
je short loc_71c98e
add eax, 030h
jmp short loc_71c991
loc_71c98e:
lea eax, [esi + 4]
loc_71c991:
push eax
push 07Eh
mov ecx, offset AudioEngine
call near ptr sub_506ee0
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b8c]
lea eax, [edi + edi*2]
fld dword ptr [esp + 024h]
lea eax, [esp + eax*4 + 030h]
push 1
fmul st(0), st(1)
fld dword ptr [esp + 02Ch]
push 2
fmul st(0), st(2)
push 0
push 0
push 03DCCCCCDh
fstp dword ptr [esp + 090h]
fld dword ptr [esp + 040h]
fmul st(0), st(2)
fstp dword ptr [esp + 094h]
fld dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858b8c]
fld dword ptr [esp + 02Ch]
fmul st(0), st(1)
fld dword ptr [esp + 030h]
fmul st(0), st(2)
fstp dword ptr [esp + 0B4h]
fld dword ptr [esp + 034h]
fmul st(0), st(2)
fstp dword ptr [esp + 0B8h]
fadd dword ptr [eax]
fstp st(1)
fld dword ptr [esp + 0B4h]
fadd dword ptr [eax + 4]
fstp dword ptr [esp + 0A8h]
fld dword ptr [esp + 0B8h]
fadd dword ptr [eax + 8]
fstp dword ptr [esp + 0ACh]
fadd st(0), st(1)
fstp dword ptr [esp + 0D4h]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 0A8h]
fadd dword ptr [esp + 090h]
fstp dword ptr [esp + 0D8h]
fld dword ptr [esp + 0ACh]
fadd dword ptr [esp + 094h]
fstp dword ptr [esp + 0DCh]
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 024h]
fstp dword ptr [esp + 0A4h]
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 024h]
fstp dword ptr [esp + 0A8h]
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 024h]
fstp dword ptr [esp + 0ACh]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 028h]
fstp dword ptr [esp + 0B0h]
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 028h]
fstp dword ptr [esp + 0B4h]
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 028h]
fstp dword ptr [esp + 0B8h]
mov edx, dword ptr [esp + 0D4h]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 0E4h]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 0E8h]
mov dword ptr [ecx + 8], edx
sub esp, 0Ch
mov ecx, esp
add esi, 044h
mov edx, dword ptr [esi]
mov dword ptr [ecx], edx
mov edx, dword ptr [esi + 4]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esi + 8]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 0BCh]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 0CCh]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 0D0h]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 0D4h]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 0E4h]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 0E8h]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [eax]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
push 2
mov dword ptr [ecx + 8], eax
call near ptr sub_71b620
add esp, 054h
loc_71cb5a:
pop edi
pop esi
pop ebp
pop ebx
add esp, 0BCh
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
