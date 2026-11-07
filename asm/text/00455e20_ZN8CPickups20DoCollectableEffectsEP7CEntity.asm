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
extern sniperZoomValue:byte
extern unk_858b8c:byte
extern unk_858c54:byte
extern unk_859030:byte
extern unk_859b50:byte
extern unk_859b64:byte
extern unk_859b68:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
public _ZN8CPickups20DoCollectableEffectsEP7CEntity
public loc_455e37
public loc_455e3a
public loc_455e5c
public loc_455e61
public loc_455ebf
public loc_455f67
public loc_455f69
public loc_455f87
public loc_455fb5
public loc_455fd6
public loc_455ff8
public loc_456016
public loc_45603c
public loc_45605e
public loc_45607c
public loc_45609a
public loc_4560c8
.text segment byte public use32 'CODE'
_ZN8CPickups20DoCollectableEffectsEP7CEntity:
sub esp, 010h
push esi
mov esi, dword ptr [esp + 018h]
mov eax, dword ptr [esi + 014h]
push edi
xor edi, edi
cmp eax, edi
je short loc_455e37
add eax, 030h
jmp short loc_455e3a
loc_455e37:
lea eax, [esi + 4]
loc_455e3a:
mov ecx, dword ptr [eax]
mov dword ptr [esp + 0Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 010h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 014h], eax
mov eax, dword ptr ds:[unk_b6f03c]
cmp eax, edi
je short loc_455e5c
add eax, 030h
jmp short loc_455e61
loc_455e5c:
mov eax, offset unk_b6f02c
loc_455e61:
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
fcom dword ptr ds:[unk_859030]
fnstsw ax
test ah, 5
jp near ptr loc_455f67
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, esi
and ecx, 07FFh
test ecx, ecx
mov dword ptr [esp + 01Ch], ecx
fild dword ptr [esp + 01Ch]
push ebx
jge short loc_455ebf
fadd dword ptr ds:[unk_858c54]
loc_455ebf:
fmul dword ptr ds:[unk_859b68]
fsin
fadd dword ptr ds:[fOne]
fmul dword ptr ds:[unk_858b8c]
fld dword ptr ds:[unk_859030]
fsub st(0), st(2)
fmulp st(1), st(0)
fmul dword ptr ds:[unk_859b50]
fstp st(1)
fmul dword ptr ds:[sniperZoomValue]
call near ptr __ftol2
push edi
push edi
push 042200000h
push 03F800000h
push 040800000h
xor ebx, ebx
mov bl, al
mov eax, dword ptr ds:[gpShadowExplosionTex]
lea edx, [esp + 024h]
push ebx
push ebx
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
push 042200000h
push 03F19999Ah
lea ecx, [esp + 08Ch]
push ecx
push 0FFh
push ebx
push ebx
push ebx
push edi
push esi
call near ptr _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffhhhhhfbfbfbb
add esp, 098h
pop ebx
jmp short loc_455f69
loc_455f67:
fstp st(0)
loc_455f69:
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
and edx, 0FFFh
test edx, edx
mov dword ptr [esp + 01Ch], edx
fild dword ptr [esp + 01Ch]
jge short loc_455f87
fadd dword ptr ds:[unk_858c54]
loc_455f87:
fmul dword ptr ds:[unk_859b64]
mov eax, dword ptr [esi + 014h]
cmp eax, edi
fld st(0)
fcos
fstp dword ptr [esp + 8]
fsin
fstp dword ptr [esp + 01Ch]
jne short loc_455fb5
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_455fb5:
mov ecx, dword ptr [esi + 014h]
mov edx, dword ptr [esp + 8]
mov dword ptr [ecx], edx
cmp dword ptr [esi + 014h], edi
jne short loc_455fd6
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_455fd6:
mov ecx, dword ptr [esi + 014h]
mov edx, dword ptr [esp + 01Ch]
mov dword ptr [ecx + 4], edx
cmp dword ptr [esi + 014h], edi
jne short loc_455ff8
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_455ff8:
mov ecx, dword ptr [esi + 014h]
mov dword ptr [ecx + 8], edi
cmp dword ptr [esi + 014h], edi
jne short loc_456016
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_456016:
fld dword ptr [esp + 01Ch]
mov eax, dword ptr [esi + 014h]
fchs
fstp dword ptr [eax + 010h]
mov eax, dword ptr [esi + 014h]
cmp eax, edi
jne short loc_45603c
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_45603c:
mov eax, dword ptr [esp + 8]
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 014h], eax
cmp dword ptr [esi + 014h], edi
jne short loc_45605e
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_45605e:
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 018h], edi
cmp dword ptr [esi + 014h], edi
jne short loc_45607c
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_45607c:
mov ecx, dword ptr [esi + 014h]
mov dword ptr [ecx + 020h], edi
cmp dword ptr [esi + 014h], edi
jne short loc_45609a
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_45609a:
mov eax, dword ptr [esi + 014h]
mov dword ptr [eax + 024h], edi
cmp dword ptr [esi + 014h], edi
jne short loc_4560c8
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
loc_4560c8:
mov eax, dword ptr [esi + 014h]
pop edi
mov dword ptr [eax + 028h], 03F800000h
pop esi
add esp, 010h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
