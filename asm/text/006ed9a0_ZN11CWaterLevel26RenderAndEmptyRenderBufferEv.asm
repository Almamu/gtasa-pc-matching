.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern TempBufferIndicesStored:byte
extern TempBufferRenderIndexList:byte
extern TempBufferVerticesStored:byte
extern TempVertexBuffer:byte
extern _RwEngineInstance:byte
extern _Z10LittleTestv:near
extern _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj:near
extern _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti:near
extern _Z9RwIm3DEndv:near
extern _ZN7CEntity11GetColModelEv:near
extern fOne:byte
extern fZero:byte
extern sub_6ea260:near
extern sub_6f2710:near
extern texWaterwakeRaster:byte
extern unk_858970:byte
extern unk_858a14:byte
extern unk_858b40:byte
extern unk_858b8c:byte
extern unk_858c58:byte
extern unk_858ce4:byte
extern unk_858cec:byte
extern unk_858ee8:byte
extern unk_858f10:byte
extern unk_858f50:byte
extern unk_858fcc:byte
extern unk_859040:byte
extern unk_85eed4:byte
extern unk_8d3940:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_c27994:byte
public _ZN11CWaterLevel15RenderBoatWakesEv
public loc_6ed9e0
public loc_6eda2f
public loc_6eda93
public loc_6eda9f
public loc_6edaa2
public loc_6edae5
public loc_6edb10
public loc_6edb88
public loc_6edb8a
public loc_6edc7d
public loc_6edcbe
public loc_6edcfa
public loc_6edd35
public loc_6edd46
public loc_6edd89
.text segment byte public use32 'CODE'
_ZN11CWaterLevel15RenderBoatWakesEv:
push ebp
mov ebp, esp
and esp, 0FFFFFFF8h
sub esp, 058h
mov eax, dword ptr ds:[texWaterwakeRaster]
mov ecx, dword ptr ds:[_RwEngineInstance]
push ebx
push ebp
push esi
push edi
push eax
push 1
call dword ptr [ecx + 020h]
add esp, 8
call near ptr sub_6f2710
xor ebp, ebp
xor ebx, ebx
mov dword ptr [esp + 034h], 0BCF5C28Fh
mov dword ptr [esp + 030h], ebx
jmp short loc_6ed9e0
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
nop
loc_6ed9e0:
movsx edx, bx
mov esi, dword ptr [edx*4 + unk_c27994]
cmp esi, ebp
je near ptr loc_6edd46
mov eax, dword ptr [esi + 014h]
fld dword ptr [eax + 014h]
add eax, 010h
fld dword ptr [eax]
mov ecx, esi
fstp dword ptr [esp + 040h]
fstp dword ptr [esp + 044h]
call near ptr _ZN7CEntity11GetColModelEv
cmp word ptr [esi + 022h], 01CCh
fld dword ptr [eax + 0Ch]
fmul dword ptr ds:[unk_858f50]
fstp dword ptr [esp + 010h]
jne short loc_6eda2f
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858ee8]
fstp dword ptr [esp + 010h]
loc_6eda2f:
movzx eax, byte ptr [esi + 07C8h]
mov dword ptr [esp + 02Ch], eax
mov eax, dword ptr ds:[unk_b6f03c]
cmp eax, ebp
fild dword ptr [esp + 02Ch]
lea ecx, [eax + 030h]
fstp dword ptr [esp + 020h]
fld dword ptr ds:[unk_8d3940]
fsub dword ptr [esi + 0748h]
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858cec]
fadd dword ptr ds:[unk_858b8c]
fdiv dword ptr ds:[unk_8d3940]
fmulp st(1), st(0)
fmul dword ptr [esp + 010h]
fadd dword ptr [esp + 010h]
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858c58]
fmul dword ptr ds:[fZero]
fstp dword ptr [esp + 020h]
jne short loc_6eda93
mov ecx, offset unk_b6f02c
loc_6eda93:
mov eax, dword ptr [esi + 014h]
cmp eax, ebp
je short loc_6eda9f
add eax, 030h
jmp short loc_6edaa2
loc_6eda9f:
lea eax, [esi + 4]
loc_6edaa2:
fld dword ptr [eax]
fsub dword ptr [ecx]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fst dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_858b40]
fnstsw ax
test ah, 041h
jne short loc_6edae5
fld dword ptr ds:[unk_858a14]
fsub dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858f10]
fmul dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
loc_6edae5:
movzx eax, word ptr [esi + 0644h]
mov edi, 1
cmp eax, edi
mov dword ptr [esp + 028h], eax
jle near ptr loc_6edd35
mov ecx, edi
mov dword ptr [esp + 02Ch], ecx
jmp short loc_6edb10
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_6edb10:
fld dword ptr [esi + ecx*8 + 0640h]
lea edx, [esi + ecx*8 + 064Ch]
fsub dword ptr [esi + ecx*8 + 0648h]
mov bl, 1
fstp dword ptr [esp + 038h]
fld dword ptr [esi + ecx*8 + 0644h]
fsub dword ptr [edx]
fst dword ptr [esp + 03Ch]
fmul dword ptr [esp + 03Ch]
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 038h]
faddp st(1), st(0)
fcom dword ptr ds:[unk_85eed4]
fnstsw ax
test ah, 041h
jne short loc_6edb88
fsqrt
fld dword ptr ds:[fOne]
fdiv st(0), st(1)
fst dword ptr [esp + 01Ch]
fmul dword ptr [esp + 038h]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 03Ch]
fxch st(1)
fstp dword ptr [esp + 038h]
fstp dword ptr [esp + 03Ch]
fcomp dword ptr ds:[unk_858ce4]
fnstsw ax
test ah, 041h
jne short loc_6edb8a
xor bl, bl
jmp short loc_6edb8a
loc_6edb88:
fstp st(0)
loc_6edb8a:
cmp di, 3
movzx eax, byte ptr [ecx + esi*1 + 07C8h]
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
fld dword ptr ds:[unk_8d3940]
fsub dword ptr [esi + ecx*4 + 0748h]
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858cec]
fadd dword ptr ds:[unk_858b8c]
fdiv dword ptr ds:[unk_8d3940]
fmulp st(1), st(0)
fmul dword ptr [esp + 010h]
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 044h]
fmul st(0), st(1)
fstp dword ptr [esp + 01Ch]
fld dword ptr [esi + ecx*8 + 0640h]
fsub dword ptr [esp + 01Ch]
fstp dword ptr [esp + 060h]
fmul dword ptr [esp + 040h]
fld st(0)
fadd dword ptr [esi + ecx*8 + 0644h]
fstp dword ptr [esp + 064h]
fld dword ptr [esp + 01Ch]
fadd dword ptr [esi + ecx*8 + 0640h]
fstp dword ptr [esp + 058h]
fld dword ptr [esi + ecx*8 + 0644h]
fsub st(0), st(1)
fstp dword ptr [esp + 05Ch]
fstp st(0)
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 03Ch]
fld st(0)
fadd dword ptr [esi + ecx*8 + 0648h]
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 038h]
fld dword ptr [edx]
fsub st(0), st(1)
fstp dword ptr [esp + 054h]
fld dword ptr [esi + ecx*8 + 0648h]
fsub st(0), st(2)
fstp dword ptr [esp + 048h]
fadd dword ptr [edx]
fstp dword ptr [esp + 04Ch]
fstp st(0)
fild dword ptr [esp + 02Ch]
fstp dword ptr [esp + 01Ch]
fild dword ptr [esp + 028h]
fdivr dword ptr [esp + 01Ch]
fsubr dword ptr ds:[fOne]
fmul dword ptr ds:[unk_858970]
jge short loc_6edc7d
fmul dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_859040]
loc_6edc7d:
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858c58]
fadd dword ptr ds:[unk_858fcc]
fmul st(0), st(1)
fstp dword ptr [esp + 01Ch]
fstp st(0)
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_858b40]
fnstsw ax
test ah, 041h
jne short loc_6edcbe
fld dword ptr ds:[unk_858a14]
fsub dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858f10]
fmul dword ptr [esp + 01Ch]
fstp dword ptr [esp + 01Ch]
loc_6edcbe:
test bl, bl
je short loc_6edcfa
lea ecx, [esp + 034h]
push ecx
lea edx, [esp + 020h]
push edx
lea eax, [esp + 028h]
push eax
lea ecx, [esp + 024h]
push ecx
lea edx, [esp + 044h]
push edx
lea eax, [esp + 05Ch]
push eax
lea ecx, [esp + 068h]
push ecx
lea edx, [esp + 074h]
push edx
lea eax, [esp + 080h]
push eax
call near ptr sub_6ea260
add esp, 024h
loc_6edcfa:
mov ecx, dword ptr [esp + 038h]
fld dword ptr [esp + 018h]
mov eax, dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 03Ch]
inc edi
mov dword ptr [esp + 040h], ecx
mov dword ptr [esp + 020h], eax
movzx eax, word ptr [esi + 0644h]
movsx ecx, di
cmp ecx, eax
mov dword ptr [esp + 044h], edx
mov dword ptr [esp + 028h], eax
mov dword ptr [esp + 02Ch], ecx
jl near ptr loc_6edb10
mov ebx, dword ptr [esp + 030h]
loc_6edd35:
inc ebx
fstp st(0)
cmp bx, 4
mov dword ptr [esp + 030h], ebx
jl near ptr loc_6ed9e0
loc_6edd46:
cmp dword ptr ds:[TempBufferVerticesStored], ebp
je short loc_6edd89
call near ptr _Z10LittleTestv
mov ecx, dword ptr ds:[TempBufferVerticesStored]
push 1
push ebp
push ecx
push offset TempVertexBuffer
call near ptr _Z15RwIm3DTransformP18RxObjSpace3DVertexjP11RwMatrixTagj
add esp, 010h
test eax, eax
je short loc_6edd89
mov edx, dword ptr ds:[TempBufferIndicesStored]
push edx
push offset TempBufferRenderIndexList
push 3
call near ptr _Z28RwIm3DRenderIndexedPrimitive15RwPrimitiveTypePti
add esp, 0Ch
call near ptr _Z9RwIm3DEndv
loc_6edd89:
pop edi
mov dword ptr ds:[TempBufferVerticesStored], ebp
mov dword ptr ds:[TempBufferIndicesStored], ebp
pop esi
pop ebp
pop ebx
mov esp, ebp
pop ebp
ret
db 090h,090h,090h
.text ends
end
