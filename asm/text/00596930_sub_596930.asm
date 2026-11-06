.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10Interior_c11PlaceObjectEhP11Furniture_cffff:near
extern _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h:near
extern _ZN10Interior_c14SetTilesStatusEiiiiih:near
extern _ZN10Interior_c15AddInteriorInfoEiffiP7CEntity:near
extern _ZN18FurnitureManager_c12GetFurnitureEiish:near
extern __ftol2:near
extern _rand:near
extern fZero:byte
extern g_blendDist_:byte
extern g_furnitureMan:byte
extern random:near
extern sub_593120:near
extern unk_858628:byte
extern unk_858b14:byte
extern unk_858b8c:byte
extern unk_858ce8:byte
extern unk_859b60:byte
extern unk_859ce4:byte
public sub_596930
public loc_5969a5
public loc_5969ca
public loc_5969d9
public loc_5969f2
public loc_596a0f
public loc_596a13
public loc_596a23
public loc_596a3c
public loc_596a52
public loc_596a6b
public loc_596af4
public loc_596b5f
public loc_596c35
public loc_596c83
public loc_596c8c
public loc_596ca0
public loc_596cf3
public loc_596d00
public loc_596d10
public loc_596d67
public loc_596d70
public loc_596dc9
public loc_596e0c
public loc_596e16
public loc_596e90
public loc_596ec7
public loc_596ecc
public loc_596efd
public loc_596f2b
public loc_596f53
public loc_596f55
public loc_596f70
public loc_596fca
public loc_596fd7
public loc_59700b
public loc_597018
public loc_59705e
public loc_5970a0
.text segment byte public use32 'CODE'
sub_596930:
push ebp
mov ebp, esp
and esp, 0FFFFFFF8h
sub esp, 0228h
push ebx
push ebp
push esi
mov esi, ecx
mov eax, dword ptr [esi + 014h]
movsx cx, byte ptr [esi + 0791h]
movzx ebx, byte ptr [eax + 3]
push edi
movzx edi, byte ptr [eax + 2]
movzx eax, byte ptr [eax + 01Fh]
push eax
push ecx
dec edi
push 7
dec ebx
push 4
mov ecx, offset g_furnitureMan
mov dword ptr [esp + 030h], edi
mov dword ptr [esp + 020h], ebx
mov byte ptr [esp + 02Ah], 0
mov byte ptr [esp + 02Bh], 0
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
push 0
mov ebp, eax
lea edx, [esp + 030h]
push edx
lea eax, [esp + 02Ch]
push eax
push 1
push 1
push 0
push ebx
push 0
push ebp
mov ecx, esi
call near ptr _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h
test eax, eax
je short loc_5969a5
mov byte ptr [esp + 01Ah], 1
loc_5969a5:
push 0
lea ecx, [esp + 030h]
push ecx
lea edx, [esp + 02Ch]
push edx
push 0
push 1
push 0
push ebx
push edi
push ebp
mov ecx, esi
call near ptr _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h
test eax, eax
je short loc_5969ca
mov byte ptr [esp + 01Bh], 1
loc_5969ca:
mov ebp, dword ptr [esi + 014h]
mov al, byte ptr [ebp + 7]
mov cl, byte ptr [ebp + 0Dh]
db 03Ah,0C1h ; cmp al, cl
jg short loc_5969d9
mov al, cl
loc_5969d9:
mov cl, byte ptr [ebp + 0Fh]
movsx eax, al
xor edx, edx
test eax, eax
setle dl
dec edx
and edx, eax
mov al, byte ptr [ebp + 9]
db 03Ah,0C1h ; cmp al, cl
jg short loc_5969f2
mov al, cl
loc_5969f2:
movsx eax, al
xor ecx, ecx
test eax, eax
setle cl
dec ecx
and ecx, eax
mov eax, ecx
jle short loc_596a13
test edx, edx
mov dword ptr [esp + 030h], eax
jle short loc_596a0f
mov ebp, edx
jmp short loc_596a3c
loc_596a0f:
xor ebp, ebp
jmp short loc_596a52
loc_596a13:
test edx, edx
jle short loc_596a23
mov ebp, edx
mov dword ptr [esp + 030h], 0
jmp short loc_596a3c
loc_596a23:
push ebx
push 0
call near ptr random
push ebx
push 0
mov ebp, eax
call near ptr random
add esp, 010h
mov dword ptr [esp + 030h], eax
loc_596a3c:
test ebp, ebp
jle short loc_596a52
push 0
push 2
push ebp
push 1
push 0
push 0
mov ecx, esi
call near ptr _ZN10Interior_c14SetTilesStatusEiiiiih
loc_596a52:
mov ebx, dword ptr [esp + 030h]
test ebx, ebx
jle short loc_596a6b
push 0
push 2
push ebx
push 1
push 0
push edi
mov ecx, esi
call near ptr _ZN10Interior_c14SetTilesStatusEiiiiih
loc_596a6b:
mov edx, dword ptr [esi + 014h]
movsx cx, byte ptr [esi + 0791h]
xor eax, eax
mov al, byte ptr [edx + 01Fh]
push eax
push ecx
push 0
push 4
mov ecx, offset g_furnitureMan
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
push 0
lea edx, [esp + 030h]
push edx
lea ecx, [esp + 02Ch]
push ecx
push 1
push 1
push 0
push ebp
push 0
push eax
mov ecx, esi
call near ptr _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h
mov edx, dword ptr [esi + 014h]
movsx cx, byte ptr [esi + 0791h]
xor eax, eax
mov al, byte ptr [edx + 01Fh]
push eax
push ecx
push 2
push 4
mov ecx, offset g_furnitureMan
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
push 0
lea edx, [esp + 030h]
push edx
lea ecx, [esp + 02Ch]
push ecx
push 3
push 1
push 0
push ebx
push edi
push eax
mov ecx, esi
call near ptr _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h
mov edx, dword ptr [esi + 014h]
mov al, byte ptr [edx + 010h]
or ecx, 0FFFFFFFFh
cmp al, 0FFh
je short loc_596af4
movsx ecx, al
loc_596af4:
push 0
push 0
push 0
push 0
lea eax, [esp + 038h]
push eax
movsx eax, byte ptr [esi + 0791h]
lea edx, [esp + 048h]
push edx
push 0
push ecx
push 0
push 1
push 0
push eax
push 3
push 4
mov ecx, esi
call near ptr sub_593120
test eax, eax
je short loc_596b5f
mov eax, dword ptr [esp + 028h]
mov ecx, dword ptr [esi + 014h]
inc eax
mov dword ptr [esp + 028h], eax
movzx edx, byte ptr [ecx + 3]
mov dword ptr [esp + 014h], edx
push 0
push 2
fild dword ptr [esp + 01Ch]
sub esp, 8
mov ecx, esi
fsub dword ptr ds:[unk_858ce8]
fstp dword ptr [esp + 4]
fild dword ptr [esp + 038h]
fstp dword ptr [esp]
push 5
call near ptr _ZN10Interior_c15AddInteriorInfoEiffiP7CEntity
loc_596b5f:
movsx edx, byte ptr [esi + 0791h]
push 0
push 0
push 0
push 0
lea eax, [esp + 038h]
push eax
lea ecx, [esp + 048h]
push ecx
push 0
push -1
push -1
push 1
push 0
push edx
push 5
push 4
mov ecx, esi
call near ptr sub_593120
movsx edx, byte ptr [esi + 0791h]
push 0
push 0
push 0
push 0
lea eax, [esp + 038h]
push eax
lea ecx, [esp + 048h]
push ecx
push 0
push -1
push -1
push 1
push 0
push edx
push 4
push 4
mov ecx, esi
call near ptr sub_593120
movsx edx, byte ptr [esi + 0791h]
push 0
push 0
push 0
push 0
lea eax, [esp + 038h]
push eax
lea ecx, [esp + 048h]
push ecx
push 0
push -1
push -1
push 1
push 0
push edx
push 6
push 4
mov ecx, esi
call near ptr sub_593120
mov eax, dword ptr [esi + 014h]
movsx dx, byte ptr [esi + 0791h]
xor ecx, ecx
mov cl, byte ptr [eax + 01Fh]
push ecx
push edx
push 1
push 4
mov ecx, offset g_furnitureMan
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
mov ebx, eax
xor eax, eax
mov ecx, 020h
lea edi, [esp + 01B8h]
rep stosd
lea edi, [ebp + 1]
mov ebp, dword ptr [esp + 010h]
cmp edi, ebp
mov dword ptr [esp + 01Ch], 0
mov dword ptr [esp + 014h], edi
jge short loc_596c8c
loc_596c35:
push 0
lea eax, [esp + 030h]
push eax
lea ecx, [esp + 02Ch]
push ecx
push 1
push 1
push 0
push edi
push 0
push ebx
mov ecx, esi
call near ptr _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h
test eax, eax
je short loc_596c83
fild dword ptr [esp + 014h]
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [esp + eax*4 + 0B8h], 03F000000h
mov dword ptr [esp + eax*4 + 0138h], 042B40000h
fadd dword ptr ds:[unk_858b8c]
inc eax
mov dword ptr [esp + 01Ch], eax
fstp dword ptr [esp + eax*4 + 034h]
loc_596c83:
inc edi
cmp edi, ebp
mov dword ptr [esp + 014h], edi
jl short loc_596c35
loc_596c8c:
mov eax, dword ptr [esp + 020h]
mov edi, 1
cmp eax, edi
mov dword ptr [esp + 014h], edi
jle short loc_596d00
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_596ca0:
push 0
lea edx, [esp + 030h]
push edx
lea eax, [esp + 02Ch]
push eax
push 0
push 1
push 0
push ebp
push edi
push ebx
mov ecx, esi
call near ptr _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h
test eax, eax
je short loc_596cf3
fild dword ptr [esp + 014h]
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [esp + eax*4 + 0138h], 0
inc eax
fadd dword ptr ds:[unk_858b8c]
mov dword ptr [esp + 01Ch], eax
fstp dword ptr [esp + eax*4 + 0B4h]
fild dword ptr [esp + 010h]
fadd dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + eax*4 + 034h]
loc_596cf3:
mov eax, dword ptr [esp + 020h]
inc edi
cmp edi, eax
mov dword ptr [esp + 014h], edi
jl short loc_596ca0
loc_596d00:
mov edi, dword ptr [esp + 030h]
dec ebp
inc edi
cmp edi, ebp
mov dword ptr [esp + 014h], edi
jg short loc_596d70
mov edi, edi
loc_596d10:
mov eax, dword ptr [esp + 020h]
push 0
lea ecx, [esp + 030h]
push ecx
lea edx, [esp + 02Ch]
push edx
push 3
push 1
push 0
push edi
push eax
push ebx
mov ecx, esi
call near ptr _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h
test eax, eax
je short loc_596d67
fild dword ptr [esp + 020h]
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [esp + eax*4 + 0138h], 043870000h
inc eax
fadd dword ptr ds:[unk_858b8c]
mov dword ptr [esp + 01Ch], eax
fstp dword ptr [esp + eax*4 + 0B4h]
fild dword ptr [esp + 014h]
fadd dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + eax*4 + 034h]
loc_596d67:
inc edi
cmp edi, ebp
mov dword ptr [esp + 014h], edi
jle short loc_596d10
loc_596d70:
mov ecx, dword ptr [esi + 014h]
xor edx, edx
mov dl, byte ptr [ecx + 01Fh]
mov ecx, offset g_furnitureMan
push edx
push -1
push 0Ah
push 4
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
mov edi, eax
call near ptr _rand
cmp eax, 03FFFh
jge short loc_596dc9
mov al, byte ptr [esp + 01Ah]
test al, al
je short loc_596dc9
mov eax, dword ptr [esi + 014h]
movzx ecx, byte ptr [eax + 3]
mov dword ptr [esp + 010h], ecx
push 042340000h
push 03F866666h
fild dword ptr [esp + 018h]
push ecx
fsub dword ptr ds:[unk_858b8c]
fstp dword ptr [esp]
push 03F000000h
jmp short loc_596e0c
loc_596dc9:
mov al, byte ptr [esp + 01Bh]
test al, al
je short loc_596e16
mov eax, dword ptr [esi + 014h]
movzx edx, byte ptr [eax + 3]
movzx eax, byte ptr [eax + 2]
mov dword ptr [esp + 010h], edx
push 0439D8000h
push 03F866666h
fild dword ptr [esp + 018h]
sub esp, 8
mov dword ptr [esp + 020h], eax
fsub dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 4]
fild dword ptr [esp + 020h]
fsub dword ptr ds:[unk_858b8c]
fstp dword ptr [esp]
loc_596e0c:
push edi
mov ecx, esi
push 1
call near ptr _ZN10Interior_c11PlaceObjectEhP11Furniture_cffff
loc_596e16:
mov eax, dword ptr [esp + 01Ch]
test eax, eax
jle near ptr loc_5970a0
fild dword ptr [esp + 01Ch]
fstp dword ptr [esp + 020h]
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr [esp + 020h]
call near ptr __ftol2
mov ebp, 03F800000h
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + eax*4 + 01B8h], ebp
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr [esp + 020h]
call near ptr __ftol2
mov ebx, eax
mov eax, dword ptr [esp + ebx*4 + 01B8h]
xor edi, edi
cmp eax, ebp
jne short loc_596ecc
jmp short loc_596e90
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_596e90:
cmp edi, 01Eh
jge short loc_596ec7
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr [esp + 020h]
call near ptr __ftol2
mov ebx, eax
mov eax, dword ptr [esp + ebx*4 + 01B8h]
inc edi
cmp eax, ebp
je short loc_596e90
cmp edi, 01Eh
loc_596ec7:
jne short loc_596ecc
or ebx, 0FFFFFFFFh
loc_596ecc:
mov ecx, dword ptr [esi + 014h]
mov al, byte ptr [ecx + 01Fh]
cmp al, 04Bh
jb short loc_596efd
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[g_blendDist_]
call near ptr __ftol2
mov ebp, eax
jmp short loc_596f55
loc_596efd:
cmp al, 032h
jb short loc_596f2b
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_859ce4]
call near ptr __ftol2
mov ebp, 014h
jmp short loc_596f53
loc_596f2b:
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_859b60]
call near ptr __ftol2
mov ebp, 032h
loc_596f53:
sub ebp, eax
loc_596f55:
mov eax, dword ptr [esp + 01Ch]
xor edi, edi
test eax, eax
jle near ptr loc_597018
jmp short loc_596f70
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_596f70:
fld dword ptr [esp + edi*4 + 01B8h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp near ptr loc_59700b
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_858628]
call near ptr __ftol2
cmp eax, ebp
jge short loc_59700b
call near ptr _rand
cmp eax, 03FFFh
jge short loc_596fca
mov edx, dword ptr [esi + 014h]
xor eax, eax
mov al, byte ptr [edx + 01Fh]
push eax
push -1
push 3
jmp short loc_596fd7
loc_596fca:
mov ecx, dword ptr [esi + 014h]
xor edx, edx
mov dl, byte ptr [ecx + 01Fh]
push edx
push -1
push 4
loc_596fd7:
mov ecx, offset g_furnitureMan
push 8
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
test eax, eax
je short loc_59700b
mov ecx, dword ptr [esp + edi*4 + 0138h]
mov edx, dword ptr [esp + edi*4 + 038h]
push ecx
mov ecx, dword ptr [esp + edi*4 + 0BCh]
push 03F866666h
push edx
push ecx
push eax
push 0
mov ecx, esi
call near ptr _ZN10Interior_c11PlaceObjectEhP11Furniture_cffff
loc_59700b:
mov eax, dword ptr [esp + 01Ch]
inc edi
cmp edi, eax
jl near ptr loc_596f70
loc_597018:
mov edi, dword ptr [esp + 014h]
cmp edi, -1
je short loc_59705e
mov edx, dword ptr [esi + 014h]
xor eax, eax
mov al, byte ptr [edx + 01Fh]
mov ecx, offset g_furnitureMan
push eax
push -1
push 8
push 4
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
mov ecx, dword ptr [esp + edi*4 + 0138h]
mov edx, dword ptr [esp + edi*4 + 038h]
push ecx
mov ecx, dword ptr [esp + edi*4 + 0BCh]
push 03F866666h
push edx
push ecx
push eax
push 1
mov ecx, esi
call near ptr _ZN10Interior_c11PlaceObjectEhP11Furniture_cffff
loc_59705e:
cmp ebx, -1
je short loc_5970a0
mov edx, dword ptr [esi + 014h]
xor eax, eax
mov al, byte ptr [edx + 01Fh]
mov ecx, offset g_furnitureMan
push eax
push -1
push 9
push 4
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
mov ecx, dword ptr [esp + ebx*4 + 0138h]
mov edx, dword ptr [esp + ebx*4 + 038h]
push ecx
mov ecx, dword ptr [esp + ebx*4 + 0BCh]
push 03F866666h
push edx
push ecx
push eax
push 1
mov ecx, esi
call near ptr _ZN10Interior_c11PlaceObjectEhP11Furniture_cffff
loc_5970a0:
pop edi
pop esi
pop ebp
pop ebx
mov esp, ebp
pop ebp
ret
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
