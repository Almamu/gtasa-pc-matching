.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RwEngineInstance:byte
extern _ZN5CDraw12ms_fFarClipZE:byte
extern __ftol2:near
extern _ZN5CDraw13ms_fNearClipZE:byte
extern _im2DRenderPrimitive:near
extern fZero:byte
extern sniperZoomValue:byte
extern unk_858f54:byte
extern unk_859918:byte
extern unk_c17044:byte
extern unk_c17048:byte
extern unk_c4b8e4:byte
extern unk_c4b8e8:byte
extern unk_c4b8ec:byte
extern unk_c4b8f0:byte
extern unk_c4b8f4:byte
extern unk_c4b8f8:byte
extern unk_c4b8fc:byte
extern unk_c4b900:byte
extern unk_c4b904:byte
extern unk_c4b908:byte
extern unk_c4b90c:byte
extern unk_c4b910:byte
extern unk_c4b914:byte
extern unk_c4b918:byte
extern unk_c4b91c:byte
extern unk_c4b920:byte
extern unk_c4b924:byte
extern unk_c4b928:byte
extern unk_c4b92c:byte
extern unk_c4b930:byte
extern unk_c4b934:byte
extern unk_c4b938:byte
extern unk_c4b93c:byte
extern unk_c4b940:byte
extern unk_c4b944:byte
extern unk_c4b948:byte
extern unk_c4b94c:byte
extern vertices:byte
public _ZN7CSprite32RenderOneXLUSprite_Rotate_AspectEfffffhhhsffh
public loc_70d4fe
public loc_70d50e
public loc_70d5ec
public loc_70d634
public loc_70d67e
public loc_70d6c8
public loc_70d81f
.text segment byte public use32 'CODE'
_ZN7CSprite32RenderOneXLUSprite_Rotate_AspectEfffffhhhsffh:
fld dword ptr [esp + 0Ch]
sub esp, 02Ch
fcomp dword ptr ds:[unk_858f54]
push ebx
push esi
fnstsw ax
test ah, 5
jp short loc_70d4fe
fld dword ptr [esp + 040h]
fcomp dword ptr ds:[unk_859918]
fnstsw ax
test ah, 5
jnp near ptr loc_70d81f
fld dword ptr [esp + 040h]
fsub dword ptr ds:[unk_859918]
fmul dword ptr ds:[sniperZoomValue]
call near ptr __ftol2
movzx ebx, byte ptr [esp + 04Ch]
movzx ecx, byte ptr [esp + 050h]
imul ebx, eax
movzx edx, byte ptr [esp + 054h]
imul ecx, eax
movsx esi, word ptr [esp + 058h]
imul edx, eax
imul esi, eax
sar ebx, 8
sar ecx, 8
sar edx, 8
sar esi, 8
jmp short loc_70d50e
loc_70d4fe:
mov dl, byte ptr [esp + 054h]
mov cl, byte ptr [esp + 050h]
mov bl, byte ptr [esp + 04Ch]
mov esi, dword ptr [esp + 058h]
loc_70d50e:
fld dword ptr [esp + 060h]
fsin
fld dword ptr [esp + 060h]
fcos
fld st(0)
fchs
fsub st(0), st(2)
fst dword ptr [esp + 010h]
fmul dword ptr [esp + 044h]
fadd dword ptr [esp + 038h]
fstp dword ptr [esp + 014h]
fld st(1)
fsub st(0), st(1)
fst dword ptr [esp + 8]
fmul dword ptr [esp + 044h]
fadd dword ptr [esp + 038h]
fstp dword ptr [esp + 018h]
fld st(0)
fadd st(0), st(2)
fst dword ptr [esp + 0Ch]
fmul dword ptr [esp + 044h]
fadd dword ptr [esp + 038h]
fstp dword ptr [esp + 01Ch]
fsubrp st(1), st(0)
fld dword ptr [esp + 044h]
fmul st(0), st(1)
fadd dword ptr [esp + 038h]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 8]
fmul dword ptr [esp + 048h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 0Ch]
fmul dword ptr [esp + 048h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 028h]
fmul dword ptr [esp + 048h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 048h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70d5ec
fld dword ptr [esp + 018h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70d5ec
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70d5ec
fld dword ptr [esp + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jnp near ptr loc_70d81f
loc_70d5ec:
fld dword ptr [esp + 024h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70d634
fld dword ptr [esp + 028h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70d634
fld dword ptr [esp + 02Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70d634
fld dword ptr [esp + 030h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jnp near ptr loc_70d81f
loc_70d634:
fild dword ptr ds:[unk_c17044]
fstp dword ptr [esp + 8]
fld dword ptr [esp + 014h]
fcomp dword ptr [esp + 8]
fnstsw ax
test ah, 041h
jne short loc_70d67e
fld dword ptr [esp + 018h]
fcomp dword ptr [esp + 8]
fnstsw ax
test ah, 041h
jne short loc_70d67e
fld dword ptr [esp + 01Ch]
fcomp dword ptr [esp + 8]
fnstsw ax
test ah, 041h
jne short loc_70d67e
fld dword ptr [esp + 020h]
fcomp dword ptr [esp + 8]
fnstsw ax
test ah, 041h
je near ptr loc_70d81f
loc_70d67e:
fild dword ptr ds:[unk_c17048]
fstp dword ptr [esp + 8]
fld dword ptr [esp + 024h]
fcomp dword ptr [esp + 8]
fnstsw ax
test ah, 041h
jne short loc_70d6c8
fld dword ptr [esp + 028h]
fcomp dword ptr [esp + 8]
fnstsw ax
test ah, 041h
jne short loc_70d6c8
fld dword ptr [esp + 02Ch]
fcomp dword ptr [esp + 8]
fnstsw ax
test ah, 041h
jne short loc_70d6c8
fld dword ptr [esp + 030h]
fcomp dword ptr [esp + 8]
fnstsw ax
test ah, 041h
je near ptr loc_70d81f
loc_70d6c8:
mov eax, dword ptr [esp + 014h]
mov dword ptr ds:[vertices], eax
mov eax, dword ptr [esp + 018h]
mov dword ptr ds:[unk_c4b8fc], eax
mov eax, dword ptr [esp + 01Ch]
mov dword ptr ds:[unk_c4b918], eax
mov eax, dword ptr [esp + 020h]
mov dword ptr ds:[unk_c4b934], eax
mov eax, dword ptr [esp + 024h]
mov dword ptr ds:[unk_c4b8e4], eax
mov eax, dword ptr [esp + 028h]
mov dword ptr ds:[unk_c4b900], eax
mov eax, dword ptr [esp + 02Ch]
mov dword ptr ds:[unk_c4b91c], eax
mov eax, dword ptr [esp + 030h]
mov dword ptr ds:[unk_c4b938], eax
mov eax, dword ptr ds:[_RwEngineInstance]
fld dword ptr [eax + 01Ch]
movsx esi, si
movzx ecx, cl
fsub dword ptr [eax + 018h]
fld dword ptr [esp + 040h]
imul ecx, esi
fsub dword ptr ds:[_ZN5CDraw13ms_fNearClipZE]
movzx edx, dl
fmulp st(1), st(0)
imul edx, esi
fmul dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
fld dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
fsub dword ptr ds:[_ZN5CDraw13ms_fNearClipZE]
sar ecx, 8
fmul dword ptr [esp + 040h]
movzx ecx, cl
sar edx, 8
fdivp st(1), st(0)
movzx edx, dl
push 4
push offset vertices
push 5
fadd dword ptr [eax + 018h]
mov eax, dword ptr [esp + 068h]
mov dword ptr ds:[unk_c4b8ec], eax
mov dword ptr ds:[unk_c4b908], eax
mov dword ptr ds:[unk_c4b924], eax
fst dword ptr ds:[unk_c4b8e8]
mov dword ptr ds:[unk_c4b940], eax
fst dword ptr ds:[unk_c4b904]
movzx eax, bl
fst dword ptr ds:[unk_c4b920]
imul eax, esi
fstp dword ptr ds:[unk_c4b93c]
xor ebx, ebx
mov bh, byte ptr [esp + 070h]
sar eax, 8
mov dword ptr ds:[unk_c4b8f4], 0
mov dword ptr ds:[unk_c4b8f8], 0
mov dword ptr ds:[unk_c4b910], 0
mov dword ptr ds:[unk_c4b914], 03F800000h
mov dword ptr ds:[unk_c4b92c], 03F800000h
mov bl, al
mov dword ptr ds:[unk_c4b930], 03F800000h
mov dword ptr ds:[unk_c4b948], 03F800000h
mov dword ptr ds:[unk_c4b94c], 0
shl ebx, 8
or ebx, ecx
shl ebx, 8
mov eax, ebx
or eax, edx
mov dword ptr ds:[unk_c4b8f0], eax
mov dword ptr ds:[unk_c4b90c], eax
mov dword ptr ds:[unk_c4b928], eax
mov dword ptr ds:[unk_c4b944], eax
call near ptr _im2DRenderPrimitive
add esp, 0Ch
loc_70d81f:
pop esi
pop ebx
add esp, 02Ch
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
