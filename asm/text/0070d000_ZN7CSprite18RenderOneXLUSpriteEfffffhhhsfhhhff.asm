.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RwEngineInstance:byte
extern _ZN5CDraw12ms_fFarClipZE:byte
extern _ZN5CDraw13ms_fNearClipZE:byte
extern _im2DRenderPrimitive:near
extern fOne:byte
extern fZero:byte
extern unk_858b8c:byte
extern unk_858f40:byte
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
public _ZN7CSprite18RenderOneXLUSpriteEfffffhhhsfhhhff
public loc_70d06d
public loc_70d08d
public loc_70d0b7
public loc_70d0d7
public loc_70d0f0
public loc_70d11b
public loc_70d148
public loc_70d173
public loc_70d19c
.text segment byte public use32 'CODE'
_ZN7CSprite18RenderOneXLUSpriteEfffffhhhsfhhhff:
sub esp, 040h
fld dword ptr [esp + 044h]
mov al, byte ptr [esp + 070h]
test al, al
fsub dword ptr [esp + 050h]
db 0D9h,054h,024h,00h ; fst dword ptr [esp]
fstp dword ptr [esp + 4]
fld dword ptr [esp + 044h]
fadd dword ptr [esp + 050h]
fst dword ptr [esp + 8]
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 048h]
fsub dword ptr [esp + 054h]
fst dword ptr [esp + 010h]
fld dword ptr [esp + 048h]
fadd dword ptr [esp + 054h]
fst dword ptr [esp + 014h]
fstp dword ptr [esp + 018h]
fstp dword ptr [esp + 01Ch]
jne short loc_70d06d
mov dword ptr [esp + 020h], 0
mov dword ptr [esp + 024h], 0
mov dword ptr [esp + 028h], 03F800000h
mov dword ptr [esp + 02Ch], 03F800000h
jmp short loc_70d08d
loc_70d06d:
mov dword ptr [esp + 020h], 03F800000h
mov dword ptr [esp + 024h], 03F800000h
mov dword ptr [esp + 028h], 0
mov dword ptr [esp + 02Ch], 0
loc_70d08d:
mov al, byte ptr [esp + 074h]
test al, al
jne short loc_70d0b7
mov dword ptr [esp + 030h], 0
mov dword ptr [esp + 034h], 03F800000h
mov dword ptr [esp + 038h], 03F800000h
mov dword ptr [esp + 03Ch], 0
jmp short loc_70d0d7
loc_70d0b7:
mov dword ptr [esp + 030h], 03F800000h
mov dword ptr [esp + 034h], 0
mov dword ptr [esp + 038h], 0
mov dword ptr [esp + 03Ch], 03F800000h
loc_70d0d7:
fild dword ptr ds:[unk_c17044]
xor ecx, ecx
fild dword ptr ds:[unk_c17048]
jmp short loc_70d0f0
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
mov edi, edi
loc_70d0f0:
db 0D9h,044h,0Ch,00h ; fld dword ptr [esp + ecx]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70d11b
db 0D9h,044h,0Ch,00h ; fld dword ptr [esp + ecx]
db 0C7h,044h,0Ch,00h,00h,00h,00h,00h ; mov dword ptr [esp + ecx], 0
fdiv dword ptr [esp + 050h]
fmul dword ptr ds:[unk_858f40]
fstp dword ptr [esp + ecx*1 + 020h]
loc_70d11b:
db 0D9h,044h,0Ch,00h ; fld dword ptr [esp + ecx]
fcomp st(2)
fnstsw ax
test ah, 041h
jne short loc_70d148
db 0D9h,044h,0Ch,00h ; fld dword ptr [esp + ecx]
fsub st(0), st(2)
fmul dword ptr ds:[unk_858b8c]
fdiv dword ptr [esp + 050h]
fsubr dword ptr ds:[fOne]
fstp dword ptr [esp + ecx*1 + 020h]
fld st(1)
db 0D9h,05Ch,0Ch,00h ; fstp dword ptr [esp + ecx]
loc_70d148:
fld dword ptr [esp + ecx*1 + 010h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70d173
fld dword ptr [esp + ecx*1 + 010h]
mov dword ptr [esp + ecx*1 + 010h], 0
fdiv dword ptr [esp + 054h]
fmul dword ptr ds:[unk_858f40]
fstp dword ptr [esp + ecx*1 + 030h]
loc_70d173:
fcom dword ptr [esp + ecx*1 + 010h]
fnstsw ax
test ah, 5
jp short loc_70d19c
fld dword ptr [esp + ecx*1 + 010h]
fsub st(0), st(1)
fmul dword ptr ds:[unk_858b8c]
fdiv dword ptr [esp + 054h]
fsubr dword ptr ds:[fOne]
fstp dword ptr [esp + ecx*1 + 030h]
fst dword ptr [esp + ecx*1 + 010h]
loc_70d19c:
add ecx, 4
cmp ecx, 010h
jl near ptr loc_70d0f0
db 08Bh,044h,024h,00h ; mov eax, dword ptr [esp]
fstp st(0)
mov ecx, dword ptr [esp + 4]
fstp st(0)
mov edx, dword ptr [esp + 8]
mov dword ptr ds:[vertices], eax
mov eax, dword ptr [esp + 0Ch]
mov dword ptr ds:[unk_c4b934], eax
mov eax, dword ptr [esp + 018h]
mov dword ptr ds:[unk_c4b8fc], ecx
mov ecx, dword ptr [esp + 010h]
mov dword ptr ds:[unk_c4b91c], eax
mov eax, dword ptr ds:[_RwEngineInstance]
mov dword ptr ds:[unk_c4b918], edx
mov edx, dword ptr [esp + 014h]
mov dword ptr ds:[unk_c4b8e4], ecx
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr ds:[unk_c4b900], edx
mov dword ptr ds:[unk_c4b938], ecx
fld dword ptr [eax + 01Ch]
fsub dword ptr [eax + 018h]
fld dword ptr [esp + 04Ch]
mov edx, dword ptr [esp + 068h]
fsub dword ptr ds:[_ZN5CDraw13ms_fNearClipZE]
push ebx
mov ecx, edx
fmulp st(1), st(0)
push esi
movsx esi, word ptr [esp + 06Ch]
fmul dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
xor ebx, ebx
fld dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
mov bh, byte ptr [esp + 074h]
fsub dword ptr ds:[_ZN5CDraw13ms_fNearClipZE]
fmul dword ptr [esp + 054h]
fdivp st(1), st(0)
fadd dword ptr [eax + 018h]
mov eax, edx
mov dword ptr ds:[unk_c4b908], eax
movzx eax, byte ptr [esp + 060h]
imul eax, esi
fst dword ptr ds:[unk_c4b8e8]
fst dword ptr ds:[unk_c4b904]
fst dword ptr ds:[unk_c4b920]
fstp dword ptr ds:[unk_c4b93c]
mov dword ptr ds:[unk_c4b924], ecx
movzx ecx, byte ptr [esp + 064h]
mov dword ptr ds:[unk_c4b8ec], edx
imul ecx, esi
mov dword ptr ds:[unk_c4b940], edx
movzx edx, byte ptr [esp + 068h]
sar eax, 8
imul edx, esi
mov bl, al
sar ecx, 8
movzx eax, cl
sar edx, 8
movzx ecx, dl
mov edx, dword ptr [esp + 028h]
shl ebx, 8
or ebx, eax
shl ebx, 8
mov eax, ebx
or eax, ecx
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr ds:[unk_c4b8f0], eax
mov dword ptr ds:[unk_c4b90c], eax
mov dword ptr ds:[unk_c4b928], eax
mov dword ptr ds:[unk_c4b944], eax
mov eax, dword ptr [esp + 038h]
mov dword ptr ds:[unk_c4b8f4], edx
mov edx, dword ptr [esp + 03Ch]
mov dword ptr ds:[unk_c4b8f8], eax
mov eax, dword ptr [esp + 030h]
mov dword ptr ds:[unk_c4b910], ecx
mov dword ptr ds:[unk_c4b914], edx
mov ecx, dword ptr [esp + 040h]
mov edx, dword ptr [esp + 034h]
push 4
mov dword ptr ds:[unk_c4b92c], eax
mov eax, dword ptr [esp + 048h]
push offset vertices
push 5
mov dword ptr ds:[unk_c4b930], ecx
mov dword ptr ds:[unk_c4b948], edx
mov dword ptr ds:[unk_c4b94c], eax
call near ptr _im2DRenderPrimitive
add esp, 0Ch
pop esi
pop ebx
add esp, 040h
ret
db 090h,090h,090h,090h
.text ends
end
