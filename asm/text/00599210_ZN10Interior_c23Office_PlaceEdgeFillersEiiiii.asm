.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h:near
extern _ZN10Interior_c15AddInteriorInfoEiffiP7CEntity:near
extern _ZN18FurnitureManager_c12GetFurnitureEiish:near
extern __ftol2:near
extern _rand:near
extern g_furnitureMan:byte
extern random:near
extern sub_591920:near
extern unk_858628:byte
extern unk_858b14:byte
extern unk_bb3dc8:byte
public _ZN10Interior_c23Office_PlaceEdgeFillersEiiiii
public loc_599252
public loc_599257
public loc_59928a
public loc_599297
public loc_59929f
public loc_5992a5
public loc_5992a9
public loc_59930c
public loc_599318
public loc_59933c
public loc_599386
public loc_599395
public loc_5993a3
public loc_5993af
.text segment byte public use32 'CODE'
_ZN10Interior_c23Office_PlaceEdgeFillersEiiiii:
sub esp, 0Ch
push ebx
push ebp
push esi
push edi
mov edi, ecx
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_858628]
call near ptr __ftol2
mov ebx, dword ptr [esp + 02Ch]
cmp ebx, 2
mov dword ptr [esp + 010h], eax
je short loc_599252
test ebx, ebx
mov eax, 2
jne short loc_599257
loc_599252:
mov eax, 1
loc_599257:
mov ebp, dword ptr [esp + 028h]
mov esi, dword ptr [esp + 024h]
push 1
push eax
push ebp
push esi
mov ecx, edi
call near ptr sub_591920
cmp eax, 1
jl near ptr loc_599386
cmp ebx, 2
mov dword ptr [esp + 028h], esi
mov dword ptr [esp + 02Ch], ebp
jne short loc_59928a
lea eax, [ebp + 1]
mov dword ptr [esp + 02Ch], eax
jmp short loc_5992a9
loc_59928a:
test ebx, ebx
jne short loc_599297
lea ecx, [ebp - 1]
mov dword ptr [esp + 02Ch], ecx
jmp short loc_5992a9
loc_599297:
cmp ebx, 3
jne short loc_59929f
dec esi
jmp short loc_5992a5
loc_59929f:
cmp ebx, 1
jne short loc_5992a9
inc esi
loc_5992a5:
mov dword ptr [esp + 028h], esi
loc_5992a9:
mov eax, dword ptr [esp + 020h]
cmp eax, -1
jne near ptr loc_599395
mov eax, dword ptr [esp + 010h]
cmp eax, 05Ah
jle short loc_599318
mov cl, byte ptr ds:[unk_bb3dc8]
test cl, cl
jne short loc_599318
mov edx, dword ptr [edi + 014h]
xor eax, eax
mov al, byte ptr [edx + 01Fh]
mov ecx, offset g_furnitureMan
push eax
push -1
push 2
push 1
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
mov esi, eax
test esi, esi
je short loc_59930c
fild dword ptr [esp + 02Ch]
push 0
lea ecx, [ebx - 2]
and ecx, 3
push ecx
sub esp, 8
fstp dword ptr [esp + 4]
mov ecx, edi
fild dword ptr [esp + 038h]
fstp dword ptr [esp]
push 7
call near ptr _ZN10Interior_c15AddInteriorInfoEiffiP7CEntity
loc_59930c:
mov byte ptr ds:[unk_bb3dc8], 1
jmp near ptr loc_5993af
loc_599318:
cmp eax, 04Bh
jle short loc_59933c
push 5
push 0
call near ptr random
mov edx, dword ptr [edi + 014h]
add esp, 8
mov ebx, eax
xor eax, eax
mov al, byte ptr [edx + 01Fh]
push eax
push -1
push 0
push 8
jmp short loc_5993a3
loc_59933c:
cmp eax, 019h
jle short loc_599386
mov ecx, dword ptr [edi + 014h]
xor edx, edx
mov dl, byte ptr [ecx + 01Fh]
mov ecx, offset g_furnitureMan
push edx
push -1
push 3
push 1
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
mov esi, eax
test esi, esi
je short loc_5993af
fild dword ptr [esp + 02Ch]
push 0
lea eax, [ebx - 2]
and eax, 3
push eax
sub esp, 8
fstp dword ptr [esp + 4]
mov ecx, edi
fild dword ptr [esp + 038h]
fstp dword ptr [esp]
push 7
call near ptr _ZN10Interior_c15AddInteriorInfoEiffiP7CEntity
jmp short loc_5993af
loc_599386:
pop edi
pop esi
pop ebp
mov eax, 1
pop ebx
add esp, 0Ch
ret 014h
loc_599395:
mov ecx, dword ptr [edi + 014h]
xor edx, edx
mov dl, byte ptr [ecx + 01Fh]
push edx
push -1
push eax
push 1
loc_5993a3:
mov ecx, offset g_furnitureMan
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
mov esi, eax
loc_5993af:
mov edx, dword ptr [esp + 024h]
push 0
lea eax, [esp + 01Ch]
push eax
lea ecx, [esp + 01Ch]
push ecx
push ebx
push 1
push 0
push ebp
push edx
push esi
mov ecx, edi
call near ptr _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h
mov eax, dword ptr [esp + 014h]
pop edi
pop esi
pop ebp
pop ebx
add esp, 0Ch
ret 014h
db 090h,090h,090h,090h
.text ends
end
