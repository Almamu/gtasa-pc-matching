.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Pi:byte
extern _Z15FindPlayerCoorsi:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CGeneral11GetATanOfXYEff:near
extern _minusPi:byte
extern _twoPi:byte
extern fOne:byte
extern fZero:byte
extern unk_858b34:byte
extern unk_858b90:byte
extern unk_858c84:byte
extern unk_858fc8:byte
extern unk_858fd0:byte
extern unk_858fd4:byte
public sub_429090
public loc_4290a6
public loc_429111
public loc_42912f
public loc_429191
public loc_42919b
public loc_4291ae
public loc_4291f0
public loc_429203
public loc_429210
public loc_429223
public loc_429299
public loc_4292a1
public loc_4292be
public loc_4292d8
public loc_4292da
.text segment byte public use32 'CODE'
sub_429090:
sub esp, 020h
push esi
mov esi, dword ptr [esp + 028h]
mov eax, dword ptr [esi + 014h]
test eax, eax
push edi
lea edi, [eax + 030h]
jne short loc_4290a6
lea edi, [esi + 4]
loc_4290a6:
lea eax, [esp + 01Ch]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [eax + 4]
fsub dword ptr [edi + 4]
add esp, 8
fld dword ptr [eax]
lea ecx, [esp + 010h]
fsub dword ptr [edi]
mov dword ptr [esp + 018h], 0
fstp dword ptr [esp + 010h]
fstp dword ptr [esp + 014h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 014h]
mov al, byte ptr [esi + 020h]
fchs
test al, 1
mov dword ptr [esp + 010h], ecx
fld dword ptr [esp + 010h]
je short loc_429111
fmul dword ptr ds:[unk_858fd4]
fstp dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858fd4]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858fd4]
jmp short loc_42912f
loc_429111:
fmul dword ptr ds:[unk_858fd0]
fstp dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858fd0]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858fd0]
loc_42912f:
lea edx, [esp + 01Ch]
fstp dword ptr [esp + 018h]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [esp + 018h]
fadd dword ptr [eax]
mov ecx, dword ptr [esi + 014h]
fld dword ptr [esp + 01Ch]
add esp, 8
fadd dword ptr [eax + 4]
mov eax, dword ptr [ecx + 014h]
fld dword ptr [ecx + 010h]
mov dword ptr [esp + 02Ch], eax
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 02Ch]
fld st(1)
fmul st(0), st(2)
faddp st(1), st(0)
fsqrt
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp short loc_429191
fdivr dword ptr ds:[fOne]
fld st(0)
fmul st(0), st(2)
fstp dword ptr [esp + 8]
fmul dword ptr [esp + 02Ch]
fstp dword ptr [esp + 02Ch]
jmp short loc_42919b
loc_429191:
fstp st(0)
mov dword ptr [esp + 8], 03F800000h
loc_42919b:
test ecx, ecx
fstp st(0)
lea edx, [ecx + 030h]
jne near ptr loc_429299
lea edx, [esi + 4]
lea eax, [esi + 4]
loc_4291ae:
fsub dword ptr [edx + 4]
sub esp, 8
fstp dword ptr [esp + 4]
fsub dword ptr [eax]
fstp dword ptr [esp]
call near ptr _ZN8CGeneral11GetATanOfXYEff
mov ecx, dword ptr [esp + 034h]
fstp dword ptr [esp + 014h]
mov edx, dword ptr [esp + 010h]
push ecx
push edx
call near ptr _ZN8CGeneral11GetATanOfXYEff
fsubr dword ptr [esp + 01Ch]
add esp, 010h
fcom dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jp short loc_429203
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_4291f0:
fadd dword ptr ds:[_twoPi]
fcom dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jnp short loc_4291f0
loc_429203:
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
jne short loc_429223
loc_429210:
fsub dword ptr ds:[_twoPi]
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
je short loc_429210
loc_429223:
lea eax, [esi + 044h]
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 010h], ecx
movzx ecx, byte ptr [esi + 03D0h]
mov dword ptr [esp + 02Ch], ecx
mov dword ptr [esp + 014h], edx
mov eax, dword ptr [eax + 8]
fild dword ptr [esp + 02Ch]
mov dword ptr [esp + 018h], eax
pop edi
pop esi
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 0Ch]
fmul dword ptr [esp + 0Ch]
fld dword ptr [esp + 8]
fmul dword ptr [esp + 8]
faddp st(1), st(0)
fsqrt
fmul dword ptr ds:[unk_858b34]
fsubr dword ptr [esp + 024h]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp short loc_4292a1
fcomp dword ptr ds:[unk_858fc8]
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [ecx], 0BDCCCCCDh
fnstsw ax
test ah, 5
jp short loc_4292da
mov dword ptr [ecx], 0BE4CCCCDh
jmp short loc_4292da
loc_429299:
lea eax, [ecx + 030h]
jmp near ptr loc_4291ae
loc_4292a1:
fdiv dword ptr [esp + 024h]
fcom dword ptr ds:[unk_858c84]
fnstsw ax
test ah, 041h
jne short loc_4292be
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [edx], 03F800000h
jmp short loc_4292d8
loc_4292be:
fld dword ptr ds:[unk_858c84]
mov eax, dword ptr [esp + 02Ch]
fsub st(0), st(1)
fmul dword ptr ds:[unk_858b90]
fsubr dword ptr ds:[fOne]
fstp dword ptr [eax]
loc_4292d8:
fstp st(0)
loc_4292da:
mov ecx, dword ptr [esp + 030h]
mov edx, dword ptr [esp + 028h]
mov eax, dword ptr [esp + 034h]
mov dword ptr [ecx], 0
fstp dword ptr [edx]
mov byte ptr [eax], 0
add esp, 020h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
