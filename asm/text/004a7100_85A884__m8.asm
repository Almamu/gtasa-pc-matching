.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RwV3dNormalize:near
extern _Z11RwV3dLengthPK5RwV3d:near
extern _ZN16FxInterpInfo32_c6GetValEPff:near
extern _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly:near
extern _rand:near
extern fOne:byte
extern unk_858c80:byte
extern unk_85a7d0:byte
public _ZN21FxInfoGroundCollide_c8GetValueEffffhPv
public loc_4a711e
public loc_4a7130
public loc_4a737b
.text segment byte public use32 'CODE'
_ZN21FxInfoGroundCollide_c8GetValueEffffhPv:
sub esp, 0ACh
push esi
push edi
mov edi, ecx
mov al, byte ptr [edi + 6]
test al, al
je short loc_4a711e
mov eax, dword ptr [esp + 0BCh]
mov dword ptr [esp + 0Ch], eax
jmp short loc_4a7130
loc_4a711e:
fld dword ptr [esp + 0B8h]
fdiv dword ptr [esp + 0C4h]
fstp dword ptr [esp + 0Ch]
loc_4a7130:
mov esi, dword ptr [esp + 0CCh]
mov ecx, dword ptr [esi]
mov edx, dword ptr [esi + 4]
mov eax, dword ptr [esi + 8]
push 0
push 0
push 0
push 0
push 0
push 0
push 1
mov dword ptr [esp + 050h], ecx
lea ecx, [esp + 060h]
mov dword ptr [esp + 058h], eax
fld dword ptr [esp + 058h]
fsub dword ptr [esi + 014h]
push ecx
mov dword ptr [esp + 058h], edx
lea edx, [esp + 068h]
push edx
push ecx
lea eax, [esp + 05Ch]
fstp dword ptr [esp]
push eax
call near ptr _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly
add esp, 02Ch
test al, al
je near ptr loc_4a737b
fld dword ptr [esp + 050h]
mov eax, dword ptr [esp + 05Ch]
fcomp dword ptr [esp + 03Ch]
mov ecx, dword ptr [esp + 050h]
mov edx, dword ptr [esp + 058h]
mov dword ptr [esp + 02Ch], eax
mov dword ptr [esp + 040h], ecx
mov ecx, dword ptr [esp + 060h]
fnstsw ax
mov dword ptr [esp + 028h], edx
test ah, 041h
mov dword ptr [esp + 030h], ecx
je near ptr loc_4a737b
fld dword ptr [esi + 8]
fcomp dword ptr [esp + 050h]
fnstsw ax
test ah, 5
jp near ptr loc_4a737b
mov edx, dword ptr [esp + 0Ch]
push edx
lea eax, [esp + 078h]
push eax
lea ecx, [edi + 8]
call near ptr _ZN16FxInterpInfo32_c6GetValEPff
fld dword ptr [esi + 0Ch]
fld dword ptr [esi + 010h]
mov ecx, dword ptr [esi + 014h]
fld dword ptr [esp + 02Ch]
mov dword ptr [esp + 018h], ecx
fmul st(0), st(1)
mov edx, dword ptr [esp + 078h]
mov dword ptr [esp + 0Ch], edx
fld dword ptr [esp + 028h]
fmul st(0), st(3)
faddp st(1), st(0)
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 018h]
faddp st(1), st(0)
fmul dword ptr [esp + 074h]
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 8]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 8]
fsubr st(0), st(2)
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 8]
fsubr st(0), st(1)
fstp dword ptr [esp + 014h]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 8]
fsubr dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
call near ptr _rand
cdq
mov ecx, 02710h
idiv ecx
mov dword ptr [esp + 8], edx
fild dword ptr [esp + 8]
fmul dword ptr ds:[unk_85a7d0]
fsub dword ptr ds:[fOne]
fstp dword ptr [esp + 01Ch]
call near ptr _rand
cdq
mov ecx, 02710h
idiv ecx
mov dword ptr [esp + 8], edx
fild dword ptr [esp + 8]
fmul dword ptr ds:[unk_85a7d0]
fsub dword ptr ds:[fOne]
fstp dword ptr [esp + 020h]
call near ptr _rand
cdq
mov ecx, 02710h
idiv ecx
mov dword ptr [esp + 8], edx
fild dword ptr [esp + 8]
lea edx, [esp + 01Ch]
fmul dword ptr ds:[unk_85a7d0]
fsub dword ptr ds:[fOne]
fstp dword ptr [esp + 024h]
push edx
lea eax, [esp + 020h]
push eax
call near ptr _RwV3dNormalize
fstp st(0)
fld dword ptr [esp + 084h]
lea ecx, [esp + 018h]
fmul dword ptr [esp + 0C8h]
push ecx
fmul dword ptr ds:[unk_858c80]
fld dword ptr [esp + 028h]
fmul st(0), st(1)
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 02Ch]
fmul st(0), st(1)
fstp dword ptr [esp + 02Ch]
fmul dword ptr [esp + 030h]
fstp dword ptr [esp + 030h]
call near ptr _Z11RwV3dLengthPK5RwV3d
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 028h]
lea edx, [esp + 01Ch]
fadd dword ptr [esp + 01Ch]
push edx
lea eax, [esp + 020h]
push eax
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 034h]
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 038h]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 02Ch]
call near ptr _RwV3dNormalize
fstp st(0)
fld dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 054h]
fmul dword ptr [esp + 024h]
add esp, 014h
fld dword ptr [esp + 8]
mov dword ptr [esi + 8], ecx
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 8]
fmul dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 0Ch]
fmul st(0), st(2)
fstp dword ptr [esi + 0Ch]
fld dword ptr [esp + 0Ch]
fmul st(0), st(1)
fstp dword ptr [esi + 010h]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 0Ch]
fmul dword ptr [esp + 018h]
fstp dword ptr [esi + 014h]
loc_4a737b:
pop edi
pop esi
add esp, 0ACh
ret 018h
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
