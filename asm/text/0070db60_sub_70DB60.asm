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
extern fOne:byte
extern fZero:byte
extern unk_858b8c:byte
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
public _sub_70DB60
public loc_70dc4d
public loc_70dc95
public loc_70dcdf
public loc_70dd29
public loc_70de23
public loc_70de38
public loc_70df4b
public loc_70df60
public loc_70e00c
public loc_70e021
public loc_70e0cd
public loc_70e0e2
public loc_70e1ad
.text segment byte public use32 'CODE'
_sub_70DB60:
sub esp, 038h
fld dword ptr [esp + 074h]
fsin
fld dword ptr [esp + 074h]
fcos
fld st(0)
fchs
fsub st(0), st(2)
fst dword ptr [esp + 8]
fmul dword ptr [esp + 048h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 018h]
fld st(1)
fsub st(0), st(1)
fst dword ptr [esp + 074h]
fmul dword ptr [esp + 048h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 01Ch]
fld st(0)
fadd st(0), st(2)
db 0D9h,054h,024h,00h ; fst dword ptr [esp]
fmul dword ptr [esp + 048h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 020h]
fsub st(0), st(1)
fstp dword ptr [esp + 4]
fstp st(0)
fld dword ptr [esp + 4]
fmul dword ptr [esp + 048h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 074h]
fmul dword ptr [esp + 04Ch]
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 028h]
db 0D9h,044h,024h,00h ; fld dword ptr [esp]
fmul dword ptr [esp + 04Ch]
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 4]
fmul dword ptr [esp + 04Ch]
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 8]
fmul dword ptr [esp + 04Ch]
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 018h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70dc4d
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70dc4d
fld dword ptr [esp + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70dc4d
fld dword ptr [esp + 024h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jnp near ptr loc_70e1ad
loc_70dc4d:
fld dword ptr [esp + 028h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70dc95
fld dword ptr [esp + 02Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70dc95
fld dword ptr [esp + 030h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_70dc95
fld dword ptr [esp + 034h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jnp near ptr loc_70e1ad
loc_70dc95:
fild dword ptr ds:[unk_c17044]
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 018h]
fcomp dword ptr [esp + 048h]
fnstsw ax
test ah, 041h
jne short loc_70dcdf
fld dword ptr [esp + 01Ch]
fcomp dword ptr [esp + 048h]
fnstsw ax
test ah, 041h
jne short loc_70dcdf
fld dword ptr [esp + 020h]
fcomp dword ptr [esp + 048h]
fnstsw ax
test ah, 041h
jne short loc_70dcdf
fld dword ptr [esp + 024h]
fcomp dword ptr [esp + 048h]
fnstsw ax
test ah, 041h
je near ptr loc_70e1ad
loc_70dcdf:
fild dword ptr ds:[unk_c17048]
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 028h]
fcomp dword ptr [esp + 048h]
fnstsw ax
test ah, 041h
jne short loc_70dd29
fld dword ptr [esp + 02Ch]
fcomp dword ptr [esp + 048h]
fnstsw ax
test ah, 041h
jne short loc_70dd29
fld dword ptr [esp + 030h]
fcomp dword ptr [esp + 048h]
fnstsw ax
test ah, 041h
jne short loc_70dd29
fld dword ptr [esp + 034h]
fcomp dword ptr [esp + 048h]
fnstsw ax
test ah, 041h
je near ptr loc_70e1ad
loc_70dd29:
mov eax, dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 020h]
mov dword ptr ds:[vertices], eax
mov eax, dword ptr [esp + 024h]
mov dword ptr ds:[unk_c4b8fc], ecx
mov ecx, dword ptr [esp + 028h]
mov dword ptr ds:[unk_c4b934], eax
mov eax, dword ptr [esp + 030h]
mov dword ptr ds:[unk_c4b918], edx
mov edx, dword ptr [esp + 02Ch]
mov dword ptr ds:[unk_c4b8e4], ecx
mov ecx, dword ptr [esp + 034h]
mov dword ptr ds:[unk_c4b91c], eax
mov eax, dword ptr ds:[_RwEngineInstance]
mov dword ptr ds:[unk_c4b900], edx
mov dword ptr ds:[unk_c4b938], ecx
fld dword ptr [eax + 01Ch]
fsub dword ptr [eax + 018h]
fld dword ptr [esp + 044h]
mov edx, dword ptr [esp + 070h]
fsub dword ptr ds:[_ZN5CDraw13ms_fNearClipZE]
mov ecx, edx
fmulp st(1), st(0)
fmul dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
fld dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
fsub dword ptr ds:[_ZN5CDraw13ms_fNearClipZE]
fmul dword ptr [esp + 044h]
fdivp st(1), st(0)
fadd dword ptr [eax + 018h]
mov eax, edx
mov dword ptr ds:[unk_c4b908], eax
mov dword ptr ds:[unk_c4b8ec], edx
fst dword ptr ds:[unk_c4b8e8]
mov dword ptr ds:[unk_c4b924], ecx
fst dword ptr ds:[unk_c4b904]
mov dword ptr ds:[unk_c4b940], edx
fst dword ptr ds:[unk_c4b920]
fstp dword ptr ds:[unk_c4b93c]
fld dword ptr [esp + 074h]
fmul dword ptr [esp + 06Ch]
fld dword ptr [esp + 8]
fmul dword ptr [esp + 068h]
faddp st(1), st(0)
fadd dword ptr ds:[fOne]
fmul dword ptr ds:[unk_858b8c]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_70de23
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_70de23
fstp st(0)
fld dword ptr ds:[fOne]
jmp short loc_70de38
loc_70de23:
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_70de38
fstp st(0)
fld dword ptr ds:[fZero]
loc_70de38:
movzx eax, byte ptr [esp + 050h]
fld dword ptr ds:[fOne]
movzx ecx, byte ptr [esp + 05Ch]
fsub st(0), st(1)
mov dword ptr [esp + 048h], eax
push ebx
push esi
fild dword ptr [esp + 050h]
mov dword ptr [esp + 050h], ecx
fstp dword ptr [esp + 054h]
fild dword ptr [esp + 050h]
fst dword ptr [esp + 044h]
fmul st(0), st(1)
fld dword ptr [esp + 054h]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
movzx edx, byte ptr [esp + 05Ch]
mov dword ptr [esp + 050h], edx
mov bl, al
movzx eax, byte ptr [esp + 068h]
fild dword ptr [esp + 050h]
mov dword ptr [esp + 050h], eax
fstp dword ptr [esp + 014h]
fild dword ptr [esp + 050h]
fst dword ptr [esp + 048h]
fmul st(0), st(1)
fld dword ptr [esp + 014h]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
movzx ecx, byte ptr [esp + 060h]
movzx edx, byte ptr [esp + 06Ch]
mov dword ptr [esp + 01Ch], ecx
mov dword ptr [esp + 018h], edx
mov byte ptr [esp + 051h], al
fild dword ptr [esp + 01Ch]
fstp dword ptr [esp + 01Ch]
fild dword ptr [esp + 018h]
fst dword ptr [esp + 018h]
fmul st(0), st(1)
fld dword ptr [esp + 01Ch]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
fstp st(0)
movzx esi, byte ptr [esp + 080h]
fstp st(0)
fld dword ptr [esp + 8]
movzx edx, byte ptr [esp + 051h]
fmul dword ptr [esp + 074h]
fld dword ptr [esp + 07Ch]
fmul dword ptr [esp + 070h]
movzx ecx, bl
faddp st(1), st(0)
shl esi, 8
or ecx, esi
fadd dword ptr ds:[fOne]
shl ecx, 8
or ecx, edx
movzx eax, al
fmul dword ptr ds:[unk_858b8c]
shl ecx, 8
or ecx, eax
fcom dword ptr ds:[fZero]
mov dword ptr ds:[unk_c4b8f0], ecx
fnstsw ax
test ah, 041h
jne short loc_70df4b
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_70df4b
fstp st(0)
fld dword ptr ds:[fOne]
jmp short loc_70df60
loc_70df4b:
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_70df60
fstp st(0)
fld dword ptr ds:[fZero]
loc_70df60:
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fld dword ptr [esp + 044h]
fmul st(0), st(1)
fld dword ptr [esp + 054h]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
fld dword ptr [esp + 048h]
fmul st(0), st(1)
mov bl, al
fld dword ptr [esp + 014h]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
fld dword ptr [esp + 018h]
fmul st(0), st(1)
mov byte ptr [esp + 051h], al
fld dword ptr [esp + 01Ch]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
fstp st(0)
movzx edx, byte ptr [esp + 051h]
fstp st(0)
fld dword ptr [esp + 0Ch]
movzx ecx, bl
fmul dword ptr [esp + 074h]
fld dword ptr [esp + 8]
fmul dword ptr [esp + 070h]
or ecx, esi
shl ecx, 8
or ecx, edx
faddp st(1), st(0)
movzx eax, al
shl ecx, 8
fadd dword ptr ds:[fOne]
or ecx, eax
mov dword ptr ds:[unk_c4b90c], ecx
fmul dword ptr ds:[unk_858b8c]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_70e00c
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_70e00c
fstp st(0)
fld dword ptr ds:[fOne]
jmp short loc_70e021
loc_70e00c:
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_70e021
fstp st(0)
fld dword ptr ds:[fZero]
loc_70e021:
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fld dword ptr [esp + 044h]
fmul st(0), st(1)
fld dword ptr [esp + 054h]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
fld dword ptr [esp + 048h]
fmul st(0), st(1)
mov bl, al
fld dword ptr [esp + 014h]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
fld dword ptr [esp + 018h]
fmul st(0), st(1)
mov byte ptr [esp + 051h], al
fld dword ptr [esp + 01Ch]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
fstp st(0)
movzx edx, byte ptr [esp + 051h]
fstp st(0)
fld dword ptr [esp + 0Ch]
movzx ecx, bl
fmul dword ptr [esp + 070h]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 074h]
or ecx, esi
shl ecx, 8
or ecx, edx
faddp st(1), st(0)
movzx eax, al
shl ecx, 8
fadd dword ptr ds:[fOne]
or ecx, eax
mov dword ptr ds:[unk_c4b928], ecx
fmul dword ptr ds:[unk_858b8c]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_70e0cd
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_70e0cd
fstp st(0)
fld dword ptr ds:[fOne]
jmp short loc_70e0e2
loc_70e0cd:
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_70e0e2
fstp st(0)
fld dword ptr ds:[fZero]
loc_70e0e2:
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fld dword ptr [esp + 044h]
fmul st(0), st(1)
fld dword ptr [esp + 054h]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
fld dword ptr [esp + 048h]
fmul st(0), st(1)
mov bl, al
fld dword ptr [esp + 014h]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
fld dword ptr [esp + 018h]
fmul st(0), st(1)
mov byte ptr [esp + 051h], al
fld dword ptr [esp + 01Ch]
fmul st(0), st(3)
faddp st(1), st(0)
call near ptr __ftol2
fstp st(0)
movzx edx, byte ptr [esp + 051h]
fstp st(0)
movzx ecx, bl
or ecx, esi
shl ecx, 8
or ecx, edx
movzx eax, al
push 4
shl ecx, 8
or ecx, eax
push offset vertices
push 5
mov dword ptr ds:[unk_c4b944], ecx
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
loc_70e1ad:
add esp, 038h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
