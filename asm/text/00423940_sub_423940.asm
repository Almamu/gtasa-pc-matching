.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Pi:byte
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
extern unk_858a14:byte
extern unk_858b1c:byte
extern unk_858b34:byte
extern unk_858b40:byte
extern unk_858b8c:byte
extern unk_858c80:byte
extern unk_858cc4:byte
extern unk_858ee4:byte
extern unk_858f28:byte
extern unk_858f30:byte
extern unk_858f34:byte
extern unk_858f38:byte
extern unk_858f40:byte
extern unk_858f44:byte
extern unk_858f48:byte
public sub_423940
public loc_4239b4
public loc_4239b7
public loc_423a8a
public loc_423a90
public loc_423ab3
public loc_423ab6
public loc_423ae7
public loc_423aed
public loc_423b45
public loc_423b5a
public loc_423b80
public loc_423b93
public loc_423ba0
public loc_423bb3
public loc_423be9
public loc_423bfe
public loc_423c11
public loc_423caf
public loc_423cc8
public loc_423cd8
public loc_423d0a
public loc_423d25
public loc_423d2b
public loc_423d42
public loc_423d5d
public loc_423d69
public loc_423da3
public loc_423dc8
.text segment byte public use32 'CODE'
sub_423940:
mov eax, dword ptr ds:[_ZN6CTimer30m_snPreviousTimeInMillisecondsE]
sub esp, 060h
push esi
mov esi, dword ptr [esp + 068h]
movzx ecx, word ptr [esi + 020h]
add eax, ecx
xor edx, edx
push edi
mov edi, 01F4h
div edi
mov edi, edx
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
lea eax, [ecx + edx*1]
xor edx, edx
mov ecx, 01F4h
div ecx
cmp edx, edi
jae near ptr loc_423a90
mov edx, dword ptr [esi + 09A8h]
mov eax, dword ptr [esi + 014h]
test eax, eax
mov dword ptr [esi + 09ACh], edx
fld dword ptr [esi + 044h]
fmul dword ptr ds:[unk_858b40]
fstp dword ptr [esp + 018h]
fld dword ptr [esi + 048h]
fmul dword ptr ds:[unk_858b40]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esi + 04Ch]
fmul dword ptr ds:[unk_858b40]
je short loc_4239b4
add eax, 030h
jmp short loc_4239b7
loc_4239b4:
lea eax, [esi + 4]
loc_4239b7:
fadd dword ptr [eax + 8]
lea ecx, [esp + 0Ch]
fld dword ptr [esp + 01Ch]
fadd dword ptr [eax + 4]
fld dword ptr [esp + 018h]
fadd dword ptr [eax]
mov dword ptr [esp + 014h], 0BF800000h
fstp dword ptr [esp + 018h]
fstp dword ptr [esp + 01Ch]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 070h]
fcos
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 070h]
fsin
fstp dword ptr [esp + 010h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 0Ch]
fmul dword ptr ds:[unk_858b34]
push 1
fld dword ptr [esp + 014h]
push 0
fmul dword ptr ds:[unk_858b34]
push 0
fld dword ptr [esp + 020h]
push 0
fmul dword ptr ds:[unk_858b34]
push 0
push 0
push 0
fstp dword ptr [esp + 054h]
fxch st(1)
push 1
fadd dword ptr [esp + 038h]
lea eax, [esp + 08Ch]
push eax
lea ecx, [esp + 060h]
fstp dword ptr [esp + 048h]
push ecx
lea edx, [esp + 04Ch]
fadd dword ptr [esp + 044h]
push edx
lea eax, [esp + 044h]
push eax
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 068h]
fadd dword ptr [esp + 050h]
fstp dword ptr [esp + 05Ch]
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
je short loc_423a90
fld dword ptr [esp + 044h]
fadd dword ptr [esi + 09B0h]
fcom dword ptr [esi + 09ACh]
fnstsw ax
test ah, 5
jp short loc_423a8a
fstp st(0)
fld dword ptr [esi + 09ACh]
loc_423a8a:
fstp dword ptr [esi + 09ACh]
loc_423a90:
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [eax + 014h]
mov edx, dword ptr [eax + 010h]
push ecx
push edx
call near ptr _ZN8CGeneral11GetATanOfXYEff
fstp dword ptr [esp + 010h]
mov eax, dword ptr [esi + 014h]
add esp, 8
test eax, eax
je short loc_423ab3
add eax, 030h
jmp short loc_423ab6
loc_423ab3:
lea eax, [esi + 4]
loc_423ab6:
fld dword ptr [esi + 04Ch]
fmul dword ptr ds:[unk_858628]
fadd dword ptr [eax + 8]
mov dword ptr [esi + 0998h], 0
fsubr dword ptr [esi + 09ACh]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_423ae7
fmul dword ptr ds:[unk_858b1c]
jmp short loc_423aed
loc_423ae7:
fmul dword ptr ds:[unk_858cc4]
loc_423aed:
fstp dword ptr [esi + 0998h]
call near ptr _rand
and eax, 0Fh
mov dword ptr [esp + 06Ch], eax
fild dword ptr [esp + 06Ch]
fsub dword ptr ds:[unk_858f48]
fmul dword ptr ds:[unk_858f44]
fadd dword ptr [esi + 0998h]
fcom dword ptr ds:[fOne]
fst dword ptr [esi + 0998h]
fnstsw ax
test ah, 5
jp short loc_423b45
fld st(0)
fld dword ptr ds:[unk_858ee4]
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_423b45
fstp st(0)
fld dword ptr ds:[unk_858ee4]
jmp short loc_423b5a
loc_423b45:
fcom dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jnp short loc_423b5a
fstp st(0)
fld dword ptr ds:[fOne]
loc_423b5a:
fstp dword ptr [esi + 0998h]
fld dword ptr [esp + 070h]
fsub dword ptr [esp + 8]
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
jne short loc_423b93
jmp short loc_423b80
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
mov edi, edi
loc_423b80:
fsub dword ptr ds:[_twoPi]
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
je short loc_423b80
loc_423b93:
fcom dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jp short loc_423bb3
loc_423ba0:
fadd dword ptr ds:[_twoPi]
fcom dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jnp short loc_423ba0
loc_423bb3:
fmul dword ptr ds:[unk_858f40]
fcom dword ptr ds:[fOne]
fst dword ptr [esi + 098Ch]
fnstsw ax
test ah, 5
jp short loc_423be9
fld st(0)
fld dword ptr ds:[fMinusOne]
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_423be9
fstp st(0)
fld dword ptr ds:[fMinusOne]
jmp short loc_423bfe
loc_423be9:
fcom dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jnp short loc_423bfe
fstp st(0)
fld dword ptr ds:[fOne]
loc_423bfe:
mov eax, dword ptr [esi + 014h]
fstp dword ptr [esi + 098Ch]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_423c11
lea ecx, [esi + 4]
loc_423c11:
fld dword ptr [esp + 074h]
fsub dword ptr [ecx]
fld dword ptr [esp + 078h]
fsub dword ptr [ecx + 4]
fld dword ptr [esi + 04Ch]
fmul dword ptr [eax + 8]
fld dword ptr [esi + 048h]
fmul dword ptr [eax + 4]
faddp st(1), st(0)
fld dword ptr [eax]
fmul dword ptr [esi + 044h]
faddp st(1), st(0)
fstp dword ptr [esp + 06Ch]
fld dword ptr [esi + 04Ch]
fmul dword ptr [eax + 018h]
fld dword ptr [esi + 048h]
fmul dword ptr [eax + 014h]
faddp st(1), st(0)
fld dword ptr [esi + 044h]
fmul dword ptr [eax + 010h]
faddp st(1), st(0)
fstp dword ptr [esp + 074h]
fld st(0)
fmul dword ptr [eax + 4]
fld st(2)
fmul dword ptr [eax]
faddp st(1), st(0)
fld dword ptr [eax + 8]
fmul dword ptr ds:[fZero]
faddp st(1), st(0)
fld dword ptr [esp + 06Ch]
fmul dword ptr ds:[unk_858a14]
faddp st(1), st(0)
fstp dword ptr [esp + 070h]
fmul dword ptr [eax + 014h]
fxch st(1)
fmul dword ptr [eax + 010h]
faddp st(1), st(0)
fld dword ptr [eax + 018h]
fmul dword ptr ds:[fZero]
faddp st(1), st(0)
fld dword ptr [esp + 074h]
fmul dword ptr ds:[unk_858a14]
faddp st(1), st(0)
fld dword ptr [esp + 070h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 070h]
fnstsw ax
test ah, 5
jp short loc_423caf
fchs
loc_423caf:
fcomp dword ptr ds:[unk_858c80]
fnstsw ax
test ah, 5
jp short loc_423cc8
mov eax, dword ptr [esp + 06Ch]
mov dword ptr [esi + 0994h], eax
jmp short loc_423cd8
loc_423cc8:
fld dword ptr [esp + 070h]
fmul qword ptr ds:[unk_858f38]
fstp dword ptr [esi + 0994h]
loc_423cd8:
fld dword ptr [esi + 0994h]
fcomp dword ptr ds:[unk_858f34]
fnstsw ax
test ah, 5
jp short loc_423d0a
fld dword ptr [esi + 0994h]
fld dword ptr ds:[unk_858f30]
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_423d0a
fld dword ptr ds:[unk_858f30]
jmp short loc_423d2b
loc_423d0a:
fld dword ptr [esi + 0994h]
fcomp dword ptr ds:[unk_858f34]
fnstsw ax
test ah, 5
jp short loc_423d25
fld dword ptr [esi + 0994h]
jmp short loc_423d2b
loc_423d25:
fld dword ptr ds:[unk_858f34]
loc_423d2b:
fstp dword ptr [esi + 0994h]
fcom dword ptr ds:[fZero]
fld st(0)
fnstsw ax
test ah, 5
jp short loc_423d42
fchs
loc_423d42:
fcomp dword ptr ds:[unk_858c80]
fnstsw ax
test ah, 5
jp short loc_423d5d
mov ecx, dword ptr [esp + 074h]
fstp st(0)
mov dword ptr [esi + 0990h], ecx
jmp short loc_423d69
loc_423d5d:
fmul qword ptr ds:[unk_858f28]
fstp dword ptr [esi + 0990h]
loc_423d69:
fld dword ptr [esi + 0990h]
fcomp dword ptr ds:[unk_858b8c]
fnstsw ax
test ah, 5
jp short loc_423da3
fld dword ptr [esi + 0990h]
fld dword ptr ds:[unk_858f40]
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_423da3
pop edi
mov dword ptr [esi + 0990h], 0BF000000h
pop esi
add esp, 060h
ret
loc_423da3:
fld dword ptr [esi + 0990h]
fcomp dword ptr ds:[unk_858b8c]
fnstsw ax
test ah, 5
jp short loc_423dc8
mov edx, dword ptr [esi + 0990h]
pop edi
mov dword ptr [esi + 0990h], edx
pop esi
add esp, 060h
ret
loc_423dc8:
pop edi
mov dword ptr [esi + 0990h], 03F000000h
pop esi
add esp, 060h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
