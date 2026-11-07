.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RwEngineInstance:byte
extern _ZN5CDraw12ms_fFarClipZE:byte
extern _ZN5CDraw13ms_fNearClipZE:byte
extern _im2DRenderPrimitive:near
extern fZero:byte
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
public _sub_70D830
public loc_70d90f
public loc_70d957
public loc_70d9a1
public loc_70d9eb
public loc_70db5a
.text segment byte public use32 'CODE'
_sub_70D830:
sub esp, 020h
fld dword ptr [esp + 04Ch]
fsin
fld dword ptr [esp + 04Ch]
fcos
fld dword ptr [esp + 030h]
fmul st(0), st(1)
fld dword ptr [esp + 024h]
fsub st(0), st(1)
fld st(3)
fmul dword ptr [esp + 034h]
fst dword ptr [esp + 04Ch]
fsubr st(0), st(1)
db 0D9h,05Ch,024h,00h ; fstp dword ptr [esp]
fld dword ptr [esp + 04Ch]
fadd st(0), st(1)
fstp dword ptr [esp + 4]
fstp st(0)
fld dword ptr [esp + 04Ch]
fadd st(0), st(1)
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 8]
fadd dword ptr [esp + 024h]
fsub dword ptr [esp + 04Ch]
fstp dword ptr [esp + 0Ch]
fmul dword ptr [esp + 034h]
fld dword ptr [esp + 028h]
fsub st(0), st(1)
fstp dword ptr [esp + 04Ch]
fxch st(1)
fmul dword ptr [esp + 030h]
fst dword ptr [esp + 024h]
fadd dword ptr [esp + 04Ch]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 024h]
fadd st(0), st(1)
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 014h]
fadd dword ptr [esp + 028h]
fsub dword ptr [esp + 024h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 04Ch]
fsub dword ptr [esp + 024h]
fstp dword ptr [esp + 01Ch]
db 0D9h,044h,024h,00h ; fld dword ptr [esp]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70d90f
fld dword ptr [esp + 4]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70d90f
fld dword ptr [esp + 8]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70d90f
fld dword ptr [esp + 0Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jnp near ptr loc_70db5a
loc_70d90f:
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70d957
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70d957
fld dword ptr [esp + 018h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70d957
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jnp near ptr loc_70db5a
loc_70d957:
fild dword ptr ds:[unk_c17044]
fstp dword ptr [esp + 024h]
db 0D9h,044h,024h,00h ; fld dword ptr [esp]
fcomp dword ptr [esp + 024h]
fnstsw ax
test ah, 041h
jne short loc_70d9a1
fld dword ptr [esp + 4]
fcomp dword ptr [esp + 024h]
fnstsw ax
test ah, 041h
jne short loc_70d9a1
fld dword ptr [esp + 8]
fcomp dword ptr [esp + 024h]
fnstsw ax
test ah, 041h
jne short loc_70d9a1
fld dword ptr [esp + 0Ch]
fcomp dword ptr [esp + 024h]
fnstsw ax
test ah, 041h
je near ptr loc_70db5a
loc_70d9a1:
fild dword ptr ds:[unk_c17048]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 010h]
fcomp dword ptr [esp + 024h]
fnstsw ax
test ah, 041h
jne short loc_70d9eb
fld dword ptr [esp + 014h]
fcomp dword ptr [esp + 024h]
fnstsw ax
test ah, 041h
jne short loc_70d9eb
fld dword ptr [esp + 018h]
fcomp dword ptr [esp + 024h]
fnstsw ax
test ah, 041h
jne short loc_70d9eb
fld dword ptr [esp + 01Ch]
fcomp dword ptr [esp + 024h]
fnstsw ax
test ah, 041h
je near ptr loc_70db5a
loc_70d9eb:
db 08Bh,044h,024h,00h ; mov eax, dword ptr [esp]
mov ecx, dword ptr [esp + 4]
mov edx, dword ptr [esp + 8]
mov dword ptr ds:[vertices], eax
mov eax, dword ptr [esp + 0Ch]
mov dword ptr ds:[unk_c4b934], eax
mov eax, dword ptr [esp + 018h]
mov dword ptr ds:[unk_c4b8fc], ecx
mov ecx, dword ptr [esp + 010h]
mov dword ptr ds:[unk_c4b91c], eax
mov eax, dword ptr ds:[_RwEngineInstance]
mov dword ptr ds:[unk_c4b8e4], ecx
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr ds:[unk_c4b918], edx
mov edx, dword ptr [esp + 014h]
mov dword ptr ds:[unk_c4b938], ecx
mov dword ptr ds:[unk_c4b900], edx
fld dword ptr [eax + 01Ch]
fsub dword ptr [eax + 018h]
fld dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 048h]
fsub dword ptr ds:[_ZN5CDraw13ms_fNearClipZE]
push ebx
push esi
fmulp st(1), st(0)
movsx esi, word ptr [esp + 04Ch]
mov ecx, edx
fmul dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
xor ebx, ebx
fld dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
mov bh, byte ptr [esp + 058h]
fsub dword ptr ds:[_ZN5CDraw13ms_fNearClipZE]
push 4
push offset vertices
fmul dword ptr [esp + 03Ch]
push 5
fdivp st(1), st(0)
fadd dword ptr [eax + 018h]
mov eax, edx
mov dword ptr ds:[unk_c4b908], eax
movzx eax, byte ptr [esp + 04Ch]
imul eax, esi
fst dword ptr ds:[unk_c4b8e8]
fst dword ptr ds:[unk_c4b904]
fst dword ptr ds:[unk_c4b920]
fstp dword ptr ds:[unk_c4b93c]
mov dword ptr ds:[unk_c4b924], ecx
movzx ecx, byte ptr [esp + 050h]
imul ecx, esi
mov dword ptr ds:[unk_c4b8ec], edx
mov dword ptr ds:[unk_c4b940], edx
movzx edx, byte ptr [esp + 054h]
sar eax, 8
imul edx, esi
mov bl, al
sar ecx, 8
movzx eax, cl
sar edx, 8
movzx ecx, dl
shl ebx, 8
or ebx, eax
shl ebx, 8
mov eax, ebx
or eax, ecx
mov dword ptr ds:[unk_c4b8f0], eax
mov dword ptr ds:[unk_c4b90c], eax
mov dword ptr ds:[unk_c4b928], eax
mov dword ptr ds:[unk_c4b944], eax
mov dword ptr ds:[unk_c4b8f4], 0
mov dword ptr ds:[unk_c4b8f8], 0
mov dword ptr ds:[unk_c4b910], 0
mov dword ptr ds:[unk_c4b914], 03F800000h
mov dword ptr ds:[unk_c4b92c], 03F800000h
mov dword ptr ds:[unk_c4b930], 03F800000h
mov dword ptr ds:[unk_c4b948], 03F800000h
mov dword ptr ds:[unk_c4b94c], 0
call near ptr _im2DRenderPrimitive
add esp, 0Ch
pop esi
pop ebx
loc_70db5a:
add esp, 020h
ret
db 090h,090h
.text ends
end
