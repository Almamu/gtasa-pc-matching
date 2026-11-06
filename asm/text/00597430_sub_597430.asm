.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10Interior_c11PlaceObjectEhP11Furniture_cffff:near
extern _ZN18FurnitureManager_c12GetFurnitureEiish:near
extern g_furnitureMan:byte
extern unk_858b8c:byte
extern unk_85991c:byte
public sub_597430
public loc_597464
public loc_597474
public loc_597482
.text segment byte public use32 'CODE'
sub_597430:
push ecx
fild dword ptr [esp + 0Ch]
mov eax, dword ptr [esp + 8]
push esi
mov esi, ecx
fstp dword ptr [esp + 010h]
mov ecx, eax
fild dword ptr [esp + 014h]
and ecx, 3
test eax, eax
mov dword ptr [esp + 4], ecx
fstp dword ptr [esp + 0Ch]
je short loc_597474
cmp eax, 2
je short loc_597474
cmp eax, 1
je short loc_597464
cmp eax, 3
jne short loc_597482
loc_597464:
fld dword ptr [esp + 0Ch]
fadd dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 0Ch]
jmp short loc_597482
loc_597474:
fld dword ptr [esp + 010h]
fadd dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 010h]
loc_597482:
mov edx, dword ptr [esi + 014h]
xor eax, eax
mov al, byte ptr [edx + 01Fh]
mov ecx, offset g_furnitureMan
push eax
push -1
push 8
push 2
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
fild dword ptr [esp + 4]
push ecx
mov ecx, esi
fmul dword ptr ds:[unk_85991c]
fstp dword ptr [esp]
push 03F000000h
fld dword ptr [esp + 014h]
sub esp, 8
fadd dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 4]
fld dword ptr [esp + 020h]
fadd dword ptr ds:[unk_858b8c]
fstp dword ptr [esp]
push eax
push 1
call near ptr _ZN10Interior_c11PlaceObjectEhP11Furniture_cffff
pop esi
pop ecx
ret 010h
db 090h,090h,090h,090h,090h
.text ends
end
