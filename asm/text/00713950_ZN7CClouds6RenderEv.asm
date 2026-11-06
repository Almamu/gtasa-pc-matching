.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern TempVertexBuffer:byte
extern _RwEngineInstance:byte
extern _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj:near
extern _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti:near
extern _Z9RwIm3DEndv:near
extern _ZN5CDraw12ms_fFarClipZE:byte
extern _ZN5CGame25CanSeeOutSideFromCurrAreaEv:near
extern _ZN6CClock17ms_nGameClockDaysE:byte
extern _ZN6CClock18ms_nGameClockHoursE:byte
extern _ZN6CClock20ms_nGameClockMinutesE:byte
extern _ZN6CClock20ms_nGameClockSecondsE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CSprite15CalcScreenCoorsERK5RwV3dPS0_PfS4_bb:near
extern _ZN7CSprite16InitSpriteBufferEv:near
extern _ZN7CSprite17FlushSpriteBufferEv:near
extern _ZN7CSprite18RenderOneXLUSpriteEfffffhhhsfhhhff:near
extern _ZN7CSprite26RenderBufferedOneXLUSpriteEfffffhhhsfh:near
extern _ZN7CSprite43RenderBufferedOneXLUSprite_Rotate_DimensionEfffffhhhsffh:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CCoronas18SunBlockedByCloudsE:byte
extern _ZN8CCoronas8MoonSizeE:byte
extern _ZN8CWeather14NewWeatherTypeE:byte
extern _ZN8CWeather14OldWeatherTypeE:byte
extern _ZN8CWeather9FoggynessE:byte
extern __ftol2:near
extern _rand:near
extern fAircraftMaxHeight:byte
extern fMinusOne:byte
extern fOne:byte
extern fZero:byte
extern gpCloudTex:byte
extern gpCoronaTexture:byte
extern gpMoonMask:byte
extern unk_858628:byte
extern unk_85862c:byte
extern unk_858a10:byte
extern unk_858a14:byte
extern unk_858b1c:byte
extern unk_858b34:byte
extern unk_858b40:byte
extern unk_858b48:byte
extern unk_858b8c:byte
extern unk_858b90:byte
extern unk_858c4c:byte
extern unk_858c50:byte
extern unk_858c54:byte
extern unk_858c80:byte
extern unk_858c98:byte
extern unk_858ce8:byte
extern unk_859044:byte
extern unk_859520:byte
extern unk_85991c:byte
extern unk_859b58:byte
extern unk_859f00:byte
extern unk_862e1c:byte
extern unk_863994:byte
extern unk_8653f4:byte
extern unk_872838:byte
extern unk_87287c:byte
extern unk_8d5370:byte
extern unk_8d5378:byte
extern unk_8d5380:byte
extern unk_8d5394:byte
extern unk_8d53c4:byte
extern unk_8d53f4:byte
extern unk_8d55ec:byte
extern unk_8d5610:byte
extern unk_8d5634:byte
extern unk_8d579c:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b7c4fc:byte
extern unk_b7c4fe:byte
extern unk_b7c500:byte
extern unk_c3e008:byte
extern unk_c4d95c:byte
extern unk_c4d960:byte
extern unk_c4d970:byte
extern unk_c4d97c:byte
extern unk_c4d980:byte
extern unk_c4d984:byte
extern unk_c4d994:byte
extern unk_c6aa64:byte
extern unk_c812e4:byte
extern unk_c812f8:byte
extern unk_c81304:byte
public _ZN7CClouds6RenderEv
public loc_7139fb
public loc_713a31
public loc_713a37
public loc_713a7e
public loc_713a83
public loc_713b23
public loc_713bc2
public loc_713ca5
public loc_713d24
public loc_713d2a
public loc_713d3b
public loc_713d53
public loc_713d73
public loc_713d8e
public loc_713d9e
public loc_713da8
public loc_713dae
public loc_713de0
public loc_713e05
public loc_713e13
public loc_713e18
public loc_713f17
public loc_713f47
public loc_713f4c
public loc_714019
public loc_71401e
public loc_714039
public loc_71403f
public loc_714058
public loc_714073
public loc_714079
public loc_71411a
public loc_714123
public loc_714129
public loc_71413f
public loc_714145
public loc_714151
public loc_71421e
public loc_714262
public loc_71428e
public loc_714293
public loc_714379
public loc_71438c
public loc_7143e3
public loc_714410
public loc_71443e
public loc_714443
public loc_714485
public loc_714639
public loc_71463d
.text segment byte public use32 'CODE'
_ZN7CClouds6RenderEv:
sub esp, 068h
call near ptr _ZN5CGame25CanSeeOutSideFromCurrAreaEv
test al, al
je near ptr loc_71463d
mov eax, dword ptr ds:[_RwEngineInstance]
push ebx
push ebp
push esi
push edi
push 0
push 8
mov byte ptr ds:[_ZN8CCoronas18SunBlockedByCloudsE], 0
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 0
push 6
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 1
push 0Ch
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 2
push 0Ah
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 2
push 0Bh
call dword ptr [ecx + 020h]
add esp, 028h
call near ptr _ZN7CSprite16InitSpriteBufferEv
mov bl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
movzx eax, byte ptr ds:[_ZN6CClock20ms_nGameClockMinutesE]
movzx ecx, word ptr ds:[_ZN6CClock20ms_nGameClockSecondsE]
movzx edx, bl
imul edx, edx, 03Ch
add edx, eax
mov dword ptr [esp + 01Ch], edx
fild dword ptr [esp + 01Ch]
mov dword ptr [esp + 01Ch], ecx
fild dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_859044]
faddp st(1), st(0)
fsub dword ptr ds:[unk_863994]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_7139fb
fchs
loc_7139fb:
call near ptr __ftol2
cmp eax, 0DCh
jge near ptr loc_713d2a
fld dword ptr ds:[unk_c81304]
mov edx, 0DCh
fcomp dword ptr ds:[_ZN8CWeather9FoggynessE]
sub edx, eax
mov dword ptr [esp + 018h], edx
fnstsw ax
test ah, 041h
jne short loc_713a31
fld dword ptr ds:[unk_c81304]
jmp short loc_713a37
loc_713a31:
fld dword ptr ds:[_ZN8CWeather9FoggynessE]
loc_713a37:
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fimul dword ptr [esp + 018h]
call near ptr __ftol2
fstp st(0)
mov esi, eax
test esi, esi
mov dword ptr [esp + 018h], esi
jle near ptr loc_713d2a
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
mov dword ptr [esp + 03Ch], 0
mov dword ptr [esp + 040h], 0C2C80000h
mov dword ptr [esp + 044h], 041700000h
je short loc_713a7e
add eax, 030h
jmp short loc_713a83
loc_713a7e:
mov eax, offset unk_b6f02c
loc_713a83:
mov ecx, dword ptr [eax]
mov dword ptr [esp + 03Ch], ecx
fld dword ptr [eax + 4]
fsub dword ptr ds:[unk_858628]
push 1
push 0
lea edx, [esp + 018h]
fstp dword ptr [esp + 048h]
push edx
fld dword ptr [eax + 8]
lea eax, [esp + 020h]
fadd dword ptr ds:[unk_858b48]
push eax
lea ecx, [esp + 034h]
push ecx
lea edx, [esp + 050h]
fstp dword ptr [esp + 058h]
push edx
call near ptr _ZN7CSprite15CalcScreenCoorsERK5RwV3dPS0_PfS4_bb
add esp, 018h
test al, al
je near ptr loc_713d24
movzx eax, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
mov ecx, dword ptr ds:[_RwEngineInstance]
mov dword ptr [esp + 01Ch], eax
push 0
push 1
fild dword ptr [esp + 024h]
fmul dword ptr ds:[unk_87287c]
fstp dword ptr [esp + 028h]
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 5
push 0Ah
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 2
push 0Bh
call dword ptr [eax + 020h]
fild dword ptr ds:[_ZN8CCoronas8MoonSizeE]
mov ecx, dword ptr ds:[_ZN8CCoronas8MoonSizeE]
add esp, 018h
test ecx, ecx
jge short loc_713b23
fadd dword ptr ds:[unk_858c54]
loc_713b23:
db 0DCh,0C0h ; fadd st(0), st(0)
push 0
mov edx, dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
push 0
fadd dword ptr ds:[unk_858b90]
mov eax, dword ptr [esp + 030h]
fld dword ptr ds:[fOne]
push 0FFh
fdiv dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
push ecx
mov ecx, dword ptr [esp + 034h]
fstp dword ptr [esp]
fld dword ptr [esp + 020h]
push 0FFh
fmul st(0), st(1)
push 0
push 0
push 0
sub esp, 8
fstp dword ptr [esp + 4]
fmul dword ptr [esp + 03Ch]
fstp dword ptr [esp]
push edx
push eax
push ecx
call near ptr _ZN7CSprite18RenderOneXLUSpriteEfffffhhhsfhhhff
mov edx, dword ptr ds:[gpMoonMask]
mov eax, dword ptr [edx]
mov ecx, dword ptr ds:[_RwEngineInstance]
push eax
push 1
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 5
push 0Ah
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
add esp, 044h
push 2
push 0Bh
call dword ptr [eax + 020h]
fild dword ptr ds:[_ZN8CCoronas8MoonSizeE]
mov ecx, dword ptr ds:[_ZN8CCoronas8MoonSizeE]
add esp, 8
test ecx, ecx
jge short loc_713bc2
fadd dword ptr ds:[unk_858c54]
loc_713bc2:
db 0DCh,0C0h ; fadd st(0), st(0)
push 0
push 0
push 0FFh
fadd dword ptr ds:[unk_858b90]
push ecx
fld dword ptr [esp + 020h]
mov edx, dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
fmul st(0), st(1)
fxch st(1)
fmul dword ptr [esp + 024h]
fstp dword ptr [esp + 02Ch]
fld dword ptr ds:[fOne]
fdiv dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
fstp dword ptr [esp]
fld dword ptr ds:[unk_859b58]
fmul st(0), st(1)
push 0
push 0
push 0
push 0
sub esp, 8
fstp dword ptr [esp + 4]
fld dword ptr [esp + 044h]
fmul dword ptr ds:[unk_859b58]
fstp dword ptr [esp]
push edx
sub esp, 8
fmul dword ptr ds:[unk_872838]
fadd dword ptr [esp + 05Ch]
fstp dword ptr [esp + 4]
fld dword ptr [esp + 050h]
fmul dword ptr ds:[unk_858c50]
fld dword ptr [esp + 054h]
fsub dword ptr ds:[unk_858b8c]
fmulp st(1), st(0)
fadd dword ptr [esp + 058h]
fstp dword ptr [esp]
call near ptr _ZN7CSprite18RenderOneXLUSpriteEfffffhhhsfhhhff
mov eax, dword ptr ds:[_RwEngineInstance]
push 7
push 0Ah
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 2
push 0Bh
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
add esp, 044h
push 0
push 8
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[unk_c3e008]
mov ecx, dword ptr [eax]
mov edx, dword ptr ds:[_RwEngineInstance]
push ecx
push 1
call dword ptr [edx + 020h]
fild dword ptr ds:[_ZN8CCoronas8MoonSizeE]
mov eax, dword ptr ds:[_ZN8CCoronas8MoonSizeE]
add esp, 010h
test eax, eax
jge short loc_713ca5
fadd dword ptr ds:[unk_858c54]
loc_713ca5:
db 0DCh,0C0h ; fadd st(0), st(0)
push 0
push 0
push 0FFh
fadd dword ptr ds:[unk_858b90]
push ecx
fld dword ptr ds:[fOne]
fdiv dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
fstp dword ptr [esp]
fild dword ptr [esp + 028h]
push 0FFh
fmul dword ptr ds:[unk_862e1c]
call near ptr __ftol2
fld dword ptr [esp + 024h]
mov ecx, dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
fmul st(0), st(1)
mov edx, dword ptr [esp + 03Ch]
push eax
mov eax, dword ptr [esp + 03Ch]
push esi
push esi
sub esp, 8
fstp dword ptr [esp + 4]
fmul dword ptr [esp + 03Ch]
fstp dword ptr [esp]
push ecx
push edx
push eax
call near ptr _ZN7CSprite18RenderOneXLUSpriteEfffffhhhsfhhhff
mov ecx, dword ptr ds:[_RwEngineInstance]
push 2
push 0Ah
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 2
push 0Bh
call dword ptr [edx + 020h]
add esp, 044h
loc_713d24:
mov bl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
loc_713d2a:
cmp bl, 016h
jae short loc_713d3b
cmp bl, 5
ja near ptr loc_71401e
cmp bl, 016h
loc_713d3b:
ja short loc_713d9e
cmp bl, 5
jb short loc_713d9e
cmp bl, 016h
mov eax, 088888889h
jne short loc_713d8e
movzx ecx, byte ptr ds:[_ZN6CClock20ms_nGameClockMinutesE]
loc_713d53:
imul ecx, ecx, 0FFh
imul ecx
add edx, ecx
sar edx, 5
mov eax, edx
shr eax, 01Fh
add edx, eax
test edx, edx
mov dword ptr [esp + 018h], edx
je near ptr loc_71401e
loc_713d73:
fld dword ptr ds:[unk_c81304]
fcomp dword ptr ds:[_ZN8CWeather9FoggynessE]
fnstsw ax
test ah, 041h
jne short loc_713da8
fld dword ptr ds:[unk_c81304]
jmp short loc_713dae
loc_713d8e:
movzx edx, byte ptr ds:[_ZN6CClock20ms_nGameClockMinutesE]
mov ecx, 03Ch
sub ecx, edx
jmp short loc_713d53
loc_713d9e:
mov dword ptr [esp + 018h], 0FFh
jmp short loc_713d73
loc_713da8:
fld dword ptr ds:[_ZN8CWeather9FoggynessE]
loc_713dae:
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fimul dword ptr [esp + 018h]
call near ptr __ftol2
fstp st(0)
mov ecx, dword ptr ds:[gpCoronaTexture]
mov edx, dword ptr [ecx]
push edx
mov dword ptr [esp + 01Ch], eax
mov eax, dword ptr ds:[_RwEngineInstance]
push 1
call dword ptr [eax + 020h]
add esp, 8
xor edi, edi
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_713de0:
cmp edi, 9
mov dword ptr [esp + 030h], 042C80000h
mov dword ptr [esp + 034h], 0
mov dword ptr [esp + 038h], 041200000h
jl short loc_713e05
mov dword ptr [esp + 030h], 0C2C80000h
loc_713e05:
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_713e13
add eax, 030h
jmp short loc_713e18
loc_713e13:
mov eax, offset unk_b6f02c
loc_713e18:
fld dword ptr [esp + 030h]
push 1
fadd dword ptr [eax]
push 0
fstp dword ptr [esp + 038h]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 03Ch], ecx
fld dword ptr [eax + 8]
mov eax, edi
fadd dword ptr ds:[unk_85862c]
cdq
mov ecx, 9
idiv ecx
lea eax, [esp + 01Ch]
lea ecx, [esp + 02Ch]
mov esi, edx
shl esi, 2
fld dword ptr [esi + unk_8d55ec]
lea edx, [esp + 018h]
fmul dword ptr ds:[unk_85991c]
push edx
push eax
push ecx
fsubr dword ptr [esp + 048h]
lea edx, [esp + 044h]
push edx
fstp dword ptr [esp + 04Ch]
fld dword ptr [esi + unk_8d5610]
fmul dword ptr ds:[unk_858a14]
fadd st(0), st(1)
fstp dword ptr [esp + 050h]
fstp st(0)
call near ptr _ZN7CSprite15CalcScreenCoorsERK5RwV3dPS0_PfS4_bb
add esp, 018h
test al, al
je near ptr loc_713f17
fld dword ptr ds:[fOne]
fdiv dword ptr [esp + 02Ch]
fstp dword ptr [esp + 01Ch]
call near ptr _rand
and eax, 01Fh
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 020h]
fmul dword ptr ds:[unk_859f00]
fsubr dword ptr ds:[fOne]
fimul dword ptr [esp + 018h]
call near ptr __ftol2
fld dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 01Ch]
fmul dword ptr [esi + unk_8d5634]
mov edx, dword ptr [esp + 02Ch]
push 0FFh
fmul dword ptr ds:[unk_858c98]
push ecx
mov ecx, dword ptr [esp + 02Ch]
push 0FFh
push eax
push eax
push eax
mov eax, dword ptr [esp + 040h]
sub esp, 8
fstp dword ptr [esp + 4]
fld dword ptr [esp + 034h]
fmul dword ptr [esi + unk_8d5634]
fmul dword ptr ds:[unk_858c98]
fstp dword ptr [esp]
push edx
push eax
push ecx
call near ptr _ZN7CSprite26RenderBufferedOneXLUSpriteEfffffhhhsfh
add esp, 02Ch
loc_713f17:
inc edi
cmp edi, 0Bh
jl near ptr loc_713de0
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
mov dword ptr [esp + 03Ch], 042C80000h
mov dword ptr [esp + 040h], 0
mov dword ptr [esp + 044h], 041200000h
je short loc_713f47
add eax, 030h
jmp short loc_713f4c
loc_713f47:
mov eax, offset unk_b6f02c
loc_713f4c:
fld dword ptr [eax]
fadd dword ptr ds:[unk_858628]
fstp dword ptr [esp + 03Ch]
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 040h], edx
fld dword ptr [eax + 8]
fadd dword ptr ds:[unk_85862c]
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 040h]
fsub dword ptr ds:[unk_85991c]
fstp dword ptr [esp + 040h]
call near ptr _rand
and eax, 07Fh
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 020h]
fmul dword ptr ds:[unk_859520]
fadd dword ptr ds:[unk_858b8c]
fimul dword ptr [esp + 018h]
call near ptr __ftol2
push 1
mov esi, eax
push 0
lea eax, [esp + 018h]
push eax
lea ecx, [esp + 020h]
push ecx
lea edx, [esp + 034h]
push edx
lea eax, [esp + 050h]
push eax
call near ptr _ZN7CSprite15CalcScreenCoorsERK5RwV3dPS0_PfS4_bb
add esp, 018h
test al, al
je short loc_714019
fld dword ptr ds:[fOne]
push 0
fdiv dword ptr [esp + 030h]
push 0
mov edx, dword ptr [esp + 030h]
push 0FFh
push ecx
mov ecx, dword ptr [esp + 03Ch]
mov eax, dword ptr [esp + 034h]
fstp dword ptr [esp]
fld dword ptr [esp + 020h]
push 0FFh
fmul dword ptr ds:[unk_858c80]
push esi
push esi
push esi
sub esp, 8
fstp dword ptr [esp + 4]
fld dword ptr [esp + 03Ch]
fmul dword ptr ds:[unk_858c80]
fstp dword ptr [esp]
push ecx
push edx
push eax
call near ptr _ZN7CSprite18RenderOneXLUSpriteEfffffhhhsfhhhff
add esp, 034h
loc_714019:
call near ptr _ZN7CSprite17FlushSpriteBufferEv
loc_71401e:
fld dword ptr ds:[_ZN8CWeather9FoggynessE]
fcomp dword ptr ds:[unk_c81304]
fnstsw ax
test ah, 041h
jne short loc_714039
fld dword ptr ds:[_ZN8CWeather9FoggynessE]
jmp short loc_71403f
loc_714039:
fld dword ptr ds:[unk_c81304]
loc_71403f:
fld dword ptr ds:[unk_c812f8]
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_714058
fld dword ptr ds:[unk_c812f8]
jmp short loc_714079
loc_714058:
fld dword ptr ds:[_ZN8CWeather9FoggynessE]
fcomp dword ptr ds:[unk_c81304]
fnstsw ax
test ah, 041h
jne short loc_714073
fld dword ptr ds:[_ZN8CWeather9FoggynessE]
jmp short loc_714079
loc_714073:
fld dword ptr ds:[unk_c81304]
loc_714079:
movzx ecx, word ptr ds:[unk_b7c4fc]
fsubr dword ptr ds:[fOne]
mov dword ptr [esp + 020h], ecx
fild dword ptr [esp + 020h]
fmul st(0), st(1)
call near ptr __ftol2
movzx edx, word ptr ds:[unk_b7c4fe]
mov dword ptr [esp + 020h], edx
mov byte ptr [esp + 01Ch], al
fild dword ptr [esp + 020h]
fmul st(0), st(1)
call near ptr __ftol2
mov byte ptr [esp + 018h], al
movzx eax, word ptr ds:[unk_b7c500]
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 020h]
fmul st(0), st(1)
call near ptr __ftol2
fstp st(0)
mov ecx, dword ptr ds:[gpCloudTex]
mov edx, dword ptr [ecx]
push edx
mov byte ptr [esp + 024h], al
mov eax, dword ptr ds:[_RwEngineInstance]
push 1
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[unk_b6f03c]
add esp, 8
test ecx, ecx
je short loc_714123
fld dword ptr [ecx + 4]
fld dword ptr [ecx]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fld dword ptr [ecx + 028h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_71411a
fmul dword ptr ds:[fMinusOne]
loc_71411a:
fld dword ptr [ecx + 8]
fxch st(1)
fpatan
jmp short loc_714129
loc_714123:
fld dword ptr ds:[fZero]
loc_714129:
mov edi, dword ptr [esp + 01Ch]
fstp dword ptr ds:[unk_c6aa64]
mov ebx, dword ptr [esp + 018h]
mov ebp, dword ptr [esp + 020h]
xor esi, esi
jmp short loc_714145
loc_71413f:
mov ecx, dword ptr ds:[unk_b6f03c]
loc_714145:
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_714151
mov eax, offset unk_b6f02c
loc_714151:
mov ecx, dword ptr [eax]
fld dword ptr [esi + unk_8d5394]
fmul dword ptr ds:[fAircraftMaxHeight]
mov dword ptr [esp + 03Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 040h], edx
fadd dword ptr [esp + 03Ch]
mov eax, dword ptr [eax + 8]
push 1
push 0
fstp dword ptr [esp + 044h]
lea ecx, [esp + 018h]
fld dword ptr [esi + unk_8d53c4]
push ecx
fmul dword ptr ds:[fAircraftMaxHeight]
mov dword ptr [esp + 050h], eax
lea edx, [esp + 020h]
push edx
fadd dword ptr [esp + 050h]
lea eax, [esp + 034h]
push eax
lea ecx, [esp + 050h]
fstp dword ptr [esp + 054h]
push ecx
fld dword ptr [esi + unk_8d53f4]
fmul dword ptr ds:[unk_858b34]
fadd dword ptr ds:[unk_858a10]
fstp dword ptr [esp + 05Ch]
call near ptr _ZN7CSprite15CalcScreenCoorsERK5RwV3dPS0_PfS4_bb
add esp, 018h
test al, al
je short loc_71421e
fld dword ptr ds:[fOne]
mov edx, dword ptr ds:[unk_c6aa64]
fdiv dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 02Ch]
push 0FFh
push edx
push ecx
mov ecx, dword ptr [esp + 034h]
mov edx, dword ptr [esp + 030h]
fstp dword ptr [esp]
fld dword ptr [esp + 01Ch]
push 0FFh
fmul dword ptr ds:[unk_858a10]
push ebp
push ebx
push edi
sub esp, 8
fstp dword ptr [esp + 4]
fld dword ptr [esp + 038h]
fmul dword ptr ds:[unk_8653f4]
fstp dword ptr [esp]
push eax
push ecx
push edx
call near ptr _ZN7CSprite43RenderBufferedOneXLUSprite_Rotate_DimensionEfffffhhhsffh
add esp, 030h
loc_71421e:
add esi, 4
cmp esi, 030h
jl near ptr loc_71413f
call near ptr _ZN7CSprite17FlushSpriteBufferEv
fld dword ptr ds:[unk_c812e4]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_71438c
mov eax, dword ptr ds:[gpCoronaTexture]
mov ecx, dword ptr [eax]
mov edx, dword ptr ds:[_RwEngineInstance]
push ecx
push 1
call dword ptr [edx + 020h]
add esp, 8
xor esi, esi
mov dword ptr [esp + 01Ch], esi
loc_714262:
fild dword ptr [esp + 01Ch]
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
mov dword ptr [esp + 040h], 042C80000h
fmul dword ptr ds:[unk_858ce8]
mov dword ptr [esp + 044h], 040A00000h
fstp dword ptr [esp + 03Ch]
je short loc_71428e
add eax, 030h
jmp short loc_714293
loc_71428e:
mov eax, offset unk_b6f02c
loc_714293:
fld dword ptr [esp + 03Ch]
push 1
fadd dword ptr [eax]
push 0
lea ecx, [esp + 01Ch]
lea edx, [esp + 02Ch]
fstp dword ptr [esp + 044h]
fld dword ptr [eax + 4]
fadd dword ptr ds:[unk_858628]
fstp dword ptr [esp + 048h]
fld dword ptr [eax + 8]
lea eax, [esp + 018h]
fadd dword ptr ds:[unk_858c80]
push eax
push ecx
push edx
lea eax, [esp + 050h]
fstp dword ptr [esp + 058h]
push eax
call near ptr _ZN7CSprite15CalcScreenCoorsERK5RwV3dPS0_PfS4_bb
add esp, 018h
test al, al
je near ptr loc_714379
fld dword ptr ds:[fOne]
push 0FFh
fdiv dword ptr [esp + 030h]
push ecx
movzx ecx, byte ptr [esi + unk_8d5380]
mov dword ptr [esp + 028h], ecx
fstp dword ptr [esp]
fild dword ptr [esp + 028h]
push 0FFh
fmul dword ptr ds:[unk_c812e4]
call near ptr __ftol2
movzx edx, byte ptr [esi + unk_8d5378]
mov dword ptr [esp + 02Ch], edx
fild dword ptr [esp + 02Ch]
push eax
fmul dword ptr ds:[unk_c812e4]
call near ptr __ftol2
push eax
movzx eax, byte ptr [esi + unk_8d5370]
mov dword ptr [esp + 034h], eax
fild dword ptr [esp + 034h]
fmul dword ptr ds:[unk_c812e4]
call near ptr __ftol2
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858b40]
mov ecx, dword ptr [esp + 040h]
mov edx, dword ptr [esp + 03Ch]
push eax
mov eax, dword ptr [esp + 03Ch]
sub esp, 8
fstp dword ptr [esp + 4]
fld dword ptr [esp + 034h]
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp]
push ecx
push edx
push eax
call near ptr _ZN7CSprite26RenderBufferedOneXLUSpriteEfffffhhhsfh
add esp, 02Ch
loc_714379:
inc esi
cmp esi, 6
mov dword ptr [esp + 01Ch], esi
jl near ptr loc_714262
call near ptr _ZN7CSprite17FlushSpriteBufferEv
loc_71438c:
mov ecx, dword ptr ds:[_RwEngineInstance]
push 5
push 0Ah
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 6
push 0Bh
call dword ptr [edx + 020h]
mov al, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
add esp, 010h
cmp al, 5
jae near ptr loc_714639
mov ax, word ptr ds:[_ZN8CWeather14OldWeatherTypeE]
test ax, ax
je short loc_7143e3
db 066h,03Dh,02h,00h ; cmp ax, 2
je short loc_7143e3
db 066h,03Dh,0Dh,00h ; cmp ax, 0xd
je short loc_7143e3
db 066h,03Dh,06h,00h ; cmp ax, 6
je short loc_7143e3
db 066h,03Dh,0Bh,00h ; cmp ax, 0xb
je short loc_7143e3
db 066h,03Dh,011h,00h ; cmp ax, 0x11
jne near ptr loc_714639
loc_7143e3:
mov ax, word ptr ds:[_ZN8CWeather14NewWeatherTypeE]
test ax, ax
je short loc_714410
db 066h,03Dh,02h,00h ; cmp ax, 2
je short loc_714410
db 066h,03Dh,0Dh,00h ; cmp ax, 0xd
je short loc_714410
db 066h,03Dh,06h,00h ; cmp ax, 6
je short loc_714410
db 066h,03Dh,0Bh,00h ; cmp ax, 0xb
je short loc_714410
db 066h,03Dh,011h,00h ; cmp ax, 0x11
jne near ptr loc_714639
loc_714410:
mov esi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov edi, esi
shr esi, 0Dh
and edi, 01FFFh
and esi, 03Fh
cmp edi, 0320h
jge near ptr loc_714639
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_71443e
add eax, 030h
jmp short loc_714443
loc_71443e:
mov eax, offset unk_b6f02c
loc_714443:
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 034h], edx
mov dword ptr [esp + 038h], eax
mov eax, esi
mov dword ptr [esp + 030h], ecx
cdq
mov ecx, 7
idiv ecx
sub edx, 3
mov dword ptr [esp + 020h], edx
fild dword ptr [esp + 020h]
mov edx, esi
and edx, 080000007h
fmul dword ptr ds:[unk_858b1c]
fstp dword ptr [esp + 03Ch]
jns short loc_714485
dec edx
or edx, 0FFFFFFF8h
inc edx
loc_714485:
sub edx, 4
mov dword ptr [esp + 020h], edx
fild dword ptr [esp + 020h]
lea ecx, [esp + 03Ch]
mov dword ptr [esp + 044h], 03F800000h
fmul dword ptr ds:[unk_858b1c]
fstp dword ptr [esp + 040h]
call near ptr _ZN7CVector9NormaliseEv
mov eax, esi
cdq
mov ecx, 9
idiv ecx
mov eax, esi
mov ecx, 0Ah
mov dword ptr [esp + 050h], 03DCCCCCDh
sub edx, 5
mov dword ptr [esp + 020h], edx
cdq
fild dword ptr [esp + 020h]
idiv ecx
fstp dword ptr [esp + 048h]
lea ecx, [esp + 048h]
sub edx, 5
mov dword ptr [esp + 020h], edx
fild dword ptr [esp + 020h]
fstp dword ptr [esp + 04Ch]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 048h]
mov edx, 0190h
fmul dword ptr ds:[unk_858c4c]
sub edx, edi
fld dword ptr [esp + 04Ch]
mov dword ptr [esp + 020h], edx
fmul dword ptr ds:[unk_858c4c]
fld dword ptr [esp + 050h]
fmul dword ptr ds:[unk_858c4c]
fstp dword ptr [esp + 05Ch]
fxch st(1)
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 030h]
fadd dword ptr [esp + 034h]
fld dword ptr [esp + 038h]
fadd dword ptr [esp + 05Ch]
fstp dword ptr [esp + 038h]
fild dword ptr [esp + 020h]
db 0DCh,0C0h ; fadd st(0), st(0)
fld st(0)
fxch st(1)
fadd dword ptr ds:[unk_858b40]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 03Ch]
fmul st(0), st(1)
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 040h]
fmul st(0), st(1)
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 044h]
fmul st(0), st(1)
fstp dword ptr [esp + 05Ch]
fstp st(0)
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 030h]
fld dword ptr [esp + 058h]
fadd st(0), st(2)
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 038h]
fstp dword ptr [esp + 074h]
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 018h]
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 018h]
fld dword ptr [esp + 044h]
fmul dword ptr [esp + 018h]
fstp dword ptr [esp + 068h]
mov eax, dword ptr [esp + 074h]
fxch st(1)
push 018h
fadd dword ptr [esp + 034h]
push 0
mov dword ptr ds:[unk_c4d960], eax
push 2
fstp dword ptr [esp + 060h]
mov ecx, dword ptr [esp + 060h]
push offset TempVertexBuffer
fadd st(0), st(3)
mov dword ptr ds:[unk_c4d970], 0E1FFFFFFh
mov dword ptr ds:[unk_c4d994], 0FFFFFFh
mov dword ptr ds:[unk_c4d97c], ecx
fstp dword ptr [esp + 068h]
fld dword ptr [esp + 078h]
mov edx, dword ptr [esp + 068h]
fadd dword ptr [esp + 048h]
mov dword ptr ds:[unk_c4d980], edx
fstp dword ptr [esp + 06Ch]
mov eax, dword ptr [esp + 06Ch]
fxch st(1)
fstp dword ptr ds:[TempVertexBuffer]
mov dword ptr ds:[unk_c4d984], eax
fstp dword ptr ds:[unk_c4d95c]
fstp st(0)
call near ptr _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj
add esp, 010h
test eax, eax
je short loc_714639
push 2
push offset unk_8d579c
push 2
call near ptr _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti
add esp, 0Ch
pop edi
pop esi
pop ebp
pop ebx
add esp, 068h
jmp near ptr _Z9RwIm3DEndv
loc_714639:
pop edi
pop esi
pop ebp
pop ebx
loc_71463d:
add esp, 068h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
