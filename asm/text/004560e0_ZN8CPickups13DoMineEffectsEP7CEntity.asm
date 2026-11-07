.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffhhhhhfbfbfbb:near
extern _ZN8CShadows17StoreStaticShadowEjhP9RwTextureP7CVectorffffshhhfffbf:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern __ftol2:near
extern gpShadowExplosionTex:byte
extern fOne:byte
extern g_blendDistInv_:byte
extern g_blendDist_:byte
extern unk_858b8c:byte
extern unk_858c54:byte
extern unk_859a44:byte
extern unk_859b6c:byte
extern unk_859b70:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
public _ZN8CPickups13DoMineEffectsEP7CEntity
public loc_4560f7
public loc_4560fa
public loc_45611c
public loc_456121
public loc_45617f
public loc_456227
public loc_456229
public loc_456247
public loc_456275
public loc_456296
public loc_4562b8
public loc_4562d6
public loc_4562fc
public loc_45631e
public loc_45633c
public loc_45635a
public loc_456388
.text segment byte public use32 'CODE'
_ZN8CPickups13DoMineEffectsEP7CEntity:
sub esp, 010h
push esi
mov esi, dword ptr [esp + 018h]
mov eax, dword ptr [esi + 014h]
push edi
xor edi, edi
cmp eax, edi
je short loc_4560f7
add eax, 030h
jmp short loc_4560fa
loc_4560f7:
lea eax, [esi + 4]
loc_4560fa:
mov ecx, dword ptr [eax]
mov dword ptr [esp + 0Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 010h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 014h], eax
mov eax, dword ptr ds:[unk_b6f03c]
cmp eax, edi
je short loc_45611c
add eax, 030h
jmp short loc_456121
loc_45611c:
mov eax, offset unk_b6f02c
loc_456121:
fld dword ptr [eax]
fsub dword ptr [esp + 0Ch]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 010h]
fld dword ptr [eax + 8]
fsub dword ptr [esp + 014h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fsqrt
fstp st(3)
fstp st(0)
fstp st(0)
fcom dword ptr ds:[g_blendDist_]
fnstsw ax
test ah, 5
jp near ptr loc_456227
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, esi
and ecx, 01FFh
test ecx, ecx
mov dword ptr [esp + 01Ch], ecx
fild dword ptr [esp + 01Ch]
push ebx
jge short loc_45617f
fadd dword ptr ds:[unk_858c54]
loc_45617f:
fmul dword ptr ds:[unk_859b70]
fsin
fadd dword ptr ds:[fOne]
fmul dword ptr ds:[unk_858b8c]
fld dword ptr ds:[g_blendDist_]
fsub st(0), st(2)
fmulp st(1), st(0)
fmul dword ptr ds:[g_blendDistInv_]
fstp st(1)
fmul dword ptr ds:[unk_859a44]
call near ptr __ftol2
push edi
push edi
push 042200000h
push 03F800000h
push 040800000h
push edi
push edi
xor ebx, ebx
mov bl, al
mov eax, dword ptr ds:[gpShadowExplosionTex]
lea edx, [esp + 02Ch]
push ebx
push edi
push 0C0000000h
push edi
push edi
push 040000000h
push edx
push eax
push 2
push esi
call near ptr _ZN8CShadows17StoreStaticShadowEjhP9RwTextureP7CVectorffffshhhfffbf
push edi
push edi
push 041700000h
push edi
push 03FC00000h
push edi
push edi
push edi
push edi
push edi
push edi
push 9
push 042700000h
push 03F19999Ah
lea ecx, [esp + 08Ch]
push ecx
push 0FFh
push edi
push edi
push ebx
push edi
push esi
call near ptr _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffhhhhhfbfbfbb
add esp, 098h
pop ebx
jmp short loc_456229
loc_456227:
fstp st(0)
loc_456229:
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
and edx, 03FFh
test edx, edx
mov dword ptr [esp + 01Ch], edx
fild dword ptr [esp + 01Ch]
jge short loc_456247
fadd dword ptr ds:[unk_858c54]
loc_456247:
fmul dword ptr ds:[unk_859b6c]
mov eax, dword ptr [esi + 014h]
cmp eax, edi
fld st(0)
fcos
fstp dword ptr [esp + 8]
fsin
fstp dword ptr [esp + 01Ch]
jne short loc_456275
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_456275:
mov ecx, dword ptr [esi + 014h]
mov edx, dword ptr [esp + 8]
mov dword ptr [ecx], edx
cmp dword ptr [esi + 014h], edi
jne short loc_456296
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_456296:
mov ecx, dword ptr [esi + 014h]
mov edx, dword ptr [esp + 01Ch]
mov dword ptr [ecx + 4], edx
cmp dword ptr [esi + 014h], edi
jne short loc_4562b8
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_4562b8:
mov ecx, dword ptr [esi + 014h]
mov dword ptr [ecx + 8], edi
cmp dword ptr [esi + 014h], edi
jne short loc_4562d6
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_4562d6:
fld dword ptr [esp + 01Ch]
mov eax, dword ptr [esi + 014h]
fchs
fstp dword ptr [eax + 010h]
mov eax, dword ptr [esi + 014h]
cmp eax, edi
jne short loc_4562fc
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_4562fc:
mov eax, dword ptr [esp + 8]
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 014h], eax
cmp dword ptr [esi + 014h], edi
jne short loc_45631e
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_45631e:
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 018h], edi
cmp dword ptr [esi + 014h], edi
jne short loc_45633c
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_45633c:
mov ecx, dword ptr [esi + 014h]
mov dword ptr [ecx + 020h], edi
cmp dword ptr [esi + 014h], edi
jne short loc_45635a
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_45635a:
mov eax, dword ptr [esi + 014h]
mov dword ptr [eax + 024h], edi
cmp dword ptr [esi + 014h], edi
jne short loc_456388
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
mov edx, dword ptr [esi + 014h]
pop edi
mov dword ptr [edx + 028h], 03F800000h
pop esi
add esp, 010h
ret
loc_456388:
mov eax, dword ptr [esi + 014h]
pop edi
mov dword ptr [eax + 028h], 03F800000h
pop esi
add esp, 010h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
