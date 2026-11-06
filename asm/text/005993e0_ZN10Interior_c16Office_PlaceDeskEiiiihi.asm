.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h:near
extern _ZN10Interior_c14SetTilesStatusEiiiiih:near
extern _ZN10Interior_c15AddInteriorInfoEiffiP7CEntity:near
extern _ZN18FurnitureManager_c12GetFurnitureEiish:near
extern g_furnitureMan:byte
extern unk_858b8c:byte
public _ZN10Interior_c16Office_PlaceDeskEiiiihi
public loc_599411
public loc_59941d
public loc_599484
public loc_59949a
public loc_5994af
public loc_5994bb
public loc_59951b
public loc_59952f
public loc_599540
public loc_59954f
public loc_599553
public loc_599596
.text segment byte public use32 'CODE'
_ZN10Interior_c16Office_PlaceDeskEiiiihi:
sub esp, 0Ch
mov eax, dword ptr [esp + 018h]
push ebx
mov ebx, dword ptr [esp + 014h]
push ebp
mov ebp, dword ptr [esp + 01Ch]
push esi
lea esi, [eax - 2]
and esi, 3
cmp eax, 2
push edi
mov edi, ecx
mov dword ptr [esp + 010h], ebx
mov dword ptr [esp + 020h], ebp
jne short loc_599411
lea eax, [ebp + 1]
mov dword ptr [esp + 020h], eax
jmp short loc_59941d
loc_599411:
cmp eax, 1
jne short loc_59941d
lea ecx, [ebx + 1]
mov dword ptr [esp + 010h], ecx
loc_59941d:
mov edx, dword ptr [edi + 014h]
mov ecx, dword ptr [esp + 034h]
xor eax, eax
mov al, byte ptr [edx + 01Fh]
push eax
push ecx
push 0
push 1
mov ecx, offset g_furnitureMan
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
push 0
lea edx, [esp + 018h]
push edx
mov edx, dword ptr [esp + 028h]
lea ecx, [esp + 020h]
push ecx
mov ecx, dword ptr [esp + 01Ch]
push esi
push 1
push 0
push edx
push ecx
push eax
mov ecx, edi
call near ptr _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h
test eax, eax
je near ptr loc_599596
mov eax, dword ptr [esp + 028h]
cmp eax, 2
mov dword ptr [esp + 020h], ebx
mov dword ptr [esp + 024h], ebp
mov dword ptr [esp + 010h], ebx
mov dword ptr [esp + 034h], ebp
jne short loc_599484
inc ebx
mov dword ptr [esp + 020h], ebx
jmp short loc_5994bb
loc_599484:
test eax, eax
jne short loc_59949a
inc ebp
lea edx, [ebx + 1]
mov dword ptr [esp + 024h], ebp
mov dword ptr [esp + 034h], ebp
mov dword ptr [esp + 010h], edx
jmp short loc_5994bb
loc_59949a:
cmp eax, 3
jne short loc_5994af
inc ebp
inc ebx
mov dword ptr [esp + 024h], ebp
mov dword ptr [esp + 020h], ebx
mov dword ptr [esp + 010h], ebx
jmp short loc_5994bb
loc_5994af:
cmp eax, 1
jne short loc_5994bb
lea eax, [ebp + 1]
mov dword ptr [esp + 034h], eax
loc_5994bb:
mov ecx, dword ptr [edi + 014h]
movsx ax, byte ptr [edi + 0792h]
xor edx, edx
mov dl, byte ptr [ecx + 01Fh]
mov ecx, offset g_furnitureMan
push edx
push eax
push 1
push 1
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
push 1
lea ecx, [esp + 018h]
push ecx
lea edx, [esp + 020h]
push edx
push esi
push 1
push 0
push ebp
push ebx
push eax
mov ecx, edi
call near ptr _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h
fild dword ptr [esp + 020h]
cmp esi, 2
fstp dword ptr [esp + 020h]
fild dword ptr [esp + 024h]
fstp dword ptr [esp + 028h]
jne short loc_59951b
fld dword ptr [esp + 028h]
fadd dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 028h]
jmp short loc_599553
loc_59951b:
test esi, esi
jne short loc_59952f
fld dword ptr [esp + 028h]
fsub dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 028h]
jmp short loc_599553
loc_59952f:
cmp esi, 3
jne short loc_599540
fld dword ptr [esp + 020h]
fsub dword ptr ds:[unk_858b8c]
jmp short loc_59954f
loc_599540:
cmp esi, 1
jne short loc_599553
fld dword ptr [esp + 020h]
fadd dword ptr ds:[unk_858b8c]
loc_59954f:
fstp dword ptr [esp + 020h]
loc_599553:
mov ecx, dword ptr [esp + 020h]
push eax
mov eax, dword ptr [esp + 02Ch]
add esi, -2
and esi, 3
push esi
push eax
push ecx
push 6
mov ecx, edi
call near ptr _ZN10Interior_c15AddInteriorInfoEiffiP7CEntity
mov edx, dword ptr [esp + 034h]
mov eax, dword ptr [esp + 010h]
push 1
push 2
push 1
push 1
push edx
push eax
mov ecx, edi
call near ptr _ZN10Interior_c14SetTilesStatusEiiiiih
pop edi
pop esi
pop ebp
mov eax, 2
pop ebx
add esp, 0Ch
ret 018h
loc_599596:
pop edi
pop esi
pop ebp
mov eax, 1
pop ebx
add esp, 0Ch
ret 018h
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
