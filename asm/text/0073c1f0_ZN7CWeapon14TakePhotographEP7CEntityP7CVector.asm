.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10FxSystem_c11PlayAndKillEv:near
extern _ZN11FxManager_c14CreateFxSystemEPcP5RwV3dP11RwMatrixTagh:near
extern _ZN4CPed15GetBonePositionER5RwV3djb:near
extern _ZN6CPools11ms_pPedPoolE:byte
extern _ZN6CPools14ms_pObjectPoolE:byte
extern _ZN6CStats13IncrementStatEtf:near
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN7CSprite15CalcScreenCoorsERK5RwV3dPS0_PfS4_bb:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN7CWeapon13ms_bTakePhotoE:byte
extern _ZN7CWeapon26ms_bPhotographHasBeenTakenE:byte
extern _ZN8CPickups12PictureTakenEv:near
extern aCamflash:byte
extern g_fxMan:byte
extern unk_858b1c:byte
extern unk_858c20:byte
extern unk_858ce8:byte
extern unk_865038:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b6f081:byte
extern unk_b6f1a8:byte
extern unk_b6f9ac:byte
extern unk_b6f9b0:byte
extern unk_b6f9b4:byte
extern unk_c17044:byte
extern unk_c17048:byte
public _ZN7CWeapon14TakePhotographEP7CEntityP7CVector
public loc_73c21d
public loc_73c23f
public loc_73c281
public loc_73c2b0
public loc_73c2b5
public loc_73c2c1
public loc_73c2c4
public loc_73c3b3
public loc_73c3b8
public loc_73c475
public loc_73c47a
public loc_73c4d2
public loc_73c4de
public loc_73c4e0
public loc_73c4e8
public loc_73c501
public loc_73c52d
public loc_73c530
public loc_73c568
public loc_73c56d
public loc_73c688
public loc_73c68d
public loc_73c6e2
public loc_73c6ee
public loc_73c6f0
public loc_73c6f8
.text segment byte public use32 'CODE'
_ZN7CWeapon14TakePhotographEP7CEntityP7CVector:
mov eax, dword ptr [esp + 8]
sub esp, 08Ch
test eax, eax
je short loc_73c21d
push 0
push 0
push eax
push offset aCamflash
mov ecx, offset g_fxMan
call near ptr _ZN11FxManager_c14CreateFxSystemEPcP5RwV3dP11RwMatrixTagh
test eax, eax
je short loc_73c21d
mov ecx, eax
call near ptr _ZN10FxSystem_c11PlayAndKillEv
loc_73c21d:
movzx eax, byte ptr ds:[unk_b6f081]
imul eax, eax, 0238h
cmp word ptr [eax + unk_b6f1a8], 02Eh
je short loc_73c23f
xor al, al
add esp, 08Ch
ret 8
loc_73c23f:
push ebx
push ebp
push esi
push edi
call near ptr _ZN8CPickups12PictureTakenEv
push 03F800000h
push 0A6h
mov byte ptr ds:[_ZN7CWeapon26ms_bPhotographHasBeenTakenE], 1
mov byte ptr ds:[_ZN7CWeapon13ms_bTakePhotoE], 1
call near ptr _ZN6CStats13IncrementStatEtf
mov ebx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
mov edi, dword ptr [ebx + 8]
add esp, 8
test edi, edi
je near ptr loc_73c4e8
mov ebp, edi
imul ebp, ebp, 07C4h
loc_73c281:
mov ecx, dword ptr [ebx + 4]
mov al, byte ptr [edi + ecx*1 - 1]
dec edi
sub ebp, 07C4h
test al, al
js near ptr loc_73c4e0
mov esi, dword ptr [ebx]
add esi, ebp
je near ptr loc_73c4e0
mov ecx, dword ptr ds:[unk_b6f03c]
test ecx, ecx
je short loc_73c2b0
add ecx, 030h
jmp short loc_73c2b5
loc_73c2b0:
mov ecx, offset unk_b6f02c
loc_73c2b5:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_73c2c1
add eax, 030h
jmp short loc_73c2c4
loc_73c2c1:
lea eax, [esi + 4]
loc_73c2c4:
fld dword ptr [eax]
fsub dword ptr [ecx]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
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
fcomp dword ptr ds:[unk_865038]
fnstsw ax
test ah, 5
jp near ptr loc_73c4e0
push 0
push 5
lea edx, [esp + 024h]
push edx
mov ecx, esi
call near ptr _ZN4CPed15GetBonePositionER5RwV3djb
push 1
push 0
lea eax, [esp + 074h]
push eax
lea ecx, [esp + 074h]
push ecx
lea edx, [esp + 03Ch]
push edx
lea eax, [esp + 030h]
push eax
call near ptr _ZN7CSprite15CalcScreenCoorsERK5RwV3dPS0_PfS4_bb
add esp, 018h
test al, al
je near ptr loc_73c4e0
fild dword ptr ds:[unk_c17044]
fld dword ptr ds:[unk_858b1c]
fmul st(0), st(1)
fcomp dword ptr [esp + 02Ch]
fnstsw ax
test ah, 5
jp near ptr loc_73c4de
fld dword ptr ds:[unk_858c20]
fmul st(0), st(1)
fld dword ptr [esp + 02Ch]
fcompp
fnstsw ax
fstp st(0)
test ah, 5
jp near ptr loc_73c4e0
fild dword ptr ds:[unk_c17048]
fld dword ptr ds:[unk_858b1c]
fmul st(0), st(1)
fcomp dword ptr [esp + 030h]
fnstsw ax
test ah, 5
jp near ptr loc_73c4de
fld dword ptr ds:[unk_858c20]
fmul st(0), st(1)
fld dword ptr [esp + 030h]
fcompp
fnstsw ax
fstp st(0)
test ah, 5
jp near ptr loc_73c4e0
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_73c3b3
add eax, 030h
jmp short loc_73c3b8
loc_73c3b3:
mov eax, offset unk_b6f02c
loc_73c3b8:
fld dword ptr [eax + 8]
lea ecx, [esp + 010h]
fsub dword ptr [esp + 024h]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 020h]
fld dword ptr [eax]
fsub dword ptr [esp + 01Ch]
fstp dword ptr [esp + 010h]
fstp dword ptr [esp + 014h]
fstp dword ptr [esp + 018h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858ce8]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858ce8]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858ce8]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 01Ch]
fld dword ptr [esp + 020h]
mov dword ptr [esp + 044h], ecx
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 020h]
mov edx, dword ptr [esp + 020h]
fld dword ptr [esp + 024h]
mov dword ptr [esp + 048h], edx
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
fld dword ptr ds:[unk_b6f9ac]
mov dword ptr [esp + 04Ch], eax
mov eax, dword ptr ds:[unk_b6f03c]
db 0DCh,0C0h ; fadd st(0), st(0)
test eax, eax
fstp dword ptr [esp + 038h]
fld dword ptr ds:[unk_b6f9b0]
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 03Ch]
fld dword ptr ds:[unk_b6f9b4]
db 0DCh,0C0h ; fadd st(0), st(0)
je short loc_73c475
add eax, 030h
jmp short loc_73c47a
loc_73c475:
mov eax, offset unk_b6f02c
loc_73c47a:
fadd dword ptr [eax + 8]
push 0
fld dword ptr [esp + 040h]
push 0
fadd dword ptr [eax + 4]
push 1
fld dword ptr [esp + 044h]
push 1
fadd dword ptr [eax]
push 1
push 1
push 1
push 1
fstp dword ptr [esp + 070h]
lea ecx, [esp + 048h]
push ecx
fstp dword ptr [esp + 078h]
lea edx, [esp + 094h]
push edx
fstp dword ptr [esp + 080h]
lea eax, [esp + 06Ch]
push eax
lea ecx, [esp + 07Ch]
push ecx
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
je short loc_73c4d2
cmp dword ptr [esp + 028h], esi
jne short loc_73c4e0
loc_73c4d2:
or dword ptr [esi + 0470h], 040000h
jmp short loc_73c4e0
loc_73c4de:
fstp st(0)
loc_73c4e0:
test edi, edi
jne near ptr loc_73c281
loc_73c4e8:
mov ebx, dword ptr ds:[_ZN6CPools14ms_pObjectPoolE]
mov edi, dword ptr [ebx + 8]
test edi, edi
je near ptr loc_73c6f8
mov ebp, edi
imul ebp, ebp, 019Ch
loc_73c501:
mov edx, dword ptr [ebx + 4]
mov al, byte ptr [edi + edx*1 - 1]
dec edi
sub ebp, 019Ch
test al, al
js near ptr loc_73c6f0
mov esi, dword ptr [ebx]
add esi, ebp
je near ptr loc_73c6f0
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_73c52d
add eax, 030h
jmp short loc_73c530
loc_73c52d:
lea eax, [esi + 4]
loc_73c530:
mov ecx, eax
mov edx, dword ptr [ecx]
mov dword ptr [esp + 05Ch], edx
mov edx, dword ptr [ecx + 4]
mov dword ptr [esp + 060h], edx
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 064h], ecx
mov edx, dword ptr [eax]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 010h], edx
mov edx, dword ptr [eax + 8]
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 018h], edx
je short loc_73c568
add eax, 030h
jmp short loc_73c56d
loc_73c568:
mov eax, offset unk_b6f02c
loc_73c56d:
fld dword ptr [esp + 010h]
fsub dword ptr [eax]
fld dword ptr [esp + 014h]
fsub dword ptr [eax + 4]
fld dword ptr [esp + 018h]
fsub dword ptr [eax + 8]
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
fcomp dword ptr ds:[unk_865038]
fnstsw ax
test ah, 5
jp near ptr loc_73c6f0
push 1
push 0
lea eax, [esp + 074h]
push eax
lea ecx, [esp + 074h]
push ecx
lea edx, [esp + 03Ch]
push edx
lea eax, [esp + 070h]
push eax
call near ptr _ZN7CSprite15CalcScreenCoorsERK5RwV3dPS0_PfS4_bb
add esp, 018h
test al, al
je near ptr loc_73c6f0
fild dword ptr ds:[unk_c17044]
fld dword ptr ds:[unk_858b1c]
fmul st(0), st(1)
fcomp dword ptr [esp + 02Ch]
fnstsw ax
test ah, 5
jp near ptr loc_73c6ee
fld dword ptr ds:[unk_858c20]
fmul st(0), st(1)
fld dword ptr [esp + 02Ch]
fcompp
fnstsw ax
fstp st(0)
test ah, 5
jp near ptr loc_73c6f0
fild dword ptr ds:[unk_c17048]
fld dword ptr ds:[unk_858b1c]
fmul st(0), st(1)
fcomp dword ptr [esp + 030h]
fnstsw ax
test ah, 5
jp near ptr loc_73c6ee
fld dword ptr ds:[unk_858c20]
fmul st(0), st(1)
fld dword ptr [esp + 030h]
fcompp
fnstsw ax
fstp st(0)
test ah, 5
jp near ptr loc_73c6f0
fld dword ptr ds:[unk_b6f9ac]
mov eax, dword ptr [esp + 064h]
mov ecx, dword ptr [esp + 05Ch]
db 0DCh,0C0h ; fadd st(0), st(0)
mov edx, dword ptr [esp + 060h]
mov dword ptr [esp + 04Ch], eax
mov eax, dword ptr ds:[unk_b6f03c]
fstp dword ptr [esp + 050h]
test eax, eax
fld dword ptr ds:[unk_b6f9b0]
db 0DCh,0C0h ; fadd st(0), st(0)
mov dword ptr [esp + 044h], ecx
mov dword ptr [esp + 048h], edx
fstp dword ptr [esp + 054h]
fld dword ptr ds:[unk_b6f9b4]
db 0DCh,0C0h ; fadd st(0), st(0)
je short loc_73c688
add eax, 030h
jmp short loc_73c68d
loc_73c688:
mov eax, offset unk_b6f02c
loc_73c68d:
fadd dword ptr [eax + 8]
push 0
fld dword ptr [esp + 058h]
push 0
fadd dword ptr [eax + 4]
push 1
fld dword ptr [esp + 05Ch]
push 1
fadd dword ptr [eax]
push 1
push 1
push 1
push 1
fstp dword ptr [esp + 058h]
lea ecx, [esp + 048h]
push ecx
fstp dword ptr [esp + 060h]
lea edx, [esp + 094h]
push edx
fstp dword ptr [esp + 068h]
lea eax, [esp + 06Ch]
push eax
lea ecx, [esp + 064h]
push ecx
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
je short loc_73c6e2
cmp dword ptr [esp + 028h], esi
jne short loc_73c6f0
loc_73c6e2:
or dword ptr [esi + 0140h], 01000h
jmp short loc_73c6f0
loc_73c6ee:
fstp st(0)
loc_73c6f0:
test edi, edi
jne near ptr loc_73c501
loc_73c6f8:
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 08Ch
ret 8
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
