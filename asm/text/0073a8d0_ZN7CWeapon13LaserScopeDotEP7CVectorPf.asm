.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN7CSprite15CalcScreenCoorsERK5RwV3dPS0_PfS4_bb:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffhhhhhfbfbfbb:near
extern g_blendDistInv_:byte
extern unk_858b8c:byte
extern unk_b6f081:byte
extern unk_b6f32c:byte
extern unk_b6f330:byte
extern unk_b6f334:byte
extern unk_b6f338:byte
extern unk_b6f33c:byte
extern unk_b6f340:byte
public _ZN7CWeapon13LaserScopeDotEP7CVectorPf
public loc_73aab3
.text segment byte public use32 'CODE'
_ZN7CWeapon13LaserScopeDotEP7CVectorPf:
sub esp, 068h
push esi
mov esi, ecx
mov eax, dword ptr [esi]
push 1
push eax
mov dword ptr [esp + 010h], 0
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov ecx, dword ptr [eax + 8]
movzx eax, byte ptr ds:[unk_b6f081]
imul eax, eax, 0238h
fld dword ptr [eax + unk_b6f32c]
fmul dword ptr ds:[unk_858b8c]
fld dword ptr [eax + unk_b6f330]
fmul dword ptr ds:[unk_858b8c]
fld dword ptr [eax + unk_b6f334]
fmul dword ptr ds:[unk_858b8c]
mov dword ptr [esp + 0Ch], ecx
lea ecx, [eax + unk_b6f32c]
add esp, 8
fstp dword ptr [esp + 03Ch]
fxch st(1)
fadd dword ptr [eax + unk_b6f338]
fstp dword ptr [esp + 028h]
mov edx, dword ptr [esp + 028h]
mov dword ptr [esp + 01Ch], edx
fadd dword ptr [eax + unk_b6f33c]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 03Ch]
fadd dword ptr [eax + unk_b6f340]
mov eax, dword ptr [esp + 02Ch]
mov dword ptr [esp + 020h], eax
mov eax, dword ptr [ecx]
fstp dword ptr [esp + 030h]
mov edx, dword ptr [esp + 030h]
mov dword ptr [esp + 024h], edx
mov edx, dword ptr [ecx + 4]
mov dword ptr [esp + 010h], eax
mov eax, dword ptr [ecx + 8]
lea ecx, [esp + 010h]
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 018h], eax
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 4]
push 0
fld dword ptr [esp + 018h]
push 0
fmul dword ptr [esp + 0Ch]
push 0
fld dword ptr [esp + 024h]
push 0
fmul dword ptr [esp + 014h]
push 1
push 1
push 1
fstp dword ptr [esp + 034h]
push 1
fld dword ptr [esp + 03Ch]
lea ecx, [esp + 028h]
fadd st(0), st(2)
push ecx
lea edx, [esp + 064h]
push edx
fstp dword ptr [esp + 038h]
lea eax, [esp + 038h]
fld dword ptr [esp + 048h]
push eax
fadd st(0), st(1)
lea ecx, [esp + 048h]
push ecx
fstp dword ptr [esp + 044h]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 048h]
fstp dword ptr [esp + 048h]
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
je near ptr loc_73aab3
mov edx, dword ptr [esp + 040h]
mov eax, dword ptr [esp + 044h]
mov ecx, dword ptr [esp + 048h]
push 1
mov dword ptr [esp + 02Ch], edx
push 1
lea edx, [esp + 014h]
push edx
mov dword ptr [esp + 038h], eax
lea eax, [esp + 010h]
mov dword ptr [esp + 03Ch], ecx
push eax
lea ecx, [esp + 038h]
push ecx
lea edx, [esp + 054h]
push edx
call near ptr _ZN7CSprite15CalcScreenCoorsERK5RwV3dPS0_PfS4_bb
add esp, 018h
test al, al
je short loc_73aab3
push 0
fld dword ptr [esp + 02Ch]
push 0
push 041700000h
mov eax, dword ptr [esp + 07Ch]
mov ecx, dword ptr [esp + 038h]
fstp dword ptr [eax]
push 0
fld dword ptr [esp + 014h]
push 03FC00000h
fmul dword ptr ds:[g_blendDistInv_]
push 0
push 0
push 1
mov edx, dword ptr [esp + 050h]
push 0
push 1
push 0
push 0
push 042480000h
push 03F99999Ah
mov dword ptr [eax + 4], ecx
lea ecx, [esp + 078h]
push ecx
push 0FFh
push 0
push 0
push 080h
mov dword ptr [eax + 8], edx
mov eax, dword ptr [esp + 0C0h]
push 0
fstp dword ptr [eax]
add esi, 7
push esi
call near ptr _ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffhhhhhfbfbfbb
add esp, 054h
mov al, 1
pop esi
add esp, 068h
ret 8
loc_73aab3:
xor al, al
pop esi
add esp, 068h
ret 8
db 090h,090h,090h,090h
.text ends
end
