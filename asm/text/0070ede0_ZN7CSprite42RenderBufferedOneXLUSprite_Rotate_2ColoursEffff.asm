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
extern __ftol2:near
extern _ZN5CDraw13ms_fNearClipZE:byte
extern fOne:byte
extern fZero:byte
extern radiosityVertexBuffer:byte
extern unk_858b8c:byte
extern unk_c17044:byte
extern unk_c17048:byte
extern unk_c6a158:byte
public _ZN7CSprite42RenderBufferedOneXLUSprite_Rotate_2ColoursEfffffhhhhhhffffh
public loc_70eed7
public loc_70ef1f
public loc_70ef69
public loc_70efb3
public loc_70f0ae
public loc_70f1ce
public loc_70f286
public loc_70f33e
public loc_70f40e
public loc_70f419
public loc_70f424
public loc_70f42f
public loc_70f43a
.text segment byte public use32 'CODE'
_ZN7CSprite42RenderBufferedOneXLUSprite_Rotate_2ColoursEfffffhhhhhhffffh:
sub esp, 03Ch
fld dword ptr [esp + 078h]
mov dword ptr ds:[_ZN7CSprite31m_bFlushSpriteBufferSwitchZTestE], 0
fld st(0)
fsin
fxch st(1)
fcos
fld st(0)
fchs
fsub st(0), st(2)
fst dword ptr [esp + 8]
fmul dword ptr [esp + 04Ch]
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 01Ch]
fld st(1)
fsub st(0), st(1)
fst dword ptr [esp + 078h]
fmul dword ptr [esp + 04Ch]
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 020h]
fld st(0)
fadd st(0), st(2)
db 0D9h,054h,024h,00h ; fst dword ptr [esp]
fmul dword ptr [esp + 04Ch]
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 024h]
fsub st(0), st(1)
fstp dword ptr [esp + 4]
fstp st(0)
fld dword ptr [esp + 4]
fmul dword ptr [esp + 04Ch]
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 078h]
fmul dword ptr [esp + 050h]
fadd dword ptr [esp + 044h]
fstp dword ptr [esp + 02Ch]
db 0D9h,044h,024h,00h ; fld dword ptr [esp]
fmul dword ptr [esp + 050h]
fadd dword ptr [esp + 044h]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 4]
fmul dword ptr [esp + 050h]
fadd dword ptr [esp + 044h]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 8]
fmul dword ptr [esp + 050h]
fadd dword ptr [esp + 044h]
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70eed7
fld dword ptr [esp + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70eed7
fld dword ptr [esp + 024h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70eed7
fld dword ptr [esp + 028h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jnp near ptr loc_70f43a
loc_70eed7:
fld dword ptr [esp + 02Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70ef1f
fld dword ptr [esp + 030h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70ef1f
fld dword ptr [esp + 034h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70ef1f
fld dword ptr [esp + 038h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jnp near ptr loc_70f43a
loc_70ef1f:
fild dword ptr ds:[unk_c17044]
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 01Ch]
fcomp dword ptr [esp + 04Ch]
fnstsw ax
test ah, 041h
jne short loc_70ef69
fld dword ptr [esp + 020h]
fcomp dword ptr [esp + 04Ch]
fnstsw ax
test ah, 041h
jne short loc_70ef69
fld dword ptr [esp + 024h]
fcomp dword ptr [esp + 04Ch]
fnstsw ax
test ah, 041h
jne short loc_70ef69
fld dword ptr [esp + 028h]
fcomp dword ptr [esp + 04Ch]
fnstsw ax
test ah, 041h
je near ptr loc_70f43a
loc_70ef69:
fild dword ptr ds:[unk_c17048]
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 02Ch]
fcomp dword ptr [esp + 04Ch]
fnstsw ax
test ah, 041h
jne short loc_70efb3
fld dword ptr [esp + 030h]
fcomp dword ptr [esp + 04Ch]
fnstsw ax
test ah, 041h
jne short loc_70efb3
fld dword ptr [esp + 034h]
fcomp dword ptr [esp + 04Ch]
fnstsw ax
test ah, 041h
jne short loc_70efb3
fld dword ptr [esp + 038h]
fcomp dword ptr [esp + 04Ch]
fnstsw ax
test ah, 041h
je near ptr loc_70f43a
loc_70efb3:
fld dword ptr ds:[_ZN7CSprite15m_f2DFarScreenZE]
mov eax, dword ptr [esp + 01Ch]
fsub dword ptr ds:[_ZN7CSprite16m_f2DNearScreenZE]
mov ecx, dword ptr [esp + 020h]
fld dword ptr [esp + 048h]
mov edx, dword ptr [esp + 024h]
fsub dword ptr ds:[_ZN5CDraw13ms_fNearClipZE]
push ebx
push ebp
fmulp st(1), st(0)
push esi
push edi
fmul dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
mov edi, dword ptr ds:[unk_c6a158]
fld dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
mov esi, edi
fsub dword ptr ds:[_ZN5CDraw13ms_fNearClipZE]
imul esi, esi, 070h
add esi, offset radiosityVertexBuffer
fmul dword ptr [esp + 058h]
mov dword ptr [esi], eax
mov eax, dword ptr [esp + 038h]
fdivp st(1), st(0)
mov dword ptr [esi + 01Ch], ecx
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [esi + 054h], eax
mov eax, dword ptr [esp + 044h]
mov dword ptr [esi + 038h], edx
mov edx, dword ptr [esp + 040h]
mov dword ptr [esi + 4], ecx
mov ecx, dword ptr [esp + 048h]
mov dword ptr [esi + 03Ch], eax
mov dword ptr [esi + 020h], edx
mov dword ptr [esi + 058h], ecx
mov edx, dword ptr [esp + 084h]
mov dword ptr [esi + 0Ch], edx
mov eax, edx
mov dword ptr [esi + 028h], eax
mov ecx, edx
mov dword ptr [esi + 044h], ecx
mov dword ptr [esi + 060h], edx
fadd dword ptr ds:[_ZN7CSprite16m_f2DNearScreenZE]
fst dword ptr [esi + 8]
fst dword ptr [esi + 024h]
fst dword ptr [esi + 040h]
fstp dword ptr [esi + 05Ch]
fld dword ptr [esp + 088h]
fmul dword ptr [esp + 080h]
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 07Ch]
faddp st(1), st(0)
fadd dword ptr ds:[fOne]
fmul dword ptr ds:[unk_858b8c]
fst dword ptr [esp + 05Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_70f40e
fld dword ptr [esp + 05Ch]
fld dword ptr ds:[fOne]
fcomp dword ptr [esp + 05Ch]
fnstsw ax
test ah, 5
jp short loc_70f0ae
fstp st(0)
fld dword ptr ds:[fOne]
loc_70f0ae:
movzx eax, byte ptr [esp + 064h]
fld dword ptr ds:[fOne]
movzx ecx, byte ptr [esp + 070h]
fsub st(0), st(1)
mov dword ptr [esp + 05Ch], eax
fild dword ptr [esp + 05Ch]
mov dword ptr [esp + 05Ch], ecx
fstp dword ptr [esp + 054h]
fild dword ptr [esp + 05Ch]
fst dword ptr [esp + 060h]
fmul st(0), st(1)
fld dword ptr [esp + 054h]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
movzx edx, byte ptr [esp + 068h]
mov dword ptr [esp + 05Ch], edx
mov bl, al
movzx eax, byte ptr [esp + 074h]
fild dword ptr [esp + 05Ch]
mov dword ptr [esp + 05Ch], eax
fstp dword ptr [esp + 020h]
fild dword ptr [esp + 05Ch]
fst dword ptr [esp + 01Ch]
fmul st(0), st(1)
fld dword ptr [esp + 020h]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
movzx ecx, byte ptr [esp + 06Ch]
movzx edx, byte ptr [esp + 078h]
mov dword ptr [esp + 05Ch], ecx
mov byte ptr [esp + 051h], al
fild dword ptr [esp + 05Ch]
mov dword ptr [esp + 05Ch], edx
fstp dword ptr [esp + 028h]
fild dword ptr [esp + 05Ch]
fst dword ptr [esp + 024h]
fmul st(0), st(1)
fld dword ptr [esp + 028h]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
fstp st(0)
movzx ebp, byte ptr [esp + 08Ch]
fstp st(0)
fld dword ptr [esp + 010h]
movzx edx, byte ptr [esp + 051h]
fmul dword ptr [esp + 080h]
fld dword ptr [esp + 088h]
fmul dword ptr [esp + 07Ch]
movzx ecx, bl
faddp st(1), st(0)
shl ebp, 8
or ecx, ebp
fadd dword ptr ds:[fOne]
shl ecx, 8
or ecx, edx
movzx eax, al
fmul dword ptr ds:[unk_858b8c]
shl ecx, 8
or ecx, eax
fst dword ptr [esp + 05Ch]
mov dword ptr [esi + 010h], ecx
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_70f419
fld dword ptr [esp + 05Ch]
fld dword ptr ds:[fOne]
fcomp dword ptr [esp + 05Ch]
fnstsw ax
test ah, 5
jp short loc_70f1ce
fstp st(0)
fld dword ptr ds:[fOne]
loc_70f1ce:
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fld dword ptr [esp + 060h]
fmul st(0), st(1)
fld dword ptr [esp + 054h]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
fld dword ptr [esp + 01Ch]
fmul st(0), st(1)
mov bl, al
fld dword ptr [esp + 020h]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
fld dword ptr [esp + 024h]
fmul st(0), st(1)
mov byte ptr [esp + 051h], al
fld dword ptr [esp + 028h]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
fstp st(0)
movzx edx, byte ptr [esp + 051h]
fstp st(0)
fld dword ptr [esp + 014h]
movzx ecx, bl
fmul dword ptr [esp + 080h]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 07Ch]
or ecx, ebp
shl ecx, 8
or ecx, edx
faddp st(1), st(0)
movzx eax, al
shl ecx, 8
fadd dword ptr ds:[fOne]
or ecx, eax
mov dword ptr [esi + 02Ch], ecx
fmul dword ptr ds:[unk_858b8c]
fst dword ptr [esp + 05Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_70f424
fld dword ptr [esp + 05Ch]
fld dword ptr ds:[fOne]
fcomp dword ptr [esp + 05Ch]
fnstsw ax
test ah, 5
jp short loc_70f286
fstp st(0)
fld dword ptr ds:[fOne]
loc_70f286:
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fld dword ptr [esp + 060h]
fmul st(0), st(1)
fld dword ptr [esp + 054h]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
fld dword ptr [esp + 01Ch]
fmul st(0), st(1)
mov bl, al
fld dword ptr [esp + 020h]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
fld dword ptr [esp + 024h]
fmul st(0), st(1)
mov byte ptr [esp + 051h], al
fld dword ptr [esp + 028h]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
fstp st(0)
movzx edx, byte ptr [esp + 051h]
fstp st(0)
fld dword ptr [esp + 014h]
movzx ecx, bl
fmul dword ptr [esp + 07Ch]
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 080h]
or ecx, ebp
shl ecx, 8
or ecx, edx
faddp st(1), st(0)
movzx eax, al
shl ecx, 8
fadd dword ptr ds:[fOne]
or ecx, eax
mov dword ptr [esi + 048h], ecx
fmul dword ptr ds:[unk_858b8c]
fst dword ptr [esp + 05Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_70f42f
fld dword ptr [esp + 05Ch]
fld dword ptr ds:[fOne]
fcomp dword ptr [esp + 05Ch]
fnstsw ax
test ah, 5
jp short loc_70f33e
fstp st(0)
fld dword ptr ds:[fOne]
loc_70f33e:
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fld dword ptr [esp + 060h]
fmul st(0), st(1)
fld dword ptr [esp + 054h]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
fld dword ptr [esp + 01Ch]
fmul st(0), st(1)
mov bl, al
fld dword ptr [esp + 020h]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
fld dword ptr [esp + 024h]
fmul st(0), st(1)
mov byte ptr [esp + 051h], al
fld dword ptr [esp + 028h]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
fstp st(0)
movzx edx, byte ptr [esp + 051h]
fstp st(0)
movzx ecx, bl
or ecx, ebp
shl ecx, 8
or ecx, edx
movzx eax, al
shl ecx, 8
or ecx, eax
mov dword ptr [esi + 064h], ecx
xor ecx, ecx
mov eax, 03F800000h
mov dword ptr [esi + 034h], eax
mov dword ptr [esi + 04Ch], eax
mov dword ptr [esi + 050h], eax
mov dword ptr [esi + 068h], eax
mov dword ptr [esi + 014h], ecx
mov dword ptr [esi + 018h], ecx
mov dword ptr [esi + 030h], ecx
mov dword ptr [esi + 06Ch], ecx
lea ecx, [edi*4]
lea eax, [edi + edi*2]
lea eax, [eax*4 + TempBufferRenderIndexList]
inc edi
lea esi, [ecx + 3]
mov dword ptr ds:[unk_c6a158], edi
cmp edi, 0180h
pop edi
lea edx, [ecx + 1]
mov word ptr [eax + 6], si
pop esi
mov word ptr [eax + 2], dx
lea edx, [ecx + 2]
pop ebp
mov word ptr [eax], cx
mov word ptr [eax + 4], dx
mov word ptr [eax + 8], cx
mov word ptr [eax + 0Ah], dx
pop ebx
jl short loc_70f43a
add esp, 03Ch
jmp near ptr _ZN7CSprite17FlushSpriteBufferEv
loc_70f40e:
fld dword ptr ds:[fZero]
jmp near ptr loc_70f0ae
loc_70f419:
fld dword ptr ds:[fZero]
jmp near ptr loc_70f1ce
loc_70f424:
fld dword ptr ds:[fZero]
jmp near ptr loc_70f286
loc_70f42f:
fld dword ptr ds:[fZero]
jmp near ptr loc_70f33e
loc_70f43a:
add esp, 03Ch
ret
db 090h,090h
.text ends
end
