.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10Interior_c11PlaceObjectEhP11Furniture_cffff:near
extern _ZN10Interior_c15AddInteriorInfoEiffiP7CEntity:near
extern _ZN18FurnitureManager_c12GetFurnitureEiish:near
extern _rand:near
extern fOne:byte
extern g_furnitureMan:byte
extern unk_858b8c:byte
extern unk_858ca0:byte
extern unk_858cb4:byte
extern unk_85991c:byte
public sub_597240
public loc_59729e
public loc_5972eb
public loc_597320
public loc_597377
public loc_597380
public loc_597389
public loc_5973f3
public loc_5973fd
.text segment byte public use32 'CODE'
sub_597240:
sub esp, 010h
mov eax, dword ptr [esp + 014h]
push esi
mov esi, ecx
mov ecx, eax
and ecx, 3
test eax, eax
mov dword ptr [esp + 010h], ecx
jne short loc_59729e
mov edx, dword ptr [esi + 014h]
movzx eax, byte ptr [edx + 3]
mov dword ptr [esp + 018h], eax
push 0
push -1
fild dword ptr [esp + 020h]
push ecx
fld dword ptr ds:[unk_858b8c]
mov dword ptr [esp + 010h], 03F000000h
mov dword ptr [esp + 018h], 03FC00000h
fsubr st(0), st(1)
fst dword ptr [esp + 024h]
fstp dword ptr [esp + 014h]
fsub dword ptr ds:[unk_858ca0]
fstp dword ptr [esp]
push 03F800000h
jmp near ptr loc_597380
loc_59729e:
cmp eax, 2
jne short loc_5972eb
mov ecx, dword ptr [esi + 014h]
movzx edx, byte ptr [ecx + 2]
mov dword ptr [esp + 018h], edx
push 0
push -1
fild dword ptr [esp + 020h]
push 03F800000h
fld dword ptr ds:[unk_858b8c]
mov dword ptr [esp + 024h], 03F000000h
mov dword ptr [esp + 014h], 03F000000h
fsubr st(0), st(1)
push ecx
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 014h]
fsub dword ptr ds:[fOne]
fstp dword ptr [esp + 01Ch]
jmp near ptr loc_597377
loc_5972eb:
cmp eax, 1
jne short loc_597320
push 0
push -1
push 03F800000h
mov dword ptr [esp + 010h], 03F000000h
mov dword ptr [esp + 018h], 03F000000h
mov dword ptr [esp + 024h], 03F000000h
mov dword ptr [esp + 014h], 03FC00000h
push 03F800000h
jmp short loc_597380
loc_597320:
cmp eax, 3
jne short loc_597389
mov eax, dword ptr [esi + 014h]
movzx ecx, byte ptr [eax + 2]
movzx edx, byte ptr [eax + 3]
mov dword ptr [esp + 018h], ecx
push 0
push -1
fild dword ptr [esp + 020h]
mov dword ptr [esp + 020h], edx
fld dword ptr ds:[unk_858b8c]
sub esp, 8
fsubr st(0), st(1)
fst dword ptr [esp + 014h]
fstp dword ptr [esp + 01Ch]
fild dword ptr [esp + 028h]
fld dword ptr ds:[unk_858b8c]
fsubr st(0), st(1)
fst dword ptr [esp + 028h]
fsub dword ptr ds:[fOne]
fstp dword ptr [esp + 018h]
fsub dword ptr ds:[unk_858ca0]
fstp dword ptr [esp + 4]
loc_597377:
fsub dword ptr ds:[unk_858ca0]
fstp dword ptr [esp]
loc_597380:
mov ecx, esi
push 0
call near ptr _ZN10Interior_c15AddInteriorInfoEiffiP7CEntity
loc_597389:
mov eax, dword ptr [esi + 014h]
xor ecx, ecx
mov cl, byte ptr [eax + 01Fh]
push ecx
push -1
push 3
push 2
mov ecx, offset g_furnitureMan
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
fild dword ptr [esp + 010h]
mov edx, dword ptr [esp + 018h]
push ecx
fmul dword ptr ds:[unk_85991c]
mov ecx, dword ptr [esp + 8]
fst dword ptr [esp + 014h]
fadd dword ptr ds:[unk_858cb4]
fstp dword ptr [esp]
push 03F000000h
push edx
push ecx
push eax
push 1
mov ecx, esi
call near ptr _ZN10Interior_c11PlaceObjectEhP11Furniture_cffff
call near ptr _rand
cmp eax, 03FFFh
mov edx, dword ptr [esi + 014h]
mov ecx, offset g_furnitureMan
jge short loc_5973f3
xor eax, eax
mov al, byte ptr [edx + 01Fh]
push eax
push -1
push 7
jmp short loc_5973fd
loc_5973f3:
xor eax, eax
mov al, byte ptr [edx + 01Fh]
push eax
push -1
push 9
loc_5973fd:
push 2
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
mov ecx, dword ptr [esp + 010h]
mov edx, dword ptr [esp + 8]
push ecx
mov ecx, dword ptr [esp + 010h]
push 03F000000h
push edx
push ecx
push eax
mov ecx, esi
push 1
call near ptr _ZN10Interior_c11PlaceObjectEhP11Furniture_cffff
pop esi
add esp, 010h
ret 010h
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
