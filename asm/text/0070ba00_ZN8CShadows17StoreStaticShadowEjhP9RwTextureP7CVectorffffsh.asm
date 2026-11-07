.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN8CShadows28GeneratePolysForStaticShadowEs:near
extern __ftol2:near
extern fOne:byte
extern fZero:byte
extern g_blendDistInv_:byte
extern _ZN8CShadows14aStaticShadowsE:byte
extern sub_707670:near
extern unk_858b90:byte
extern unk_858ca0:byte
extern unk_858f34:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_c4a034:byte
extern unk_c4a038:byte
extern unk_c4a03c:byte
extern unk_c4a040:byte
extern unk_c4a044:byte
extern unk_c4a048:byte
extern unk_c4a04c:byte
extern unk_c4a050:byte
extern unk_c4a054:byte
extern unk_c4a058:byte
extern unk_c4a05c:byte
extern unk_c4a060:byte
extern unk_c4a064:byte
extern unk_c4a066:byte
extern unk_c4a067:byte
extern unk_c4a068:byte
extern unk_c4a069:byte
extern unk_c4a06a:byte
extern unk_c4a06c:byte
public _ZN8CShadows17StoreStaticShadowEjhP9RwTextureP7CVectorffffshhhfffbf
public loc_70ba18
public loc_70ba23
public loc_70ba6f
public loc_70ba76
public loc_70bb16
public loc_70bb18
public loc_70bb1a
public loc_70bb20
public loc_70bb3c
public loc_70bb43
public loc_70bb50
public loc_70bb67
public loc_70bb71
public loc_70bc49
public loc_70bc89
public loc_70bd0a
public loc_70bd1a
public loc_70bd1c
.text segment byte public use32 'CODE'
_ZN8CShadows17StoreStaticShadowEjhP9RwTextureP7CVectorffffshhhfffbf:
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
push ebx
push ebp
push esi
push edi
je short loc_70ba18
add eax, 030h
mov esi, eax
mov edx, eax
mov ecx, eax
jmp short loc_70ba23
loc_70ba18:
mov eax, offset unk_b6f02c
mov esi, eax
mov edx, eax
mov ecx, eax
loc_70ba23:
mov ebp, dword ptr [esp + 020h]
fld dword ptr [ebp + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [ebp + 4]
fsub dword ptr [edx + 4]
fmulp st(1), st(0)
fld dword ptr [ebp]
fsub dword ptr [esi]
fld dword ptr [ebp]
fsub dword ptr [eax]
fmulp st(1), st(0)
faddp st(1), st(0)
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 04Ch]
fmul dword ptr [esp + 04Ch]
fcomp dword ptr [esp + 020h]
fld dword ptr [esp + 04Ch]
fnstsw ax
fcomp dword ptr ds:[fZero]
test ah, 041h
fnstsw ax
je short loc_70ba76
test ah, 044h
jnp near ptr loc_70bb1a
loc_70ba6f:
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
ret
loc_70ba76:
test ah, 044h
jnp near ptr loc_70bb1a
fld dword ptr [esp + 020h]
fsqrt
fld dword ptr [esp + 04Ch]
fmul dword ptr ds:[unk_858f34]
fld st(1)
fcomp st(1)
fnstsw ax
test ah, 5
jnp short loc_70bb16
fxch st(1)
movsx eax, word ptr [esp + 034h]
fsub st(0), st(1)
fld dword ptr ds:[unk_858b90]
fdiv dword ptr [esp + 04Ch]
mov dword ptr [esp + 04Ch], eax
fmulp st(1), st(0)
fsubr dword ptr ds:[fOne]
fxch st(1)
fstp st(0)
fild dword ptr [esp + 04Ch]
fmul st(0), st(1)
call near ptr __ftol2
movzx ecx, byte ptr [esp + 038h]
mov dword ptr [esp + 04Ch], ecx
fild dword ptr [esp + 04Ch]
mov dword ptr [esp + 034h], eax
fmul st(0), st(1)
call near ptr __ftol2
movzx edx, byte ptr [esp + 03Ch]
mov dword ptr [esp + 04Ch], edx
mov byte ptr [esp + 038h], al
fild dword ptr [esp + 04Ch]
fmul st(0), st(1)
call near ptr __ftol2
mov byte ptr [esp + 03Ch], al
movzx eax, byte ptr [esp + 040h]
mov dword ptr [esp + 04Ch], eax
fild dword ptr [esp + 04Ch]
fmul st(0), st(1)
call near ptr __ftol2
mov byte ptr [esp + 040h], al
jmp short loc_70bb18
loc_70bb16:
fstp st(0)
loc_70bb18:
fstp st(0)
loc_70bb1a:
mov ebx, dword ptr [esp + 014h]
xor edi, edi
loc_70bb20:
movsx eax, di
shl eax, 6
cmp ebx, dword ptr [eax + _ZN8CShadows14aStaticShadowsE]
jne short loc_70bb3c
mov ecx, dword ptr [eax + unk_c4a034]
test ecx, ecx
jne near ptr loc_70bc49
loc_70bb3c:
inc edi
cmp di, 030h
jl short loc_70bb20
loc_70bb43:
xor edi, edi
jmp short loc_70bb50
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
mov edi, edi
loc_70bb50:
movsx ecx, di
shl ecx, 6
mov eax, dword ptr [ecx + unk_c4a034]
test eax, eax
je short loc_70bb67
inc edi
cmp di, 030h
jl short loc_70bb50
loc_70bb67:
cmp di, 030h
je near ptr loc_70ba6f
loc_70bb71:
mov dl, byte ptr [esp + 018h]
mov eax, dword ptr [esp + 01Ch]
mov cx, word ptr [esp + 034h]
movsx esi, di
shl esi, 6
mov byte ptr [esi + unk_c4a066], dl
mov dl, byte ptr [esp + 038h]
mov dword ptr [esi + unk_c4a060], eax
mov al, byte ptr [esp + 03Ch]
mov word ptr [esi + unk_c4a064], cx
mov cl, byte ptr [esp + 040h]
mov byte ptr [esi + unk_c4a067], dl
mov edx, dword ptr [esp + 044h]
mov byte ptr [esi + unk_c4a068], al
mov eax, dword ptr [esp + 048h]
mov byte ptr [esi + unk_c4a069], cl
mov dword ptr [esi + unk_c4a058], edx
mov dword ptr [esi + unk_c4a05c], eax
mov dword ptr [esi + _ZN8CShadows14aStaticShadowsE], ebx
mov edx, dword ptr [ebp]
lea ecx, [esi + unk_c4a03c]
mov dword ptr [ecx], edx
mov eax, dword ptr [ebp + 4]
mov dword ptr [ecx + 4], eax
mov edx, dword ptr [ebp + 8]
mov eax, dword ptr [esp + 024h]
mov dword ptr [ecx + 8], edx
mov ecx, dword ptr [esp + 028h]
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [esi + unk_c4a048], eax
mov eax, dword ptr [esp + 030h]
mov dword ptr [esi + unk_c4a04c], ecx
mov cl, byte ptr [esp + 050h]
mov dword ptr [esi + unk_c4a050], edx
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
push edi
mov dword ptr [esi + unk_c4a054], eax
mov byte ptr [esi + unk_c4a06a], 1
mov byte ptr [esi + unk_c4a06c], cl
mov dword ptr [esi + unk_c4a038], edx
call near ptr _ZN8CShadows28GeneratePolysForStaticShadowEs
mov eax, dword ptr [esi + unk_c4a034]
add esp, 4
test eax, eax
jne near ptr loc_70ba6f
pop edi
pop esi
pop ebp
xor al, al
pop ebx
ret
loc_70bc49:
cmp di, 030h
jge near ptr loc_70bb43
fld dword ptr [ebp]
movsx ecx, di
shl ecx, 6
fsub dword ptr [ecx + unk_c4a03c]
fabs
fcom dword ptr [esp + 054h]
fnstsw ax
test ah, 5
jp short loc_70bc89
fld dword ptr [ebp + 4]
fsub dword ptr [ecx + unk_c4a040]
fabs
fcomp dword ptr [esp + 054h]
fnstsw ax
test ah, 5
jnp near ptr loc_70bd1a
loc_70bc89:
fcomp dword ptr ds:[g_blendDistInv_]
fnstsw ax
test ah, 5
jp short loc_70bd0a
fld dword ptr [ebp + 4]
fsub dword ptr [ecx + unk_c4a040]
fabs
fcomp dword ptr ds:[g_blendDistInv_]
fnstsw ax
test ah, 5
jp short loc_70bd0a
fld dword ptr [ebp + 8]
fsub dword ptr [ecx + unk_c4a044]
fabs
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 5
jp short loc_70bd0a
fld dword ptr [esp + 024h]
fcomp dword ptr [ecx + unk_c4a048]
fnstsw ax
test ah, 044h
jp short loc_70bd0a
fld dword ptr [esp + 028h]
fcomp dword ptr [ecx + unk_c4a04c]
fnstsw ax
test ah, 044h
jp short loc_70bd0a
fld dword ptr [esp + 02Ch]
fcomp dword ptr [ecx + unk_c4a050]
fnstsw ax
test ah, 044h
jp short loc_70bd0a
fld dword ptr [esp + 030h]
fcomp dword ptr [ecx + unk_c4a054]
fnstsw ax
test ah, 044h
jnp short loc_70bd1c
loc_70bd0a:
lea ecx, [ecx + _ZN8CShadows14aStaticShadowsE]
call near ptr sub_707670
jmp near ptr loc_70bb71
loc_70bd1a:
fstp st(0)
loc_70bd1c:
mov eax, dword ptr [esp + 01Ch]
mov dl, byte ptr [esp + 018h]
mov dword ptr [ecx + unk_c4a060], eax
mov al, byte ptr [esp + 038h]
mov byte ptr [ecx + unk_c4a066], dl
mov dx, word ptr [esp + 034h]
mov byte ptr [ecx + unk_c4a067], al
mov al, byte ptr [esp + 040h]
mov word ptr [ecx + unk_c4a064], dx
mov dl, byte ptr [esp + 03Ch]
mov byte ptr [ecx + unk_c4a069], al
mov eax, dword ptr [esp + 048h]
pop edi
mov byte ptr [ecx + unk_c4a068], dl
mov edx, dword ptr [esp + 040h]
mov dword ptr [ecx + unk_c4a05c], eax
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
pop esi
mov dword ptr [ecx + unk_c4a058], edx
mov dl, byte ptr [esp + 048h]
pop ebp
mov dword ptr [ecx + unk_c4a038], eax
mov byte ptr [ecx + unk_c4a06a], 1
mov byte ptr [ecx + unk_c4a06c], dl
mov al, 1
pop ebx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
