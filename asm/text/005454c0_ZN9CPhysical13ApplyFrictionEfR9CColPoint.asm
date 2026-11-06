.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__Scale:near
extern _CSurfaceData__getFrictionEffect:near
extern _Z11Multiply3x3RK7CMatrixRK7CVector:near
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN4Fx_c9AddSparksER7CVectorS1_fiS0_hff:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN9CPhysical8GetSpeedE7CVector:near
extern _rand:near
extern _vectorOpPlus:near
extern dotProduct:near
extern fOne:byte
extern fZero:byte
extern g_fx:byte
extern g_surfaceInfos:byte
extern sub_543220:near
extern unk_858b1c:byte
extern unk_858c7c:byte
extern unk_858c84:byte
extern unk_858cc4:byte
extern unk_858ee8:byte
extern unk_86321c:byte
extern unk_863c14:byte
public _ZN9CPhysical13ApplyFrictionEfR9CColPoint
public loc_54558c
public loc_5455c0
public loc_545751
public loc_5457f3
public loc_545831
public loc_5458c0
public loc_54595f
public loc_54596b
public loc_54596f
.text segment byte public use32 'CODE'
_ZN9CPhysical13ApplyFrictionEfR9CColPoint:
sub esp, 054h
push ebx
push ebp
push esi
push edi
mov edi, ecx
mov eax, dword ptr [edi + 040h]
test al, 4
jne near ptr loc_54596f
test al, 010h
je near ptr loc_5455c0
mov eax, dword ptr [esp + 06Ch]
fld dword ptr [edi + 04Ch]
fmul dword ptr [eax + 018h]
fld dword ptr [edi + 048h]
fmul dword ptr [eax + 014h]
faddp st(1), st(0)
fld dword ptr [edi + 044h]
fmul dword ptr [eax + 010h]
faddp st(1), st(0)
fld st(0)
fmul dword ptr [eax + 010h]
fld st(1)
fmul dword ptr [eax + 014h]
fstp dword ptr [esp + 02Ch]
fxch st(1)
fmul dword ptr [eax + 018h]
fstp dword ptr [esp + 030h]
fsubr dword ptr [edi + 044h]
fld dword ptr [edi + 048h]
fsub dword ptr [esp + 02Ch]
fld dword ptr [edi + 04Ch]
fsub dword ptr [esp + 030h]
fld st(0)
fmulp st(1), st(0)
fld st(1)
fmul st(0), st(2)
faddp st(1), st(0)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fst dword ptr [esp + 06Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_54596b
fld dword ptr ds:[fOne]
fdiv dword ptr [esp + 06Ch]
fld st(0)
fmul st(0), st(3)
fstp dword ptr [esp + 058h]
fxch st(1)
fmul st(0), st(1)
fstp st(2)
fstp st(0)
fld dword ptr [esp + 06Ch]
fchs
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fdiv dword ptr [edi + 08Ch]
fmul dword ptr [esp + 068h]
fchs
fstp dword ptr [esp + 068h]
fcom dword ptr [esp + 068h]
fnstsw ax
test ah, 5
jp short loc_54558c
fstp st(0)
fld dword ptr [esp + 068h]
loc_54558c:
fld dword ptr [esp + 058h]
mov eax, dword ptr [edi + 064h]
fmul st(0), st(1)
mov dword ptr [edi + 064h], eax
mov al, 1
fstp dword ptr [esp + 058h]
fxch st(1)
fmul st(0), st(1)
fxch st(1)
fstp st(0)
fld dword ptr [esp + 058h]
fadd dword ptr [edi + 05Ch]
fstp dword ptr [edi + 05Ch]
fadd dword ptr [edi + 060h]
fstp dword ptr [edi + 060h]
pop edi
pop esi
pop ebp
pop ebx
add esp, 054h
ret 8
loc_5455c0:
mov esi, dword ptr [esp + 06Ch]
mov eax, dword ptr [edi + 014h]
fld dword ptr [esi]
fsub dword ptr [eax + 030h]
add eax, 030h
sub esp, 0Ch
mov ecx, esp
fstp dword ptr [esp + 01Ch]
mov ebp, dword ptr [esp + 01Ch]
fld dword ptr [esi + 4]
mov dword ptr [ecx], ebp
fsub dword ptr [eax + 4]
fstp dword ptr [esp + 020h]
fld dword ptr [esi + 8]
mov edx, dword ptr [esp + 020h]
fsub dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
mov dword ptr [ecx + 8], eax
lea ecx, [esp + 028h]
push ecx
mov ecx, edi
call near ptr _ZN9CPhysical8GetSpeedE7CVector
fld dword ptr [esp + 020h]
fmul dword ptr [esi + 014h]
lea ebx, [esi + 010h]
fld dword ptr [esp + 024h]
fmul dword ptr [ebx + 8]
faddp st(1), st(0)
fld dword ptr [esp + 01Ch]
fmul dword ptr [ebx]
faddp st(1), st(0)
fld st(0)
fmul dword ptr [ebx]
fld st(1)
fmul dword ptr [ebx + 4]
fstp dword ptr [esp + 02Ch]
fxch st(1)
fmul dword ptr [ebx + 8]
fstp dword ptr [esp + 030h]
fsubr dword ptr [esp + 01Ch]
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 02Ch]
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 024h]
fsub dword ptr [esp + 030h]
fld st(0)
fmul st(0), st(1)
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 038h]
faddp st(1), st(0)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fst dword ptr [esp + 06Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_54596b
fld dword ptr ds:[fOne]
mov eax, dword ptr [edi + 014h]
fdiv dword ptr [esp + 06Ch]
lea edx, [edi + 0A4h]
push edx
push eax
lea ecx, [esp + 03Ch]
push ecx
fld st(0)
fmul st(0), st(3)
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 044h]
fmul st(0), st(1)
fstp dword ptr [esp + 02Ch]
fxch st(1)
fmul st(0), st(1)
fstp dword ptr [esp + 030h]
fstp st(0)
fstp st(0)
call near ptr _Z11Multiply3x3RK7CMatrixRK7CVector
fld dword ptr [esp + 01Ch]
lea edx, [esp + 028h]
fsub dword ptr [esp + 040h]
push edx
lea eax, [esp + 038h]
push eax
fstp dword ptr [esp + 03Ch]
lea ecx, [esp + 06Ch]
fld dword ptr [esp + 028h]
push ecx
fsub dword ptr [esp + 050h]
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 054h]
fstp dword ptr [esp + 048h]
call near ptr _Z12CrossProductRK7CVectorS1_
fld dword ptr [eax + 8]
fld dword ptr [eax + 4]
add esp, 018h
fld dword ptr [eax]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fdiv dword ptr [edi + 090h]
fld dword ptr ds:[fOne]
fdiv dword ptr [edi + 08Ch]
faddp st(1), st(0)
fdivr dword ptr ds:[fOne]
fmul dword ptr [esp + 06Ch]
fchs
fstp st(3)
fstp st(0)
fstp st(0)
fld dword ptr [esp + 068h]
fchs
fstp dword ptr [esp + 068h]
fcom dword ptr [esp + 068h]
fnstsw ax
test ah, 5
jp short loc_545751
fstp st(0)
fld dword ptr [esp + 068h]
loc_545751:
fld dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 018h]
fmul st(0), st(1)
sub esp, 0Ch
mov edx, esp
fstp dword ptr [esp + 034h]
mov dword ptr [edx], ebp
fld dword ptr [esp + 02Ch]
mov dword ptr [edx + 4], eax
mov eax, dword ptr [esp + 034h]
fmul st(0), st(1)
mov dword ptr [edx + 8], ecx
sub esp, 0Ch
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 03Ch]
mov ecx, dword ptr [esp + 044h]
fmul st(0), st(1)
mov edx, esp
mov dword ptr [edx], eax
mov dword ptr [edx + 4], ecx
fstp dword ptr [esp + 048h]
mov eax, dword ptr [esp + 048h]
mov ecx, edi
fstp st(0)
mov dword ptr [edx + 8], eax
call near ptr sub_543220
fld dword ptr [esp + 06Ch]
fcomp dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 041h
jne near ptr loc_54595f
movzx ecx, byte ptr [esi + 023h]
push ecx
mov ecx, offset g_surfaceInfos
call near ptr _CSurfaceData__getFrictionEffect
test eax, eax
je near ptr loc_54595f
movzx edx, byte ptr [esi + 020h]
push edx
mov ecx, offset g_surfaceInfos
call near ptr _CSurfaceData__getFrictionEffect
cmp eax, 1
je short loc_5457f3
mov al, byte ptr [edi + 036h]
and al, 7
cmp al, 2
jne near ptr loc_54595f
loc_5457f3:
mov cl, byte ptr [edi + 036h]
and cl, 7
cmp cl, 2
jne short loc_545831
cmp dword ptr [edi + 0594h], 0Ah
jne short loc_545831
mov eax, dword ptr [edi + 0460h]
test eax, eax
je short loc_545831
mov edx, dword ptr [edi + 014h]
push edx
push ebx
call near ptr dotProduct
fabs
fcomp dword ptr ds:[unk_863c14]
add esp, 8
fnstsw ax
test ah, 5
jnp near ptr loc_54595f
loc_545831:
fld dword ptr [esp + 06Ch]
lea eax, [esp + 01Ch]
fmul dword ptr ds:[unk_858c84]
push eax
push ecx
lea ecx, [esp + 054h]
fstp dword ptr [esp]
push ecx
call near ptr CVector__Scale
fld dword ptr [esp + 078h]
mov edx, dword ptr [esp + 028h]
fmul dword ptr ds:[unk_86321c]
mov eax, dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 030h]
push ebx
fstp dword ptr [esp + 078h]
mov dword ptr [esp + 020h], edx
lea edx, [esp + 068h]
push 03DCCCCCDh
push edx
mov dword ptr [esp + 02Ch], eax
mov dword ptr [esp + 030h], ecx
call near ptr CVector__Scale
add esp, 018h
push eax
lea ecx, [esp + 014h]
call near ptr _vectorOpPlus
add edi, 044h
push edi
lea eax, [esp + 02Ch]
push ebx
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 028h]
call near ptr _ZN7CVector9NormaliseEv
mov ebx, dword ptr [esp + 054h]
mov ebp, dword ptr [esp + 050h]
mov edi, 8
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_5458c0:
call near ptr _rand
mov dword ptr [esp + 06Ch], eax
fild dword ptr [esp + 06Ch]
mov edx, dword ptr [esp + 04Ch]
mov eax, dword ptr [esp + 068h]
push 03F800000h
fmul dword ptr ds:[unk_858c7c]
push 03DCCCCCDh
push 0
sub esp, 0Ch
fmul dword ptr ds:[unk_858ee8]
mov ecx, esp
mov dword ptr [ecx], edx
fsub dword ptr ds:[unk_858cc4]
fld dword ptr [esp + 040h]
mov dword ptr [ecx + 4], ebp
push 1
fmul st(0), st(1)
mov dword ptr [ecx + 8], ebx
fld dword ptr [esp + 048h]
push eax
fmul st(0), st(2)
lea ecx, [esp + 030h]
push ecx
lea edx, [esp + 07Ch]
fstp dword ptr [esp + 068h]
fld dword ptr [esp + 054h]
push edx
fmul st(0), st(2)
mov ecx, offset g_fx
fstp dword ptr [esp + 070h]
fadd dword ptr [esi]
fstp dword ptr [esp + 080h]
fstp st(0)
fld dword ptr [esp + 06Ch]
fadd dword ptr [esi + 4]
fstp dword ptr [esp + 084h]
fld dword ptr [esp + 070h]
fadd dword ptr [esi + 8]
fstp dword ptr [esp + 088h]
call near ptr _ZN4Fx_c9AddSparksER7CVectorS1_fiS0_hff
dec edi
jne near ptr loc_5458c0
loc_54595f:
mov al, 1
pop edi
pop esi
pop ebp
pop ebx
add esp, 054h
ret 8
loc_54596b:
fstp st(0)
fstp st(0)
loc_54596f:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 054h
ret 8
db 090h,090h,090h,090h,090h
.text ends
end
