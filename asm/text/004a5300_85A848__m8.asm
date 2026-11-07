.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RwV3dNormalize:near
extern _Z11RwV3dLengthPK5RwV3d:near
extern _ZN16FxInterpInfo32_c6GetValEPff:near
extern _rand:near
extern fOne:byte
extern fZero:byte
extern unk_85a7d0:byte
public _ZN13FxInfoNoise_c8GetValueEffffhPv
public loc_4a5314
public loc_4a5320
public loc_4a5427
.text segment byte public use32 'CODE'
_ZN13FxInfoNoise_c8GetValueEffffhPv:
mov al, byte ptr [ecx + 6]
sub esp, 04Ch
test al, al
je short loc_4a5314
mov eax, dword ptr [esp + 054h]
mov dword ptr [esp + 054h], eax
jmp short loc_4a5320
loc_4a5314:
fld dword ptr [esp + 050h]
fdiv dword ptr [esp + 05Ch]
fstp dword ptr [esp + 054h]
loc_4a5320:
mov edx, dword ptr [esp + 054h]
push esi
push edi
push edx
lea eax, [esp + 018h]
push eax
add ecx, 8
call near ptr _ZN16FxInterpInfo32_c6GetValEPff
call near ptr _rand
cdq
mov ecx, 02710h
idiv ecx
mov dword ptr [esp + 05Ch], edx
fild dword ptr [esp + 05Ch]
fmul dword ptr ds:[unk_85a7d0]
fsub dword ptr ds:[fOne]
fstp dword ptr [esp + 8]
call near ptr _rand
cdq
mov ecx, 02710h
idiv ecx
mov dword ptr [esp + 05Ch], edx
fild dword ptr [esp + 05Ch]
fmul dword ptr ds:[unk_85a7d0]
fsub dword ptr ds:[fOne]
fstp dword ptr [esp + 0Ch]
call near ptr _rand
cdq
mov ecx, 02710h
idiv ecx
lea eax, [esp + 8]
mov dword ptr [esp + 05Ch], edx
fild dword ptr [esp + 05Ch]
lea edx, [esp + 8]
push edx
push eax
fmul dword ptr ds:[unk_85a7d0]
fsub dword ptr ds:[fOne]
fstp dword ptr [esp + 018h]
call near ptr _RwV3dNormalize
fstp st(0)
fld dword ptr [esp + 01Ch]
mov esi, dword ptr [esp + 074h]
fmul dword ptr [esp + 068h]
lea edi, [esi + 0Ch]
fld dword ptr [esp + 010h]
push edi
fmul st(0), st(1)
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 018h]
fmul st(0), st(1)
fstp dword ptr [esp + 018h]
fmul dword ptr [esp + 01Ch]
fstp dword ptr [esp + 01Ch]
call near ptr _Z11RwV3dLengthPK5RwV3d
fstp dword ptr [esp + 068h]
fld dword ptr [esp + 014h]
push edi
fadd dword ptr [edi]
fstp dword ptr [edi]
fld dword ptr [esp + 01Ch]
fadd dword ptr [esi + 010h]
fstp dword ptr [esi + 010h]
fld dword ptr [esp + 020h]
fadd dword ptr [esi + 014h]
fstp dword ptr [esi + 014h]
call near ptr _Z11RwV3dLengthPK5RwV3d
fcomp dword ptr ds:[fZero]
add esp, 010h
fnstsw ax
test ah, 041h
jne short loc_4a5427
push edi
push edi
call near ptr _RwV3dNormalize
fstp st(0)
add esp, 8
loc_4a5427:
fld dword ptr [esp + 05Ch]
fmul dword ptr [edi]
fstp dword ptr [edi]
fld dword ptr [esp + 05Ch]
pop edi
fmul dword ptr [esi + 010h]
fstp dword ptr [esi + 010h]
fld dword ptr [esp + 058h]
fmul dword ptr [esi + 014h]
fstp dword ptr [esi + 014h]
pop esi
add esp, 04Ch
ret 018h
db 090h,090h,090h,090h,090h
.text ends
end
