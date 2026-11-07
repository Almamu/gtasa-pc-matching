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
extern fZero:byte
extern radiosityVertexBuffer:byte
extern unk_c17044:byte
extern unk_c17048:byte
extern unk_c6a158:byte
public _ZN7CSprite40RenderBufferedOneXLUSprite_Rotate_AspectEfffffhhhsffh
public loc_70e86a
public loc_70e8b2
public loc_70e8fc
public loc_70e946
public loc_70eaa4
.text segment byte public use32 'CODE'
_ZN7CSprite40RenderBufferedOneXLUSprite_Rotate_AspectEfffffhhhsffh:
sub esp, 028h
fld dword ptr [esp + 054h]
push ebp
fld st(0)
xor ebp, ebp
fsin
mov dword ptr ds:[_ZN7CSprite31m_bFlushSpriteBufferSwitchZTestE], ebp
fxch st(1)
fcos
fld st(0)
fchs
fsub st(0), st(2)
fst dword ptr [esp + 8]
fmul dword ptr [esp + 03Ch]
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 0Ch]
fld st(1)
fsub st(0), st(1)
fst dword ptr [esp + 058h]
fmul dword ptr [esp + 03Ch]
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 010h]
fld st(0)
fadd st(0), st(2)
fst dword ptr [esp + 4]
fmul dword ptr [esp + 03Ch]
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 014h]
fsubrp st(1), st(0)
fld dword ptr [esp + 03Ch]
fmul st(0), st(1)
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 058h]
fmul dword ptr [esp + 040h]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 4]
fmul dword ptr [esp + 040h]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 020h]
fmul dword ptr [esp + 040h]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 8]
fmul dword ptr [esp + 040h]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 0Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70e86a
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70e86a
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70e86a
fld dword ptr [esp + 018h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jnp near ptr loc_70eaa4
loc_70e86a:
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70e8b2
fld dword ptr [esp + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70e8b2
fld dword ptr [esp + 024h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70e8b2
fld dword ptr [esp + 028h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jnp near ptr loc_70eaa4
loc_70e8b2:
fild dword ptr ds:[unk_c17044]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 0Ch]
fcomp dword ptr [esp + 03Ch]
fnstsw ax
test ah, 041h
jne short loc_70e8fc
fld dword ptr [esp + 010h]
fcomp dword ptr [esp + 03Ch]
fnstsw ax
test ah, 041h
jne short loc_70e8fc
fld dword ptr [esp + 014h]
fcomp dword ptr [esp + 03Ch]
fnstsw ax
test ah, 041h
jne short loc_70e8fc
fld dword ptr [esp + 018h]
fcomp dword ptr [esp + 03Ch]
fnstsw ax
test ah, 041h
je near ptr loc_70eaa4
loc_70e8fc:
fild dword ptr ds:[unk_c17048]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 01Ch]
fcomp dword ptr [esp + 03Ch]
fnstsw ax
test ah, 041h
jne short loc_70e946
fld dword ptr [esp + 020h]
fcomp dword ptr [esp + 03Ch]
fnstsw ax
test ah, 041h
jne short loc_70e946
fld dword ptr [esp + 024h]
fcomp dword ptr [esp + 03Ch]
fnstsw ax
test ah, 041h
jne short loc_70e946
fld dword ptr [esp + 028h]
fcomp dword ptr [esp + 03Ch]
fnstsw ax
test ah, 041h
je near ptr loc_70eaa4
loc_70e946:
fld dword ptr ds:[_ZN7CSprite15m_f2DFarScreenZE]
mov ecx, dword ptr [esp + 0Ch]
fsub dword ptr ds:[_ZN7CSprite16m_f2DNearScreenZE]
mov edx, dword ptr [esp + 010h]
fld dword ptr [esp + 038h]
push ebx
fsub dword ptr ds:[_ZN5CDraw13ms_fNearClipZE]
push esi
mov esi, dword ptr ds:[unk_c6a158]
movzx ebx, byte ptr [esp + 054h]
mov eax, esi
imul eax, eax, 070h
add eax, offset radiosityVertexBuffer
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [eax + 01Ch], edx
mov edx, dword ptr [esp + 020h]
mov dword ptr [eax + 038h], ecx
mov ecx, dword ptr [esp + 024h]
mov dword ptr [eax + 054h], edx
mov edx, dword ptr [esp + 028h]
mov dword ptr [eax + 4], ecx
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [eax + 020h], edx
mov edx, dword ptr [esp + 030h]
mov dword ptr [eax + 03Ch], ecx
movzx ecx, byte ptr [esp + 04Ch]
mov dword ptr [eax + 058h], edx
movzx edx, byte ptr [esp + 050h]
fmulp st(1), st(0)
push edi
movsx edi, word ptr [esp + 05Ch]
imul ecx, edi
imul edx, edi
fmul dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
fld dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
fsub dword ptr ds:[_ZN5CDraw13ms_fNearClipZE]
movsx edi, word ptr [esp + 05Ch]
imul ebx, edi
sar ebx, 8
fmul dword ptr [esp + 044h]
mov byte ptr [esp + 04Ah], bl
mov edi, dword ptr [esp + 060h]
fdivp st(1), st(0)
xor ebx, ebx
mov bh, byte ptr [esp + 068h]
sar ecx, 8
sar edx, 8
mov dword ptr [eax + 0Ch], edi
mov bl, cl
movzx ecx, dl
movzx edx, byte ptr [esp + 04Ah]
shl ebx, 8
or ebx, ecx
shl ebx, 8
mov ecx, ebx
or ecx, edx
mov dword ptr [eax + 010h], ecx
mov dword ptr [eax + 02Ch], ecx
mov dword ptr [eax + 048h], ecx
mov dword ptr [eax + 064h], ecx
mov edx, edi
mov dword ptr [eax + 028h], edx
mov dword ptr [eax + 044h], edx
mov dword ptr [eax + 060h], edx
mov ecx, 03F800000h
fadd dword ptr ds:[_ZN7CSprite16m_f2DNearScreenZE]
fst dword ptr [eax + 8]
fst dword ptr [eax + 024h]
fst dword ptr [eax + 040h]
fstp dword ptr [eax + 05Ch]
mov dword ptr [eax + 014h], ebp
mov dword ptr [eax + 018h], ebp
mov dword ptr [eax + 030h], ebp
mov dword ptr [eax + 034h], ecx
mov dword ptr [eax + 04Ch], ecx
mov dword ptr [eax + 050h], ecx
mov dword ptr [eax + 068h], ecx
lea ecx, [esi*4]
mov dword ptr [eax + 06Ch], ebp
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
jl short loc_70eaa4
pop ebp
add esp, 028h
jmp near ptr _ZN7CSprite17FlushSpriteBufferEv
loc_70eaa4:
pop ebp
add esp, 028h
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
