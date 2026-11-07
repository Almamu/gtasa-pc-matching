.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CGameLogic17LaRiotsActiveHereEv:near
extern _ZN10FxSystem_c11PlayAndKillEv:near
extern _ZN11FxManager_c14CreateFxSystemEPcP5RwV3dP11RwMatrixTagh:near
extern _ZN12CFireManager9StartFireE7CVectorfhP7CEntityjah:near
extern _ZN5CFire11ProcessFireEv:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CTimer30m_snPreviousTimeInMillisecondsE:byte
extern _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity:near
extern _ZN7CReplay4ModeE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffhhhhhfbfbfbb:near
extern _ZN8CShadows17StoreStaticShadowEjhP9RwTextureP7CVectorffffshhhfffbf:near
extern __ftol2:near
extern _ceil:near
extern _rand:near
extern gpShadowExplosionTex:byte
extern _twoPi:byte
extern aRiot_smoke:byte
extern fMinusOne:byte
extern g_fxMan:byte
extern randomf:near
extern unk_85862c:byte
extern unk_858b3c:byte
extern unk_858b44:byte
extern unk_858b8c:byte
extern unk_858b90:byte
extern unk_858c7c:byte
extern unk_858c80:byte
extern unk_858c98:byte
extern unk_858ca0:byte
extern unk_858cc8:byte
extern unk_858f08:byte
extern unk_858f48:byte
extern unk_858fe8:byte
extern unk_859028:byte
extern unk_85f070:byte
extern unk_862d08:byte
extern unk_862d50:byte
extern unk_863a4c:byte
extern unk_863a50:byte
extern unk_8ccff0:byte
extern unk_8ccff1:byte
extern unk_8ccff2:byte
extern unk_b6f02c:byte
extern unk_b6f038:byte
extern unk_b6f03c:byte
extern unk_b6f99c:byte
extern unk_b6f9a0:byte
extern unk_b6f9a4:byte
public _ZN12CFireManager6UpdateEv
public loc_53af30
public loc_53af3c
public loc_53afe1
public loc_53afe6
public loc_53b03b
public loc_53b040
public loc_53b08b
public loc_53b0ad
public loc_53b15b
public loc_53b17e
public loc_53b1a0
public loc_53b1a6
public loc_53b271
public loc_53b280
public loc_53b290
public loc_53b2b7
public loc_53b2d4
public loc_53b2f3
public loc_53b319
public loc_53b348
public loc_53b377
public loc_53b3a6
public loc_53b3d2
public loc_53b3fe
public loc_53b42a
public loc_53b470
public loc_53b53b
public loc_53b590
public loc_53b594
public loc_53b6de
public loc_53b6e3
public loc_53bab0
public loc_53babc
.text segment byte public use32 'CODE'
_ZN12CFireManager6UpdateEv:
push ebp
mov ebp, esp
and esp, 0FFFFFFF8h
sub esp, 0F0h
cmp byte ptr ds:[_ZN7CReplay4ModeE], 1
push ebx
push ebp
push esi
mov ebx, ecx
push edi
mov dword ptr [esp + 04Ch], ebx
je near ptr loc_53babc
mov esi, ebx
mov edi, 03Ch
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_53af30:
test byte ptr [esi], 1
je short loc_53af3c
mov ecx, esi
call near ptr _ZN5CFire11ProcessFireEv
loc_53af3c:
add esi, 028h
dec edi
jne short loc_53af30
call near ptr _ZN10CGameLogic17LaRiotsActiveHereEv
test al, al
je near ptr loc_53b17e
mov eax, 010624DD3h
mul dword ptr ds:[_ZN6CTimer30m_snPreviousTimeInMillisecondsE]
mov ecx, edx
mov eax, 010624DD3h
mul dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
shr ecx, 5
shr edx, 5
cmp edx, ecx
je near ptr loc_53b17e
call near ptr _rand
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[_twoPi]
fstp dword ptr [esp + 024h]
call near ptr _rand
mov dword ptr [esp + 030h], eax
fild dword ptr [esp + 030h]
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
mov dword ptr [esp + 020h], 041200000h
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_858fe8]
fadd dword ptr ds:[unk_85f070]
fld dword ptr [esp + 024h]
fsin
fmul st(0), st(1)
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 024h]
fcos
fmul st(0), st(1)
fstp dword ptr [esp + 01Ch]
fstp st(0)
je short loc_53afe1
add eax, 030h
jmp short loc_53afe6
loc_53afe1:
mov eax, offset unk_b6f02c
loc_53afe6:
fld dword ptr [esp + 018h]
lea edx, [esp + 028h]
fadd dword ptr [eax]
push edx
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 020h]
fadd dword ptr [eax + 4]
fstp dword ptr [esp + 020h]
mov edx, dword ptr [esp + 020h]
fld dword ptr [eax + 8]
lea eax, [esp + 033h]
fadd dword ptr ds:[unk_85862c]
push eax
mov eax, dword ptr [esp + 020h]
fstp dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 028h]
push ecx
push edx
push eax
call near ptr _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity
fstp dword ptr [esp + 034h]
mov eax, dword ptr ds:[unk_b6f03c]
add esp, 014h
test eax, eax
je short loc_53b03b
add eax, 030h
jmp short loc_53b040
loc_53b03b:
mov eax, offset unk_b6f02c
loc_53b040:
fld dword ptr [esp + 020h]
lea ecx, [esp + 040h]
fsub dword ptr [eax + 8]
fld dword ptr [esp + 01Ch]
fsub dword ptr [eax + 4]
fld dword ptr [esp + 018h]
fsub dword ptr [eax]
fstp dword ptr [esp + 040h]
fstp dword ptr [esp + 044h]
fstp dword ptr [esp + 048h]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_53b08b
add eax, 010h
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 034h], ecx
mov dword ptr [esp + 038h], edx
mov dword ptr [esp + 03Ch], eax
jmp short loc_53b0ad
loc_53b08b:
fld dword ptr ds:[unk_b6f038]
mov dword ptr [esp + 03Ch], 0
fsin
fchs
fstp dword ptr [esp + 034h]
fld dword ptr ds:[unk_b6f038]
fcos
fstp dword ptr [esp + 038h]
loc_53b0ad:
mov eax, dword ptr [esp + 028h]
test eax, eax
je near ptr loc_53b17e
test byte ptr [eax + 01Eh], 1
je near ptr loc_53b17e
mov al, byte ptr [esp + 02Fh]
test al, al
je near ptr loc_53b17e
fld dword ptr [esp + 020h]
fcomp dword ptr ds:[unk_858b8c]
fnstsw ax
test ah, 041h
jne near ptr loc_53b17e
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 048h]
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 044h]
faddp st(1), st(0)
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 040h]
faddp st(1), st(0)
fcomp qword ptr ds:[unk_862d08]
fnstsw ax
test ah, 041h
je short loc_53b15b
call near ptr _rand
cmp eax, 03FFFh
jl short loc_53b15b
push 1
push 5
push 07530h
push 0
push 1
push 040200000h
push 03F000000h
call near ptr randomf
mov edx, dword ptr [esp + 034h]
mov eax, dword ptr [esp + 038h]
sub esp, 8
fstp dword ptr [esp + 0Ch]
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 044h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov ecx, ebx
call near ptr _ZN12CFireManager9StartFireE7CVectorfhP7CEntityjah
jmp short loc_53b17e
loc_53b15b:
push 1
push 0
lea eax, [esp + 020h]
push eax
push offset aRiot_smoke
mov ecx, offset g_fxMan
call near ptr _ZN11FxManager_c14CreateFxSystemEPcP5RwV3dP11RwMatrixTagh
test eax, eax
je short loc_53b17e
mov ecx, eax
call near ptr _ZN10FxSystem_c11PlayAndKillEv
loc_53b17e:
xor esi, esi
xor eax, eax
mov ecx, 0Fh
lea edi, [esp + 0A0h]
rep stosd
mov dword ptr [esp + 024h], esi
mov edx, ebx
mov eax, 03Ch
jmp short loc_53b1a0
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_53b1a0:
test byte ptr [edx], 1
je short loc_53b1a6
inc esi
loc_53b1a6:
add edx, 028h
dec eax
jne short loc_53b1a0
test esi, esi
mov dword ptr [esp + 024h], esi
jle near ptr loc_53babc
lea edx, [esp + 0A1h]
mov eax, 3
sub eax, edx
mov dword ptr [esp + 088h], eax
lea ecx, [esp + 0A1h]
mov ebp, 2
sub ebp, ecx
lea ecx, [esp + 0A1h]
mov eax, 4
sub eax, ecx
mov dword ptr [esp + 080h], eax
lea edx, [esp + 0A1h]
mov eax, 5
sub eax, edx
mov dword ptr [esp + 090h], eax
lea ecx, [esp + 0A1h]
mov eax, 6
sub eax, ecx
mov dword ptr [esp + 08Ch], eax
lea edx, [esp + 0A1h]
mov eax, 7
sub eax, edx
mov dword ptr [esp + 060h], eax
mov eax, 8
lea ecx, [esp + 0A1h]
sub eax, ecx
mov dword ptr [esp + 05Ch], eax
mov eax, 9
lea edx, [esp + 0A1h]
sub eax, edx
mov dword ptr [esp + 084h], ebp
mov dword ptr [esp + 070h], eax
mov dword ptr [esp + 064h], 0
mov dword ptr [esp + 068h], 0
mov dword ptr [esp + 06Ch], 0
jmp short loc_53b280
loc_53b271:
mov ebp, dword ptr [esp + 084h]
mov ebx, dword ptr [esp + 04Ch]
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_53b280:
fld dword ptr ds:[fMinusOne]
or edi, 0FFFFFFFFh
xor esi, esi
lea ecx, [ebx + 01Ch]
mov edi, edi
loc_53b290:
mov al, byte ptr [esp + esi*1 + 0A0h]
test al, al
lea edx, [esp + esi*1 + 0A1h]
jne short loc_53b2b7
test byte ptr [ecx - 01Ch], 1
je short loc_53b2b7
fcom dword ptr [ecx]
fnstsw ax
test ah, 5
jp short loc_53b2b7
fstp st(0)
mov edi, esi
fld dword ptr [ecx]
loc_53b2b7:
cmp byte ptr [edx], 0
jne short loc_53b2d4
test byte ptr [ecx + 0Ch], 1
je short loc_53b2d4
fcom dword ptr [ecx + 028h]
fnstsw ax
test ah, 5
jp short loc_53b2d4
fstp st(0)
lea edi, [esi + 1]
fld dword ptr [ecx + 028h]
loc_53b2d4:
mov al, byte ptr [edx + 1]
test al, al
jne short loc_53b2f3
test byte ptr [ecx + 034h], 1
je short loc_53b2f3
fcom dword ptr [ecx + 050h]
fnstsw ax
test ah, 5
jp short loc_53b2f3
fstp st(0)
lea edi, [edx + ebp*1]
fld dword ptr [ecx + 050h]
loc_53b2f3:
mov al, byte ptr [edx + 2]
test al, al
jne short loc_53b319
test byte ptr [ecx + 05Ch], 1
je short loc_53b319
fcom dword ptr [ecx + 078h]
fnstsw ax
test ah, 5
jp short loc_53b319
mov eax, dword ptr [esp + 088h]
fstp st(0)
fld dword ptr [ecx + 078h]
lea edi, [eax + edx*1]
loc_53b319:
mov al, byte ptr [edx + 3]
test al, al
jne short loc_53b348
test byte ptr [ecx + 084h], 1
je short loc_53b348
fcom dword ptr [ecx + 0A0h]
fnstsw ax
test ah, 5
jp short loc_53b348
mov eax, dword ptr [esp + 080h]
fstp st(0)
fld dword ptr [ecx + 0A0h]
lea edi, [eax + edx*1]
loc_53b348:
mov al, byte ptr [edx + 4]
test al, al
jne short loc_53b377
test byte ptr [ecx + 0ACh], 1
je short loc_53b377
fcom dword ptr [ecx + 0C8h]
fnstsw ax
test ah, 5
jp short loc_53b377
mov eax, dword ptr [esp + 090h]
fstp st(0)
fld dword ptr [ecx + 0C8h]
lea edi, [eax + edx*1]
loc_53b377:
mov al, byte ptr [edx + 5]
test al, al
jne short loc_53b3a6
test byte ptr [ecx + 0D4h], 1
je short loc_53b3a6
fcom dword ptr [ecx + 0F0h]
fnstsw ax
test ah, 5
jp short loc_53b3a6
mov eax, dword ptr [esp + 08Ch]
fstp st(0)
fld dword ptr [ecx + 0F0h]
lea edi, [eax + edx*1]
loc_53b3a6:
mov al, byte ptr [edx + 6]
test al, al
jne short loc_53b3d2
test byte ptr [ecx + 0FCh], 1
je short loc_53b3d2
fcom dword ptr [ecx + 0118h]
fnstsw ax
test ah, 5
jp short loc_53b3d2
mov eax, dword ptr [esp + 060h]
fstp st(0)
fld dword ptr [ecx + 0118h]
lea edi, [eax + edx*1]
loc_53b3d2:
mov al, byte ptr [edx + 7]
test al, al
jne short loc_53b3fe
test byte ptr [ecx + 0124h], 1
je short loc_53b3fe
fcom dword ptr [ecx + 0140h]
fnstsw ax
test ah, 5
jp short loc_53b3fe
mov eax, dword ptr [esp + 05Ch]
fstp st(0)
fld dword ptr [ecx + 0140h]
lea edi, [eax + edx*1]
loc_53b3fe:
mov al, byte ptr [edx + 8]
test al, al
jne short loc_53b42a
test byte ptr [ecx + 014Ch], 1
je short loc_53b42a
fcom dword ptr [ecx + 0168h]
fnstsw ax
test ah, 5
jp short loc_53b42a
mov eax, dword ptr [esp + 070h]
fstp st(0)
fld dword ptr [ecx + 0168h]
lea edi, [eax + edx*1]
loc_53b42a:
add esi, 0Ah
add ecx, 0190h
cmp esi, 03Ch
jl near ptr loc_53b290
mov ecx, dword ptr [esp + 064h]
fstp st(0)
mov edx, dword ptr [esp + 068h]
mov eax, dword ptr [esp + 06Ch]
mov esi, dword ptr [esp + 04Ch]
xor ebx, ebx
xor ebp, ebp
mov dword ptr [esp + 028h], 0
mov dword ptr [esp + 040h], ecx
mov dword ptr [esp + 044h], edx
mov dword ptr [esp + 048h], eax
add esi, 8
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_53b470:
mov al, byte ptr [esp + ebp*1 + 0A0h]
test al, al
jne near ptr loc_53b53b
test byte ptr [esi - 8], 1
je near ptr loc_53b53b
mov edx, dword ptr [esp + 04Ch]
fld dword ptr [esi - 4]
lea ecx, [edi + edi*4]
fsub dword ptr [edx + ecx*8 + 4]
lea eax, [edx + ecx*8 + 4]
fld dword ptr [esi]
fsub dword ptr [eax + 4]
fld st(1)
fmulp st(2), st(0)
fld st(0)
fmul st(0), st(1)
faddp st(2), st(0)
fxch st(1)
fsqrt
fstp st(1)
fcomp dword ptr ds:[unk_858b44]
fnstsw ax
test ah, 5
jp short loc_53b53b
fld dword ptr [esp + 028h]
sub esp, 8
fadd dword ptr [esi + 014h]
fstp dword ptr [esp + 030h]
fld dword ptr [esi + 014h]
fstp qword ptr [esp]
call near ptr _ceil
add esp, 8
call near ptr __ftol2
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
add ebx, eax
mov eax, dword ptr [esp + 024h]
dec eax
fld st(0)
mov byte ptr [esp + ebp*1 + 0A0h], 1
fmul dword ptr [esi - 4]
mov dword ptr [esp + 024h], eax
fld st(1)
fmul dword ptr [esi]
fstp dword ptr [esp + 098h]
fxch st(1)
fmul dword ptr [esi + 4]
fstp dword ptr [esp + 09Ch]
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 044h]
fadd dword ptr [esp + 098h]
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 048h]
fadd dword ptr [esp + 09Ch]
fstp dword ptr [esp + 048h]
loc_53b53b:
inc ebp
add esi, 028h
cmp ebp, 03Ch
jl near ptr loc_53b470
fld dword ptr [esp + 028h]
fcomp dword ptr ds:[unk_858b90]
fnstsw ax
test ah, 041h
jne near ptr loc_53bab0
test ebx, ebx
je near ptr loc_53bab0
fld dword ptr [esp + 028h]
fsub dword ptr ds:[unk_858b44]
fadd dword ptr ds:[unk_858b3c]
fld dword ptr ds:[unk_858f48]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_53b590
fstp st(0)
mov dword ptr [esp + 030h], 040E00000h
jmp short loc_53b594
loc_53b590:
fstp dword ptr [esp + 030h]
loc_53b594:
call near ptr _rand
mov ecx, dword ptr [esp + 04Ch]
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
lea eax, [edi + edi*4]
lea esi, [ecx + eax*8]
lea edi, [esi + 4]
fmul dword ptr ds:[unk_858c7c]
mov edx, edi
mov eax, dword ptr [edx]
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
fmul dword ptr ds:[unk_862d50]
mov dword ptr [esp + 07Ch], edx
mov dword ptr [esp + 074h], eax
movzx eax, byte ptr ds:[unk_8ccff2]
push 0
fadd dword ptr ds:[unk_858cc8]
mov dword ptr [esp + 014h], eax
push 0
push 042200000h
fstp dword ptr [esp + 020h]
push 03F800000h
fld dword ptr [esp + 08Ch]
mov dword ptr [esp + 088h], ecx
fadd dword ptr ds:[unk_858c80]
push 041200000h
fstp dword ptr [esp + 090h]
fild dword ptr [esp + 024h]
fmul dword ptr [esp + 028h]
call near ptr __ftol2
movzx ecx, byte ptr ds:[unk_8ccff1]
mov dword ptr [esp + 024h], ecx
fild dword ptr [esp + 024h]
push eax
fmul dword ptr [esp + 02Ch]
call near ptr __ftol2
movzx edx, byte ptr ds:[unk_8ccff0]
mov dword ptr [esp + 028h], edx
fild dword ptr [esp + 028h]
push eax
fmul dword ptr [esp + 030h]
call near ptr __ftol2
fld dword ptr [esp + 04Ch]
fmul dword ptr ds:[unk_863a50]
push eax
push 0
push ecx
fstp dword ptr [esp]
push 0
fld dword ptr [esp + 05Ch]
push 0
fmul dword ptr ds:[unk_858f08]
push ecx
mov ecx, dword ptr ds:[gpShadowExplosionTex]
lea eax, [esp + 0A8h]
fstp dword ptr [esp]
push eax
push ecx
push 2
push esi
call near ptr _ZN8CShadows17StoreStaticShadowEjhP9RwTextureP7CVectorffffshhhfffbf
fld dword ptr [esp + 06Ch]
fcomp dword ptr ds:[unk_858b44]
add esp, 044h
fnstsw ax
test ah, 041h
jne near ptr loc_53bab0
fld dword ptr [esp + 014h]
mov ecx, dword ptr [edi + 8]
fmul dword ptr ds:[unk_858c98]
mov eax, dword ptr [edi + 4]
mov edx, dword ptr [edi]
mov dword ptr [esp + 020h], ecx
fstp dword ptr [esp + 014h]
mov dword ptr [esp + 01Ch], eax
fld dword ptr [esp + 020h]
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
fadd dword ptr ds:[unk_863a4c]
mov dword ptr [esp + 018h], edx
fstp dword ptr [esp + 020h]
je short loc_53b6de
add eax, 030h
jmp short loc_53b6e3
loc_53b6de:
mov eax, offset unk_b6f02c
loc_53b6e3:
fld dword ptr [eax + 8]
lea ecx, [esp + 050h]
fsub dword ptr [esp + 020h]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 01Ch]
fld dword ptr [eax]
fsub dword ptr [esp + 018h]
fstp dword ptr [esp + 050h]
fstp dword ptr [esp + 054h]
fstp dword ptr [esp + 058h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 050h]
movzx eax, byte ptr ds:[unk_8ccff2]
fmul dword ptr ds:[unk_859028]
push 0
fld dword ptr [esp + 058h]
push 0
fmul dword ptr ds:[unk_859028]
push 041700000h
fld dword ptr [esp + 064h]
push 0
fmul dword ptr ds:[unk_859028]
push 03FC00000h
push 0
fstp dword ptr [esp + 0114h]
push 0
fxch st(1)
push 0
fadd dword ptr [esp + 038h]
push 0
push 0
push 2
fstp dword ptr [esp + 044h]
push 1
push 0428C0000h
fadd dword ptr [esp + 050h]
lea edx, [esp + 04Ch]
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 0130h]
fadd dword ptr [esp + 054h]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 064h]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 044h]
mov edi, dword ptr [esp + 044h]
mov dword ptr [esp + 044h], eax
fild dword ptr [esp + 044h]
push edi
push edx
push 0FFh
fmul dword ptr [esp + 054h]
call near ptr __ftol2
movzx ecx, byte ptr ds:[unk_8ccff1]
mov dword ptr [esp + 050h], ecx
fild dword ptr [esp + 050h]
push eax
fmul dword ptr [esp + 058h]
call near ptr __ftol2
movzx edx, byte ptr ds:[unk_8ccff0]
mov dword ptr [esp + 054h], edx
fild dword ptr [esp + 054h]
push eax
fmul dword ptr [esp + 05Ch]
call near ptr __ftol2
push eax
push 0
push esi
call near ptr _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffhhhhhfbfbfbb
fld dword ptr [esp + 074h]
fadd dword ptr ds:[unk_858ca0]
push 0
push 0
push 041700000h
push 0
fstp dword ptr [esp + 084h]
push 03FC00000h
push 0
push 0
push 0
movzx ecx, byte ptr ds:[unk_8ccff2]
push 0
push 0
push 0
push 1
mov dword ptr [esp + 094h], ecx
push 0428C0000h
push edi
fild dword ptr [esp + 09Ch]
lea eax, [esp + 0A4h]
push eax
push 0FFh
fmul dword ptr [esp + 0A8h]
call near ptr __ftol2
movzx edx, byte ptr ds:[unk_8ccff1]
mov dword ptr [esp + 0A4h], edx
fild dword ptr [esp + 0A4h]
push eax
fmul dword ptr [esp + 0ACh]
call near ptr __ftol2
push eax
movzx eax, byte ptr ds:[unk_8ccff0]
mov dword ptr [esp + 0ACh], eax
fild dword ptr [esp + 0ACh]
fmul dword ptr [esp + 0B0h]
call near ptr __ftol2
lea ecx, [esi + 1]
push eax
push 0
push ecx
call near ptr _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffhhhhhfbfbfbb
fld dword ptr [esp + 0C8h]
mov ecx, dword ptr ds:[unk_b6f9a4]
fsub dword ptr ds:[unk_858ca0]
mov edx, dword ptr ds:[unk_b6f99c]
mov eax, dword ptr ds:[unk_b6f9a0]
mov dword ptr [esp + 0E4h], ecx
fstp dword ptr [esp + 0C8h]
add esp, 0A8h
lea ecx, [esp + 034h]
mov dword ptr [esp + 034h], edx
mov dword ptr [esp + 038h], eax
mov dword ptr [esp + 03Ch], 0
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 034h]
db 0DCh,0C0h ; fadd st(0), st(0)
push 0
fld dword ptr [esp + 03Ch]
push 0
db 0DCh,0C0h ; fadd st(0), st(0)
push 041700000h
fld dword ptr [esp + 048h]
movzx eax, byte ptr ds:[unk_8ccff2]
db 0DCh,0C0h ; fadd st(0), st(0)
push 0
push 03FC00000h
push 0
push 0
push 0
fstp dword ptr [esp + 0104h]
push 0
fxch st(1)
push 0
fadd dword ptr [esp + 040h]
push 0
push 1
push 0428C0000h
fstp dword ptr [esp + 04Ch]
push edi
lea edx, [esp + 050h]
fadd dword ptr [esp + 054h]
push edx
mov dword ptr [esp + 04Ch], eax
fstp dword ptr [esp + 058h]
push 0FFh
fld dword ptr [esp + 0124h]
fadd dword ptr [esp + 060h]
fstp dword ptr [esp + 060h]
fild dword ptr [esp + 050h]
fmul dword ptr [esp + 054h]
call near ptr __ftol2
movzx ecx, byte ptr ds:[unk_8ccff1]
mov dword ptr [esp + 050h], ecx
fild dword ptr [esp + 050h]
push eax
fmul dword ptr [esp + 058h]
call near ptr __ftol2
movzx edx, byte ptr ds:[unk_8ccff0]
mov dword ptr [esp + 054h], edx
fild dword ptr [esp + 054h]
push eax
fmul dword ptr [esp + 05Ch]
call near ptr __ftol2
push eax
lea eax, [esi + 2]
push 0
push eax
call near ptr _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffhhhhhfbfbfbb
fld dword ptr [esp + 088h]
fmul dword ptr ds:[unk_858b90]
movzx edx, byte ptr ds:[unk_8ccff2]
fld dword ptr [esp + 08Ch]
push 0
fmul dword ptr ds:[unk_858b90]
push 0
fld dword ptr [esp + 098h]
push 041700000h
fmul dword ptr ds:[unk_858b90]
push 0
push 03FC00000h
fstp dword ptr [esp + 0158h]
push 0
fld dword ptr [esp + 084h]
push 0
fsub st(0), st(2)
push 0
push 0
push 0
fstp dword ptr [esp + 094h]
push 0
fld dword ptr [esp + 09Ch]
push 1
fsub st(0), st(1)
mov dword ptr [esp + 094h], edx
push 0428C0000h
push edi
fstp dword ptr [esp + 0A8h]
lea ecx, [esp + 0A4h]
push ecx
fstp st(0)
fstp st(0)
push 0FFh
fld dword ptr [esp + 0B4h]
fsub dword ptr [esp + 0184h]
fstp dword ptr [esp + 0B4h]
fild dword ptr [esp + 0A4h]
fmul dword ptr [esp + 0A8h]
call near ptr __ftol2
push eax
movzx eax, byte ptr ds:[unk_8ccff1]
mov dword ptr [esp + 0A8h], eax
fild dword ptr [esp + 0A8h]
fmul dword ptr [esp + 0ACh]
call near ptr __ftol2
movzx ecx, byte ptr ds:[unk_8ccff0]
mov dword ptr [esp + 0A8h], ecx
fild dword ptr [esp + 0A8h]
push eax
fmul dword ptr [esp + 0B0h]
call near ptr __ftol2
add esi, 3
push eax
push 0
push esi
call near ptr _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffhhhhhfbfbfbb
add esp, 0A8h
loc_53bab0:
mov eax, dword ptr [esp + 024h]
test eax, eax
jg near ptr loc_53b271
loc_53babc:
pop edi
pop esi
pop ebp
pop ebx
mov esp, ebp
pop ebp
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
