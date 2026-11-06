.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern fMinusOne:byte
extern fZero:byte
extern unk_8ac258:byte
extern unk_8ac25c:byte
extern unk_8ac260:byte
public sub_4d7f60
public loc_4d7fbe
public loc_4d7fc8
public loc_4d7fe3
.text segment byte public use32 'CODE'
sub_4d7f60:
sub esp, 0Ch
mov eax, dword ptr [esp + 010h]
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
db 089h,04Ch,024h,00h ; mov dword ptr [esp], ecx
db 08Dh,04Ch,024h,00h ; lea ecx, [esp]
mov dword ptr [esp + 4], edx
mov dword ptr [esp + 8], eax
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 8]
db 0D8h,044h,024h,00h ; fadd dword ptr [esp]
fmul dword ptr ds:[fZero]
fadd dword ptr [esp + 4]
fstp dword ptr [esp + 010h]
fld dword ptr ds:[unk_8ac258]
fcomp dword ptr ds:[fMinusOne]
fnstsw ax
test ah, 044h
jnp short loc_4d7fbe
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_8ac258]
fnstsw ax
test ah, 1
jne short loc_4d7fc8
loc_4d7fbe:
fld dword ptr ds:[fZero]
add esp, 0Ch
ret
loc_4d7fc8:
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_8ac25c]
fnstsw ax
test ah, 041h
jp short loc_4d7fe3
fld dword ptr ds:[unk_8ac260]
add esp, 0Ch
ret
loc_4d7fe3:
fld dword ptr ds:[unk_8ac258]
fsub dword ptr [esp + 010h]
fld dword ptr ds:[unk_8ac258]
fsub dword ptr ds:[unk_8ac25c]
fdivp st(1), st(0)
fmul dword ptr ds:[unk_8ac260]
add esp, 0Ch
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
