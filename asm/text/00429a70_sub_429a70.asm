.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Pi:byte
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CTimer30m_snPreviousTimeInMillisecondsE:byte
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CGeneral11GetATanOfXYEff:near
extern _minusPi:byte
extern _rand:near
extern _twoPi:byte
extern fMinusOne:byte
extern fOne:byte
extern fZero:byte
extern unk_858628:byte
extern unk_85862c:byte
extern unk_858b18:byte
extern unk_858b1c:byte
extern unk_858b34:byte
extern unk_858b40:byte
extern unk_858b8c:byte
extern unk_858c58:byte
extern unk_858c80:byte
extern unk_858c9c:byte
extern unk_858ca4:byte
extern unk_858cc4:byte
extern unk_858cdc:byte
extern unk_858ee4:byte
extern unk_858f44:byte
extern unk_858f48:byte
extern unk_858fdc:byte
extern unk_858fe0:byte
extern unk_858fe4:byte
public sub_429a70
public loc_429ae2
public loc_429b4f
public loc_429b52
public loc_429c30
public loc_429c3a
public loc_429c53
public loc_429c59
public loc_429cc6
public loc_429ccc
public loc_429dcc
public loc_429e59
public loc_429e5c
public loc_429e8f
public loc_429ef3
public loc_429f22
public loc_429fb6
public loc_429fe7
public loc_42a049
public loc_42a04d
public loc_42a064
public loc_42a070
public loc_42a07f
public loc_42a081
public loc_42a097
public loc_42a0ba
public loc_42a0bd
public loc_42a0ea
public loc_42a0f0
public loc_42a15c
public loc_42a180
public loc_42a193
public loc_42a1a0
public loc_42a1b3
public loc_42a1e9
public loc_42a1f4
public loc_42a209
public loc_42a258
public loc_42a25b
public loc_42a2c4
public loc_42a2d0
public loc_42a2d2
public loc_42a301
public loc_42a314
public loc_42a321
public loc_42a334
public loc_42a343
public loc_42a368
public loc_42a3b3
public loc_42a3db
public loc_42a3e1
public loc_42a3f7
public loc_42a470
public loc_42a487
public loc_42a49e
public loc_42a54f
public loc_42a551
public loc_42a55b
public loc_42a5a7
public loc_42a5e5
public loc_42a60e
.text segment byte public use32 'CODE'
sub_429a70:
sub esp, 090h
push ebx
push esi
mov esi, dword ptr [esp + 09Ch]
mov al, byte ptr [esi + 03BAh]
xor bl, bl
cmp al, 029h
push edi
jne short loc_429ae2
movzx eax, byte ptr [esi + 03DFh]
mov dword ptr [esp + 0Ch], eax
fild dword ptr [esp + 0Ch]
fcomp dword ptr [esp + 0A8h]
fnstsw ax
test ah, 041h
jne short loc_429ae2
fld dword ptr [esi + 048h]
fld dword ptr [esi + 044h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 5
jp short loc_429ae2
fld dword ptr [esp + 0A4h]
mov bl, 1
fadd dword ptr ds:[unk_858fe4]
fstp dword ptr [esp + 0A4h]
loc_429ae2:
movzx ecx, word ptr [esi + 020h]
mov edx, dword ptr ds:[_ZN6CTimer30m_snPreviousTimeInMillisecondsE]
lea eax, [ecx + edx*1]
xor edx, edx
mov edi, 01F4h
div edi
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add eax, ecx
mov ecx, 01F4h
mov edi, edx
xor edx, edx
div ecx
cmp edx, edi
jae near ptr loc_42a07f
mov edx, dword ptr [esi + 09A8h]
mov eax, dword ptr [esi + 014h]
mov dword ptr [esi + 09ACh], edx
fld dword ptr [esi + 044h]
fmul dword ptr ds:[unk_858b40]
xor edi, edi
cmp eax, edi
fstp dword ptr [esp + 024h]
fld dword ptr [esi + 048h]
fmul dword ptr ds:[unk_858b40]
fstp dword ptr [esp + 028h]
fld dword ptr [esi + 04Ch]
fmul dword ptr ds:[unk_858b40]
je short loc_429b4f
add eax, 030h
jmp short loc_429b52
loc_429b4f:
lea eax, [esi + 4]
loc_429b52:
fadd dword ptr [eax + 8]
lea ecx, [esp + 04Ch]
fld dword ptr [esp + 028h]
fadd dword ptr [eax + 4]
fld dword ptr [esp + 024h]
fadd dword ptr [eax]
mov dword ptr [esp + 054h], 0BF800000h
fstp dword ptr [esp + 034h]
fstp dword ptr [esp + 038h]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 0A4h]
fcos
fst dword ptr [esp + 01Ch]
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 0A4h]
fsin
fst dword ptr [esp + 020h]
fstp dword ptr [esp + 050h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 04Ch]
fmul dword ptr ds:[unk_858b34]
push 1
fld dword ptr [esp + 054h]
push edi
fmul dword ptr ds:[unk_858b34]
push edi
fld dword ptr [esp + 060h]
push edi
fmul dword ptr ds:[unk_858b34]
push edi
push edi
push edi
push 1
fstp dword ptr [esp + 04Ch]
fxch st(1)
lea eax, [esp + 050h]
fadd dword ptr [esp + 054h]
push eax
lea ecx, [esp + 094h]
push ecx
fstp dword ptr [esp + 080h]
lea edx, [esp + 080h]
push edx
fadd dword ptr [esp + 064h]
lea eax, [esp + 060h]
push eax
fstp dword ptr [esp + 08Ch]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 06Ch]
fstp dword ptr [esp + 090h]
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
je short loc_429c59
test bl, bl
je short loc_429c30
fld dword ptr [esi + 09B0h]
fmul dword ptr ds:[unk_858b8c]
fadd dword ptr [esp + 078h]
jmp short loc_429c3a
loc_429c30:
fld dword ptr [esp + 078h]
fadd dword ptr [esi + 09B0h]
loc_429c3a:
fld dword ptr [esi + 09ACh]
fst dword ptr [esp + 0Ch]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_429c53
fstp st(0)
fld dword ptr [esp + 0Ch]
loc_429c53:
fstp dword ptr [esi + 09ACh]
loc_429c59:
mov ecx, dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 020h]
mov eax, ecx
mov dword ptr [esp + 010h], ecx
mov ecx, edx
mov dword ptr [esp + 050h], ecx
mov ecx, dword ptr [esi + 048h]
mov dword ptr [esp + 04Ch], eax
mov eax, dword ptr [esi + 044h]
mov dword ptr [esp + 044h], ecx
fld dword ptr [esp + 044h]
fmul dword ptr [esp + 044h]
mov dword ptr [esp + 040h], eax
fld dword ptr [esp + 040h]
mov al, byte ptr [esi + 042Ch]
test al, al
fmul dword ptr [esp + 040h]
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 018h], 0
faddp st(1), st(0)
mov edx, dword ptr [esp + 018h]
mov dword ptr [esp + 054h], edx
mov edx, dword ptr [esi + 04Ch]
fsqrt
mov dword ptr [esp + 048h], edx
fmul dword ptr ds:[unk_858628]
jns short loc_429cc6
fadd dword ptr ds:[unk_858c80]
jmp short loc_429ccc
loc_429cc6:
fadd dword ptr ds:[unk_858ca4]
loc_429ccc:
fstp dword ptr [esp + 01Ch]
push 1
fld dword ptr [esp + 014h]
push edi
fmul dword ptr [esp + 024h]
push edi
fld dword ptr [esp + 020h]
push edi
fmul dword ptr [esp + 02Ch]
push edi
fld dword ptr [esp + 030h]
push edi
fmul dword ptr ds:[fZero]
push edi
push 1
mov byte ptr [esi + 09B8h], 1
fstp dword ptr [esp + 04Ch]
fxch st(1)
fadd dword ptr [esp + 054h]
fstp dword ptr [esp + 030h]
mov eax, dword ptr [esp + 030h]
mov dword ptr [esp + 078h], eax
fadd dword ptr [esp + 058h]
lea eax, [esp + 050h]
push eax
lea eax, [esp + 058h]
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 050h]
mov ecx, dword ptr [esp + 038h]
fadd dword ptr [esp + 060h]
mov dword ptr [esp + 080h], ecx
lea ecx, [esp + 094h]
push ecx
fstp dword ptr [esp + 040h]
mov edx, dword ptr [esp + 040h]
mov dword ptr [esp + 088h], edx
lea edx, [esp + 080h]
push edx
push eax
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
je near ptr loc_42a070
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [eax]
mov dword ptr [esp + 040h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 044h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 048h], eax
lea ecx, [esp + 040h]
mov dword ptr [esp + 020h], 0447A0000h
mov dword ptr [esp + 0Ch], 0447A0000h
mov dword ptr [esp + 048h], 0
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 040h]
fmul dword ptr ds:[unk_85862c]
mov eax, dword ptr [esi + 014h]
cmp eax, edi
fld dword ptr [esp + 044h]
fmul dword ptr ds:[unk_85862c]
lea ecx, [eax + 030h]
fld dword ptr [esp + 048h]
fmul dword ptr ds:[unk_85862c]
fstp dword ptr [esp + 02Ch]
jne short loc_429dcc
lea ecx, [esi + 4]
loc_429dcc:
cmp eax, edi
fxch st(1)
fadd dword ptr [ecx]
fstp dword ptr [esp + 010h]
fadd dword ptr [ecx + 4]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 014h]
fadd dword ptr [ecx + 8]
mov ecx, dword ptr [esp + 010h]
mov dword ptr [esp + 034h], ecx
mov dword ptr [esp + 038h], edx
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 04Ch]
mov ecx, dword ptr [esp + 018h]
fmul dword ptr [esp + 01Ch]
mov dword ptr [esp + 03Ch], ecx
fld dword ptr [esp + 050h]
fmul dword ptr [esp + 01Ch]
fld dword ptr [esp + 054h]
fmul dword ptr [esp + 01Ch]
fstp dword ptr [esp + 06Ch]
fxch st(1)
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 024h]
mov edx, dword ptr [esp + 024h]
mov dword ptr [esp + 058h], edx
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 06Ch]
mov ecx, dword ptr [esp + 028h]
fadd dword ptr [esp + 018h]
mov dword ptr [esp + 05Ch], ecx
fstp dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [esp + 060h], edx
je short loc_429e59
add eax, 030h
jmp short loc_429e5c
loc_429e59:
lea eax, [esi + 4]
loc_429e5c:
push 1
push edi
push edi
push edi
push edi
push edi
push edi
push 1
lea ecx, [esp + 050h]
push ecx
lea edx, [esp + 094h]
push edx
lea ecx, [esp + 05Ch]
push ecx
push eax
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
je short loc_429e8f
mov dword ptr [esp + 0Ch], 0
jmp short loc_429ef3
loc_429e8f:
push 1
push edi
push edi
push edi
push edi
push edi
push edi
push 1
lea edx, [esp + 050h]
push edx
lea eax, [esp + 094h]
push eax
lea ecx, [esp + 080h]
push ecx
lea edx, [esp + 060h]
push edx
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
je short loc_429ef3
fld dword ptr [esp + 070h]
fsub dword ptr [esp + 034h]
fld dword ptr [esp + 074h]
fsub dword ptr [esp + 038h]
fld dword ptr [esp + 078h]
fsub dword ptr [esp + 03Ch]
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
fstp dword ptr [esp + 0Ch]
loc_429ef3:
fld dword ptr [esp + 040h]
mov ecx, dword ptr [esi + 014h]
cmp ecx, edi
fmul dword ptr ds:[unk_85862c]
fld dword ptr [esp + 044h]
lea eax, [ecx + 030h]
fmul dword ptr ds:[unk_85862c]
fld dword ptr [esp + 048h]
fmul dword ptr ds:[unk_85862c]
fstp dword ptr [esp + 06Ch]
jne short loc_429f22
lea eax, [esi + 4]
loc_429f22:
cmp ecx, edi
fld dword ptr [eax]
fsub st(0), st(2)
fstp dword ptr [esp + 010h]
fld dword ptr [eax + 4]
fsub st(0), st(1)
fstp dword ptr [esp + 014h]
mov edx, dword ptr [esp + 014h]
fstp st(0)
fstp st(0)
fld dword ptr [eax + 8]
mov eax, dword ptr [esp + 010h]
fsub dword ptr [esp + 06Ch]
mov dword ptr [esp + 034h], eax
mov dword ptr [esp + 038h], edx
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 04Ch]
mov eax, dword ptr [esp + 018h]
fmul dword ptr [esp + 01Ch]
mov dword ptr [esp + 03Ch], eax
fld dword ptr [esp + 050h]
fmul dword ptr [esp + 01Ch]
fld dword ptr [esp + 054h]
fmul dword ptr [esp + 01Ch]
fstp dword ptr [esp + 06Ch]
fxch st(1)
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 024h]
mov edx, dword ptr [esp + 024h]
mov dword ptr [esp + 058h], edx
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 06Ch]
mov eax, dword ptr [esp + 028h]
fadd dword ptr [esp + 018h]
mov dword ptr [esp + 05Ch], eax
lea eax, [ecx + 030h]
fstp dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [esp + 060h], edx
jne short loc_429fb6
lea eax, [esi + 4]
loc_429fb6:
push 1
push edi
push edi
push edi
push edi
push edi
push edi
push 1
lea ecx, [esp + 050h]
push ecx
lea edx, [esp + 094h]
push edx
lea ecx, [esp + 05Ch]
push ecx
push eax
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
je short loc_429fe7
fld dword ptr ds:[fZero]
jmp short loc_42a04d
loc_429fe7:
push 1
push edi
push edi
push edi
push edi
push edi
push edi
push 1
lea edx, [esp + 050h]
push edx
lea eax, [esp + 094h]
push eax
lea ecx, [esp + 080h]
push ecx
lea edx, [esp + 060h]
push edx
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
je short loc_42a049
fld dword ptr [esp + 070h]
fsub dword ptr [esp + 034h]
fld dword ptr [esp + 074h]
fsub dword ptr [esp + 038h]
fld dword ptr [esp + 078h]
fsub dword ptr [esp + 03Ch]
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
jmp short loc_42a04d
loc_42a049:
fld dword ptr [esp + 020h]
loc_42a04d:
fcomp dword ptr [esp + 0Ch]
fnstsw ax
test ah, 041h
jne short loc_42a064
mov dword ptr [esi + 0994h], 03F000000h
jmp short loc_42a081
loc_42a064:
mov dword ptr [esi + 0994h], 0BF000000h
jmp short loc_42a081
loc_42a070:
mov byte ptr [esi + 09B8h], 0
mov dword ptr [esi + 0994h], edi
jmp short loc_42a081
loc_42a07f:
xor edi, edi
loc_42a081:
cmp byte ptr [esi + 03BAh], 030h
jne short loc_42a097
mov byte ptr [esi + 09B8h], 0
mov dword ptr [esi + 0994h], edi
loc_42a097:
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [eax + 014h]
mov edx, dword ptr [eax + 010h]
push ecx
push edx
call near ptr _ZN8CGeneral11GetATanOfXYEff
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esi + 014h]
add esp, 8
cmp eax, edi
je short loc_42a0ba
add eax, 030h
jmp short loc_42a0bd
loc_42a0ba:
lea eax, [esi + 4]
loc_42a0bd:
fld dword ptr [esi + 04Ch]
fmul dword ptr ds:[unk_858628]
fadd dword ptr [eax + 8]
mov dword ptr [esi + 0998h], edi
fsubr dword ptr [esi + 09ACh]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_42a0ea
fmul dword ptr ds:[unk_858b1c]
jmp short loc_42a0f0
loc_42a0ea:
fmul dword ptr ds:[unk_858cc4]
loc_42a0f0:
fstp dword ptr [esi + 0998h]
call near ptr _rand
and eax, 0Fh
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 020h]
fsub dword ptr ds:[unk_858f48]
fmul dword ptr ds:[unk_858f44]
fadd dword ptr [esi + 0998h]
fst dword ptr [esi + 0998h]
fld dword ptr ds:[unk_858b8c]
fsubr st(0), st(1)
fstp dword ptr [esp + 030h]
fst dword ptr [esp + 0Ch]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp near ptr loc_42a1e9
fld dword ptr [esp + 0Ch]
fld dword ptr ds:[unk_858ee4]
fcomp dword ptr [esp + 0Ch]
fnstsw ax
test ah, 041h
jne short loc_42a15c
fstp st(0)
fld dword ptr ds:[unk_858ee4]
loc_42a15c:
fstp dword ptr [esi + 0998h]
fld dword ptr [esp + 0A4h]
fsub dword ptr [esp + 01Ch]
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
jne short loc_42a193
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_42a180:
fsub dword ptr ds:[_twoPi]
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
je short loc_42a180
loc_42a193:
fcom dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jp short loc_42a1b3
loc_42a1a0:
fadd dword ptr ds:[_twoPi]
fcom dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jnp short loc_42a1a0
loc_42a1b3:
fmul dword ptr ds:[unk_858b18]
fcom dword ptr ds:[fOne]
fst dword ptr [esi + 098Ch]
fnstsw ax
test ah, 5
jp short loc_42a1f4
fld st(0)
fld dword ptr ds:[fMinusOne]
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_42a1f4
fstp st(0)
fld dword ptr ds:[fMinusOne]
jmp short loc_42a209
loc_42a1e9:
fld dword ptr ds:[fOne]
jmp near ptr loc_42a15c
loc_42a1f4:
fcom dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jnp short loc_42a209
fstp st(0)
fld dword ptr ds:[fOne]
loc_42a209:
fstp dword ptr [esi + 098Ch]
fld dword ptr [esp + 0A8h]
fcomp dword ptr ds:[unk_858b34]
fnstsw ax
test ah, 041h
je near ptr loc_42a2c4
mov al, byte ptr [esp + 0ACh]
test al, al
je near ptr loc_42a2c4
fld dword ptr [esi + 044h]
mov eax, dword ptr [esi + 014h]
cmp eax, edi
fmul dword ptr ds:[unk_858b40]
fld dword ptr [esi + 048h]
fmul dword ptr ds:[unk_858b40]
fstp dword ptr [esp + 068h]
je short loc_42a258
add eax, 030h
jmp short loc_42a25b
loc_42a258:
lea eax, [esi + 4]
loc_42a25b:
fadd dword ptr [eax]
fld dword ptr [esp + 068h]
fadd dword ptr [eax + 4]
movzx eax, byte ptr [esi + 03DFh]
fxch st(1)
mov dword ptr [esp + 020h], eax
fsub dword ptr [esi + 03ECh]
fstp dword ptr [esp + 024h]
fsub dword ptr [esi + 03F0h]
fild dword ptr [esp + 020h]
fstp dword ptr [esp + 0Ch]
fld st(0)
fmulp st(1), st(0)
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 024h]
faddp st(1), st(0)
fsqrt
fsub dword ptr [esp + 0Ch]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jnp short loc_42a2d0
fmul dword ptr ds:[unk_858c9c]
fld dword ptr ds:[unk_858ca4]
fsub dword ptr [esp + 0Ch]
fdivp st(1), st(0)
fstp dword ptr [esi + 0990h]
jmp short loc_42a2d2
loc_42a2c4:
mov dword ptr [esi + 0990h], 0BF4CCCCDh
jmp short loc_42a2d2
loc_42a2d0:
fstp st(0)
loc_42a2d2:
fld dword ptr [esi + 0990h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp near ptr loc_42a3b3
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 0A4h]
fcom dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jp short loc_42a314
loc_42a301:
fadd dword ptr ds:[_twoPi]
fcom dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jnp short loc_42a301
loc_42a314:
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
jne short loc_42a334
loc_42a321:
fsub dword ptr ds:[_twoPi]
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
je short loc_42a321
loc_42a334:
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_42a343
fchs
loc_42a343:
fld dword ptr ds:[unk_858fe0]
fmul st(0), st(1)
fsubr dword ptr ds:[fOne]
fld dword ptr ds:[fZero]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_42a368
fstp st(0)
fld dword ptr ds:[fZero]
loc_42a368:
fmul dword ptr [esi + 0990h]
fstp dword ptr [esi + 0990h]
fcomp dword ptr ds:[unk_858fe4]
fnstsw ax
test ah, 041h
jne short loc_42a3b3
mov eax, dword ptr [esi + 014h]
fld dword ptr [esi + 04Ch]
fmul dword ptr [eax + 018h]
add eax, 010h
fld dword ptr [esi + 048h]
fmul dword ptr [eax + 4]
faddp st(1), st(0)
fld dword ptr [eax]
fmul dword ptr [esi + 044h]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_42a3b3
mov dword ptr [esi + 0990h], 03E99999Ah
loc_42a3b3:
fld dword ptr [esp + 030h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_42a3f7
fld dword ptr [esp + 030h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp short loc_42a3db
fld dword ptr [esp + 030h]
jmp short loc_42a3e1
loc_42a3db:
fld dword ptr ds:[fOne]
loc_42a3e1:
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fmul dword ptr [esi + 0990h]
fstp dword ptr [esi + 0990h]
fstp st(0)
loc_42a3f7:
fld dword ptr [esi + 0990h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp near ptr loc_42a551
movzx edx, byte ptr [esi + 03D0h]
mov ecx, dword ptr [esi + 014h]
mov dword ptr [esp + 020h], edx
fild dword ptr [esp + 020h]
fld dword ptr [esi + 04Ch]
fmul dword ptr [ecx + 018h]
fld dword ptr [esi + 048h]
fmul dword ptr [ecx + 014h]
faddp st(1), st(0)
fld dword ptr [esi + 044h]
fmul dword ptr [ecx + 010h]
faddp st(1), st(0)
fmul dword ptr ds:[unk_858b34]
fsubp st(1), st(0)
fmul dword ptr ds:[unk_858b1c]
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jnp short loc_42a470
fld st(0)
fld dword ptr ds:[fZero]
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_42a470
fstp st(0)
fld dword ptr ds:[fZero]
jmp short loc_42a487
loc_42a470:
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_42a487
fstp st(0)
fld dword ptr ds:[fOne]
loc_42a487:
fchs
fcom dword ptr [esi + 0990h]
fnstsw ax
test ah, 5
jp short loc_42a49e
fstp st(0)
fld dword ptr [esi + 0990h]
loc_42a49e:
mov dl, byte ptr [esi + 03D9h]
fst dword ptr [esi + 0990h]
test dl, dl
je near ptr loc_42a54f
fcomp dword ptr ds:[unk_858fdc]
fnstsw ax
test ah, 5
jp near ptr loc_42a551
mov al, byte ptr [esi + 09B8h]
test al, al
jne near ptr loc_42a55b
movsx edx, dl
mov dword ptr [esp + 020h], edx
add ecx, 010h
mov eax, dword ptr [ecx]
fild dword ptr [esp + 020h]
mov dword ptr [esp + 010h], eax
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 018h], ecx
fmul dword ptr ds:[unk_858cdc]
fld dword ptr [esp + 010h]
fmul st(0), st(1)
fld dword ptr [esp + 014h]
fmul st(0), st(2)
fstp dword ptr [esp + 014h]
fxch st(1)
fmul dword ptr ds:[fZero]
fstp dword ptr [esp + 018h]
fadd dword ptr [esi + 044h]
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
fld dword ptr [esp + 014h]
fadd dword ptr [esi + 048h]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 028h]
fadd dword ptr [esi + 04Ch]
mov dword ptr [esi + 044h], eax
mov dword ptr [esi + 048h], ecx
fstp dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [esi + 04Ch], edx
jmp short loc_42a551
loc_42a54f:
fstp st(0)
loc_42a551:
mov al, byte ptr [esi + 09B8h]
test al, al
je short loc_42a5a7
loc_42a55b:
mov eax, dword ptr [esi + 014h]
add eax, 010h
mov ecx, dword ptr [eax]
mov dword ptr [esp + 010h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 014h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 018h], eax
lea ecx, [esp + 010h]
mov dword ptr [esp + 018h], 0
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 014h]
fmul dword ptr [esi + 048h]
fld dword ptr [esp + 018h]
fmul dword ptr [esi + 04Ch]
faddp st(1), st(0)
fld dword ptr [esp + 010h]
fmul dword ptr [esi + 044h]
faddp st(1), st(0)
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esi + 0990h]
loc_42a5a7:
fld dword ptr [esi + 0990h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp short loc_42a5e5
fld dword ptr [esi + 0990h]
fld dword ptr ds:[fMinusOne]
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_42a5e5
pop edi
mov dword ptr [esi + 0990h], 0BF800000h
pop esi
pop ebx
add esp, 090h
ret
loc_42a5e5:
fld dword ptr [esi + 0990h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp short loc_42a60e
mov ecx, dword ptr [esi + 0990h]
pop edi
mov dword ptr [esi + 0990h], ecx
pop esi
pop ebx
add esp, 090h
ret
loc_42a60e:
pop edi
mov dword ptr [esi + 0990h], 03F800000h
pop esi
pop ebx
add esp, 090h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
