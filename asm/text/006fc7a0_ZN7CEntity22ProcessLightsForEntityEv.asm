.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ?transformFromObjectSpace@CPlaceable@@QAEPAVRwV3D@@PAV2@PAV2@@Z:near
extern _Z11Multiply3x3RK7CMatrixRK7CVector:near
extern _Z18GetDayNightBalancev:near
extern _ZN10CGameLogic17LaRiotsActiveHereEv:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN10CTimeCycle13m_VectorToSunE:byte
extern _ZN10CTimeCycle20m_CurrentStoredValueE:byte
extern _ZN12CPointLights8AddLightEh7CVectorS0_ffffhbP7CEntity:near
extern _ZN14CBaseModelInfo11Get2dEffectEi:near
extern _ZN6CTimer14m_FrameCounterE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffP9RwTexturehhhhfbfbfbb:near
extern _ZN8CCoronas17UpdateCoronaCoorsEjRK7CVectorff:near
extern _ZN8CShadows17StoreStaticShadowEjhP9RwTextureP7CVectorffffshhhfffbf:near
extern _ZN8CWeather4RainE:byte
extern _ZN8CWeather8WetRoadsE:byte
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern __ftol2:near
extern _rand:near
extern dummy_41BC90:near
extern fOne:byte
extern fZero:byte
extern g_blendDist_:byte
extern gpCoronaTexture:byte
extern sniperZoomValue:byte
extern unk_85862c:byte
extern unk_858b1c:byte
extern unk_858b8c:byte
extern unk_858ca0:byte
extern unk_858fc4:byte
extern unk_859040:byte
extern unk_859054:byte
extern unk_859aa0:byte
extern unk_85a5cc:byte
extern unk_866c0c:byte
extern unk_872538:byte
extern unk_8d5028:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b7c4d0:byte
extern unk_b7c4d2:byte
extern unk_b7c4d4:byte
extern unk_b7c4e4:byte
extern unk_b7ca54:byte
extern unk_c812e0:byte
public _ZN7CEntity22ProcessLightsForEntityEv
public loc_6fc7ef
public loc_6fc7f4
public loc_6fc801
public loc_6fc821
public loc_6fc88b
public loc_6fc88e
public loc_6fc8c5
public loc_6fc8ca
public loc_6fca8d
public loc_6fcae9
public loc_6fcb07
public loc_6fcb09
public loc_6fcb24
public loc_6fcb2c
public loc_6fcb3f
public loc_6fcb46
public loc_6fcb57
public loc_6fcb72
public loc_6fcb8d
public loc_6fcba5
public loc_6fcbac
public loc_6fcbcd
public loc_6fcbd2
public loc_6fcbdc
public loc_6fcbe0
public loc_6fcc00
public loc_6fcc0c
public loc_6fcc13
public loc_6fcc15
public loc_6fcc66
public loc_6fcc72
public loc_6fcc90
public loc_6fccb8
public loc_6fccda
public loc_6fccf9
public loc_6fcd57
public loc_6fcd64
public loc_6fcd71
public loc_6fcd84
public loc_6fcde9
public loc_6fce13
public loc_6fce18
public loc_6fce65
public loc_6fce71
public loc_6fcecd
public loc_6fcef6
public loc_6fcefa
public loc_6fcf1c
public loc_6fcf3c
public loc_6fcf42
public loc_6fcf60
public loc_6fd025
public loc_6fd038
public loc_6fd05a
public loc_6fd10d
public loc_6fd1b9
public loc_6fd279
public loc_6fd347
public loc_6fd34f
public loc_6fd381
public loc_6fd436
public loc_6fd486
public loc_6fd488
public loc_6fd4a1
public loc_6fd4ac
public loc_6fd4e4
.text segment byte public use32 'CODE'
_ZN7CEntity22ProcessLightsForEntityEv:
sub esp, 094h
push ebx
push ebp
push esi
push edi
mov ebp, ecx
call near ptr _Z18GetDayNightBalancev
fstp dword ptr [esp + 034h]
mov eax, dword ptr [ebp + 01Ch]
test ah, 2
db 0Fh,085h,0E0h,0Ch,00h,00h ; jne 0x6fd4a1
test al, al
db 0Fh,089h,0D8h,0Ch,00h,00h ; jns 0x6fd4a1
mov cl, byte ptr [ebp + 036h]
and cl, 7
cmp cl, 2
je short loc_6fc7f4
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_6fc7ef
fld dword ptr [eax + 028h]
fcomp dword ptr ds:[unk_85a5cc]
fnstsw ax
test ah, 5
db 0Fh,08Bh,0B2h,0Ch,00h,00h ; jnp 0x6fd4a1
loc_6fc7ef:
cmp cl, 2
jne short loc_6fc801
loc_6fc7f4:
test dword ptr [ebp + 040h], 020000000h
db 0Fh,085h,0A0h,0Ch,00h,00h ; jne 0x6fd4a1
loc_6fc801:
movsx eax, word ptr [ebp + 022h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov al, byte ptr [ecx + 0Dh]
xor edi, edi
test al, al
mov dword ptr [esp + 064h], ecx
mov dword ptr [esp + 01Ch], edi
db 0Fh,086h,080h,0Ch,00h,00h ; jbe 0x6fd4a1
loc_6fc821:
push edi
call near ptr _ZN14CBaseModelInfo11Get2dEffectEi
mov esi, eax
xor eax, eax
mov ecx, edi
and ecx, 7
mov ax, word ptr [ecx*2 + unk_8d5028]
xor ax, word ptr [ebp + 020h]
mov dword ptr [esp + 018h], 03F800000h
mov dword ptr [esp + 02Ch], eax
mov al, byte ptr [esi + 0Ch]
test al, al
je near ptr loc_6fca8d
cmp al, 4
db 0Fh,085h,02Dh,0Ch,00h,00h ; jne 0x6fd488
fld dword ptr ds:[unk_c812e0]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 1
db 0Fh,085h,016h,0Ch,00h,00h ; jne 0x6fd488
push esi
lea edx, [esp + 024h]
push edx
mov ecx, ebp
call near ptr ?transformFromObjectSpace@CPlaceable@@QAEPAVRwV3D@@PAV2@PAV2@@Z
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_6fc88b
add eax, 030h
jmp short loc_6fc88e
loc_6fc88b:
lea eax, [ebp + 4]
loc_6fc88e:
fld dword ptr [esp + 028h]
lea ecx, [esp + 03Ch]
fsub dword ptr [eax + 8]
fld dword ptr [esp + 024h]
fsub dword ptr [eax + 4]
fld dword ptr [esp + 020h]
fsub dword ptr [eax]
fstp dword ptr [esp + 03Ch]
fstp dword ptr [esp + 040h]
fstp dword ptr [esp + 044h]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_6fc8c5
add eax, 030h
jmp short loc_6fc8ca
loc_6fc8c5:
mov eax, offset unk_b6f02c
loc_6fc8ca:
fld dword ptr [eax]
lea ecx, [esp + 03Ch]
fsub dword ptr [esp + 020h]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 024h]
fld dword ptr [eax + 8]
fsub dword ptr [esp + 028h]
fstp dword ptr [esp + 050h]
fld st(0)
fmul st(0), st(1)
fld dword ptr [esp + 050h]
fmul dword ptr [esp + 050h]
faddp st(1), st(0)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp dword ptr [esp + 010h]
fld dword ptr ds:[unk_858ca0]
fdiv dword ptr [esp + 010h]
fstp dword ptr [esp + 02Ch]
fxch st(1)
fmul dword ptr [esp + 02Ch]
fstp dword ptr [esp + 048h]
fmul dword ptr [esp + 02Ch]
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 050h]
fmul dword ptr [esp + 02Ch]
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 048h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 040h]
fadd dword ptr [esp + 04Ch]
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 044h]
fadd dword ptr [esp + 050h]
fstp dword ptr [esp + 044h]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr ds:[_ZN10CTimeCycle20m_CurrentStoredValueE]
fld dword ptr [esp + 040h]
lea eax, [eax + eax*2]
fmul dword ptr [eax*4 + unk_b7ca54]
lea eax, [eax*4 + _ZN10CTimeCycle13m_VectorToSunE]
fld dword ptr [esp + 044h]
fmul dword ptr [eax + 8]
faddp st(1), st(0)
fld dword ptr [esp + 03Ch]
fmul dword ptr [eax]
faddp st(1), st(0)
fchs
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
db 0Fh,085h,0F3h,0Ah,00h,00h ; jne 0x6fd486
fsqrt
push 0
mov eax, dword ptr ds:[gpCoronaTexture]
push 0
movzx edx, word ptr ds:[unk_b7c4d4]
push 041700000h
push 0
push 03FC00000h
push 0
push 0
push 0
push 0
push 0
push 0
push eax
push 042F00000h
push ecx
add edx, 01FEh
lea ecx, [esp + 058h]
fmul dword ptr ds:[unk_c812e0]
fld dword ptr [esp + 080h]
fadd dword ptr [esp + 058h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 084h]
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 060h]
fadd dword ptr [esp + 088h]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 048h]
mov dword ptr [esp + 048h], edx
fsqrt
fmul dword ptr ds:[unk_c812e0]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp]
fild dword ptr [esp + 048h]
push ecx
push 0FFh
fmul st(0), st(1)
fmul dword ptr ds:[unk_859040]
call near ptr __ftol2
push eax
movzx eax, word ptr ds:[unk_b7c4d2]
add eax, 01FEh
mov dword ptr [esp + 054h], eax
fild dword ptr [esp + 054h]
fmul st(0), st(1)
fmul dword ptr ds:[unk_859040]
call near ptr __ftol2
movzx ecx, word ptr ds:[unk_b7c4d0]
add ecx, 01FEh
mov dword ptr [esp + 054h], ecx
push eax
fild dword ptr [esp + 058h]
fmul st(0), st(1)
fmul dword ptr ds:[unk_859040]
call near ptr __ftol2
fstp st(0)
lea edx, [edi + ebp*1 + 021h]
push eax
push 0
push edx
call near ptr _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffP9RwTexturehhhhfbfbfbb
add esp, 054h
db 0E9h,0FBh,09h,00h,00h ; jmp 0x6fd488
loc_6fca8d:
push esi
lea eax, [esp + 024h]
push eax
mov ecx, ebp
call near ptr ?transformFromObjectSpace@CPlaceable@@QAEPAVRwV3D@@PAV2@PAV2@@Z
xor ecx, ecx
mov cx, word ptr [esi + 024h]
xor bl, bl
xor dl, dl
mov byte ptr [esp + 016h], bl
mov byte ptr [esp + 017h], dl
mov dword ptr [esp + 038h], 03F800000h
mov eax, ecx
and eax, 020h
test ax, ax
je short loc_6fcae9
test cl, 040h
jne short loc_6fcb07
test ax, ax
je short loc_6fcae9
fld dword ptr [esp + 034h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp short loc_6fcae9
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 034h]
fstp dword ptr [esp + 038h]
jmp short loc_6fcb07
loc_6fcae9:
test cl, 040h
je short loc_6fcb09
fld dword ptr [esp + 034h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6fcb09
mov ecx, dword ptr [esp + 034h]
mov dword ptr [esp + 038h], ecx
loc_6fcb07:
mov dl, 1
loc_6fcb09:
mov cl, byte ptr [esi + 026h]
cmp cl, 2
jne short loc_6fcb24
fld dword ptr ds:[_ZN8CWeather8WetRoadsE]
fcomp dword ptr ds:[unk_858b8c]
fnstsw ax
test ah, 041h
je short loc_6fcb2c
loc_6fcb24:
test dl, dl
db 0Fh,084h,0E9h,00h,00h,00h ; je 0x6fcc15
loc_6fcb2c:
movzx eax, cl
cmp eax, 0Dh
db 0Fh,087h,0DDh,00h,00h,00h ; ja 0x6fcc15
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x6fd4ac]
dd offset loc_6fd4ac
loc_6fcb3f:
movzx eax, word ptr [esp + 02Ch]
mov edx, eax
loc_6fcb46:
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
xor edx, ecx
test dl, 060h
je short loc_6fcbcd
mov bl, 1
jmp short loc_6fcbd2
loc_6fcb57:
mov eax, dword ptr [esp + 01Ch]
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
shl eax, 7
add eax, edx
test ah, 2
je short loc_6fcba5
mov bl, 1
jmp near ptr loc_6fcc15
loc_6fcb72:
mov ecx, dword ptr [esp + 01Ch]
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
shl ecx, 8
add ecx, edx
test ch, 4
je short loc_6fcba5
mov bl, 1
jmp near ptr loc_6fcc15
loc_6fcb8d:
mov edx, dword ptr [esp + 01Ch]
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
shl edx, 9
add edx, ecx
test dh, 8
je short loc_6fcba5
mov bl, 1
jmp short loc_6fcc15
loc_6fcba5:
mov byte ptr [esp + 017h], 1
jmp short loc_6fcc15
loc_6fcbac:
xor eax, eax
mov al, byte ptr [esp + 02Ch]
and eax, 0FFh
cmp eax, 010h
ja short loc_6fcbdc
movzx eax, word ptr [esp + 02Ch]
lea edx, [eax*8]
jmp near ptr loc_6fcb46
loc_6fcbcd:
mov byte ptr [esp + 016h], 1
loc_6fcbd2:
shr ecx, 0Bh
xor ecx, eax
test cl, 3
je short loc_6fcc15
loc_6fcbdc:
mov bl, 1
jmp short loc_6fcc15
loc_6fcbe0:
mov al, byte ptr [ebp + 036h]
and al, 7
cmp al, 4
jne short loc_6fcc0c
mov eax, dword ptr [ebp + 0140h]
test ah, 8
je short loc_6fcc0c
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
test ah, 4
je short loc_6fcc00
mov bl, 1
loc_6fcc00:
test byte ptr [esp + 01Ch], 1
je short loc_6fcc0c
test bl, bl
sete bl
loc_6fcc0c:
cmp dword ptr [esp + 01Ch], 4
jl short loc_6fcc15
loc_6fcc13:
xor bl, bl
loc_6fcc15:
call near ptr _ZN10CGameLogic17LaRiotsActiveHereEv
test al, al
db 0Fh,084h,062h,01h,00h,00h ; je 0x6fcd84
test bl, bl
db 0Fh,084h,03Bh,02h,00h,00h ; je 0x6fce65
mov dl, byte ptr [ebp + 036h]
and dl, 7
cmp dl, 2
db 0Fh,084h,04Bh,01h,00h,00h ; je 0x6fcd84
movzx ecx, word ptr [esp + 02Ch]
mov eax, ecx
and eax, 3
sub eax, 0
je short loc_6fcc66
dec eax
db 0Fh,085h,035h,01h,00h,00h ; jne 0x6fcd84
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
lea eax, [ecx*8]
xor eax, edx
test al, 060h
db 0Fh,084h,01Eh,01h,00h,00h ; je 0x6fcd84
loc_6fcc66:
xor bl, bl
mov byte ptr [esp + 016h], 1
db 0E9h,0FFh,01h,00h,00h ; jmp 0x6fce71
loc_6fcc72:
call near ptr dummy_41BC90
test al, al
je short loc_6fcc15
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
and ecx, 01FFh
cmp ecx, 03Ch
jae short loc_6fcc15
mov bl, 1
jmp short loc_6fcc15
loc_6fcc90:
fld dword ptr ds:[_ZN8CWeather4RainE]
fcomp dword ptr ds:[unk_858fc4]
fnstsw ax
test ah, 041h
jne near ptr loc_6fcc15
mov edx, dword ptr ds:[_ZN8CWeather4RainE]
mov dword ptr [esp + 018h], edx
mov bl, 1
jmp near ptr loc_6fcc15
loc_6fccb8:
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov edi, dword ptr [ebp + 014h]
add eax, -0Bh
imul eax, eax, 0D05h
add eax, ecx
test edi, edi
mov dword ptr [esp + 010h], eax
lea eax, [edi + 030h]
jne short loc_6fccda
lea eax, [ebp + 4]
loc_6fccda:
fld dword ptr [eax]
fmul dword ptr ds:[g_blendDist_]
fiadd dword ptr [esp + 010h]
call near ptr __ftol2
test edi, edi
mov dword ptr [esp + 010h], eax
lea eax, [edi + 030h]
jne short loc_6fccf9
lea eax, [ebp + 4]
loc_6fccf9:
fld dword ptr [eax + 4]
fmul dword ptr ds:[unk_85862c]
fiadd dword ptr [esp + 010h]
call near ptr __ftol2
cdq
mov ecx, 02710h
idiv ecx
mov eax, 068DB8BADh
mov bl, 1
mov ecx, edx
lea edx, [ecx + ecx*8]
imul edx
sar edx, 0Ch
mov eax, edx
shr eax, 01Fh
add edx, eax
mov eax, edx
imul eax, eax, 0457h
sub ecx, eax
cmp edx, 3
mov dword ptr [esp + 010h], ecx
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_872538]
fstp dword ptr [esp + 010h]
ja near ptr loc_6fcc13
db 0FFh,024h,095h ; jmp dword ptr [edx*4 + 0x6fd4e4]
dd offset loc_6fd4e4
loc_6fcd57:
mov ecx, dword ptr [esp + 010h]
mov dword ptr [esp + 018h], ecx
db 0E9h,0B1h,0FEh,0FFh,0FFh ; jmp 0x6fcc15
loc_6fcd64:
mov dword ptr [esp + 018h], 03F800000h
db 0E9h,0A4h,0FEh,0FFh,0FFh ; jmp 0x6fcc15
loc_6fcd71:
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 010h]
fstp dword ptr [esp + 018h]
db 0E9h,091h,0FEh,0FFh,0FFh ; jmp 0x6fcc15
loc_6fcd84:
test bl, bl
je near ptr loc_6fce65
test byte ptr [esi + 025h], 8
je near ptr loc_6fcecd
movsx ecx, byte ptr [esi + 02Bh]
movsx edx, byte ptr [esi + 02Ch]
movsx eax, byte ptr [esi + 02Dh]
mov dword ptr [esp + 010h], ecx
fild dword ptr [esp + 010h]
mov dword ptr [esp + 010h], edx
fstp dword ptr [esp + 08Ch]
fild dword ptr [esp + 010h]
mov dword ptr [esp + 010h], eax
mov eax, dword ptr [ebp + 014h]
test eax, eax
fstp dword ptr [esp + 090h]
fild dword ptr [esp + 010h]
fstp dword ptr [esp + 094h]
jne short loc_6fcde9
mov ecx, ebp
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [ebp + 014h]
push ecx
lea ecx, [ebp + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_6fcde9:
mov eax, dword ptr [ebp + 014h]
lea edx, [esp + 08Ch]
push edx
push eax
lea ecx, [esp + 0A0h]
push ecx
call near ptr _Z11Multiply3x3RK7CMatrixRK7CVector
mov eax, dword ptr ds:[unk_b6f03c]
add esp, 0Ch
test eax, eax
je short loc_6fce13
add eax, 030h
jmp short loc_6fce18
loc_6fce13:
mov eax, offset unk_b6f02c
loc_6fce18:
fld dword ptr [eax]
fsub dword ptr [esp + 020h]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 024h]
fld dword ptr [eax + 8]
fsub dword ptr [esp + 028h]
fld dword ptr [esp + 09Ch]
fmul st(0), st(2)
fld dword ptr [esp + 0A0h]
fmul st(0), st(2)
faddp st(1), st(0)
fxch st(3)
fmul dword ptr [esp + 098h]
faddp st(3), st(0)
fxch st(2)
fcomp dword ptr ds:[fZero]
fnstsw ax
fstp st(1)
test ah, 5
fstp st(0)
jp short loc_6fcecd
xor bl, bl
mov byte ptr [esp + 017h], 1
loc_6fce65:
mov al, byte ptr [esp + 016h]
test al, al
je near ptr loc_6fd038
loc_6fce71:
push 0
push 0
push 041700000h
push 0
xor ecx, ecx
mov cl, byte ptr [esi + 024h]
push 03FC00000h
shr cl, 4
xor edx, edx
mov dl, byte ptr [esi + 024h]
xor eax, eax
mov al, byte ptr [esi + 027h]
and ecx, 0FFFFFF01h
push ecx
push 0
push 0
and edx, 0FFFFFF01h
push edx
mov edx, dword ptr [esi + 030h]
push eax
mov eax, dword ptr [esi + 014h]
xor ecx, ecx
mov cl, byte ptr [esi + 028h]
push ecx
mov ecx, dword ptr [esi + 01Ch]
push edx
push eax
push ecx
lea edx, [esp + 058h]
push edx
push 0FFh
push 0
push 0
push 0
jmp near ptr loc_6fd025
loc_6fcecd:
mov al, byte ptr [esi + 024h]
test al, al
jns short loc_6fcef6
call near ptr _rand
and eax, 01Fh
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_859054]
fsubr dword ptr ds:[fOne]
fmul dword ptr [esp + 018h]
jmp short loc_6fcefa
loc_6fcef6:
fld dword ptr [esp + 018h]
loc_6fcefa:
mov ax, word ptr [esi + 024h]
test ah, 2
mov ecx, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
je short loc_6fcf1c
mov edx, dword ptr [esp + 02Ch]
add edx, ecx
test dl, 3
je short loc_6fcf1c
fstp st(0)
fld dword ptr ds:[fZero]
loc_6fcf1c:
test ah, 010h
je short loc_6fcf42
mov edx, dword ptr [esp + 02Ch]
add ecx, edx
and ecx, 03Fh
sub ecx, 0
je short loc_6fcf42
dec ecx
je short loc_6fcf3c
fstp st(0)
fld dword ptr ds:[fZero]
jmp short loc_6fcf42
loc_6fcf3c:
fmul dword ptr ds:[unk_858b8c]
loc_6fcf42:
cmp word ptr [ebp + 022h], 01D0h
mov dword ptr [esp + 054h], 03F800000h
jne short loc_6fcf60
fmul dword ptr ds:[unk_866c0c]
mov dword ptr [esp + 054h], 040000000h
loc_6fcf60:
fld dword ptr ds:[unk_b7c4e4]
xor edx, edx
mov ecx, eax
fmul st(0), st(1)
mov dl, ah
shr ecx, 0Ah
fmul dword ptr ds:[unk_858b1c]
and ecx, 0FFFFFF01h
push ecx
shr al, 4
xor ecx, ecx
fstp dword ptr [esp + 01Ch]
mov cl, byte ptr [esi + 027h]
and edx, 0FFFFFF01h
fstp st(0)
push edx
fld dword ptr [esp + 05Ch]
push 041700000h
fmul dword ptr [esi + 01Ch]
push 0
push 03F4CCCCDh
and eax, 0FFFFFF01h
push eax
xor eax, eax
mov al, byte ptr [esi + 024h]
push 0
push 0
xor edx, edx
mov dl, byte ptr [esi + 028h]
and eax, 0FFFFFF01h
push eax
mov eax, dword ptr [esi + 030h]
push ecx
mov ecx, dword ptr [esi + 014h]
push edx
push eax
push ecx
push ecx
fstp dword ptr [esp]
lea edx, [esp + 058h]
fld dword ptr [esp + 070h]
push edx
fmul dword ptr ds:[sniperZoomValue]
call near ptr __ftol2
push eax
movzx eax, byte ptr [esi + 012h]
mov dword ptr [esp + 050h], eax
fild dword ptr [esp + 050h]
fmul dword ptr [esp + 058h]
call near ptr __ftol2
movzx ecx, byte ptr [esi + 011h]
mov dword ptr [esp + 050h], ecx
fild dword ptr [esp + 050h]
push eax
fmul dword ptr [esp + 05Ch]
call near ptr __ftol2
movzx edx, byte ptr [esi + 010h]
mov dword ptr [esp + 054h], edx
fild dword ptr [esp + 054h]
push eax
fmul dword ptr [esp + 060h]
call near ptr __ftol2
push eax
loc_6fd025:
mov eax, dword ptr [esp + 068h]
add eax, ebp
push 0
push eax
call near ptr _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffP9RwTexturehhhhfbfbfbb
add esp, 054h
jmp short loc_6fd05a
loc_6fd038:
mov al, byte ptr [esp + 017h]
test al, al
je short loc_6fd05a
mov ecx, dword ptr [esi + 014h]
mov eax, dword ptr [esp + 01Ch]
push 0
push ecx
lea edx, [esp + 028h]
push edx
add eax, ebp
push eax
call near ptr _ZN8CCoronas17UpdateCoronaCoorsEjRK7CVectorff
add esp, 010h
loc_6fd05a:
fld dword ptr [esi + 018h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_6fd10d
test bl, bl
je near ptr loc_6fd10d
mov al, byte ptr [esi + 010h]
test al, al
jne near ptr loc_6fd1b9
mov cl, byte ptr [esi + 011h]
test cl, cl
jne near ptr loc_6fd1b9
mov cl, byte ptr [esi + 012h]
test cl, cl
jne near ptr loc_6fd1b9
mov ecx, dword ptr [esi + 018h]
push 0
push 1
push 0
push 0
push 0
push 0
push ecx
sub esp, 0Ch
mov edx, esp
mov dword ptr [esp + 0A8h], 0
mov eax, dword ptr [esp + 0A8h]
mov dword ptr [edx], eax
mov dword ptr [esp + 0ACh], 0
mov ecx, dword ptr [esp + 0ACh]
mov dword ptr [edx + 4], ecx
mov dword ptr [esp + 0B0h], 0
mov eax, dword ptr [esp + 0B0h]
mov dword ptr [edx + 8], eax
mov edx, dword ptr [esp + 048h]
mov eax, dword ptr [esp + 04Ch]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 05Ch]
mov dword ptr [ecx + 4], eax
push 2
mov dword ptr [ecx + 8], edx
call near ptr _ZN12CPointLights8AddLightEh7CVectorS0_ffffhbP7CEntity
add esp, 038h
loc_6fd10d:
mov ax, word ptr [esi + 024h]
test al, 4
je near ptr loc_6fd279
movzx edx, byte ptr [esi + 012h]
movzx eax, byte ptr [esi + 011h]
movzx ecx, byte ptr [esi + 010h]
mov dword ptr [esp + 010h], edx
push 0
push 1
fild dword ptr [esp + 018h]
push 2
sub esp, 0Ch
mov dword ptr [esp + 028h], eax
fmul dword ptr ds:[unk_859aa0]
mov dword ptr [esp + 070h], 0
mov eax, dword ptr [esp + 070h]
mov dword ptr [esp + 074h], 0
fstp dword ptr [esp + 8]
mov dword ptr [esp + 078h], 0
fild dword ptr [esp + 028h]
mov dword ptr [esp + 028h], ecx
mov ecx, dword ptr [esp + 074h]
fmul dword ptr ds:[unk_859aa0]
fstp dword ptr [esp + 4]
fild dword ptr [esp + 028h]
fmul dword ptr ds:[unk_859aa0]
fstp dword ptr [esp]
push 0
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 088h]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
mov edx, dword ptr [esp + 048h]
mov eax, dword ptr [esp + 04Ch]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 05Ch]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
push 3
jmp near ptr loc_6fd347
loc_6fd1b9:
fld dword ptr [esp + 038h]
movzx edx, byte ptr [esi + 012h]
fmul dword ptr [esp + 018h]
xor ecx, ecx
mov cl, byte ptr [esi + 024h]
shr cl, 1
fmul dword ptr ds:[unk_859aa0]
push 0
mov dword ptr [esp + 014h], edx
push 1
movzx edx, al
fild dword ptr [esp + 018h]
mov eax, dword ptr [esi + 018h]
and ecx, 0FFFFFF03h
fmul st(0), st(1)
push ecx
movzx ecx, byte ptr [esi + 011h]
sub esp, 0Ch
mov dword ptr [esp + 028h], ecx
mov dword ptr [esp + 08Ch], 0
fstp dword ptr [esp + 8]
mov dword ptr [esp + 090h], 0
fild dword ptr [esp + 028h]
mov dword ptr [esp + 028h], edx
mov edx, dword ptr [esp + 08Ch]
mov dword ptr [esp + 094h], 0
fmul st(0), st(1)
fstp dword ptr [esp + 4]
fild dword ptr [esp + 028h]
fmul st(0), st(1)
fstp dword ptr [esp]
push eax
mov eax, dword ptr [esp + 094h]
sub esp, 0Ch
fstp st(0)
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 0A4h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov ecx, dword ptr [esp + 048h]
mov edx, dword ptr [esp + 04Ch]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 05Ch]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
push 0
jmp near ptr loc_6fd347
loc_6fd279:
test al, 2
je near ptr loc_6fd34f
test bl, bl
je near ptr loc_6fd34f
fld dword ptr [esi + 018h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp near ptr loc_6fd34f
movzx eax, byte ptr [esi + 012h]
movzx ecx, byte ptr [esi + 011h]
movzx edx, byte ptr [esi + 010h]
mov dword ptr [esp + 010h], eax
push 0
push 1
fild dword ptr [esp + 018h]
push 1
sub esp, 0Ch
mov dword ptr [esp + 028h], ecx
fmul dword ptr ds:[unk_859aa0]
mov dword ptr [esp + 080h], 0
mov ecx, dword ptr [esp + 080h]
mov dword ptr [esp + 084h], 0
fstp dword ptr [esp + 8]
mov dword ptr [esp + 088h], 0
fild dword ptr [esp + 028h]
mov dword ptr [esp + 028h], edx
mov edx, dword ptr [esp + 084h]
fmul dword ptr ds:[unk_859aa0]
fstp dword ptr [esp + 4]
fild dword ptr [esp + 028h]
fmul dword ptr ds:[unk_859aa0]
fstp dword ptr [esp]
push 0
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 098h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov eax, dword ptr [esp + 048h]
mov ecx, dword ptr [esp + 04Ch]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 05Ch]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
push 4
loc_6fd347:
call near ptr _ZN12CPointLights8AddLightEh7CVectorS0_ffffhbP7CEntity
add esp, 038h
loc_6fd34f:
fld dword ptr [esi + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_6fd488
mov al, byte ptr [esi + 02Ah]
test al, al
mov dword ptr [esp + 030h], 041700000h
je short loc_6fd381
movzx ecx, al
mov dword ptr [esp + 030h], ecx
fild dword ptr [esp + 030h]
fstp dword ptr [esp + 030h]
loc_6fd381:
test bl, bl
je near ptr loc_6fd436
movzx edx, byte ptr [esi + 029h]
movzx ecx, byte ptr [esi + 012h]
mov eax, dword ptr [esp + 030h]
mov dword ptr [esp + 010h], edx
push 0
push 0
fild dword ptr [esp + 018h]
mov dword ptr [esp + 018h], ecx
push 042200000h
push 03F800000h
fild dword ptr [esp + 020h]
push eax
fmul st(0), st(1)
fmul dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_859aa0]
call near ptr __ftol2
movzx edx, byte ptr [esi + 011h]
mov dword ptr [esp + 024h], edx
fild dword ptr [esp + 024h]
push eax
fmul st(0), st(1)
fmul dword ptr [esp + 030h]
fmul dword ptr ds:[unk_859aa0]
call near ptr __ftol2
push eax
movzx eax, byte ptr [esi + 010h]
mov dword ptr [esp + 02Ch], eax
fild dword ptr [esp + 02Ch]
fmul st(0), st(1)
fmul dword ptr [esp + 034h]
fmul dword ptr ds:[unk_859aa0]
call near ptr __ftol2
fstp st(0)
fld dword ptr [esi + 020h]
lea edx, [esp + 03Ch]
fchs
push eax
mov eax, dword ptr [esi + 034h]
push 080h
push ecx
mov ecx, dword ptr [esi + 020h]
fstp dword ptr [esp]
push 0
push 0
push ecx
mov ecx, dword ptr [esp + 050h]
push edx
push eax
add ecx, ebp
push 2
push ecx
call near ptr _ZN8CShadows17StoreStaticShadowEjhP9RwTextureP7CVectorffffshhhfffbf
add esp, 044h
jmp short loc_6fd488
loc_6fd436:
mov al, byte ptr [esp + 016h]
test al, al
je short loc_6fd488
mov edx, dword ptr [esp + 030h]
fld dword ptr [esi + 020h]
push 0
fchs
push 0
mov eax, dword ptr [esi + 020h]
push 042200000h
push 03F800000h
push edx
mov edx, dword ptr [esi + 034h]
push 0
push 0
push 0
push 0
push ecx
fstp dword ptr [esp]
push 0
push 0
push eax
mov eax, dword ptr [esp + 050h]
lea ecx, [esp + 054h]
push ecx
push edx
add eax, ebp
push 2
push eax
call near ptr _ZN8CShadows17StoreStaticShadowEjhP9RwTextureP7CVectorffffshhhfffbf
add esp, 044h
jmp short loc_6fd488
loc_6fd486:
fstp st(0)
loc_6fd488:
mov ecx, dword ptr [esp + 064h]
mov edi, dword ptr [esp + 01Ch]
movzx edx, byte ptr [ecx + 0Dh]
inc edi
cmp edi, edx
mov dword ptr [esp + 01Ch], edi
db 0Fh,08Ch,080h,0F3h,0FFh,0FFh ; jl 0x6fc821
loc_6fd4a1:
pop edi
pop esi
pop ebp
pop ebx
add esp, 094h
ret
loc_6fd4ac:
dd offset loc_6fcbdc
dd offset loc_6fcb3f
dd offset loc_6fcb3f
dd offset loc_6fcb57
dd offset loc_6fcb72
dd offset loc_6fcb8d
dd offset loc_6fcbac
dd offset loc_6fcc15
dd offset loc_6fcbe0
dd offset loc_6fcc72
dd offset loc_6fcc90
dd offset loc_6fccb8
dd offset loc_6fccb8
dd offset loc_6fccb8
loc_6fd4e4:
dd offset loc_6fcd57
dd offset loc_6fcd64
dd offset loc_6fcd64
dd offset loc_6fcd71
nop
nop
nop
nop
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
