.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern Camera:byte
extern _RwEngineInstance:byte
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN5CGame8currAreaE:byte
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN7CSprite15CalcScreenCoorsERK5RwV3dPS0_PfS4_bb:near
extern _ZN7CSprite17FlushSpriteBufferEv:near
extern _ZN7CSprite28RenderBufferedOneXLUSprite2DEffffRK6RwRGBAsh:near
extern _ZN7CSprite32RenderOneXLUSprite_Rotate_AspectEfffffhhhsffh:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CWeather9FoggynessE:byte
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _ZmlRK7CMatrixRK7CVector:near
extern __ftol2:near
extern _rand:near
extern fOne:byte
extern fZero:byte
extern g_blendDistInv_:byte
extern g_blendDist_:byte
extern gpCoronaTexture:byte
extern unk_858a10:byte
extern unk_858b8c:byte
extern unk_858b90:byte
extern unk_858c24:byte
extern unk_858c7c:byte
extern unk_858cb0:byte
extern unk_858ef0:byte
extern unk_859038:byte
extern unk_859aa0:byte
extern unk_859d5c:byte
extern unk_8d4b68:byte
extern unk_8d4d88:byte
extern unk_8d4d98:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_c3e090:byte
extern unk_c812d0:byte
public _ZN8CCoronas6RenderEv
public loc_6faf50
public loc_6faf67
public loc_6faf92
public loc_6fafb0
public loc_6fafc8
public loc_6fafda
public loc_6faff1
public loc_6fb062
public loc_6fb068
public loc_6fb0b3
public loc_6fb0c1
public loc_6fb0fe
public loc_6fb116
public loc_6fb119
public loc_6fb139
public loc_6fb13f
public loc_6fb172
public loc_6fb1b9
public loc_6fb1be
public loc_6fb2ee
public loc_6fb309
public loc_6fb30e
public loc_6fb370
public loc_6fb3e3
public loc_6fb3e8
public loc_6fb469
public loc_6fb476
public loc_6fb4e0
public loc_6fb601
public loc_6fb605
.text segment byte public use32 'CODE'
_ZN8CCoronas6RenderEv:
sub esp, 0B8h
mov eax, dword ptr ds:[Camera]
mov ecx, dword ptr [eax + 060h]
mov eax, dword ptr [ecx + 0Ch]
mov ecx, dword ptr [ecx + 010h]
mov dword ptr [esp + 05Ch], eax
cdq
sub eax, edx
sar eax, 1
push ebx
mov dword ptr [esp + 050h], eax
push ebp
mov eax, ecx
push esi
cdq
push edi
sub eax, edx
xor ebx, ebx
mov dword ptr [esp + 070h], ecx
mov ecx, dword ptr ds:[_RwEngineInstance]
sar eax, 1
push ebx
push 8
mov dword ptr [esp + 054h], eax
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
mov edx, dword ptr ds:[_RwEngineInstance]
push 1
push 6
call dword ptr [edx + 020h]
mov esi, dword ptr [esp + 064h]
add esp, 028h
mov byte ptr [esp + 017h], 1
mov edi, offset unk_c3e090
mov dword ptr [esp + 058h], 040h
mov edi, edi
loc_6faf50:
cmp dword ptr [edi - 02Ch], ebx
je near ptr loc_6fb605
cmp byte ptr [edi - 8], bl
ja short loc_6faf67
cmp byte ptr [edi - 9], bl
jbe near ptr loc_6fb605
loc_6faf67:
mov ebp, dword ptr [edi]
cmp ebp, ebx
je short loc_6fafda
mov al, byte ptr [ebp + 036h]
and al, 7
cmp al, 2
jne short loc_6fafb0
cmp dword ptr [ebp + 0594h], 9
jne short loc_6fafb0
lea ecx, [edi - 038h]
push ecx
add ebp, 05CCh
push ebp
lea edx, [esp + 08Ch]
push edx
loc_6faf92:
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 038h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 03Ch], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [esp + 034h], eax
jmp short loc_6faff1
loc_6fafb0:
cmp dword ptr [ebp + 014h], ebx
jne short loc_6fafc8
mov ecx, ebp
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [ebp + 014h]
push ecx
lea ecx, [ebp + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_6fafc8:
mov ebp, dword ptr [ebp + 014h]
lea edx, [edi - 038h]
push edx
push ebp
lea eax, [esp + 098h]
push eax
jmp short loc_6faf92
loc_6fafda:
lea ecx, [edi - 038h]
mov edx, dword ptr [ecx]
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 02Ch], edx
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 034h], ecx
loc_6faff1:
push 1
push 1
lea edx, [esp + 05Ch]
push edx
lea eax, [esp + 05Ch]
push eax
lea ecx, [esp + 030h]
push ecx
lea edx, [esp + 040h]
push edx
call near ptr _ZN7CSprite15CalcScreenCoorsERK5RwV3dPS0_PfS4_bb
add esp, 018h
test al, al
je near ptr loc_6fb601
fld dword ptr [esp + 020h]
mov cl, byte ptr [edi - 4]
fcomp dword ptr ds:[fZero]
and cl, 0FDh
mov byte ptr [edi - 4], cl
fnstsw ax
test ah, 5
jnp short loc_6fb062
fld dword ptr [esp + 024h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jnp short loc_6fb062
fild dword ptr [esp + 06Ch]
fcomp dword ptr [esp + 020h]
fnstsw ax
test ah, 5
jnp short loc_6fb062
fild dword ptr [esp + 070h]
fcomp dword ptr [esp + 024h]
fnstsw ax
test ah, 5
jp short loc_6fb068
loc_6fb062:
or cl, 2
mov byte ptr [edi - 4], cl
loc_6fb068:
mov cl, byte ptr [edi - 8]
db 03Ah,0CBh ; cmp cl, bl
jbe near ptr loc_6fb605
fld dword ptr [esp + 028h]
fcomp dword ptr [edi - 01Ch]
fnstsw ax
test ah, 5
jp near ptr loc_6fb605
fld dword ptr ds:[fOne]
fdiv dword ptr [esp + 028h]
fstp dword ptr [esp + 010h]
fld dword ptr [edi - 01Ch]
fmul dword ptr ds:[unk_858b8c]
fld dword ptr [esp + 028h]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_6fb0b3
fstp st(0)
fld dword ptr ds:[fOne]
jmp short loc_6fb0c1
loc_6fb0b3:
fld dword ptr [esp + 028h]
fsub st(0), st(1)
fdivrp st(1), st(0)
fsubr dword ptr ds:[fOne]
loc_6fb0c1:
movzx eax, cl
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
fmul st(0), st(1)
call near ptr __ftol2
fstp st(0)
mov ebp, eax
xor eax, eax
mov al, byte ptr [edi - 4]
and eax, 1
sub eax, ebx
je short loc_6fb0fe
dec eax
jne short loc_6fb119
cmp byte ptr [esp + 017h], bl
je short loc_6fb119
mov ecx, dword ptr ds:[_RwEngineInstance]
push ebx
push 6
call dword ptr [ecx + 020h]
mov byte ptr [esp + 01Fh], bl
jmp short loc_6fb116
loc_6fb0fe:
cmp byte ptr [esp + 017h], bl
jne short loc_6fb119
mov edx, dword ptr ds:[_RwEngineInstance]
push 1
push 6
call dword ptr [edx + 020h]
mov byte ptr [esp + 01Fh], 1
loc_6fb116:
add esp, 8
loc_6fb119:
cmp dword ptr [edi - 028h], ebx
je near ptr loc_6fb2ee
fld dword ptr [esp + 028h]
fcomp dword ptr ds:[unk_858a10]
fnstsw ax
test ah, 5
jp short loc_6fb139
fld dword ptr [esp + 028h]
jmp short loc_6fb13f
loc_6fb139:
fld dword ptr ds:[unk_858a10]
loc_6fb13f:
fmul dword ptr ds:[_ZN8CWeather9FoggynessE]
mov eax, dword ptr [edi - 02Ch]
cmp eax, 1
fmul dword ptr ds:[unk_859038]
fadd dword ptr ds:[fOne]
fstp dword ptr [esp + 018h]
jne short loc_6fb172
mov eax, dword ptr ds:[Camera]
fld dword ptr [eax + 084h]
fmul dword ptr ds:[unk_858ef0]
fstp dword ptr [esp + 028h]
loc_6fb172:
mov ecx, dword ptr ds:[_RwEngineInstance]
push 1
push 6
call dword ptr [ecx + 020h]
mov edx, dword ptr [edi - 028h]
mov eax, dword ptr [edx]
mov ecx, dword ptr ds:[_RwEngineInstance]
push eax
push 1
call dword ptr [ecx + 020h]
mov eax, dword ptr [esp + 040h]
mov edx, dword ptr [esp + 03Ch]
mov ecx, dword ptr [esp + 044h]
mov dword ptr [esp + 054h], eax
mov eax, dword ptr ds:[unk_b6f03c]
add esp, 010h
cmp eax, ebx
mov dword ptr [esp + 040h], edx
mov dword ptr [esp + 048h], ecx
je short loc_6fb1b9
add eax, 030h
jmp short loc_6fb1be
loc_6fb1b9:
mov eax, offset unk_b6f02c
loc_6fb1be:
fld dword ptr [esp + 034h]
lea ecx, [esp + 060h]
fsub dword ptr [eax + 8]
fld dword ptr [esp + 030h]
fsub dword ptr [eax + 4]
fld dword ptr [esp + 02Ch]
fsub dword ptr [eax]
fstp dword ptr [esp + 060h]
fstp dword ptr [esp + 064h]
fstp dword ptr [esp + 068h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [edi - 018h]
push 1
fld dword ptr [esp + 064h]
push 1
fmul st(0), st(1)
lea edx, [esp + 05Ch]
fld dword ptr [esp + 06Ch]
push edx
fmul st(0), st(2)
lea eax, [esp + 05Ch]
push eax
lea ecx, [esp + 030h]
fstp dword ptr [esp + 088h]
fld dword ptr [esp + 078h]
push ecx
fmul st(0), st(2)
lea edx, [esp + 054h]
push edx
fstp dword ptr [esp + 094h]
fld dword ptr [esp + 058h]
fsub st(0), st(1)
fstp dword ptr [esp + 058h]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 05Ch]
fsub dword ptr [esp + 090h]
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 060h]
fsub dword ptr [esp + 094h]
fstp dword ptr [esp + 060h]
call near ptr _ZN7CSprite15CalcScreenCoorsERK5RwV3dPS0_PfS4_bb
add esp, 018h
test al, al
je near ptr loc_6fb2ee
fld dword ptr ds:[fOne]
movzx eax, byte ptr [edi - 0Ah]
fdiv dword ptr [esp + 018h]
push 0FFh
push ebx
push ecx
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[g_blendDist_]
mov dword ptr [esp + 01Ch], eax
fstp dword ptr [esp]
push ebp
fild dword ptr [esp + 020h]
fmul st(0), st(1)
call near ptr __ftol2
movzx ecx, byte ptr [edi - 0Bh]
mov dword ptr [esp + 020h], ecx
fild dword ptr [esp + 020h]
push eax
fmul st(0), st(1)
call near ptr __ftol2
movzx edx, byte ptr [edi - 0Ch]
mov dword ptr [esp + 024h], edx
fild dword ptr [esp + 024h]
push eax
fmul st(0), st(1)
call near ptr __ftol2
fstp st(0)
fld dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 03Ch]
fmul dword ptr [edi - 024h]
mov edx, dword ptr [esp + 038h]
fmul dword ptr [esp + 06Ch]
push eax
mov eax, dword ptr [esp + 044h]
sub esp, 8
fstp dword ptr [esp + 4]
fld dword ptr [esp + 074h]
fmul dword ptr [edi - 024h]
fstp dword ptr [esp]
push eax
push ecx
push edx
call near ptr _ZN7CSprite32RenderOneXLUSprite_Rotate_AspectEfffffhhhsffh
add esp, 030h
loc_6fb2ee:
mov al, byte ptr [edi - 6]
db 03Ah,0C3h ; cmp al, bl
je near ptr loc_6fb605
movzx eax, al
dec eax
je short loc_6fb309
dec eax
jne short loc_6fb30e
mov esi, offset unk_8d4d88
jmp short loc_6fb30e
loc_6fb309:
mov esi, offset unk_8d4b68
loc_6fb30e:
mov eax, dword ptr ds:[_RwEngineInstance]
push ebx
push 6
call dword ptr [eax + 020h]
call near ptr _rand
movzx ecx, byte ptr [edi - 8]
mov edx, dword ptr ds:[gpCoronaTexture]
mov dword ptr [esp + 020h], eax
mov eax, dword ptr [edx]
push eax
fild dword ptr [esp + 024h]
mov dword ptr [esp + 024h], ecx
mov ecx, dword ptr ds:[_RwEngineInstance]
push 1
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_858c24]
fadd dword ptr ds:[unk_858cb0]
fimul dword ptr [esp + 028h]
fmul dword ptr ds:[unk_859d5c]
fstp dword ptr [esp + 028h]
call dword ptr [ecx + 020h]
add esp, 010h
cmp word ptr [esi + 010h], bx
je near ptr loc_6fb476
nop
loc_6fb370:
movzx eax, byte ptr [edi - 0Ch]
movsx edx, word ptr [esi + 8]
imul edx, eax
mov dword ptr [esp + 010h], edx
fild dword ptr [esp + 010h]
fmul dword ptr [esp + 018h]
call near ptr __ftol2
movzx edx, byte ptr [edi - 0Bh]
movsx ecx, word ptr [esi + 0Ah]
imul ecx, edx
mov dword ptr [esp + 010h], ecx
mov byte ptr [esp + 038h], al
fild dword ptr [esp + 010h]
fmul dword ptr [esp + 018h]
call near ptr __ftol2
movzx ecx, byte ptr [edi - 0Ah]
mov byte ptr [esp + 039h], al
movsx eax, word ptr [esi + 0Ch]
imul eax, ecx
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fmul dword ptr [esp + 018h]
call near ptr __ftol2
mov byte ptr [esp + 03Ah], al
mov eax, dword ptr ds:[unk_b6f03c]
cmp eax, ebx
mov byte ptr [esp + 03Bh], 0FFh
je short loc_6fb3e3
add eax, 030h
jmp short loc_6fb3e8
loc_6fb3e3:
mov eax, offset unk_b6f02c
loc_6fb3e8:
push 1
push ebx
push ebx
push ebx
push ebx
push 1
push 1
push ebx
lea edx, [esp + 0A0h]
push edx
lea ecx, [esp + 0C0h]
push ecx
push eax
lea edx, [esp + 058h]
push edx
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
jne short loc_6fb469
fld dword ptr [esi + 4]
push 0FFh
fmul dword ptr ds:[unk_858b90]
push 0FFh
lea eax, [esp + 040h]
push eax
fstp dword ptr [esp + 01Ch]
fild dword ptr [esp + 058h]
mov eax, dword ptr [esp + 01Ch]
fild dword ptr [esp + 068h]
push eax
fld dword ptr [esp + 034h]
push eax
fsub st(0), st(2)
sub esp, 8
fmul dword ptr [esi]
fadd st(0), st(2)
fstp dword ptr [esp + 4]
fld dword ptr [esp + 03Ch]
fsub st(0), st(1)
fmul dword ptr [esi]
fadd st(0), st(1)
fstp dword ptr [esp]
fstp st(0)
fstp st(0)
call near ptr _ZN7CSprite28RenderBufferedOneXLUSprite2DEffffRK6RwRGBAsh
add esp, 01Ch
loc_6fb469:
add esi, 014h
cmp word ptr [esi + 010h], bx
jne near ptr loc_6fb370
loc_6fb476:
mov ecx, dword ptr ds:[_RwEngineInstance]
push 1
push 6
call dword ptr [ecx + 020h]
mov al, byte ptr [edi - 6]
add esp, 8
cmp al, 2
jne near ptr loc_6fb605
fld dword ptr ds:[unk_c812d0]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_6fb605
cmp dword ptr ds:[_ZN5CGame8currAreaE], ebx
jne near ptr loc_6fb605
cmp word ptr ds:[unk_8d4d98], bx
mov esi, offset unk_8d4d88
je near ptr loc_6fb605
fild dword ptr [esp + 04Ch]
movsx ebp, bp
fstp dword ptr [esp + 010h]
fild dword ptr [esp + 05Ch]
fstp dword ptr [esp + 018h]
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_6fb4e0:
movzx eax, byte ptr [edi - 0Ch]
movsx edx, word ptr [esi + 8]
imul edx, eax
mov dword ptr [esp + 03Ch], edx
fild dword ptr [esp + 03Ch]
fmul dword ptr ds:[unk_c812d0]
fmul dword ptr ds:[unk_859aa0]
call near ptr __ftol2
fld dword ptr [esi]
fadd dword ptr ds:[g_blendDistInv_]
movsx ecx, word ptr [esi + 0Eh]
fld dword ptr [esp + 024h]
imul ecx, ebp
fsub dword ptr [esp + 010h]
push 0FFh
sar ecx, 8
push ecx
lea edx, [esp + 024h]
push edx
mov byte ptr [esp + 028h], al
mov eax, dword ptr [esi + 4]
push eax
fmul st(0), st(1)
mov ecx, eax
push ecx
sub esp, 8
fadd dword ptr [esp + 02Ch]
mov byte ptr [esp + 039h], bl
mov byte ptr [esp + 03Ah], bl
mov byte ptr [esp + 03Bh], 0FFh
fstp dword ptr [esp + 4]
fld dword ptr [esp + 03Ch]
fsub dword ptr [esp + 034h]
fmul st(0), st(1)
fadd dword ptr [esp + 034h]
fstp dword ptr [esp]
fstp st(0)
call near ptr _ZN7CSprite28RenderBufferedOneXLUSprite2DEffffRK6RwRGBAsh
movsx eax, word ptr [esi + 0Ch]
movzx edx, byte ptr [edi - 0Ah]
imul edx, eax
mov dword ptr [esp + 058h], edx
add esp, 01Ch
mov byte ptr [esp + 01Ch], bl
fild dword ptr [esp + 03Ch]
mov byte ptr [esp + 01Dh], bl
fmul dword ptr ds:[unk_c812d0]
fmul dword ptr ds:[unk_859aa0]
call near ptr __ftol2
fld dword ptr [esi]
fsub dword ptr ds:[g_blendDistInv_]
movsx ecx, word ptr [esi + 0Eh]
fld dword ptr [esp + 024h]
imul ecx, ebp
fsub dword ptr [esp + 010h]
push 0FFh
sar ecx, 8
push ecx
lea edx, [esp + 024h]
push edx
mov byte ptr [esp + 02Ah], al
mov eax, dword ptr [esi + 4]
push eax
fmul st(0), st(1)
mov ecx, eax
push ecx
sub esp, 8
fadd dword ptr [esp + 02Ch]
mov byte ptr [esp + 03Bh], 0FFh
fstp dword ptr [esp + 4]
fld dword ptr [esp + 03Ch]
fsub dword ptr [esp + 034h]
fmul st(0), st(1)
fadd dword ptr [esp + 034h]
fstp dword ptr [esp]
fstp st(0)
call near ptr _ZN7CSprite28RenderBufferedOneXLUSprite2DEffffRK6RwRGBAsh
add esi, 014h
add esp, 01Ch
cmp word ptr [esi + 010h], bx
jne near ptr loc_6fb4e0
jmp short loc_6fb605
loc_6fb601:
or byte ptr [edi - 4], 2
loc_6fb605:
mov eax, dword ptr [esp + 058h]
add edi, 03Ch
dec eax
mov dword ptr [esp + 058h], eax
jne near ptr loc_6faf50
pop edi
pop esi
pop ebp
pop ebx
add esp, 0B8h
jmp near ptr _ZN7CSprite17FlushSpriteBufferEv
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
