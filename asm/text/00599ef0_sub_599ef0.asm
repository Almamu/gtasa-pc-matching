.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h:near
extern _ZN10Interior_c14SetTilesStatusEiiiiih:near
extern _ZN18FurnitureManager_c12GetFurnitureEiish:near
extern __ftol2:near
extern _rand:near
extern g_furnitureMan:byte
extern unk_858b14:byte
extern unk_858b90:byte
public sub_599ef0
public loc_599fb4
public loc_59a005
.text segment byte public use32 'CODE'
sub_599ef0:
sub esp, 0Ch
push ebx
push ebp
push esi
mov esi, ecx
mov eax, dword ptr [esi + 014h]
xor ecx, ecx
mov cl, byte ptr [eax + 01Fh]
push edi
push ecx
push -1
push 0Ch
push 0
mov ecx, offset g_furnitureMan
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
mov edx, dword ptr [esi + 014h]
mov ebx, eax
xor eax, eax
mov al, byte ptr [edx + 01Fh]
mov ecx, offset g_furnitureMan
push eax
push -1
push 0Dh
push 0
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
mov ebp, eax
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_858b90]
call near ptr __ftol2
mov dword ptr [esp + 018h], eax
mov al, byte ptr [esp + 020h]
test al, al
push 0
je short loc_599fb4
mov ecx, dword ptr [esi + 014h]
movsx edi, byte ptr [ecx + 5]
lea edx, [esp + 018h]
push edx
lea eax, [esp + 018h]
push eax
push 0
push 1
push 0
push 1
sub edi, 5
push edi
push ebx
mov ecx, esi
call near ptr _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h
mov ecx, dword ptr [esp + 010h]
push 0
push 2
push 1
inc ecx
push ecx
push 0
lea edx, [edi - 1]
push edx
mov ecx, esi
call near ptr _ZN10Interior_c14SetTilesStatusEiiiiih
push 1
lea eax, [esp + 018h]
push eax
mov eax, dword ptr [esi + 014h]
lea ecx, [esp + 018h]
push ecx
movsx ecx, byte ptr [eax + 5]
inc ecx
jmp short loc_59a005
loc_599fb4:
mov edx, dword ptr [esi + 014h]
movsx edi, byte ptr [edx + 5]
lea eax, [esp + 018h]
push eax
lea ecx, [esp + 018h]
push ecx
push 0
push 1
push 0
push 1
add edi, 2
push edi
push ebx
mov ecx, esi
call near ptr _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h
mov edx, dword ptr [esp + 010h]
push 0
push 2
push 1
inc edx
push edx
push 0
push edi
mov ecx, esi
call near ptr _ZN10Interior_c14SetTilesStatusEiiiiih
push 1
lea eax, [esp + 018h]
push eax
mov eax, dword ptr [esi + 014h]
lea ecx, [esp + 018h]
push ecx
movsx ecx, byte ptr [eax + 5]
sub ecx, 2
loc_59a005:
mov edx, dword ptr [esp + 024h]
push edx
push 1
push 0
push 0
push ecx
mov ecx, esi
push ebp
call near ptr _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h
lea eax, [edi + 2]
pop edi
pop esi
pop ebp
pop ebx
add esp, 0Ch
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
