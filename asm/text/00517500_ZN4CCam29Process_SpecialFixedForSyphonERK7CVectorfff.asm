.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPlaceable10SetHeadingEf:near
extern CEntity__updateRwMatrix:near
extern CVector__Sub:near
extern TheCamera:byte
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN4CPed14GetWeaponSkillEv:near
extern _ZN7CVector9NormaliseEv:near
extern sub_509ce0:near
extern sub_514030:near
public _ZN4CCam29Process_SpecialFixedForSyphonERK7CVectorfff
public loc_5176ba
public loc_5176cc
public loc_5176de
public loc_5176e1
public loc_51771f
.text segment byte public use32 'CODE'
_ZN4CCam29Process_SpecialFixedForSyphonERK7CVectorfff:
sub esp, 018h
push ebx
push ebp
push esi
mov esi, ecx
push edi
fld dword ptr [esi + 038h]
lea ecx, [esi + 0160h]
lea eax, [esi + 019Ch]
mov edx, ecx
mov ebx, dword ptr [edx]
mov edi, eax
mov dword ptr [edi], ebx
mov ebx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [edi + 4], ebx
mov dword ptr [edi + 8], edx
mov edx, dword ptr [esp + 02Ch]
mov ebx, edx
mov ebp, dword ptr [ebx]
lea edi, [esi + 0148h]
mov dword ptr [edi], ebp
mov ebp, dword ptr [ebx + 4]
mov dword ptr [edi + 4], ebp
mov ebx, dword ptr [ebx + 8]
mov dword ptr [edi + 8], ebx
fadd dword ptr [esi + 0150h]
lea ebx, [esi + 0190h]
fstp dword ptr [esi + 0150h]
fld dword ptr [edx]
fsub dword ptr [eax]
fstp dword ptr [esp + 010h]
mov edi, dword ptr [esp + 010h]
fld dword ptr [edx + 4]
fsub dword ptr [eax + 4]
fstp dword ptr [esp + 014h]
fld dword ptr [edx + 8]
mov edx, ebx
fsub dword ptr [eax + 8]
mov dword ptr [edx], edi
mov edi, dword ptr [esp + 014h]
mov dword ptr [edx + 4], edi
fstp dword ptr [esp + 018h]
mov edi, dword ptr [esp + 018h]
mov dword ptr [edx + 8], edi
mov edx, dword ptr [ecx]
mov dword ptr [esp + 010h], edx
mov edx, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 014h], edx
mov edx, dword ptr [esi + 0B4h]
push edx
push eax
lea eax, [esi + 0148h]
push eax
lea eax, [esp + 01Ch]
mov dword ptr [esp + 024h], ecx
push eax
mov ecx, offset TheCamera
call near ptr sub_514030
fld dword ptr [esi + 0198h]
fadd dword ptr [esi + 038h]
mov ecx, esi
fstp dword ptr [esi + 0198h]
call near ptr sub_509ce0
fld dword ptr [esi + 01B4h]
lea edi, [esi + 01B4h]
fadd dword ptr [esi + 016Ch]
mov ecx, edi
fstp dword ptr [edi]
fld dword ptr [esi + 0170h]
fadd dword ptr [edi + 4]
fstp dword ptr [edi + 4]
fld dword ptr [esi + 0174h]
fadd dword ptr [edi + 8]
fstp dword ptr [edi + 8]
call near ptr _ZN7CVector9NormaliseEv
push ebx
push edi
lea ecx, [esp + 024h]
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 01Ch]
call near ptr _ZN7CVector9NormaliseEv
push edi
lea edx, [esp + 020h]
push edx
lea eax, [esp + 018h]
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov ecx, ebx
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [ecx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
mov dword ptr [esi + 0B4h], 0428C0000h
mov esi, dword ptr [esi + 021Ch]
test esi, esi
je near ptr loc_51771f
mov cl, byte ptr [esi + 036h]
and cl, 7
cmp cl, 3
jne near ptr loc_51771f
mov eax, dword ptr [esi + 071Ch]
test eax, eax
je near ptr loc_51771f
movsx edx, byte ptr [esi + 0718h]
imul edx, edx, 01Ch
mov edi, dword ptr [edx + esi*1 + 05A0h]
mov ecx, esi
call near ptr _ZN4CPed14GetWeaponSkillEv
push eax
push edi
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
add esp, 8
test eax, eax
je short loc_51771f
mov ecx, dword ptr [eax + 018h]
shr ecx, 1
test cl, 1
je short loc_5176ba
test dword ptr [esi + 046Ch], 04000000h
je short loc_51771f
loc_5176ba:
cmp dword ptr [eax], 0
je short loc_51771f
mov eax, dword ptr [esi + 014h]
test eax, eax
lea edx, [eax + 030h]
jne short loc_5176cc
lea edx, [esi + 4]
loc_5176cc:
mov eax, dword ptr [esi + 071Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_5176de
lea eax, [ecx + 030h]
jmp short loc_5176e1
loc_5176de:
add eax, 4
loc_5176e1:
push edx
push eax
lea edx, [esp + 018h]
push edx
call near ptr CVector__Sub
fld dword ptr [esp + 01Ch]
fchs
add esp, 0Ch
fld dword ptr [esp + 014h]
fpatan
mov ecx, esi
fst dword ptr [esp + 02Ch]
fst dword ptr [esi + 055Ch]
fstp dword ptr [esi + 0558h]
mov eax, dword ptr [esp + 02Ch]
push eax
call near ptr _ZN10CPlaceable10SetHeadingEf
mov ecx, esi
call near ptr CEntity__updateRwMatrix
loc_51771f:
pop edi
pop esi
pop ebp
pop ebx
add esp, 018h
ret 010h
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
