.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN10CTimeCycle13m_VectorToSunE:byte
extern _ZN10CTimeCycle20m_CurrentStoredValueE:byte
extern _ZN8CShadows17StoreStaticShadowEjhP9RwTextureP7CVectorffffshhhfffbf:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern __ftol2:near
extern _ZN10CTimeCycle14m_fShadowSideYE:byte
extern gpPostShadowTex:byte
extern sub_70f9b0:near
extern unk_858b8c:byte
extern unk_b79f10:byte
extern unk_b7c4ec:byte
extern unk_b7ca54:byte
public _ZN8CShadows18StoreShadowForPoleEP7CEntityfffffj
public loc_70c792
public loc_70c7a5
public loc_70c7d5
public loc_70c800
public loc_70c81c
public loc_70c84d
public loc_70c867
public loc_70c948
public loc_70c949
.text segment byte public use32 'CODE'
_ZN8CShadows18StoreShadowForPoleEP7CEntityfffffj:
sub esp, 014h
call near ptr sub_70f9b0
test al, al
jne near ptr loc_70c949
cmp word ptr ds:[unk_b7c4ec], 0
je near ptr loc_70c949
push esi
mov esi, dword ptr [esp + 01Ch]
mov ecx, dword ptr [esi + 014h]
test ecx, ecx
je short loc_70c792
fld dword ptr [ecx + 028h]
fcomp dword ptr ds:[unk_858b8c]
fnstsw ax
test ah, 5
jnp near ptr loc_70c948
test ecx, ecx
jne short loc_70c7a5
loc_70c792:
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_70c7a5:
movsx ecx, word ptr ds:[unk_b7c4ec]
push ebx
push edi
mov edi, dword ptr [esi + 014h]
mov dword ptr [esp + 010h], ecx
fld dword ptr [edi + 028h]
fsub dword ptr ds:[unk_858b8c]
fimul dword ptr [esp + 010h]
db 0DCh,0C0h ; fadd st(0), st(0)
call near ptr __ftol2
test edi, edi
mov ebx, eax
lea eax, [edi + 030h]
jne short loc_70c7d5
lea eax, [esi + 4]
loc_70c7d5:
test edi, edi
mov edx, dword ptr [eax]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 014h], edx
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 018h], ecx
mov dword ptr [esp + 01Ch], edx
jne short loc_70c800
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_70c800:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov edi, eax
jne short loc_70c81c
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_70c81c:
fld dword ptr [esp + 02Ch]
mov eax, dword ptr [esi + 014h]
test eax, eax
fmul dword ptr [edi + 010h]
fld dword ptr [esp + 028h]
fmul dword ptr [eax]
faddp st(1), st(0)
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
jne short loc_70c84d
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_70c84d:
mov edi, dword ptr [esi + 014h]
test edi, edi
jne short loc_70c867
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_70c867:
mov ecx, dword ptr [esi + 014h]
fld dword ptr [esp + 028h]
fmul dword ptr [ecx + 4]
mov ecx, dword ptr ds:[_ZN10CTimeCycle20m_CurrentStoredValueE]
fld dword ptr [esp + 02Ch]
lea eax, [ecx + ecx*2]
fmul dword ptr [edi + 014h]
shl eax, 2
push 0
push 0
faddp st(1), st(0)
push 042200000h
push 03F800000h
lea edx, [ebx + ebx*1]
fadd dword ptr [esp + 028h]
push 041100000h
fld dword ptr [esp + 030h]
push 0
fadd dword ptr [esp + 048h]
push 0
push 0
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 054h]
fmul dword ptr ds:[unk_858b8c]
fld st(0)
fmul dword ptr [eax + _ZN10CTimeCycle13m_VectorToSunE]
fchs
fstp dword ptr [esp + 030h]
fmul dword ptr [eax + unk_b7ca54]
mov eax, 055555556h
imul edx
fchs
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 034h]
mov eax, edx
fld dword ptr [esp + 02Ch]
shr eax, 01Fh
fadd st(0), st(1)
add edx, eax
push edx
mov edx, dword ptr [esp + 034h]
fstp dword ptr [esp + 03Ch]
sub esp, 8
lea eax, [esp + 040h]
fstp st(0)
fld dword ptr [esp + 064h]
fmul dword ptr [ecx*4 + _ZN10CTimeCycle14m_fShadowSideYE]
fstp dword ptr [esp + 4]
fld dword ptr [esp + 064h]
fmul dword ptr [ecx*4 + unk_b79f10]
mov ecx, dword ptr [esp + 038h]
fstp dword ptr [esp]
push ecx
mov ecx, dword ptr ds:[gpPostShadowTex]
push edx
mov edx, dword ptr [esp + 070h]
push eax
push ecx
lea eax, [esi + edx*1 + 033h]
push 1
push eax
call near ptr _ZN8CShadows17StoreStaticShadowEjhP9RwTextureP7CVectorffffshhhfffbf
add esp, 044h
pop edi
pop ebx
loc_70c948:
pop esi
loc_70c949:
add esp, 014h
ret
db 090h,090h,090h
.text ends
end
