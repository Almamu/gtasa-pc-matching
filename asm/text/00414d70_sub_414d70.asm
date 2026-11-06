.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN7CVector9NormaliseEv:near
extern fZero:byte
public sub_414d70
public loc_414e55
public loc_414e6c
public loc_414e90
public loc_414ea7
public loc_414ec9
public loc_414ecd
public loc_414ee4
public loc_414efb
public loc_414f1d
public loc_414f21
public loc_414f36
public loc_415028
public loc_41505f
public loc_415096
public loc_4150cc
public loc_4150ff
public loc_41511d
public loc_415139
public loc_415150
public loc_415158
public loc_415189
public loc_41518b
public loc_41518e
public loc_415196
public loc_415210
.text segment byte public use32 'CODE'
sub_414d70:
sub esp, 064h
push ebx
push esi
mov esi, dword ptr [esp + 07Ch]
mov al, byte ptr [esi + 024h]
xor bl, bl
db 03Ah,0C3h ; cmp al, bl
db 0Fh,084h,08h,04h,00h,00h ; je 0x41518e
fld dword ptr [esi + 0Ch]
mov eax, dword ptr [esp + 070h]
fsub dword ptr [esi]
mov ecx, eax
mov edx, dword ptr [ecx]
mov dword ptr [esp + 04Ch], edx
fstp dword ptr [esp + 028h]
mov edx, dword ptr [ecx + 4]
fld dword ptr [esi + 010h]
mov ecx, dword ptr [ecx + 8]
fsub dword ptr [esi + 4]
mov dword ptr [esp + 050h], edx
mov edx, dword ptr [eax]
mov dword ptr [esp + 054h], ecx
mov ecx, dword ptr [eax + 4]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esi + 014h]
mov dword ptr [esp + 05Ch], edx
fsub dword ptr [esi + 8]
mov edx, dword ptr [eax + 8]
lea eax, [esp + 028h]
mov dword ptr [esp + 060h], ecx
fstp dword ptr [esp + 030h]
fld dword ptr [esi + 018h]
push eax
fsub dword ptr [esi]
lea ecx, [esp + 038h]
mov dword ptr [esp + 068h], edx
push ecx
fstp dword ptr [esp + 03Ch]
lea edx, [esp + 048h]
fld dword ptr [esi + 01Ch]
push edx
fsub dword ptr [esi + 4]
fstp dword ptr [esp + 044h]
fld dword ptr [esi + 020h]
fsub dword ptr [esi + 8]
fstp dword ptr [esp + 048h]
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 028h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 02Ch], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 01Ch]
mov dword ptr [esp + 024h], eax
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 024h]
fmul dword ptr [esi + 8]
fld dword ptr [esp + 020h]
fmul dword ptr [esi + 4]
faddp st(1), st(0)
fld dword ptr [esp + 01Ch]
fmul dword ptr [esi]
faddp st(1), st(0)
fstp dword ptr [esp + 07Ch]
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 01Ch]
fnstsw ax
test ah, 5
jp short loc_414e55
fchs
loc_414e55:
fld dword ptr [esp + 020h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 020h]
fnstsw ax
test ah, 5
jp short loc_414e6c
fchs
loc_414e6c:
fxch st(1)
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_414ecd
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 01Ch]
fnstsw ax
test ah, 5
jp short loc_414e90
fchs
loc_414e90:
fld dword ptr [esp + 024h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 024h]
fnstsw ax
test ah, 5
jp short loc_414ea7
fchs
loc_414ea7:
fxch st(1)
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_414ecd
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_414ec9
xor cl, cl
jmp short loc_414f36
loc_414ec9:
mov cl, 1
jmp short loc_414f36
loc_414ecd:
fld dword ptr [esp + 020h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 020h]
fnstsw ax
test ah, 5
jp short loc_414ee4
fchs
loc_414ee4:
fld dword ptr [esp + 024h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 024h]
fnstsw ax
test ah, 5
jp short loc_414efb
fchs
loc_414efb:
fxch st(1)
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_414f21
fld dword ptr [esp + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_414f1d
mov cl, 2
jmp short loc_414f36
loc_414f1d:
mov cl, 3
jmp short loc_414f36
loc_414f21:
fld dword ptr [esp + 024h]
mov cl, 4
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_414f36
mov cl, 5
loc_414f36:
fld dword ptr [esp + 054h]
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 050h]
fmul dword ptr [esp + 020h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 04Ch]
fmul dword ptr [esp + 01Ch]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 060h]
fmul dword ptr [esp + 020h]
fld dword ptr [esp + 05Ch]
fmul dword ptr [esp + 01Ch]
faddp st(1), st(0)
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 074h]
faddp st(1), st(0)
fsub dword ptr [esp + 07Ch]
fld dword ptr [esp + 018h]
fadd dword ptr [esp + 014h]
fadd st(0), st(2)
fsub dword ptr [esp + 07Ch]
fmulp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
db 0Fh,08Ah,0F2h,01h,00h,00h ; jp 0x415189
fld dword ptr [esp + 05Ch]
movzx eax, cl
cmp eax, 5
fsub dword ptr [esp + 04Ch]
fld dword ptr [esp + 060h]
fsub dword ptr [esp + 050h]
fld dword ptr [esp + 074h]
fsub dword ptr [esp + 054h]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 07Ch]
fsub dword ptr [esp + 018h]
fsub dword ptr [esp + 014h]
fsub st(0), st(3)
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 024h]
fld st(2)
fmul dword ptr [esp + 020h]
faddp st(1), st(0)
fld st(3)
fmul dword ptr [esp + 01Ch]
faddp st(1), st(0)
fdivp st(1), st(0)
fstp dword ptr [esp + 07Ch]
fxch st(1)
fmul dword ptr [esp + 07Ch]
fstp dword ptr [esp + 028h]
fmul dword ptr [esp + 07Ch]
fstp st(1)
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 07Ch]
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 04Ch]
fstp dword ptr [esp + 01Ch]
fxch st(1)
fadd dword ptr [esp + 050h]
fstp dword ptr [esp + 020h]
fadd dword ptr [esp + 054h]
fstp dword ptr [esp + 024h]
db 0Fh,087h,02Fh,01h,00h,00h ; ja 0x415150
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x415210]
dd offset loc_415210
loc_415028:
mov ecx, dword ptr [esi + 010h]
fld dword ptr [esi + 4]
mov edx, dword ptr [esi + 014h]
fld dword ptr [esi + 8]
mov eax, dword ptr [esi + 01Ch]
mov dword ptr [esp + 010h], ecx
mov ecx, dword ptr [esi + 020h]
mov dword ptr [esp + 018h], edx
mov edx, dword ptr [esp + 020h]
mov dword ptr [esp + 07Ch], eax
mov eax, dword ptr [esp + 024h]
mov dword ptr [esp + 8], ecx
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 0Ch], eax
jmp near ptr loc_415158
loc_41505f:
mov ecx, dword ptr [esi + 010h]
fld dword ptr [esi + 4]
mov edx, dword ptr [esi + 014h]
fld dword ptr [esi + 8]
mov eax, dword ptr [esi + 01Ch]
mov dword ptr [esp + 07Ch], ecx
mov ecx, dword ptr [esi + 020h]
mov dword ptr [esp + 8], edx
mov edx, dword ptr [esp + 020h]
mov dword ptr [esp + 010h], eax
mov eax, dword ptr [esp + 024h]
mov dword ptr [esp + 018h], ecx
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 0Ch], eax
jmp near ptr loc_415158
loc_415096:
mov ecx, dword ptr [esi + 014h]
fld dword ptr [esi + 8]
mov edx, dword ptr [esi + 0Ch]
fld dword ptr [esi]
mov eax, dword ptr [esi + 020h]
mov dword ptr [esp + 010h], ecx
mov ecx, dword ptr [esi + 018h]
mov dword ptr [esp + 018h], edx
mov edx, dword ptr [esp + 024h]
mov dword ptr [esp + 07Ch], eax
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [esp + 8], ecx
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 0Ch], eax
jmp near ptr loc_415158
loc_4150cc:
mov ecx, dword ptr [esi + 014h]
fld dword ptr [esi + 8]
mov edx, dword ptr [esi + 0Ch]
fld dword ptr [esi]
mov eax, dword ptr [esi + 020h]
mov dword ptr [esp + 07Ch], ecx
mov ecx, dword ptr [esi + 018h]
mov dword ptr [esp + 8], edx
mov edx, dword ptr [esp + 024h]
mov dword ptr [esp + 010h], eax
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [esp + 018h], ecx
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 0Ch], eax
jmp short loc_415158
loc_4150ff:
mov ecx, dword ptr [esi + 0Ch]
mov edx, dword ptr [esi + 010h]
mov eax, dword ptr [esi + 018h]
mov dword ptr [esp + 010h], ecx
mov ecx, dword ptr [esi + 01Ch]
mov dword ptr [esp + 018h], edx
mov dword ptr [esp + 07Ch], eax
mov dword ptr [esp + 8], ecx
jmp short loc_415139
loc_41511d:
mov ecx, dword ptr [esi + 0Ch]
mov edx, dword ptr [esi + 010h]
mov eax, dword ptr [esi + 018h]
mov dword ptr [esp + 07Ch], ecx
mov ecx, dword ptr [esi + 01Ch]
mov dword ptr [esp + 8], edx
mov dword ptr [esp + 010h], eax
mov dword ptr [esp + 018h], ecx
loc_415139:
mov edx, dword ptr [esp + 01Ch]
fld dword ptr [esi]
mov eax, dword ptr [esp + 020h]
fld dword ptr [esi + 4]
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 0Ch], eax
jmp short loc_415158
loc_415150:
fld dword ptr [esp + 07Ch]
fld dword ptr [esp + 07Ch]
loc_415158:
fld dword ptr [esp + 0Ch]
fsub st(0), st(1)
fld dword ptr [esp + 014h]
fsub st(0), st(3)
fld dword ptr [esp + 07Ch]
fsub st(0), st(4)
fmul st(0), st(2)
fld dword ptr [esp + 8]
fsub st(0), st(4)
fmul st(0), st(2)
fsubp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_415196
fstp st(0)
fstp st(0)
fstp st(0)
loc_415189:
fstp st(0)
loc_41518b:
mov byte ptr [esi + 024h], bl
loc_41518e:
pop esi
xor al, al
pop ebx
add esp, 064h
ret
loc_415196:
fld dword ptr [esp + 010h]
fsub st(0), st(4)
fmul st(0), st(2)
fld dword ptr [esp + 018h]
fsub st(0), st(4)
fmul st(0), st(2)
fsubp st(1), st(0)
fcomp dword ptr ds:[fZero]
fstp st(0)
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 041h
fstp st(0)
je short loc_41518b
fld dword ptr [esp + 0Ch]
fsub dword ptr [esp + 8]
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 07Ch]
fmulp st(1), st(0)
fld dword ptr [esp + 014h]
fsub dword ptr [esp + 07Ch]
fld dword ptr [esp + 018h]
fsub dword ptr [esp + 8]
fmulp st(1), st(0)
fsubp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jnp short loc_41518b
mov edx, dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 078h]
mov eax, dword ptr [esp + 020h]
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 024h]
mov dword ptr [ecx + 4], eax
pop esi
mov dword ptr [ecx + 8], edx
mov al, 1
pop ebx
add esp, 064h
ret
loc_415210:
dd offset loc_415028
dd offset loc_41505f
dd offset loc_415096
dd offset loc_4150cc
dd offset loc_4150ff
dd offset loc_41511d
nop
nop
nop
nop
nop
nop
nop
nop
.text ends
end
