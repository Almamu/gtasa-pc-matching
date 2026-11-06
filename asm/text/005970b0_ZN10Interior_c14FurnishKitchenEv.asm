.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h:near
extern _ZN10Interior_c14SetTilesStatusEiiiiih:near
extern _ZN10Interior_c9AddGotoPtEiiff:near
extern _ZN18FurnitureManager_c11GetRandomIdEiih:near
extern _ZN18FurnitureManager_c12GetFurnitureEiish:near
extern __ftol2:near
extern g_furnitureMan:byte
extern sub_596930:near
extern unk_858b8c:byte
public _ZN10Interior_c14FurnishKitchenEv
public loc_5970f0
public loc_597118
public loc_597120
public loc_597148
.text segment byte public use32 'CODE'
_ZN10Interior_c14FurnishKitchenEv:
sub esp, 0Ch
push ebx
push ebp
push esi
push edi
push 0
mov esi, ecx
mov eax, dword ptr [esi + 014h]
movsx ecx, byte ptr [eax + 5]
push 7
push 1
push 2
dec ecx
push 0
push ecx
mov ecx, esi
call near ptr _ZN10Interior_c14SetTilesStatusEiiiiih
mov eax, dword ptr [esi + 014h]
movzx edi, byte ptr [eax + 2]
movzx ebx, byte ptr [eax + 3]
sub edi, 2
mov ebp, 1
sub ebx, 2
cmp edi, ebp
jl short loc_597118
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_5970f0:
push 0
push 3
push 1
push 1
push ebx
push ebp
mov ecx, esi
call near ptr _ZN10Interior_c14SetTilesStatusEiiiiih
push 0
push 3
push 1
push 1
push 0
push ebp
mov ecx, esi
call near ptr _ZN10Interior_c14SetTilesStatusEiiiiih
inc ebp
cmp ebp, edi
jle short loc_5970f0
loc_597118:
xor ebp, ebp
test ebx, ebx
jl short loc_597148
mov edi, edi
loc_597120:
push 0
push 3
push 1
push 1
push ebp
push 1
mov ecx, esi
call near ptr _ZN10Interior_c14SetTilesStatusEiiiiih
push 0
push 3
push 1
push 1
push ebp
push edi
mov ecx, esi
call near ptr _ZN10Interior_c14SetTilesStatusEiiiiih
inc ebp
cmp ebp, ebx
jle short loc_597120
loc_597148:
push 0
push 0
push 1
push 1
mov ecx, esi
call near ptr _ZN10Interior_c9AddGotoPtEiiff
push 0
push 0
push ebx
push 1
mov ecx, esi
call near ptr _ZN10Interior_c9AddGotoPtEiiff
push 0
push 0
push 1
push edi
mov ecx, esi
call near ptr _ZN10Interior_c9AddGotoPtEiiff
push 0
push 0
push ebx
push edi
mov ecx, esi
call near ptr _ZN10Interior_c9AddGotoPtEiiff
mov edx, dword ptr [esi + 014h]
xor eax, eax
mov al, byte ptr [edx + 01Fh]
mov ecx, offset g_furnitureMan
push eax
push 0
push 4
call near ptr _ZN18FurnitureManager_c11GetRandomIdEiih
mov ecx, esi
mov byte ptr [esi + 0791h], al
call near ptr sub_596930
mov ecx, dword ptr [esi + 014h]
xor edx, edx
mov dl, byte ptr [ecx + 01Fh]
mov ecx, offset g_furnitureMan
push edx
push -1
push 1
push 8
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
mov ebx, dword ptr [esi + 014h]
movzx edx, byte ptr [ebx + 3]
push 0
mov edi, eax
lea eax, [esp + 018h]
push eax
movzx eax, byte ptr [edi + 0Dh]
mov dword ptr [esp + 018h], edx
lea ecx, [esp + 020h]
push ecx
fild dword ptr [esp + 01Ch]
mov dword ptr [esp + 01Ch], eax
push 0
push 0
fmul dword ptr ds:[unk_858b8c]
push 0
fild dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858b8c]
fsubp st(1), st(0)
call near ptr __ftol2
movzx ecx, byte ptr [ebx + 2]
movzx edx, byte ptr [edi + 0Ch]
mov dword ptr [esp + 028h], ecx
push eax
fild dword ptr [esp + 02Ch]
mov dword ptr [esp + 02Ch], edx
fmul dword ptr ds:[unk_858b8c]
fild dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_858b8c]
fsubp st(1), st(0)
call near ptr __ftol2
push eax
push edi
mov ecx, esi
call near ptr _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h
pop edi
pop esi
pop ebp
pop ebx
add esp, 0Ch
ret
db 090h,090h,090h,090h
.text ends
end
