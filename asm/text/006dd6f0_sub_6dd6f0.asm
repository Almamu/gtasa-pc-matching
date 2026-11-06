.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CCollision23CalculateTrianglePlanesEP14CCollisionData:near
extern _ZN10CTimeCycle13m_VectorToSunE:byte
extern _ZN10CTimeCycle20m_CurrentStoredValueE:byte
extern _ZN7CEntity11GetColModelEv:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffhhhhhfbfbfbb:near
extern _ZNK8CVehicle20GetVehicleAppearanceEv:near
extern _ZmlRK7CMatrixRK7CVector:near
extern __ftol2:near
extern dummy_404350:near
extern fOne:byte
extern fZero:byte
extern sub_44e480:near
extern unk_858a48:byte
extern unk_858b88:byte
extern unk_858c20:byte
extern unk_858c84:byte
extern unk_858c98:byte
extern unk_858ca0:byte
extern unk_858ca4:byte
extern unk_858cc8:byte
extern unk_858ce4:byte
extern unk_859040:byte
extern unk_859994:byte
extern unk_862cd0:byte
extern unk_871fc0:byte
extern unk_871fc4:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b7c4d0:byte
extern unk_b7c4d2:byte
extern unk_b7c4d4:byte
extern unk_c812e0:byte
extern vector_constructor_403D60:near
public sub_6dd6f0
public loc_6dd76c
public loc_6dd77b
public loc_6dd780
public loc_6dd8b4
public loc_6dd8cb
public loc_6dd8e8
public loc_6dd920
public loc_6dd9d0
public loc_6ddbeb
public loc_6ddc70
public loc_6ddd0a
public loc_6dddca
public loc_6ddde8
public loc_6dddfd
public loc_6dde0d
public loc_6dde16
public loc_6ddf32
public loc_6ddf36
public loc_6ddf53
public loc_6ddf55
public loc_6ddf56
.text segment byte public use32 'CODE'
sub_6dd6f0:
sub esp, 0114h
push esi
mov esi, ecx
test dword ptr [esi + 040h], 020000000h
mov dword ptr [esp + 078h], esi
jne near ptr loc_6ddf56
mov eax, dword ptr [esi + 014h]
fld dword ptr [eax + 028h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jnp near ptr loc_6ddf56
call near ptr _ZNK8CVehicle20GetVehicleAppearanceEv
cmp eax, 1
jne near ptr loc_6ddf56
fld dword ptr ds:[unk_c812e0]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_6ddf56
push edi
push offset dummy_404350
push 4
push 0Ch
lea ecx, [esp + 0B0h]
push ecx
call near ptr vector_constructor_403D60
mov eax, dword ptr [esi + 014h]
xor edi, edi
test eax, eax
lea edx, [eax + 030h]
jne short loc_6dd76c
lea edx, [esi + 4]
loc_6dd76c:
mov ecx, dword ptr ds:[unk_b6f03c]
test ecx, ecx
je short loc_6dd77b
add ecx, 030h
jmp short loc_6dd780
loc_6dd77b:
mov ecx, offset unk_b6f02c
loc_6dd780:
fld dword ptr [ecx]
fsub dword ptr [edx]
fstp dword ptr [esp + 010h]
fld dword ptr [ecx + 4]
fsub dword ptr [edx + 4]
fstp dword ptr [esp + 014h]
fld dword ptr [ecx + 8]
mov ecx, dword ptr [esp + 014h]
fsub dword ptr [edx + 8]
mov edx, dword ptr [esp + 010h]
mov dword ptr [esp + 020h], ecx
mov ecx, dword ptr ds:[_ZN10CTimeCycle20m_CurrentStoredValueE]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 010h]
mov dword ptr [esp + 01Ch], edx
fmul dword ptr [esp + 010h]
mov edx, dword ptr [esp + 018h]
fld dword ptr [esp + 018h]
mov dword ptr [esp + 024h], edx
fmul dword ptr [esp + 018h]
lea ecx, [ecx + ecx*2]
lea ecx, [ecx*4 + _ZN10CTimeCycle13m_VectorToSunE]
faddp st(1), st(0)
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
faddp st(1), st(0)
fsqrt
fstp dword ptr [esp + 8]
fld dword ptr ds:[unk_858ca0]
fdiv dword ptr [esp + 8]
fld dword ptr [esp + 010h]
fmul st(0), st(1)
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 020h]
fmul st(0), st(1)
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 024h]
fmul st(0), st(1)
fstp dword ptr [esp + 024h]
fstp st(0)
fld dword ptr [esp + 01Ch]
fadd dword ptr [ecx]
fld dword ptr [esp + 020h]
fadd dword ptr [ecx + 4]
fld dword ptr [esp + 024h]
fadd dword ptr [ecx + 8]
lea ecx, [esp + 060h]
fld st(0)
fmul dword ptr [eax + 8]
fld st(2)
fmul dword ptr [eax + 4]
faddp st(1), st(0)
fld st(3)
fmul dword ptr [eax]
faddp st(1), st(0)
fstp dword ptr [esp + 060h]
fmul dword ptr [eax + 018h]
fxch st(1)
fmul dword ptr [eax + 014h]
faddp st(1), st(0)
fxch st(1)
fmul dword ptr [eax + 010h]
mov dword ptr [esp + 068h], 0
faddp st(1), st(0)
fstp dword ptr [esp + 064h]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [eax + 010h]
mov edx, dword ptr [eax + 014h]
mov dword ptr [esp + 034h], ecx
mov dword ptr [esp + 038h], edx
mov ecx, dword ptr [esp + 020h]
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [esp + 014h], ecx
lea ecx, [esp + 034h]
mov dword ptr [esp + 010h], eax
call near ptr sub_44e480
lea ecx, [esp + 010h]
call near ptr sub_44e480
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 038h]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 034h]
faddp st(1), st(0)
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_6dd8b4
fchs
loc_6dd8b4:
fcom dword ptr ds:[unk_871fc4]
fnstsw ax
test ah, 041h
jne short loc_6dd8cb
fstp st(0)
fld dword ptr ds:[fOne]
jmp short loc_6dd8e8
loc_6dd8cb:
fcom dword ptr ds:[unk_862cd0]
fnstsw ax
test ah, 041h
jne near ptr loc_6ddf53
fsub dword ptr ds:[unk_862cd0]
fmul dword ptr ds:[unk_858a48]
loc_6dd8e8:
fld dword ptr [esp + 8]
fcomp dword ptr ds:[unk_858ca4]
fnstsw ax
test ah, 041h
je short loc_6dd920
fld dword ptr [esp + 8]
fcomp dword ptr ds:[unk_858ce4]
fnstsw ax
test ah, 041h
jne near ptr loc_6ddf53
fld dword ptr [esp + 8]
fsub dword ptr ds:[unk_858ce4]
fmulp st(1), st(0)
fmul dword ptr ds:[unk_871fc0]
loc_6dd920:
movzx edx, word ptr ds:[unk_b7c4d0]
fmul dword ptr ds:[unk_858c98]
add edx, 01FEh
mov dword ptr [esp + 8], edx
fild dword ptr [esp + 8]
fmul st(0), st(1)
fmul dword ptr ds:[unk_c812e0]
fmul dword ptr ds:[unk_859040]
call near ptr __ftol2
mov byte ptr [esp + 010h], al
movzx eax, word ptr ds:[unk_b7c4d2]
add eax, 01FEh
mov dword ptr [esp + 8], eax
fild dword ptr [esp + 8]
fmul st(0), st(1)
fmul dword ptr ds:[unk_c812e0]
fmul dword ptr ds:[unk_859040]
call near ptr __ftol2
movzx ecx, word ptr ds:[unk_b7c4d4]
add ecx, 01FEh
mov dword ptr [esp + 8], ecx
mov byte ptr [esp + 034h], al
fild dword ptr [esp + 8]
fmul st(0), st(1)
fmul dword ptr ds:[unk_c812e0]
fmul dword ptr ds:[unk_859040]
call near ptr __ftol2
fstp st(0)
mov ecx, esi
mov byte ptr [esp + 078h], al
call near ptr _ZN7CEntity11GetColModelEv
mov esi, dword ptr [eax + 02Ch]
push esi
call near ptr _ZN10CCollision23CalculateTrianglePlanesEP14CCollisionData
movsx edx, word ptr [esi + 4]
add esp, 4
sub edx, 2
js near ptr loc_6ddf55
push ebx
push ebp
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_6dd9d0:
mov eax, dword ptr [esi + 018h]
movzx ebx, word ptr [eax + edi*8]
mov edx, dword ptr [esi + 014h]
lea ecx, [ebx + ebx*2]
lea eax, [edx + ecx*2]
movsx ecx, word ptr [eax]
movsx edx, word ptr [eax + 2]
movsx eax, word ptr [eax + 4]
mov dword ptr [esp + 010h], ecx
fild dword ptr [esp + 010h]
mov dword ptr [esp + 010h], edx
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 030h]
fild dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 030h]
mov dword ptr [esp + 010h], eax
mov dword ptr [esp + 0ACh], ecx
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 034h]
fild dword ptr [esp + 010h]
mov edx, dword ptr [esp + 034h]
mov dword ptr [esp + 0B0h], edx
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 038h]
mov eax, dword ptr [esp + 038h]
fcomp dword ptr ds:[fZero]
mov dword ptr [esp + 0B4h], eax
fnstsw ax
test ah, 041h
jne near ptr loc_6ddf36
mov ecx, dword ptr [esi + 018h]
movzx ecx, word ptr [ecx + edi*8 + 2]
mov eax, dword ptr [esi + 014h]
lea edx, [ecx + ecx*2]
lea eax, [eax + edx*2]
movsx edx, word ptr [eax]
mov dword ptr [esp + 010h], edx
movsx edx, word ptr [eax + 2]
fild dword ptr [esp + 010h]
movsx eax, word ptr [eax + 4]
fmul dword ptr ds:[unk_858b88]
mov dword ptr [esp + 010h], edx
fstp dword ptr [esp + 050h]
mov edx, dword ptr [esp + 050h]
fild dword ptr [esp + 010h]
mov dword ptr [esp + 010h], eax
mov dword ptr [esp + 0B8h], edx
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 054h]
fild dword ptr [esp + 010h]
mov eax, dword ptr [esp + 054h]
mov dword ptr [esp + 0BCh], eax
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 058h]
mov edx, dword ptr [esp + 058h]
mov dword ptr [esp + 0C0h], edx
mov eax, dword ptr [esi + 018h]
movzx edx, word ptr [eax + edi*8 + 4]
mov ebp, dword ptr [esi + 014h]
lea eax, [edx + edx*2]
lea eax, [ebp + eax*2]
movsx ebp, word ptr [eax]
mov dword ptr [esp + 010h], ebp
movsx ebp, word ptr [eax + 2]
fild dword ptr [esp + 010h]
movsx eax, word ptr [eax + 4]
fmul dword ptr ds:[unk_858b88]
mov dword ptr [esp + 010h], ebp
xor ebp, ebp
fstp dword ptr [esp + 05Ch]
fild dword ptr [esp + 010h]
mov dword ptr [esp + 010h], eax
mov eax, dword ptr [esp + 05Ch]
mov dword ptr [esp + 0C4h], eax
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 060h]
fild dword ptr [esp + 010h]
mov eax, dword ptr [esp + 060h]
mov dword ptr [esp + 0C8h], eax
mov dword ptr [esp + 010h], ebp
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 064h]
mov eax, dword ptr [esp + 064h]
mov dword ptr [esp + 0CCh], eax
mov eax, dword ptr [esi + 018h]
movzx eax, word ptr [eax + edi*8 + 8]
cmp eax, ebx
je near ptr loc_6ddbeb
cmp eax, ecx
je near ptr loc_6ddbeb
cmp eax, edx
je near ptr loc_6ddbeb
mov ebp, dword ptr [esi + 014h]
lea eax, [eax + eax*2]
lea eax, [ebp + eax*2]
movsx ebp, word ptr [eax]
mov dword ptr [esp + 010h], ebp
movsx ebp, word ptr [eax + 2]
fild dword ptr [esp + 010h]
movsx eax, word ptr [eax + 4]
fmul dword ptr ds:[unk_858b88]
mov dword ptr [esp + 010h], ebp
mov ebp, 1
fstp dword ptr [esp + 094h]
fild dword ptr [esp + 010h]
mov dword ptr [esp + 010h], eax
mov eax, dword ptr [esp + 094h]
mov dword ptr [esp + 0D0h], eax
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 098h]
fild dword ptr [esp + 010h]
mov eax, dword ptr [esp + 098h]
mov dword ptr [esp + 0D4h], eax
mov dword ptr [esp + 010h], ebp
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 09Ch]
mov eax, dword ptr [esp + 09Ch]
mov dword ptr [esp + 0D8h], eax
loc_6ddbeb:
mov eax, dword ptr [esi + 018h]
movzx eax, word ptr [eax + edi*8 + 0Ah]
cmp eax, ebx
je short loc_6ddc70
cmp eax, ecx
je short loc_6ddc70
cmp eax, edx
je short loc_6ddc70
mov ebp, dword ptr [esi + 014h]
lea eax, [eax + eax*2]
lea eax, [ebp + eax*2]
movsx ebp, word ptr [eax]
mov dword ptr [esp + 014h], ebp
movsx ebp, word ptr [eax + 2]
fild dword ptr [esp + 014h]
movsx eax, word ptr [eax + 4]
fmul dword ptr ds:[unk_858b88]
mov dword ptr [esp + 014h], ebp
mov ebp, dword ptr [esp + 010h]
inc ebp
fstp dword ptr [esp + 074h]
fild dword ptr [esp + 014h]
mov dword ptr [esp + 014h], eax
mov eax, dword ptr [esp + 074h]
mov dword ptr [esp + 0D0h], eax
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 078h]
fild dword ptr [esp + 014h]
mov eax, dword ptr [esp + 078h]
mov dword ptr [esp + 0D4h], eax
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 07Ch]
mov eax, dword ptr [esp + 07Ch]
mov dword ptr [esp + 0D8h], eax
loc_6ddc70:
mov eax, dword ptr [esi + 018h]
movzx eax, word ptr [eax + edi*8 + 0Ch]
cmp eax, ebx
je near ptr loc_6ddd0a
cmp eax, ecx
je near ptr loc_6ddd0a
cmp eax, edx
je short loc_6ddd0a
mov edx, dword ptr [esi + 014h]
lea ecx, [eax + eax*2]
lea eax, [edx + ecx*2]
movsx ecx, word ptr [eax]
movsx edx, word ptr [eax + 2]
movsx eax, word ptr [eax + 4]
mov dword ptr [esp + 014h], ecx
inc ebp
fild dword ptr [esp + 014h]
mov dword ptr [esp + 014h], edx
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 088h]
fild dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 088h]
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 0D0h], ecx
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 08Ch]
fild dword ptr [esp + 014h]
mov edx, dword ptr [esp + 08Ch]
mov dword ptr [esp + 0D4h], edx
fmul dword ptr ds:[unk_858b88]
fstp dword ptr [esp + 090h]
mov eax, dword ptr [esp + 090h]
mov dword ptr [esp + 0D8h], eax
loc_6ddd0a:
cmp ebp, 1
jne near ptr loc_6ddf36
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 030h]
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 034h]
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 038h]
fstp dword ptr [esp + 0114h]
fxch st(1)
fadd dword ptr [esp + 05Ch]
fstp dword ptr [esp + 0100h]
fadd dword ptr [esp + 060h]
fld dword ptr [esp + 0114h]
fadd dword ptr [esp + 064h]
fld dword ptr [esp + 0D0h]
fadd dword ptr [esp + 0100h]
fstp dword ptr [esp + 0DCh]
fld dword ptr [esp + 0D4h]
fadd st(0), st(2)
fstp dword ptr [esp + 0E0h]
fld dword ptr [esp + 0D8h]
fadd st(0), st(1)
fstp st(2)
fstp st(0)
fld dword ptr [esp + 0DCh]
fmul dword ptr ds:[unk_858c84]
fstp dword ptr [esp + 0A0h]
fld dword ptr [esp + 0E0h]
fmul dword ptr ds:[unk_858c84]
fstp dword ptr [esp + 0A4h]
fmul dword ptr ds:[unk_858c84]
fld dword ptr [esp + 0A0h]
fsub dword ptr [esp + 030h]
fcom dword ptr ds:[fZero]
fld st(0)
fnstsw ax
test ah, 5
jp short loc_6dddca
fchs
loc_6dddca:
fld dword ptr [esp + 0A4h]
fsub dword ptr [esp + 034h]
fcom dword ptr ds:[fZero]
fst dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jp short loc_6ddde8
fchs
loc_6ddde8:
fxch st(1)
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_6dddfd
fcom dword ptr ds:[fZero]
jmp short loc_6dde0d
loc_6dddfd:
fstp st(0)
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 010h]
loc_6dde0d:
fnstsw ax
test ah, 5
jp short loc_6dde16
fchs
loc_6dde16:
fmul dword ptr ds:[unk_859994]
fcom dword ptr ds:[unk_858cc8]
fnstsw ax
test ah, 041h
jne near ptr loc_6ddf32
fld dword ptr [esp + 068h]
mov ebx, dword ptr [esp + 084h]
fmul st(0), st(1)
mov eax, dword ptr [ebx + 014h]
fld st(1)
lea ecx, [esp + 0E8h]
fmul dword ptr [esp + 06Ch]
push ecx
fxch st(2)
push eax
fmul dword ptr [esp + 078h]
lea edx, [esp + 0120h]
push edx
fstp dword ptr [esp + 0108h]
fadd dword ptr [esp + 0ACh]
fstp dword ptr [esp + 0F4h]
fadd dword ptr [esp + 0B0h]
fstp dword ptr [esp + 0F8h]
fld dword ptr [esp + 0108h]
fadd st(0), st(1)
fstp dword ptr [esp + 0FCh]
fstp st(0)
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
add esp, 0Ch
push 0
push 0
push 041700000h
push 0
push 03FC00000h
mov dword ptr [esp + 058h], ecx
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 038h]
mov edx, dword ptr [eax + 4]
push 0
push 0
mov dword ptr [esp + 064h], edx
mov eax, dword ptr [eax + 8]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 064h]
mov edx, dword ptr [esp + 09Ch]
fadd dword ptr [esp + 044h]
push 0
push 0
push 0
fstp dword ptr [esp + 070h]
mov dword ptr [esp + 074h], eax
fld dword ptr [esp + 074h]
mov eax, dword ptr [esp + 064h]
fadd dword ptr [esp + 054h]
push 0
push 0
push 042B40000h
push ecx
fstp dword ptr [esp + 084h]
fld dword ptr ds:[unk_c812e0]
lea ecx, [esp + 07Ch]
fmul dword ptr ds:[unk_858c20]
fstp dword ptr [esp]
push ecx
mov ecx, dword ptr [esp + 054h]
push 0FFh
push edx
push eax
push ecx
lea edx, [edi + ebx*1 + 01Bh]
push 0
push edx
call near ptr _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffhhhhhfbfbfbb
add esp, 054h
jmp short loc_6ddf36
loc_6ddf32:
fstp st(0)
fstp st(0)
loc_6ddf36:
movsx eax, word ptr [esi + 4]
add edi, 2
sub eax, 2
cmp edi, eax
jle near ptr loc_6dd9d0
pop ebp
pop ebx
pop edi
pop esi
add esp, 0114h
ret
loc_6ddf53:
fstp st(0)
loc_6ddf55:
pop edi
loc_6ddf56:
pop esi
add esp, 0114h
ret
db 090h,090h
.text ends
end
