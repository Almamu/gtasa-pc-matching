.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10Interior_c11PlaceObjectEhP11Furniture_cffff:near
extern _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h:near
extern _ZN10Interior_c14SetTilesStatusEiiiiih:near
extern _ZN10Interior_c15AddInteriorInfoEiffiP7CEntity:near
extern _ZN10Interior_c9AddGotoPtEiiff:near
extern _ZN18FurnitureManager_c11GetRandomIdEiih:near
extern _ZN18FurnitureManager_c12GetFurnitureEiish:near
extern __ftol2:near
extern _rand:near
extern g_blendDist_:byte
extern g_furnitureMan:byte
extern sub_5917c0:near
extern sub_5918e0:near
extern sub_591c50:near
extern sub_593120:near
extern sub_593340:near
extern sub_597240:near
extern sub_597430:near
extern sub_5974e0:near
extern sub_5975c0:near
extern unk_858628:byte
extern unk_858b14:byte
extern unk_858b34:byte
extern unk_858b8c:byte
extern unk_859b60:byte
extern unk_859ce4:byte
public _ZN10Interior_c13FurnishLoungeEv
public loc_597803
public loc_597830
public loc_597858
public loc_597861
public loc_597889
public loc_5979aa
public loc_5979ef
public loc_597a34
public loc_597a80
public loc_597a97
public loc_597aab
public loc_597abf
public loc_597ad3
public loc_597b1b
public loc_597bb5
public loc_597be3
public loc_597c0b
public loc_597c0d
public loc_597cae
public loc_597d4f
public loc_597df0
public loc_597e96
public loc_597ebe
public loc_597ed5
public loc_597ede
public loc_597f09
public loc_597f1e
public loc_597f40
public loc_597f68
public loc_597f7f
public loc_597f88
public loc_597fb3
public loc_597fca
.text segment byte public use32 'CODE'
_ZN10Interior_c13FurnishLoungeEv:
sub esp, 028h
push ebx
push ebp
push esi
push edi
mov esi, ecx
mov eax, dword ptr [esi + 014h]
movzx ecx, byte ptr [eax + 3]
movzx edx, byte ptr [eax + 2]
movsx eax, byte ptr [eax + 5]
push 0
push 7
push 1
add ecx, edx
shl ecx, 1
push 2
push 0
dec eax
mov dword ptr [esp + 030h], ecx
push eax
mov ecx, esi
call near ptr _ZN10Interior_c14SetTilesStatusEiiiiih
mov ecx, dword ptr [esi + 014h]
movsx edx, byte ptr [ecx + 5]
push 0
push 2
push 1
push 1
push 0
sub edx, 2
push edx
mov ecx, esi
call near ptr _ZN10Interior_c14SetTilesStatusEiiiiih
mov eax, dword ptr [esi + 014h]
movsx ecx, byte ptr [eax + 5]
push 0
push 2
push 1
push 1
inc ecx
push 0
push ecx
mov ecx, esi
call near ptr _ZN10Interior_c14SetTilesStatusEiiiiih
lea edx, [esp + 030h]
push edx
lea eax, [esp + 038h]
push eax
lea ecx, [esp + 028h]
push ecx
lea edx, [esp + 030h]
push edx
lea eax, [esp + 020h]
push eax
push 0
push -1
push 1
push 0
push -1
push 2
push 2
mov ecx, esi
mov dword ptr [esp + 048h], 0FFFFFFFFh
call near ptr sub_593340
test eax, eax
je short loc_597803
mov ecx, dword ptr [esp + 020h]
mov edx, dword ptr [esp + 024h]
mov eax, dword ptr [esp + 010h]
push 0
push ecx
push edx
push eax
mov ecx, esi
call near ptr sub_597240
mov ecx, dword ptr [esp + 010h]
mov dword ptr [esp + 018h], ecx
loc_597803:
mov edx, dword ptr [esp + 010h]
push 1
push 2
push 2
push edx
mov ecx, esi
call near ptr sub_5917c0
mov eax, dword ptr [esi + 014h]
movzx edi, byte ptr [eax + 2]
movzx ebx, byte ptr [eax + 3]
sub edi, 2
mov ebp, 1
sub ebx, 2
cmp edi, ebp
jl short loc_597858
nop
loc_597830:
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
push 1
push ebp
mov ecx, esi
call near ptr _ZN10Interior_c14SetTilesStatusEiiiiih
inc ebp
cmp ebp, edi
jle short loc_597830
loc_597858:
mov ebp, 1
cmp ebx, ebp
jl short loc_597889
loc_597861:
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
jle short loc_597861
loc_597889:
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
push 0
push 2
push 2
push 0
mov ecx, esi
call near ptr sub_5917c0
push 0
push 2
push 2
push 2
mov ecx, esi
call near ptr sub_5917c0
push 0
push 2
push 2
push 1
mov ecx, esi
call near ptr sub_5917c0
push 0
push 2
push 2
push 3
mov ecx, esi
call near ptr sub_5917c0
mov eax, dword ptr [esi + 014h]
xor ecx, ecx
mov cl, byte ptr [eax + 01Fh]
push ecx
push 0
push 2
mov ecx, offset g_furnitureMan
call near ptr _ZN18FurnitureManager_c11GetRandomIdEiih
push 0
push 0
push 0
push 0
lea edx, [esp + 024h]
push edx
lea ecx, [esp + 024h]
push ecx
push 0
push -1
push -1
push 1
push 0
movsx edx, al
push edx
push 0
push 2
mov ecx, esi
mov byte ptr [esi + 0791h], al
call near ptr sub_593120
test eax, eax
je short loc_5979aa
mov ecx, dword ptr [esp + 010h]
push eax
mov eax, dword ptr [esp + 018h]
push eax
push ecx
mov ecx, esi
call near ptr sub_5975c0
mov edx, dword ptr [esp + 014h]
mov eax, dword ptr [esp + 010h]
push 0
push 0
push 0
push 0
push 0
push 0
push 2
push edx
push eax
push 1
push 0
push -1
push 4
push 2
mov ecx, esi
call near ptr sub_593120
test eax, eax
jne short loc_5979aa
mov ecx, dword ptr [esp + 014h]
mov edx, dword ptr [esp + 010h]
push eax
push eax
push eax
push eax
push eax
push eax
push 3
push ecx
push edx
push 1
push eax
push -1
push 4
push 2
mov ecx, esi
call near ptr sub_593120
loc_5979aa:
movsx edx, byte ptr [esi + 0791h]
push 0
push 0
push 0
push 0
lea eax, [esp + 024h]
push eax
lea ecx, [esp + 024h]
push ecx
push 0
push -1
push -1
push 1
push 0
push edx
push 1
push 2
mov ecx, esi
call near ptr sub_593120
test eax, eax
je short loc_5979ef
mov ecx, dword ptr [esp + 010h]
push eax
mov eax, dword ptr [esp + 018h]
push eax
push ecx
mov ecx, esi
call near ptr sub_5974e0
loc_5979ef:
movsx ecx, byte ptr [esi + 0791h]
push 0
push 0
push 0
push 0
lea edx, [esp + 024h]
push edx
lea eax, [esp + 024h]
push eax
push 0
push -1
push -1
push 1
push 0
push ecx
push 1
push 2
mov ecx, esi
call near ptr sub_593120
test eax, eax
je short loc_597a34
mov edx, dword ptr [esp + 014h]
push eax
mov eax, dword ptr [esp + 014h]
push edx
push eax
mov ecx, esi
call near ptr sub_5974e0
loc_597a34:
cmp dword ptr [esp + 01Ch], 01Ch
jle short loc_597a80
movsx eax, byte ptr [esi + 0791h]
push 0
push 0
push 0
push 0
lea ecx, [esp + 024h]
push ecx
lea edx, [esp + 024h]
push edx
push 0
push -1
push -1
push 1
push 0
push eax
push 1
push 2
mov ecx, esi
call near ptr sub_593120
test eax, eax
je short loc_597a80
mov ecx, dword ptr [esp + 014h]
mov edx, dword ptr [esp + 010h]
push eax
push ecx
push edx
mov ecx, esi
call near ptr sub_5974e0
loc_597a80:
mov edi, dword ptr [esp + 018h]
test edi, edi
je short loc_597a97
push 0
push 0
push 2
push 0
mov ecx, esi
call near ptr sub_5917c0
loc_597a97:
cmp edi, 2
je short loc_597aab
push 0
push 0
push 2
push 2
mov ecx, esi
call near ptr sub_5917c0
loc_597aab:
cmp edi, 1
je short loc_597abf
push 0
push 0
push 2
push 1
mov ecx, esi
call near ptr sub_5917c0
loc_597abf:
cmp edi, 3
je short loc_597ad3
push 0
push 0
push 2
push 3
mov ecx, esi
call near ptr sub_5917c0
loc_597ad3:
push 0
push 0
lea eax, [esp + 030h]
push eax
lea ecx, [esp + 038h]
push ecx
push 0
lea edx, [esp + 024h]
push edx
push 0
push -1
push -1
push 1
push 0
push -1
push 6
push 2
mov ecx, esi
call near ptr sub_593120
test eax, eax
je short loc_597b1b
mov eax, dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 010h]
push 0
push eax
push ecx
push edx
mov ecx, esi
call near ptr sub_597430
loc_597b1b:
push 0
push 0
push 0
push 0
push 0
push 0
push 0
push -1
push -1
push 1
push 0
push -1
push 5
push 2
mov ecx, esi
call near ptr sub_593120
push 0
push 0
push 0
push 0
push 0
push 0
push 0
push -1
push -1
push 1
push 0
push -1
push 0
push 8
mov ecx, esi
call near ptr sub_593120
push 0
push 0
push 0
push 0
push 0
push 0
push 0
push -1
push -1
push 1
push 0
push -1
push 0
push 8
mov ecx, esi
call near ptr sub_593120
mov eax, dword ptr [esi + 014h]
mov al, byte ptr [eax + 01Fh]
cmp al, 04Bh
jb short loc_597bb5
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[g_blendDist_]
call near ptr __ftol2
mov edi, eax
jmp short loc_597c0d
loc_597bb5:
cmp al, 032h
jb short loc_597be3
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_859ce4]
call near ptr __ftol2
mov edi, 014h
jmp short loc_597c0b
loc_597be3:
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_859b60]
call near ptr __ftol2
mov edi, 032h
loc_597c0b:
sub edi, eax
loc_597c0d:
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_858b34]
call near ptr __ftol2
cmp eax, edi
jge short loc_597cae
lea ecx, [esp + 018h]
push ecx
lea edx, [esp + 020h]
push edx
push 2
push 2
mov ecx, esi
call near ptr sub_591c50
test al, al
je short loc_597cae
mov eax, dword ptr [esi + 014h]
xor ecx, ecx
mov cl, byte ptr [eax + 01Fh]
push ecx
push -1
push 2
push 8
mov ecx, offset g_furnitureMan
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
fild dword ptr [esp + 018h]
push 0
push 03D4CCCCDh
fadd dword ptr ds:[unk_858b8c]
sub esp, 8
mov ecx, esi
fstp dword ptr [esp + 4]
fild dword ptr [esp + 02Ch]
fadd dword ptr ds:[unk_858b8c]
fstp dword ptr [esp]
push eax
push 0
call near ptr _ZN10Interior_c11PlaceObjectEhP11Furniture_cffff
mov edx, dword ptr [esp + 018h]
mov eax, dword ptr [esp + 01Ch]
push 0
push 2
push 2
push 2
push edx
push eax
mov ecx, esi
call near ptr _ZN10Interior_c14SetTilesStatusEiiiiih
loc_597cae:
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_858628]
call near ptr __ftol2
cmp eax, edi
jge short loc_597d4f
lea ecx, [esp + 01Ch]
push ecx
lea edx, [esp + 01Ch]
push edx
push 1
push 1
mov ecx, esi
call near ptr sub_591c50
test al, al
je short loc_597d4f
mov eax, dword ptr [esi + 014h]
xor ecx, ecx
mov cl, byte ptr [eax + 01Fh]
push ecx
push -1
push 5
push 8
mov ecx, offset g_furnitureMan
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
fild dword ptr [esp + 01Ch]
push 0
push 03D4CCCCDh
fadd dword ptr ds:[unk_858b8c]
sub esp, 8
mov ecx, esi
fstp dword ptr [esp + 4]
fild dword ptr [esp + 028h]
fadd dword ptr ds:[unk_858b8c]
fstp dword ptr [esp]
push eax
push 0
call near ptr _ZN10Interior_c11PlaceObjectEhP11Furniture_cffff
mov edx, dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 018h]
push 0
push 2
push 1
push 1
push edx
push eax
mov ecx, esi
call near ptr _ZN10Interior_c14SetTilesStatusEiiiiih
loc_597d4f:
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_858628]
call near ptr __ftol2
cmp eax, edi
jge short loc_597df0
lea ecx, [esp + 01Ch]
push ecx
lea edx, [esp + 01Ch]
push edx
push 1
push 1
mov ecx, esi
call near ptr sub_591c50
test al, al
je short loc_597df0
mov eax, dword ptr [esi + 014h]
xor ecx, ecx
mov cl, byte ptr [eax + 01Fh]
push ecx
push -1
push 4
push 8
mov ecx, offset g_furnitureMan
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
fild dword ptr [esp + 01Ch]
push 0
push 03D4CCCCDh
fadd dword ptr ds:[unk_858b8c]
sub esp, 8
mov ecx, esi
fstp dword ptr [esp + 4]
fild dword ptr [esp + 028h]
fadd dword ptr ds:[unk_858b8c]
fstp dword ptr [esp]
push eax
push 0
call near ptr _ZN10Interior_c11PlaceObjectEhP11Furniture_cffff
mov edx, dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 018h]
push 0
push 2
push 1
push 1
push edx
push eax
mov ecx, esi
call near ptr _ZN10Interior_c14SetTilesStatusEiiiiih
loc_597df0:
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
lea eax, [esp + 034h]
push eax
movzx eax, byte ptr [edi + 0Dh]
mov dword ptr [esp + 024h], edx
lea ecx, [esp + 03Ch]
fild dword ptr [esp + 024h]
mov dword ptr [esp + 024h], eax
push ecx
push 0
fmul dword ptr ds:[unk_858b8c]
push 0
fild dword ptr [esp + 030h]
push 0
fmul dword ptr ds:[unk_858b8c]
fsubp st(1), st(0)
call near ptr __ftol2
movzx ecx, byte ptr [ebx + 2]
movzx edx, byte ptr [edi + 0Ch]
mov dword ptr [esp + 034h], ecx
push eax
fild dword ptr [esp + 038h]
mov dword ptr [esp + 038h], edx
fmul dword ptr ds:[unk_858b8c]
fild dword ptr [esp + 038h]
fmul dword ptr ds:[unk_858b8c]
fsubp st(1), st(0)
call near ptr __ftol2
push eax
push edi
mov ecx, esi
call near ptr _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h
mov eax, dword ptr [esi + 014h]
movzx ecx, byte ptr [eax + 2]
xor edi, edi
dec ecx
test ecx, ecx
mov dword ptr [esp + 018h], edi
jle near ptr loc_597f1e
loc_597e96:
push 0
push edi
mov ecx, esi
call near ptr sub_5918e0
mov edx, dword ptr [esi + 014h]
mov ebx, eax
movzx eax, byte ptr [edx + 3]
dec eax
push eax
push edi
mov ecx, esi
call near ptr sub_5918e0
test ebx, ebx
mov ebp, eax
je short loc_597ebe
cmp ebx, 2
jne short loc_597ed5
loc_597ebe:
fild dword ptr [esp + 018h]
push 0
push 2
push 0
push ecx
fstp dword ptr [esp]
push 2
mov ecx, esi
call near ptr _ZN10Interior_c15AddInteriorInfoEiffiP7CEntity
loc_597ed5:
test ebp, ebp
je short loc_597ede
cmp ebp, 2
jne short loc_597f09
loc_597ede:
mov ecx, dword ptr [esi + 014h]
movzx edx, byte ptr [ecx + 3]
push 0
dec edx
push 0
mov dword ptr [esp + 024h], edx
sub esp, 8
fild dword ptr [esp + 02Ch]
mov ecx, esi
fstp dword ptr [esp + 4]
fild dword ptr [esp + 028h]
fstp dword ptr [esp]
push 2
call near ptr _ZN10Interior_c15AddInteriorInfoEiffiP7CEntity
loc_597f09:
mov eax, dword ptr [esi + 014h]
movzx ecx, byte ptr [eax + 2]
inc edi
dec ecx
cmp edi, ecx
mov dword ptr [esp + 018h], edi
jl near ptr loc_597e96
loc_597f1e:
mov edx, dword ptr [esi + 014h]
movzx eax, byte ptr [edx + 3]
mov ebx, 1
sub eax, 2
cmp eax, ebx
mov dword ptr [esp + 018h], ebx
jle near ptr loc_597fca
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_597f40:
push ebx
push 0
mov ecx, esi
call near ptr sub_5918e0
mov ecx, dword ptr [esi + 014h]
movzx edx, byte ptr [ecx + 2]
push ebx
dec edx
push edx
mov ecx, esi
mov edi, eax
call near ptr sub_5918e0
test edi, edi
mov ebp, eax
je short loc_597f68
cmp edi, 2
jne short loc_597f7f
loc_597f68:
fild dword ptr [esp + 018h]
push 0
push 1
push ecx
fstp dword ptr [esp]
push 0
push 2
mov ecx, esi
call near ptr _ZN10Interior_c15AddInteriorInfoEiffiP7CEntity
loc_597f7f:
test ebp, ebp
je short loc_597f88
cmp ebp, 2
jne short loc_597fb3
loc_597f88:
mov eax, dword ptr [esi + 014h]
fild dword ptr [esp + 018h]
movzx ecx, byte ptr [eax + 2]
push 0
push 3
sub esp, 8
dec ecx
mov dword ptr [esp + 02Ch], ecx
fstp dword ptr [esp + 4]
mov ecx, esi
fild dword ptr [esp + 02Ch]
fstp dword ptr [esp]
push 2
call near ptr _ZN10Interior_c15AddInteriorInfoEiffiP7CEntity
loc_597fb3:
mov edx, dword ptr [esi + 014h]
movzx eax, byte ptr [edx + 3]
inc ebx
sub eax, 2
cmp ebx, eax
mov dword ptr [esp + 018h], ebx
jl near ptr loc_597f40
loc_597fca:
pop edi
pop esi
pop ebp
pop ebx
add esp, 028h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
