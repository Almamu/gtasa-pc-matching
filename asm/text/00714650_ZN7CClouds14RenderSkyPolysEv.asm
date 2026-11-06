.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern TempBufferIndicesStored:byte
extern TempBufferVerticesStored:byte
extern _RwEngineInstance:byte
extern _ZN13CBrightLights23RenderOutGeometryBufferEv:near
extern _ZN7CClouds15SetUpOneSkyPolyE7CVectorS0_S0_S0_hhhhhh:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CWeather9FoggynessE:byte
extern __ftol2:near
extern fOne:byte
extern fZero:byte
extern unk_858b1c:byte
extern unk_858b8c:byte
extern unk_858c24:byte
extern unk_858ca4:byte
extern unk_858fe8:byte
extern unk_859994:byte
extern unk_85a5c4:byte
extern unk_b6f02c:byte
extern unk_b6f038:byte
extern unk_b6f03c:byte
extern unk_b7c4c4:byte
extern unk_b7c4c6:byte
extern unk_b7c4c8:byte
extern unk_b7c4ca:byte
extern unk_b7c4cc:byte
extern unk_b7c4ce:byte
extern unk_b7cb10:byte
extern unk_b7cb12:byte
public _ZN7CClouds14RenderSkyPolysEv
public loc_71467b
public loc_714695
public loc_7146ca
public loc_7146ea
public loc_714716
public loc_714733
public loc_714748
.text segment byte public use32 'CODE'
_ZN7CClouds14RenderSkyPolysEv:
mov eax, dword ptr ds:[unk_b6f03c]
sub esp, 064h
push ebx
push ebp
push esi
xor esi, esi
cmp eax, esi
push edi
je short loc_71467b
add eax, 010h
mov ecx, dword ptr [eax]
mov dword ptr [esp + 02Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 030h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 034h], eax
jmp short loc_714695
loc_71467b:
fld dword ptr ds:[unk_b6f038]
fsin
fchs
fstp dword ptr [esp + 02Ch]
fld dword ptr ds:[unk_b6f038]
fcos
fstp dword ptr [esp + 030h]
loc_714695:
lea ecx, [esp + 02Ch]
mov dword ptr [esp + 034h], 0
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 030h]
fchs
mov dword ptr [esp + 05Ch], ecx
mov ecx, dword ptr ds:[unk_b6f03c]
cmp ecx, esi
fstp dword ptr [esp + 060h]
lea eax, [ecx + 030h]
jne short loc_7146ca
mov eax, offset unk_b6f02c
loc_7146ca:
cmp ecx, esi
mov edx, dword ptr [eax]
mov dword ptr [esp + 020h], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 028h], eax
mov dword ptr [esp + 024h], edx
lea eax, [ecx + 030h]
jne short loc_7146ea
mov eax, offset unk_b6f02c
loc_7146ea:
fld dword ptr [eax + 8]
fsub dword ptr ds:[unk_858fe8]
fmul dword ptr ds:[unk_85a5c4]
fstp dword ptr [esp + 010h]
fld dword ptr ds:[fOne]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jp short loc_714716
fld dword ptr ds:[fOne]
jmp short loc_714733
loc_714716:
fld dword ptr [esp + 010h]
fld dword ptr ds:[fZero]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne short loc_714733
fstp st(0)
fld dword ptr ds:[fZero]
loc_714733:
fcom dword ptr ds:[_ZN8CWeather9FoggynessE]
fnstsw ax
test ah, 041h
je short loc_714748
fstp st(0)
fld dword ptr ds:[_ZN8CWeather9FoggynessE]
loc_714748:
mov ebx, dword ptr ds:[unk_b7cb10]
fld dword ptr ds:[fOne]
movzx edx, word ptr ds:[unk_b7c4ca]
fsub st(0), st(1)
movzx ecx, bl
mov dword ptr [esp + 014h], ecx
fild dword ptr [esp + 014h]
mov dword ptr [esp + 014h], edx
fmul st(0), st(1)
fild dword ptr [esp + 014h]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
movzx ecx, word ptr ds:[unk_b7c4cc]
mov byte ptr [esp + 018h], al
movzx eax, bh
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
mov dword ptr [esp + 014h], ecx
fmul st(0), st(1)
fild dword ptr [esp + 014h]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
movzx edx, byte ptr ds:[unk_b7cb12]
mov dword ptr [esp + 014h], edx
mov byte ptr [esp + 019h], al
movzx eax, word ptr ds:[unk_b7c4ce]
fild dword ptr [esp + 014h]
mov dword ptr [esp + 014h], eax
fmul st(0), st(1)
fild dword ptr [esp + 014h]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
fstp st(0)
mov ecx, dword ptr ds:[_RwEngineInstance]
fstp st(0)
push esi
push 1
mov byte ptr [esp + 022h], al
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push esi
push 6
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push esi
push 8
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push esi
push 0Ch
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 5
push 0Ah
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 6
push 0Bh
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push esi
push 0Eh
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 1
push 014h
call dword ptr [edx + 020h]
fld dword ptr [esp + 09Ch]
fmul dword ptr ds:[unk_859994]
add esp, 040h
mov dword ptr ds:[TempBufferIndicesStored], esi
mov dword ptr ds:[TempBufferVerticesStored], esi
fst dword ptr [esp + 068h]
fld dword ptr [esp + 060h]
fmul dword ptr ds:[unk_859994]
fld st(0)
fld dword ptr [esp + 068h]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 05Ch]
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 034h]
fld st(0)
fld dword ptr [esp + 05Ch]
fmul dword ptr ds:[unk_858ca4]
fld dword ptr [esp + 060h]
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 060h]
fxch st(1)
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 064h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 024h]
fadd dword ptr [esp + 060h]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 064h]
fstp dword ptr [esp + 040h]
fld st(2)
fld st(2)
fld dword ptr [esp + 02Ch]
fsub st(0), st(2)
fstp dword ptr [esp + 068h]
fld dword ptr [esp + 030h]
fsub st(0), st(1)
fstp st(2)
fstp st(0)
fld dword ptr [esp + 034h]
fst dword ptr [esp + 010h]
fld dword ptr [esp + 068h]
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 05Ch]
fxch st(1)
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 060h]
fmul dword ptr ds:[unk_858ca4]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 060h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 048h]
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 04Ch]
fld st(2)
fld st(2)
fstp dword ptr [esp + 06Ch]
fadd dword ptr [esp + 02Ch]
fld dword ptr [esp + 06Ch]
fadd dword ptr [esp + 030h]
fld st(2)
fstp dword ptr [esp + 070h]
fxch st(1)
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 070h]
fadd dword ptr ds:[unk_858b8c]
fld dword ptr [esp + 05Ch]
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 05Ch]
fxch st(1)
mov eax, dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858ca4]
mov bl, byte ptr ds:[unk_b7c4ce]
mov dword ptr [esp + 070h], eax
xor ecx, ecx
fstp dword ptr [esp + 060h]
xor edx, edx
fmul dword ptr ds:[unk_858ca4]
mov dl, byte ptr ds:[unk_b7c4cc]
fld dword ptr [esp + 05Ch]
xor eax, eax
fadd dword ptr [esp + 020h]
mov al, byte ptr ds:[unk_b7c4ca]
mov cl, bl
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 060h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 054h]
push ecx
fadd dword ptr [esp + 02Ch]
push edx
push eax
xor ecx, ecx
fstp dword ptr [esp + 064h]
mov cl, byte ptr ds:[unk_b7c4c8]
fld st(2)
fld st(2)
xor edx, edx
fstp dword ptr [esp + 078h]
mov dl, byte ptr ds:[unk_b7c4c6]
xor eax, eax
fsubr dword ptr [esp + 038h]
mov al, byte ptr ds:[unk_b7c4c4]
fld dword ptr [esp + 03Ch]
fsub dword ptr [esp + 078h]
fxch st(1)
push ecx
fstp dword ptr [esp + 06Ch]
fld dword ptr [esp + 080h]
push edx
fadd dword ptr ds:[unk_858b8c]
mov edx, dword ptr [esp + 04Ch]
fld dword ptr [esp + 070h]
push eax
fmul dword ptr ds:[unk_858ca4]
mov eax, dword ptr [esp + 054h]
sub esp, 0Ch
mov ecx, esp
fstp dword ptr [esp + 08Ch]
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 064h]
fxch st(1)
fmul dword ptr ds:[unk_858ca4]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov ecx, dword ptr [esp + 068h]
fstp dword ptr [esp + 090h]
sub esp, 0Ch
fmul dword ptr ds:[unk_858ca4]
mov eax, esp
fld dword ptr [esp + 098h]
fadd dword ptr [esp + 050h]
fstp dword ptr [esp + 08Ch]
mov dword ptr [eax], ecx
fld dword ptr [esp + 09Ch]
fadd dword ptr [esp + 054h]
fstp dword ptr [esp + 090h]
fadd dword ptr [esp + 058h]
fstp dword ptr [esp + 094h]
mov edx, dword ptr [esp + 078h]
mov ecx, dword ptr [esp + 07Ch]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov eax, dword ptr [esp + 080h]
mov ecx, dword ptr [esp + 084h]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 094h]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
mov edx, dword ptr [esp + 098h]
mov eax, dword ptr [esp + 09Ch]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 0ACh]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
call near ptr _ZN7CClouds15SetUpOneSkyPolyE7CVectorS0_S0_S0_hhhhhh
fld st(2)
fld st(2)
mov eax, dword ptr [esp + 058h]
fstp dword ptr [esp + 0B4h]
add esp, 048h
fadd dword ptr [esp + 02Ch]
fld dword ptr [esp + 06Ch]
fadd dword ptr [esp + 030h]
fld st(2)
fstp dword ptr [esp + 070h]
fxch st(1)
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 070h]
mov dword ptr [esp + 070h], eax
fsub dword ptr ds:[unk_858b1c]
fld dword ptr [esp + 05Ch]
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 068h]
fxch st(1)
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 06Ch]
fmul dword ptr ds:[unk_858ca4]
fld dword ptr [esp + 068h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 06Ch]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 060h]
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 064h]
fld st(2)
fld st(2)
fstp dword ptr [esp + 06Ch]
fsubr dword ptr [esp + 02Ch]
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 06Ch]
fxch st(1)
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 070h]
fsub dword ptr ds:[unk_858b1c]
fld dword ptr [esp + 050h]
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 068h]
fxch st(1)
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 06Ch]
fmul dword ptr ds:[unk_858ca4]
fld dword ptr [esp + 068h]
fadd dword ptr [esp + 020h]
mov al, byte ptr ds:[unk_b7c4cc]
xor ecx, ecx
xor edx, edx
fstp dword ptr [esp + 050h]
mov cl, bl
fld dword ptr [esp + 06Ch]
mov dl, al
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 054h]
fadd dword ptr [esp + 028h]
push ecx
mov cl, byte ptr ds:[unk_b7c4ca]
push edx
fstp dword ptr [esp + 060h]
fld st(2)
xor edx, edx
fld st(2)
mov dl, cl
fxch st(1)
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 070h]
fadd dword ptr [esp + 038h]
push edx
fld st(1)
xor edx, edx
fld dword ptr [esp + 074h]
mov dl, bl
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 074h]
fxch st(1)
fmul dword ptr ds:[unk_858ca4]
push edx
push eax
fstp dword ptr [esp + 080h]
fmul dword ptr ds:[unk_858ca4]
fld dword ptr [esp + 07Ch]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 080h]
fadd dword ptr [esp + 038h]
fstp dword ptr [esp + 05Ch]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 060h]
fld st(2)
fld st(2)
fld dword ptr [esp + 040h]
fsub st(0), st(2)
fstp dword ptr [esp + 07Ch]
fld dword ptr [esp + 044h]
fsub st(0), st(1)
fstp st(2)
fstp st(0)
fld dword ptr [esp + 024h]
fld dword ptr [esp + 07Ch]
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 07Ch]
fxch st(1)
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 080h]
fmul dword ptr ds:[unk_858ca4]
fld dword ptr [esp + 07Ch]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 080h]
fadd dword ptr [esp + 038h]
fstp dword ptr [esp + 050h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 054h]
mov edx, dword ptr [esp + 074h]
push ecx
mov ecx, dword ptr [esp + 074h]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 088h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov eax, dword ptr [esp + 074h]
mov ecx, dword ptr [esp + 078h]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 088h]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
mov edx, dword ptr [esp + 074h]
mov eax, dword ptr [esp + 078h]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 088h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov ecx, dword ptr [esp + 074h]
mov edx, dword ptr [esp + 078h]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 088h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
call near ptr _ZN7CClouds15SetUpOneSkyPolyE7CVectorS0_S0_S0_hhhhhh
fld st(2)
fld st(2)
mov edx, dword ptr [esp + 058h]
fstp dword ptr [esp + 0B4h]
add esp, 048h
fadd dword ptr [esp + 02Ch]
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 06Ch]
fld st(2)
fstp dword ptr [esp + 070h]
fxch st(1)
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 070h]
mov dword ptr [esp + 070h], edx
fsub dword ptr ds:[unk_858c24]
fld dword ptr [esp + 05Ch]
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 068h]
fxch st(1)
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 06Ch]
fmul dword ptr ds:[unk_858ca4]
fld dword ptr [esp + 068h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 024h]
fadd dword ptr [esp + 06Ch]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 028h]
fadd st(0), st(1)
fstp dword ptr [esp + 064h]
fstp st(0)
fld st(2)
fld st(2)
fstp dword ptr [esp + 06Ch]
fsubr dword ptr [esp + 02Ch]
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 06Ch]
fxch st(1)
fstp dword ptr [esp + 050h]
mov eax, edx
fld dword ptr [esp + 070h]
fsub dword ptr ds:[unk_858c24]
fld dword ptr [esp + 050h]
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 068h]
fxch st(1)
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 06Ch]
fmul dword ptr ds:[unk_858ca4]
fld dword ptr [esp + 068h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 024h]
fadd dword ptr [esp + 06Ch]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 028h]
fadd st(0), st(1)
fstp dword ptr [esp + 058h]
fstp st(0)
fld st(2)
fld st(2)
fstp dword ptr [esp + 06Ch]
fadd dword ptr [esp + 02Ch]
fld dword ptr [esp + 06Ch]
fadd dword ptr [esp + 030h]
fld st(2)
fstp dword ptr [esp + 070h]
fxch st(1)
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 070h]
mov dword ptr [esp + 070h], eax
fsub dword ptr ds:[unk_858b1c]
fld dword ptr [esp + 044h]
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 068h]
fxch st(1)
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 06Ch]
fmul dword ptr ds:[unk_858ca4]
fld dword ptr [esp + 068h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 024h]
fadd dword ptr [esp + 06Ch]
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 028h]
fadd st(0), st(1)
fstp dword ptr [esp + 04Ch]
fstp st(0)
fld st(2)
fld st(2)
fstp dword ptr [esp + 06Ch]
fsubr dword ptr [esp + 02Ch]
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 06Ch]
fxch st(1)
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 070h]
fsub dword ptr ds:[unk_858b1c]
fld dword ptr [esp + 038h]
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 068h]
fxch st(1)
fmul dword ptr ds:[unk_858ca4]
mov esi, dword ptr [esp + 01Ah]
mov edi, dword ptr [esp + 019h]
mov ebp, dword ptr [esp + 018h]
xor ecx, ecx
mov cl, byte ptr ds:[unk_b7c4cc]
push esi
xor edx, edx
mov dl, byte ptr ds:[unk_b7c4ca]
push edi
push ebp
push ebx
push ecx
mov ecx, dword ptr [esp + 070h]
fstp dword ptr [esp + 080h]
push edx
fmul dword ptr ds:[unk_858ca4]
mov edx, dword ptr [esp + 078h]
fld dword ptr [esp + 080h]
sub esp, 0Ch
fadd dword ptr [esp + 044h]
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 088h]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 048h]
mov dword ptr [eax + 8], ecx
fadd dword ptr [esp + 090h]
mov eax, dword ptr [esp + 074h]
mov ecx, dword ptr [esp + 078h]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 088h]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
mov edx, dword ptr [esp + 074h]
mov eax, dword ptr [esp + 078h]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 088h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov ecx, dword ptr [esp + 074h]
fstp dword ptr [esp + 078h]
fld dword ptr [esp + 064h]
mov edx, dword ptr [esp + 078h]
fadd st(0), st(1)
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
fstp dword ptr [esp + 088h]
mov ecx, dword ptr [esp + 088h]
mov dword ptr [eax + 4], edx
fstp st(0)
mov dword ptr [eax + 8], ecx
call near ptr _ZN7CClouds15SetUpOneSkyPolyE7CVectorS0_S0_S0_hhhhhh
fld st(2)
fstp dword ptr [esp + 0B0h]
add esp, 048h
fld st(1)
fstp dword ptr [esp + 06Ch]
fld dword ptr [esp + 02Ch]
fchs
fst dword ptr [esp + 05Ch]
fld dword ptr [esp + 030h]
fchs
fst dword ptr [esp + 060h]
fld dword ptr [esp + 034h]
fchs
fst dword ptr [esp + 014h]
fstp dword ptr [esp + 064h]
fld dword ptr [esp + 068h]
fadd dword ptr [esp + 05Ch]
fld dword ptr [esp + 060h]
fadd dword ptr [esp + 06Ch]
mov edx, dword ptr [esp + 014h]
fld dword ptr [esp + 064h]
fstp dword ptr [esp + 064h]
fxch st(1)
fstp dword ptr [esp + 068h]
fstp dword ptr [esp + 06Ch]
fld dword ptr [esp + 064h]
fadd dword ptr ds:[unk_858b8c]
fld dword ptr [esp + 068h]
fmul dword ptr ds:[unk_858ca4]
fld dword ptr [esp + 06Ch]
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 06Ch]
fxch st(1)
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 070h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 024h]
fadd dword ptr [esp + 06Ch]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 070h]
mov dword ptr [esp + 070h], edx
fstp dword ptr [esp + 064h]
fld st(4)
fld st(4)
fstp dword ptr [esp + 054h]
fld st(2)
fld st(2)
fstp dword ptr [esp + 06Ch]
fsubrp st(1), st(0)
fld dword ptr [esp + 06Ch]
fsub dword ptr [esp + 054h]
fld dword ptr [esp + 070h]
fstp dword ptr [esp + 058h]
fxch st(1)
fstp dword ptr [esp + 068h]
fstp dword ptr [esp + 06Ch]
fld dword ptr [esp + 058h]
fadd dword ptr ds:[unk_858b8c]
fld dword ptr [esp + 068h]
fmul dword ptr ds:[unk_858ca4]
fld dword ptr [esp + 06Ch]
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 06Ch]
fxch st(1)
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 070h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 024h]
fadd dword ptr [esp + 06Ch]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 070h]
fstp dword ptr [esp + 058h]
fld st(4)
fld st(4)
fstp dword ptr [esp + 06Ch]
fadd dword ptr [esp + 02Ch]
fld dword ptr [esp + 06Ch]
fadd dword ptr [esp + 030h]
fld st(4)
mov eax, dword ptr [esp + 010h]
fstp dword ptr [esp + 04Ch]
mov dword ptr [esp + 040h], eax
fxch st(1)
mov al, byte ptr ds:[unk_b7c4c8]
fstp dword ptr [esp + 068h]
xor ecx, ecx
mov cl, al
fstp dword ptr [esp + 06Ch]
fld dword ptr [esp + 04Ch]
xor edx, edx
fadd dword ptr ds:[unk_858b8c]
fld dword ptr [esp + 068h]
fmul dword ptr ds:[unk_858ca4]
fld dword ptr [esp + 06Ch]
fmul dword ptr ds:[unk_858ca4]
push ecx
mov cl, byte ptr ds:[unk_b7c4c6]
mov dl, cl
fstp dword ptr [esp + 070h]
fxch st(1)
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 074h]
push edx
fadd dword ptr [esp + 028h]
xor edx, edx
mov dl, byte ptr ds:[unk_b7c4c4]
xor ebx, ebx
fstp dword ptr [esp + 04Ch]
mov bl, dl
fld dword ptr [esp + 02Ch]
fadd dword ptr [esp + 074h]
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 078h]
push ebx
push eax
push ecx
fstp dword ptr [esp + 060h]
fld st(4)
push edx
fld st(4)
fstp dword ptr [esp + 084h]
fsubr dword ptr [esp + 044h]
fld dword ptr [esp + 048h]
fsub dword ptr [esp + 084h]
fxch st(1)
fstp dword ptr [esp + 080h]
fstp dword ptr [esp + 084h]
fld dword ptr [esp + 058h]
fadd dword ptr ds:[unk_858b8c]
fld dword ptr [esp + 080h]
fmul dword ptr ds:[unk_858ca4]
fld dword ptr [esp + 084h]
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 084h]
fxch st(1)
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 088h]
fadd dword ptr [esp + 038h]
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 03Ch]
fadd dword ptr [esp + 084h]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 040h]
fadd dword ptr [esp + 088h]
fstp dword ptr [esp + 058h]
mov ecx, dword ptr [esp + 074h]
mov edx, dword ptr [esp + 078h]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 088h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov eax, dword ptr [esp + 074h]
mov ecx, dword ptr [esp + 078h]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 088h]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
mov edx, dword ptr [esp + 074h]
mov eax, dword ptr [esp + 078h]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 088h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov ecx, dword ptr [esp + 074h]
mov edx, dword ptr [esp + 078h]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 088h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
call near ptr _ZN7CClouds15SetUpOneSkyPolyE7CVectorS0_S0_S0_hhhhhh
fld st(4)
mov edx, dword ptr [esp + 05Ch]
fld st(4)
fstp dword ptr [esp + 0A8h]
mov dword ptr [esp + 0B8h], edx
fld st(2)
add esp, 048h
fld st(2)
fstp dword ptr [esp + 06Ch]
faddp st(1), st(0)
fld dword ptr [esp + 06Ch]
fadd dword ptr [esp + 060h]
fld dword ptr [esp + 070h]
fstp dword ptr [esp + 064h]
fxch st(1)
fstp dword ptr [esp + 068h]
fstp dword ptr [esp + 06Ch]
fld dword ptr [esp + 064h]
fsub dword ptr ds:[unk_858c24]
fld dword ptr [esp + 068h]
fmul dword ptr ds:[unk_858ca4]
fld dword ptr [esp + 06Ch]
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 06Ch]
fxch st(1)
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 070h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 024h]
fadd dword ptr [esp + 06Ch]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 070h]
fstp dword ptr [esp + 058h]
fld st(4)
fstp dword ptr [esp + 068h]
fld st(3)
fstp dword ptr [esp + 06Ch]
fxch st(1)
fstp dword ptr [esp + 05Ch]
mov eax, edx
mov dword ptr [esp + 064h], eax
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 05Ch]
fsub dword ptr [esp + 068h]
fld dword ptr [esp + 060h]
fsub dword ptr [esp + 06Ch]
fld dword ptr [esp + 064h]
fstp dword ptr [esp + 070h]
fxch st(1)
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 070h]
fsub dword ptr ds:[unk_858c24]
fld dword ptr [esp + 05Ch]
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 068h]
fxch st(1)
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 06Ch]
fmul dword ptr ds:[unk_858ca4]
fld dword ptr [esp + 068h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 024h]
fadd dword ptr [esp + 06Ch]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 028h]
fadd st(0), st(1)
fstp dword ptr [esp + 064h]
fstp st(0)
fld st(2)
fld st(2)
fstp dword ptr [esp + 06Ch]
fadd dword ptr [esp + 02Ch]
fld dword ptr [esp + 06Ch]
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 06Ch]
fxch st(1)
fstp dword ptr [esp + 070h]
fld dword ptr [esp + 06Ch]
fld dword ptr [esp + 070h]
fsub dword ptr ds:[unk_858c24]
fstp dword ptr [esp + 070h]
fxch st(1)
fmul dword ptr ds:[unk_858ca4]
fstp dword ptr [esp + 044h]
fmul dword ptr ds:[unk_858ca4]
fld dword ptr [esp + 070h]
fmul dword ptr ds:[unk_858ca4]
fld dword ptr [esp + 044h]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 024h]
fadd st(0), st(2)
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 028h]
fadd st(0), st(1)
fstp dword ptr [esp + 04Ch]
fstp st(0)
fstp st(0)
fxch st(1)
fstp dword ptr [esp + 068h]
fstp dword ptr [esp + 06Ch]
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 068h]
fld dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 010h]
fsub dword ptr [esp + 06Ch]
mov eax, dword ptr [esp + 050h]
mov dword ptr [esp + 070h], ecx
fxch st(1)
fstp dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 054h]
fld dword ptr [esp + 070h]
push esi
fsub dword ptr ds:[unk_858c24]
push edi
fld dword ptr [esp + 040h]
push ebp
fmul dword ptr ds:[unk_858ca4]
push esi
push edi
push ebp
fstp dword ptr [esp + 080h]
sub esp, 0Ch
fxch st(1)
mov edx, esp
fmul dword ptr ds:[unk_858ca4]
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 07Ch]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
mov edx, dword ptr [esp + 080h]
mov eax, dword ptr [esp + 084h]
fstp dword ptr [esp + 090h]
sub esp, 0Ch
fmul dword ptr ds:[unk_858ca4]
mov ecx, esp
fld dword ptr [esp + 098h]
mov dword ptr [ecx], edx
fadd dword ptr [esp + 050h]
mov edx, dword ptr [esp + 094h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov ecx, dword ptr [esp + 074h]
fstp dword ptr [esp + 068h]
fld dword ptr [esp + 054h]
mov edx, dword ptr [esp + 078h]
fadd dword ptr [esp + 09Ch]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 088h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov eax, dword ptr [esp + 074h]
fstp dword ptr [esp + 078h]
fld dword ptr [esp + 064h]
mov ecx, dword ptr [esp + 078h]
fadd st(0), st(1)
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
fstp dword ptr [esp + 088h]
mov eax, dword ptr [esp + 088h]
mov dword ptr [edx + 4], ecx
fstp st(0)
mov dword ptr [edx + 8], eax
call near ptr _ZN7CClouds15SetUpOneSkyPolyE7CVectorS0_S0_S0_hhhhhh
add esp, 048h
pop edi
pop esi
pop ebp
pop ebx
add esp, 064h
jmp near ptr _ZN13CBrightLights23RenderOutGeometryBufferEv
db 090h,090h,090h
.text ends
end
