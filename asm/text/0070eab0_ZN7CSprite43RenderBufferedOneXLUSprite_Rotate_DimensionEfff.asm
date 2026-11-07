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
public _ZN7CSprite43RenderBufferedOneXLUSprite_Rotate_DimensionEfffffhhhsffh
public loc_70eb9c
public loc_70ebe4
public loc_70ec2e
public loc_70ec78
public loc_70edd6
.text segment byte public use32 'CODE'
_ZN7CSprite43RenderBufferedOneXLUSprite_Rotate_DimensionEfffffhhhsffh:
sub esp, 020h
fld dword ptr [esp + 04Ch]
push ebp
fld st(0)
xor ebp, ebp
fsin
mov dword ptr ds:[_ZN7CSprite31m_bFlushSpriteBufferSwitchZTestE], ebp
fxch st(1)
fcos
fld dword ptr [esp + 034h]
fmul st(0), st(1)
fld dword ptr [esp + 028h]
fsub st(0), st(1)
fld st(3)
fmul dword ptr [esp + 038h]
fst dword ptr [esp + 050h]
fsubr st(0), st(1)
fstp dword ptr [esp + 4]
fld dword ptr [esp + 050h]
fadd st(0), st(1)
fstp dword ptr [esp + 8]
fstp st(0)
fld dword ptr [esp + 050h]
fadd st(0), st(1)
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 0Ch]
fadd dword ptr [esp + 028h]
fsub dword ptr [esp + 050h]
fstp dword ptr [esp + 010h]
fmul dword ptr [esp + 038h]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 028h]
fstp dword ptr [esp + 038h]
fmul dword ptr [esp + 034h]
fld dword ptr [esp + 038h]
fadd st(0), st(1)
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 028h]
fadd st(0), st(1)
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 02Ch]
fsub st(0), st(1)
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 038h]
fsub st(0), st(1)
fstp dword ptr [esp + 020h]
fstp st(0)
fld dword ptr [esp + 4]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70eb9c
fld dword ptr [esp + 8]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70eb9c
fld dword ptr [esp + 0Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70eb9c
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jnp near ptr loc_70edd6
loc_70eb9c:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70ebe4
fld dword ptr [esp + 018h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70ebe4
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70ebe4
fld dword ptr [esp + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jnp near ptr loc_70edd6
loc_70ebe4:
fild dword ptr ds:[unk_c17044]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 4]
fcomp dword ptr [esp + 028h]
fnstsw ax
test ah, 041h
jne short loc_70ec2e
fld dword ptr [esp + 8]
fcomp dword ptr [esp + 028h]
fnstsw ax
test ah, 041h
jne short loc_70ec2e
fld dword ptr [esp + 0Ch]
fcomp dword ptr [esp + 028h]
fnstsw ax
test ah, 041h
jne short loc_70ec2e
fld dword ptr [esp + 010h]
fcomp dword ptr [esp + 028h]
fnstsw ax
test ah, 041h
je near ptr loc_70edd6
loc_70ec2e:
fild dword ptr ds:[unk_c17048]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 014h]
fcomp dword ptr [esp + 028h]
fnstsw ax
test ah, 041h
jne short loc_70ec78
fld dword ptr [esp + 018h]
fcomp dword ptr [esp + 028h]
fnstsw ax
test ah, 041h
jne short loc_70ec78
fld dword ptr [esp + 01Ch]
fcomp dword ptr [esp + 028h]
fnstsw ax
test ah, 041h
jne short loc_70ec78
fld dword ptr [esp + 020h]
fcomp dword ptr [esp + 028h]
fnstsw ax
test ah, 041h
je near ptr loc_70edd6
loc_70ec78:
fld dword ptr ds:[_ZN7CSprite15m_f2DFarScreenZE]
mov ecx, dword ptr [esp + 4]
fsub dword ptr ds:[_ZN7CSprite16m_f2DNearScreenZE]
mov edx, dword ptr [esp + 8]
fld dword ptr [esp + 030h]
push ebx
fsub dword ptr ds:[_ZN5CDraw13ms_fNearClipZE]
push esi
mov esi, dword ptr ds:[unk_c6a158]
movzx ebx, byte ptr [esp + 04Ch]
mov eax, esi
imul eax, eax, 070h
add eax, offset radiosityVertexBuffer
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 014h]
mov dword ptr [eax + 01Ch], edx
mov edx, dword ptr [esp + 018h]
mov dword ptr [eax + 038h], ecx
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [eax + 054h], edx
mov edx, dword ptr [esp + 020h]
mov dword ptr [eax + 4], ecx
mov ecx, dword ptr [esp + 024h]
mov dword ptr [eax + 020h], edx
mov edx, dword ptr [esp + 028h]
mov dword ptr [eax + 03Ch], ecx
movzx ecx, byte ptr [esp + 044h]
mov dword ptr [eax + 058h], edx
movzx edx, byte ptr [esp + 048h]
fmulp st(1), st(0)
push edi
movsx edi, word ptr [esp + 054h]
imul ecx, edi
imul edx, edi
fmul dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
fld dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
fsub dword ptr ds:[_ZN5CDraw13ms_fNearClipZE]
movsx edi, word ptr [esp + 054h]
imul ebx, edi
sar ebx, 8
fmul dword ptr [esp + 03Ch]
mov byte ptr [esp + 036h], bl
mov edi, dword ptr [esp + 058h]
fdivp st(1), st(0)
xor ebx, ebx
mov bh, byte ptr [esp + 060h]
sar ecx, 8
sar edx, 8
mov dword ptr [eax + 0Ch], edi
mov bl, cl
movzx ecx, dl
movzx edx, byte ptr [esp + 036h]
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
jl short loc_70edd6
pop ebp
add esp, 020h
jmp near ptr _ZN7CSprite17FlushSpriteBufferEv
loc_70edd6:
pop ebp
add esp, 020h
ret
db 090h,090h,090h,090h,090h
.text ends
end
