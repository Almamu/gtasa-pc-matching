.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RwV3dNormalize:near
extern _ZN16FxInterpInfo32_c6GetValEPff:near
extern _rand:near
extern fOne:byte
extern unk_85a7d0:byte
public _ZN14FxInfoJitter_c8GetValueEffffhPv
public loc_4a5bc4
public loc_4a5bd0
.text segment byte public use32 'CODE'
_ZN14FxInfoJitter_c8GetValueEffffhPv:
mov al, byte ptr [ecx + 6]
sub esp, 04Ch
test al, al
je short loc_4a5bc4
mov eax, dword ptr [esp + 054h]
mov dword ptr [esp + 054h], eax
jmp short loc_4a5bd0
loc_4a5bc4:
fld dword ptr [esp + 050h]
fdiv dword ptr [esp + 05Ch]
fstp dword ptr [esp + 054h]
loc_4a5bd0:
mov edx, dword ptr [esp + 054h]
push edx
lea eax, [esp + 010h]
push eax
add ecx, 8
call near ptr _ZN16FxInterpInfo32_c6GetValEPff
call near ptr _rand
cdq
mov ecx, 02710h
idiv ecx
mov dword ptr [esp + 054h], edx
fild dword ptr [esp + 054h]
fmul dword ptr ds:[unk_85a7d0]
fsub dword ptr ds:[fOne]
db 0D9h,05Ch,024h,00h ; fstp dword ptr [esp]
call near ptr _rand
cdq
mov ecx, 02710h
idiv ecx
mov dword ptr [esp + 054h], edx
fild dword ptr [esp + 054h]
fmul dword ptr ds:[unk_85a7d0]
fsub dword ptr ds:[fOne]
fstp dword ptr [esp + 4]
call near ptr _rand
cdq
mov ecx, 02710h
idiv ecx
db 08Dh,044h,024h,00h ; lea eax, [esp]
mov dword ptr [esp + 054h], edx
fild dword ptr [esp + 054h]
db 08Dh,054h,024h,00h ; lea edx, [esp]
push edx
push eax
fmul dword ptr ds:[unk_85a7d0]
fsub dword ptr ds:[fOne]
fstp dword ptr [esp + 010h]
call near ptr _RwV3dNormalize
fstp st(0)
fld dword ptr [esp + 014h]
mov eax, dword ptr [esp + 06Ch]
fmul dword ptr [esp + 060h]
fld dword ptr [esp + 8]
fmul st(0), st(1)
fld st(1)
fmul dword ptr [esp + 0Ch]
fstp dword ptr [esp + 0Ch]
fxch st(1)
fmul dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
fadd dword ptr [eax]
fstp dword ptr [eax]
fld dword ptr [esp + 0Ch]
fadd dword ptr [eax + 4]
fstp dword ptr [eax + 4]
fld dword ptr [esp + 010h]
fadd dword ptr [eax + 8]
fstp dword ptr [eax + 8]
add esp, 054h
ret 018h
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
