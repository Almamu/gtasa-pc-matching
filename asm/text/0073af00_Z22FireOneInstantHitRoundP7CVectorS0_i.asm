.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AudioEngine:byte
extern CAnimManager__AddAnimation:near
extern CBulletTraces__AddTrace:near
extern _ZN11CWaterLevel13GetWaterLevelEfffPfbP7CVector:near
extern _ZN12CPointLights8AddLightEh7CVectorS0_ffffhbP7CEntity:near
extern _ZN4CPed17GetLocalDirectionERK9CVector2D:near
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN7CWeapon19GenerateDamageEventEP4CPedP7CEntity11eWeaponTypei14ePedPieceTypesi:near
extern _ZN8CVehicle13InflictDamageEP7CEntity11eWeaponTypef7CVector:near
extern __CIasin:near
extern _radToDeg:byte
extern fZero:byte
extern sub_506ec0:near
extern unk_85862c:byte
public _Z22FireOneInstantHitRoundP7CVectorS0_i
public loc_73afc5
public loc_73afc6
public loc_73b00e
public loc_73b011
public loc_73b07e
public loc_73b0c4
public loc_73b150
public loc_73b1aa
.text segment byte public use32 'CODE'
_Z22FireOneInstantHitRoundP7CVectorS0_i:
sub esp, 044h
push ebx
push ebp
push esi
mov esi, dword ptr [esp + 054h]
push edi
push 0
push 0
push 0
push 0
push 03E6147AEh
push 03E800000h
push 040400000h
sub esp, 0Ch
mov eax, esp
mov dword ptr [esp + 044h], 0
mov ecx, dword ptr [esp + 044h]
mov dword ptr [eax], ecx
mov dword ptr [esp + 048h], 0
mov edx, dword ptr [esp + 048h]
mov dword ptr [eax + 4], edx
mov dword ptr [esp + 04Ch], 0
mov ecx, dword ptr [esp + 04Ch]
mov dword ptr [eax + 8], ecx
sub esp, 0Ch
mov edx, esi
mov ecx, dword ptr [edx]
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [eax + 4], ecx
push 0
mov dword ptr [esp + 048h], 0
mov dword ptr [eax + 8], edx
call near ptr _ZN12CPointLights8AddLightEh7CVectorS0_ffffhbP7CEntity
mov ebx, dword ptr [esp + 094h]
push 0
push 0
push 1
push 1
push 1
push 1
push 1
push 1
lea eax, [esp + 068h]
push eax
lea ecx, [esp + 084h]
push ecx
push ebx
push esi
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
mov eax, dword ptr [esp + 078h]
add esp, 068h
test eax, eax
push 096h
push 02EEh
push 03CA3D70Ah
je short loc_73afc5
lea edx, [esp + 034h]
push edx
jmp short loc_73afc6
loc_73afc5:
push ebx
loc_73afc6:
push esi
call near ptr CBulletTraces__AddTrace
mov ecx, dword ptr [esp + 024h]
add esp, 014h
test ecx, ecx
je near ptr loc_73b150
mov al, byte ptr [ecx + 036h]
and al, 7
cmp al, 3
jne near ptr loc_73b07e
mov eax, dword ptr [ecx + 0530h]
cmp eax, 036h
mov ebp, ecx
je near ptr loc_73b0c4
cmp eax, 037h
je near ptr loc_73b0c4
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_73b00e
add eax, 030h
jmp short loc_73b011
loc_73b00e:
lea eax, [ecx + 4]
loc_73b011:
mov edx, dword ptr [eax]
fld dword ptr [esi]
mov dword ptr [esp + 01Ch], edx
fsub dword ptr [esp + 01Ch]
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 020h], edx
mov eax, dword ptr [eax + 8]
fstp dword ptr [esp + 014h]
fld dword ptr [esi + 4]
lea edx, [esp + 014h]
fsub dword ptr [esp + 020h]
push edx
mov dword ptr [esp + 028h], eax
fstp dword ptr [esp + 01Ch]
call near ptr _ZN4CPed17GetLocalDirectionERK9CVector2D
mov ecx, dword ptr [ebp + 018h]
mov edi, eax
lea eax, [edi + 01Ch]
push eax
push 0
push ecx
call near ptr CAnimManager__AddAnimation
mov dword ptr [eax + 018h], 0
mov dword ptr [eax + 01Ch], 041000000h
movzx edx, byte ptr [esp + 058h]
mov eax, dword ptr [esp + 06Ch]
push edi
push edx
push eax
push 034h
push 0
push ebp
call near ptr _ZN7CWeapon19GenerateDamageEventEP4CPedP7CEntity11eWeaponTypei14ePedPieceTypesi
add esp, 024h
jmp short loc_73b0c4
loc_73b07e:
cmp al, 2
jne short loc_73b0c4
fild dword ptr [esp + 060h]
sub esp, 0Ch
mov edx, esp
mov dword ptr [esp + 028h], 0
mov eax, dword ptr [esp + 028h]
mov dword ptr [edx], eax
mov dword ptr [esp + 02Ch], 0
mov eax, dword ptr [esp + 02Ch]
mov dword ptr [edx + 4], eax
mov dword ptr [esp + 030h], 0
mov eax, dword ptr [esp + 030h]
push ecx
mov dword ptr [edx + 8], eax
fstp dword ptr [esp]
push 01Ch
push 0
call near ptr _ZN8CVehicle13InflictDamageEP7CEntity11eWeaponTypef7CVector
loc_73b0c4:
fld dword ptr [ebx]
lea ecx, [esp + 01Ch]
fsub dword ptr [esi]
fstp dword ptr [esp + 01Ch]
fld dword ptr [ebx + 4]
fsub dword ptr [esi + 4]
fstp dword ptr [esp + 020h]
fld dword ptr [ebx + 8]
fsub dword ptr [esi + 8]
fstp dword ptr [esp + 024h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 024h]
fld dword ptr [esp + 03Ch]
fmul dword ptr [esp + 020h]
faddp st(1), st(0)
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 01Ch]
faddp st(1), st(0)
fst dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp near ptr loc_73b1aa
fld dword ptr [esp + 014h]
fchs
call near ptr __CIasin
mov edx, dword ptr [esp + 04Bh]
mov eax, dword ptr [esp + 010h]
push ecx
fmul dword ptr ds:[_radToDeg]
lea ecx, [esp + 02Ch]
fstp dword ptr [esp]
push ecx
push edx
push eax
mov ecx, offset AudioEngine
call near ptr sub_506ec0
pop edi
pop esi
pop ebp
pop ebx
add esp, 044h
ret
loc_73b150:
fld dword ptr [ebx + 8]
mov edx, dword ptr [ebx + 4]
fadd dword ptr ds:[unk_85862c]
mov eax, dword ptr [ebx]
push 0
push 1
lea ecx, [esp + 01Ch]
push ecx
push ecx
fstp dword ptr [esp]
push edx
push eax
call near ptr _ZN11CWaterLevel13GetWaterLevelEfffPfbP7CVector
add esp, 018h
test al, al
je short loc_73b1aa
mov edx, dword ptr [ebx + 4]
mov ecx, dword ptr [ebx]
mov eax, dword ptr [ebx + 8]
push 0
mov dword ptr [esp + 024h], edx
lea edx, [esp + 020h]
mov dword ptr [esp + 020h], ecx
mov ecx, dword ptr [esp + 018h]
push edx
mov dword ptr [esp + 02Ch], eax
push 027h
mov dword ptr [esp + 030h], ecx
push 0
mov ecx, offset AudioEngine
call near ptr sub_506ec0
loc_73b1aa:
pop edi
pop esi
pop ebp
pop ebx
add esp, 044h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
