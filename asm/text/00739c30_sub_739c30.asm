.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CVector9NormaliseEv:near
extern __ftol2:near
extern _rand:near
extern fZero:byte
extern unk_858c54:byte
extern unk_c89628:byte
extern unk_c89690:byte
extern unk_c89694:byte
extern unk_c896a0:byte
extern unk_c896a4:byte
extern unk_c896a8:byte
extern unk_c896ac:byte
extern unk_c896b0:byte
extern unk_c896b4:byte
extern unk_c896b8:byte
extern unk_c896b9:byte
extern unk_c8a7e8:byte
public sub_739c30
public loc_739c57
public loc_739c69
public loc_739c77
public loc_739d5f
public loc_739d88
public loc_739d8b
public loc_739dc1
.text segment byte public use32 'CODE'
sub_739c30:
sub esp, 010h
push ebx
push esi
push edi
mov edi, dword ptr [esp + 024h]
push 1
push edi
xor esi, esi
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov ebx, eax
mov al, byte ptr ds:[unk_c896b8]
add esp, 8
test al, al
je short loc_739c77
mov eax, offset unk_c896b8
loc_739c57:
cmp eax, offset unk_c8a7e8
jge short loc_739c69
mov cl, byte ptr [eax + 02Ch]
add eax, 02Ch
inc esi
test cl, cl
jne short loc_739c57
loc_739c69:
cmp esi, 064h
jne short loc_739c77
pop edi
pop esi
xor al, al
pop ebx
add esp, 010h
ret
loc_739c77:
fld dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 028h]
imul esi, esi, 02Ch
fsub dword ptr [esp + 028h]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 038h]
fsub dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 02Ch]
lea eax, [esi + unk_c89694]
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 030h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov eax, dword ptr [esp + 010h]
mov dword ptr [esi + unk_c89690], edi
fstp dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 014h]
fld dword ptr [esp + 03Ch]
lea edi, [esi + unk_c896a0]
fsub dword ptr [esp + 030h]
mov edx, edi
mov dword ptr [edx], eax
fstp dword ptr [esp + 018h]
mov eax, dword ptr [esp + 018h]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
mov byte ptr [esi + unk_c896b8], 1
mov byte ptr [esi + unk_c896b9], 0
fld dword ptr [ebx + 060h]
fstp dword ptr [esi + unk_c896ac]
fld dword ptr [ebx + 068h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp short loc_739d5f
call near ptr _rand
cdq
mov ecx, 014h
idiv ecx
fld dword ptr [edx*4 + unk_c89628]
fmul dword ptr [ebx + 068h]
fadd dword ptr [edi]
fstp dword ptr [edi]
call near ptr _rand
cdq
mov ecx, 014h
idiv ecx
fld dword ptr [edx*4 + unk_c89628]
fmul dword ptr [ebx + 068h]
fadd dword ptr [esi + unk_c896a4]
fstp dword ptr [esi + unk_c896a4]
call near ptr _rand
cdq
mov ecx, 014h
idiv ecx
fld dword ptr [edx*4 + unk_c89628]
fadd dword ptr [esi + unk_c896a8]
fstp dword ptr [esi + unk_c896a8]
loc_739d5f:
mov ecx, edi
call near ptr _ZN7CVector9NormaliseEv
test dword ptr [ebx + 018h], 020000h
je short loc_739d88
call near ptr _rand
fld dword ptr [ebx + 05Ch]
cdq
mov ecx, 014h
idiv ecx
fadd dword ptr [edx*4 + unk_c89628]
jmp short loc_739d8b
loc_739d88:
fld dword ptr [ebx + 05Ch]
loc_739d8b:
mov edx, dword ptr [esp + 020h]
fld st(0)
fmul dword ptr [edi]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
test eax, eax
fstp dword ptr [edi]
fld st(0)
fmul dword ptr [edi + 4]
fstp dword ptr [edi + 4]
fmul dword ptr [edi + 8]
fstp dword ptr [edi + 8]
mov dword ptr [esi + unk_c896b0], edx
fld dword ptr [ebx + 064h]
fild dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
jge short loc_739dc1
fadd dword ptr ds:[unk_858c54]
loc_739dc1:
faddp st(1), st(0)
call near ptr __ftol2
mov dword ptr [esp + 0Ch], eax
fild dword ptr [esp + 0Ch]
pop edi
mov al, 1
fstp dword ptr [esi + unk_c896b4]
pop esi
pop ebx
add esp, 010h
ret
db 090h
.text ends
end
