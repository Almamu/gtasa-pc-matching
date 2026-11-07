.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern TempBufferRenderIndexList:byte
extern _ZN5CDraw12ms_fFarClipZE:byte
extern _ZN7CSprite15m_f2DFarScreenZE:byte
extern _ZN7CSprite16m_f2DNearScreenZE:byte
extern _ZN7CSprite17FlushSpriteBufferEv:near
extern _ZN7CSprite31m_bFlushSpriteBufferSwitchZTestE:byte
extern _ZN5CDraw13ms_fNearClipZE:byte
extern fOne:byte
extern fZero:byte
extern radiosityVertexBuffer:byte
extern unk_858b8c:byte
extern unk_858f40:byte
extern unk_c17044:byte
extern unk_c17048:byte
extern unk_c6a158:byte
public _ZN7CSprite26RenderBufferedOneXLUSpriteEfffffhhhsfh
public loc_70e540
public loc_70e56b
public loc_70e598
public loc_70e5c3
public loc_70e5ec
public loc_70e774
.text segment byte public use32 'CODE'
_ZN7CSprite26RenderBufferedOneXLUSpriteEfffffhhhsfh:
sub esp, 040h
fld dword ptr [esp + 044h]
mov dword ptr ds:[_ZN7CSprite31m_bFlushSpriteBufferSwitchZTestE], 0
fsub dword ptr [esp + 050h]
mov dword ptr [esp + 020h], 0
mov dword ptr [esp + 030h], 0
mov dword ptr [esp + 024h], 0
db 0D9h,054h,024h,00h ; fst dword ptr [esp]
mov dword ptr [esp + 034h], 03F800000h
fstp dword ptr [esp + 4]
mov dword ptr [esp + 028h], 03F800000h
fld dword ptr [esp + 044h]
mov dword ptr [esp + 038h], 03F800000h
fadd dword ptr [esp + 050h]
mov dword ptr [esp + 02Ch], 03F800000h
mov dword ptr [esp + 03Ch], 0
xor ecx, ecx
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
fild dword ptr ds:[unk_c17044]
fild dword ptr ds:[unk_c17048]
jmp short loc_70e540
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_70e540:
db 0D9h,044h,0Ch,00h ; fld dword ptr [esp + ecx]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70e56b
db 0D9h,044h,0Ch,00h ; fld dword ptr [esp + ecx]
db 0C7h,044h,0Ch,00h,00h,00h,00h,00h ; mov dword ptr [esp + ecx], 0
fdiv dword ptr [esp + 050h]
fmul dword ptr ds:[unk_858f40]
fstp dword ptr [esp + ecx*1 + 020h]
loc_70e56b:
db 0D9h,044h,0Ch,00h ; fld dword ptr [esp + ecx]
fcomp st(2)
fnstsw ax
test ah, 041h
jne short loc_70e598
db 0D9h,044h,0Ch,00h ; fld dword ptr [esp + ecx]
fsub st(0), st(2)
fmul dword ptr ds:[unk_858b8c]
fdiv dword ptr [esp + 050h]
fsubr dword ptr ds:[fOne]
fstp dword ptr [esp + ecx*1 + 020h]
fld st(1)
db 0D9h,05Ch,0Ch,00h ; fstp dword ptr [esp + ecx]
loc_70e598:
fld dword ptr [esp + ecx*1 + 010h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70e5c3
fld dword ptr [esp + ecx*1 + 010h]
mov dword ptr [esp + ecx*1 + 010h], 0
fdiv dword ptr [esp + 054h]
fmul dword ptr ds:[unk_858f40]
fstp dword ptr [esp + ecx*1 + 030h]
loc_70e5c3:
fcom dword ptr [esp + ecx*1 + 010h]
fnstsw ax
test ah, 5
jp short loc_70e5ec
fld dword ptr [esp + ecx*1 + 010h]
fsub st(0), st(1)
fmul dword ptr ds:[unk_858b8c]
fdiv dword ptr [esp + 054h]
fsubr dword ptr ds:[fOne]
fstp dword ptr [esp + ecx*1 + 030h]
fst dword ptr [esp + ecx*1 + 010h]
loc_70e5ec:
add ecx, 4
cmp ecx, 010h
jl near ptr loc_70e540
db 08Bh,04Ch,024h,00h ; mov ecx, dword ptr [esp]
fstp st(0)
mov edx, dword ptr [esp + 4]
fstp st(0)
fld dword ptr ds:[_ZN7CSprite15m_f2DFarScreenZE]
push ebx
fsub dword ptr ds:[_ZN7CSprite16m_f2DNearScreenZE]
push esi
mov esi, dword ptr ds:[unk_c6a158]
fld dword ptr [esp + 054h]
fsub dword ptr ds:[_ZN5CDraw13ms_fNearClipZE]
movzx ebx, byte ptr [esp + 068h]
mov eax, esi
imul eax, eax, 070h
add eax, offset radiosityVertexBuffer
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 010h]
mov dword ptr [eax + 01Ch], edx
mov edx, dword ptr [esp + 014h]
mov dword ptr [eax + 038h], ecx
mov ecx, dword ptr [esp + 018h]
mov dword ptr [eax + 054h], edx
mov edx, dword ptr [esp + 01Ch]
mov dword ptr [eax + 4], ecx
mov ecx, dword ptr [esp + 020h]
mov dword ptr [eax + 020h], edx
mov edx, dword ptr [esp + 024h]
mov dword ptr [eax + 03Ch], ecx
movzx ecx, byte ptr [esp + 060h]
mov dword ptr [eax + 058h], edx
movzx edx, byte ptr [esp + 064h]
fmulp st(1), st(0)
push edi
movsx edi, word ptr [esp + 070h]
imul ecx, edi
imul edx, edi
fmul dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
fld dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
fsub dword ptr ds:[_ZN5CDraw13ms_fNearClipZE]
movsx edi, word ptr [esp + 070h]
imul ebx, edi
sar ebx, 8
fmul dword ptr [esp + 058h]
mov edi, dword ptr [esp + 074h]
mov byte ptr [esp + 066h], bl
fdivp st(1), st(0)
xor ebx, ebx
mov bh, byte ptr [esp + 078h]
sar ecx, 8
sar edx, 8
mov dword ptr [eax + 0Ch], edi
mov bl, cl
movzx ecx, dl
movzx edx, byte ptr [esp + 066h]
shl ebx, 8
or ebx, ecx
shl ebx, 8
mov ecx, ebx
or ecx, edx
mov dword ptr [eax + 010h], ecx
mov dword ptr [eax + 02Ch], ecx
mov edx, edi
mov dword ptr [eax + 028h], edx
mov dword ptr [eax + 048h], ecx
mov dword ptr [eax + 044h], edx
mov dword ptr [eax + 064h], ecx
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [eax + 060h], edx
mov edx, dword ptr [esp + 03Ch]
fadd dword ptr ds:[_ZN7CSprite16m_f2DNearScreenZE]
fst dword ptr [eax + 8]
fst dword ptr [eax + 024h]
fst dword ptr [eax + 040h]
fstp dword ptr [eax + 05Ch]
mov dword ptr [eax + 014h], ecx
mov ecx, dword ptr [esp + 030h]
mov dword ptr [eax + 018h], edx
mov edx, dword ptr [esp + 040h]
mov dword ptr [eax + 034h], edx
mov edx, dword ptr [esp + 044h]
mov dword ptr [eax + 030h], ecx
mov ecx, dword ptr [esp + 034h]
mov dword ptr [eax + 050h], edx
mov edx, dword ptr [esp + 048h]
mov dword ptr [eax + 04Ch], ecx
mov ecx, dword ptr [esp + 038h]
mov dword ptr [eax + 06Ch], edx
mov dword ptr [eax + 068h], ecx
lea ecx, [esi*4]
lea eax, [esi + esi*2]
lea eax, [eax*4 + TempBufferRenderIndexList]
lea edi, [ecx + 3]
inc esi
lea edx, [ecx + 1]
mov word ptr [eax + 6], di
pop edi
mov word ptr [eax + 2], dx
lea edx, [ecx + 2]
mov dword ptr ds:[unk_c6a158], esi
cmp esi, 0180h
pop esi
mov word ptr [eax], cx
mov word ptr [eax + 4], dx
mov word ptr [eax + 8], cx
mov word ptr [eax + 0Ah], dx
pop ebx
jl short loc_70e774
add esp, 040h
jmp near ptr _ZN7CSprite17FlushSpriteBufferEv
loc_70e774:
add esp, 040h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
