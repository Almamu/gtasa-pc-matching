.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h:near
extern _ZN18FurnitureManager_c12GetFurnitureEiish:near
extern g_furnitureMan:byte
public sub_599bb0
public loc_599c09
public loc_599c49
public loc_599cd0
public loc_599cfa
public loc_599d29
public loc_599d60
public loc_599d8a
.text segment byte public use32 'CODE'
sub_599bb0:
sub esp, 8
push ebx
mov ebx, dword ptr [esp + 01Ch]
cmp ebx, 2
push ebp
push esi
push edi
mov esi, ecx
je short loc_599c09
cmp ebx, 3
je short loc_599c09
mov eax, dword ptr [esi + 014h]
mov edi, dword ptr [esp + 01Ch]
movsx edx, byte ptr [esi + 0790h]
xor ecx, ecx
mov cl, byte ptr [eax + 01Fh]
push ecx
push -1
push edi
push edx
mov ecx, offset g_furnitureMan
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
mov ebp, eax
mov eax, dword ptr [esi + 014h]
xor ecx, ecx
mov cl, byte ptr [eax + 01Fh]
xor edx, edx
mov dx, word ptr [ebp + 0Ah]
lea eax, [edi + 1]
push ecx
movsx ecx, byte ptr [esi + 0790h]
push edx
push eax
push ecx
jmp short loc_599c49
loc_599c09:
mov edx, dword ptr [esi + 014h]
mov edi, dword ptr [esp + 01Ch]
xor eax, eax
mov al, byte ptr [edx + 01Fh]
movsx edx, byte ptr [esi + 0790h]
lea ecx, [edi + 1]
push eax
push -1
push ecx
push edx
mov ecx, offset g_furnitureMan
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
mov ebp, eax
mov eax, dword ptr [esi + 014h]
xor ecx, ecx
mov cl, byte ptr [eax + 01Fh]
movsx eax, byte ptr [esi + 0790h]
xor edx, edx
mov dx, word ptr [ebp + 0Ah]
push ecx
push edx
push edi
push eax
loc_599c49:
mov ecx, offset g_furnitureMan
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
mov ecx, dword ptr [esi + 014h]
xor edx, edx
mov dl, byte ptr [ecx + 01Fh]
movsx ecx, byte ptr [esi + 0790h]
mov dword ptr [esp + 010h], eax
xor eax, eax
mov ax, word ptr [ebp + 0Ah]
push edx
add edi, 2
push eax
push edi
push ecx
mov ecx, offset g_furnitureMan
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
cmp ebx, 2
mov dword ptr [esp + 014h], eax
je near ptr loc_599d29
test ebx, ebx
je near ptr loc_599d29
mov edi, dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 020h]
push 0
lea edx, [esp + 020h]
push edx
lea eax, [esp + 030h]
push eax
push ebx
push 1
push 0
push edi
push ecx
push ebp
mov ecx, esi
call near ptr _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h
mov eax, dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 01Ch]
add eax, -2
add edi, edx
test eax, eax
jle short loc_599cfa
mov ebp, eax
jmp short loc_599cd0
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_599cd0:
mov ecx, dword ptr [esp + 020h]
push 0
lea edx, [esp + 020h]
push edx
mov edx, dword ptr [esp + 01Ch]
lea eax, [esp + 030h]
push eax
push ebx
push 1
push 0
push edi
push ecx
push edx
mov ecx, esi
call near ptr _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h
add edi, dword ptr [esp + 01Ch]
dec ebp
jne short loc_599cd0
loc_599cfa:
mov edx, dword ptr [esp + 020h]
push 0
lea eax, [esp + 020h]
push eax
mov eax, dword ptr [esp + 018h]
lea ecx, [esp + 030h]
push ecx
push ebx
push 1
push 0
push edi
push edx
push eax
mov ecx, esi
call near ptr _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 8
ret 014h
loc_599d29:
mov eax, dword ptr [esp + 024h]
mov edi, dword ptr [esp + 020h]
push 0
lea ecx, [esp + 020h]
push ecx
lea edx, [esp + 030h]
push edx
push ebx
push 1
push 0
push eax
push edi
push ebp
mov ecx, esi
call near ptr _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h
mov eax, dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 028h]
add eax, -2
add edi, edx
test eax, eax
jle short loc_599d8a
mov ebp, eax
nop
loc_599d60:
mov eax, dword ptr [esp + 024h]
push 0
lea ecx, [esp + 020h]
push ecx
mov ecx, dword ptr [esp + 01Ch]
lea edx, [esp + 030h]
push edx
push ebx
push 1
push 0
push eax
push edi
push ecx
mov ecx, esi
call near ptr _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h
add edi, dword ptr [esp + 028h]
dec ebp
jne short loc_599d60
loc_599d8a:
mov ecx, dword ptr [esp + 024h]
push 0
lea edx, [esp + 020h]
push edx
mov edx, dword ptr [esp + 018h]
lea eax, [esp + 030h]
push eax
push ebx
push 1
push 0
push ecx
push edi
push edx
mov ecx, esi
call near ptr _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 8
ret 014h
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
