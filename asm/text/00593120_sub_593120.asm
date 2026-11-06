.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h:near
extern _ZN18FurnitureManager_c12GetFurnitureEiish:near
extern __ftol2:near
extern _rand:near
extern g_furnitureMan:byte
extern unk_858b14:byte
extern unk_858b90:byte
public sub_593120
public loc_593178
public loc_59318c
public loc_59318e
public loc_593198
public loc_5931a3
public loc_5931d5
public loc_59321d
public loc_59322a
public loc_59323f
public loc_59327d
public loc_593288
public loc_59329b
public loc_5932e5
public loc_5932f3
public loc_593301
public loc_59330b
public loc_593315
public loc_593323
.text segment byte public use32 'CODE'
sub_593120:
sub esp, 010h
mov edx, dword ptr [esp + 01Ch]
push ebx
mov ebx, ecx
mov eax, dword ptr [ebx + 014h]
xor ecx, ecx
mov cl, byte ptr [eax + 01Fh]
mov eax, dword ptr [esp + 01Ch]
push ebp
push esi
push edi
push ecx
mov ecx, dword ptr [esp + 028h]
push edx
push eax
push ecx
mov ecx, offset g_furnitureMan
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
mov esi, dword ptr [esp + 038h]
mov edi, dword ptr [esp + 03Ch]
mov ebp, eax
or eax, 0FFFFFFFFh
cmp esi, eax
mov dword ptr [esp + 010h], esi
mov dword ptr [esp + 028h], edi
mov dword ptr [esp + 02Ch], 064h
je short loc_593178
cmp edi, eax
je short loc_593178
mov dword ptr [esp + 02Ch], 1
loc_593178:
test ebp, ebp
je short loc_59318c
mov ecx, dword ptr [esp + 02Ch]
test ecx, ecx
mov dword ptr [esp + 024h], 0
jg short loc_5931a3
loc_59318c:
xor eax, eax
loc_59318e:
pop edi
pop esi
pop ebp
pop ebx
add esp, 010h
ret 038h
loc_593198:
mov esi, dword ptr [esp + 038h]
mov edi, dword ptr [esp + 03Ch]
or eax, 0FFFFFFFFh
loc_5931a3:
cmp dword ptr [esp + 010h], eax
jne short loc_5931d5
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 038h], eax
fild dword ptr [esp + 038h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_858b90]
call near ptr __ftol2
mov dword ptr [esp + 038h], eax
mov esi, eax
or eax, 0FFFFFFFFh
loc_5931d5:
cmp esi, 1
je short loc_59323f
cmp esi, 3
je short loc_59323f
cmp dword ptr [esp + 028h], eax
jne short loc_59321d
mov eax, dword ptr [ebx + 014h]
movzx edx, byte ptr [ebp + 0Ch]
movzx ecx, byte ptr [eax + 2]
sub ecx, edx
mov dword ptr [esp + 014h], ecx
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 03Ch], eax
fild dword ptr [esp + 03Ch]
fmul dword ptr ds:[unk_858b14]
fimul dword ptr [esp + 014h]
call near ptr __ftol2
mov dword ptr [esp + 03Ch], eax
mov edi, eax
loc_59321d:
cmp esi, 2
mov esi, edi
jne short loc_59322a
mov edi, dword ptr [esp + 040h]
jmp short loc_59329b
loc_59322a:
mov eax, dword ptr [ebx + 014h]
movzx edi, byte ptr [eax + 3]
movzx edx, byte ptr [ebp + 0Dh]
mov eax, dword ptr [esp + 040h]
sub edi, edx
sub edi, eax
jmp short loc_59329b
loc_59323f:
cmp dword ptr [esp + 028h], eax
jne short loc_59327d
mov edx, dword ptr [ebx + 014h]
movzx ecx, byte ptr [ebp + 0Ch]
movzx eax, byte ptr [edx + 3]
sub eax, ecx
mov dword ptr [esp + 014h], eax
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 03Ch], eax
fild dword ptr [esp + 03Ch]
fmul dword ptr ds:[unk_858b14]
fimul dword ptr [esp + 014h]
call near ptr __ftol2
mov dword ptr [esp + 03Ch], eax
mov edi, eax
loc_59327d:
cmp esi, 1
jne short loc_593288
mov esi, dword ptr [esp + 040h]
jmp short loc_59329b
loc_593288:
mov edx, dword ptr [ebx + 014h]
movzx ecx, byte ptr [ebp + 0Dh]
movzx esi, byte ptr [edx + 2]
mov eax, dword ptr [esp + 040h]
sub esi, ecx
sub esi, eax
loc_59329b:
mov edx, dword ptr [esp + 038h]
push 0
lea eax, [esp + 020h]
push eax
mov eax, dword ptr [esp + 03Ch]
lea ecx, [esp + 020h]
push ecx
mov ecx, dword ptr [esp + 03Ch]
push edx
push eax
push ecx
push edi
push esi
push ebp
mov ecx, ebx
call near ptr _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h
test eax, eax
jne short loc_5932e5
mov eax, dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 02Ch]
inc eax
cmp eax, ecx
mov dword ptr [esp + 024h], eax
jl near ptr loc_593198
pop edi
pop esi
pop ebp
xor eax, eax
pop ebx
add esp, 010h
ret 038h
loc_5932e5:
mov ecx, dword ptr [esp + 044h]
test ecx, ecx
je short loc_5932f3
mov edx, dword ptr [esp + 038h]
mov dword ptr [ecx], edx
loc_5932f3:
mov ecx, dword ptr [esp + 048h]
test ecx, ecx
je short loc_593301
mov edx, dword ptr [esp + 03Ch]
mov dword ptr [ecx], edx
loc_593301:
mov ecx, dword ptr [esp + 04Ch]
test ecx, ecx
je short loc_59330b
mov dword ptr [ecx], esi
loc_59330b:
mov ecx, dword ptr [esp + 050h]
test ecx, ecx
je short loc_593315
mov dword ptr [ecx], edi
loc_593315:
mov ecx, dword ptr [esp + 054h]
test ecx, ecx
je short loc_593323
mov edx, dword ptr [esp + 018h]
mov dword ptr [ecx], edx
loc_593323:
mov ecx, dword ptr [esp + 058h]
test ecx, ecx
je near ptr loc_59318e
mov edx, dword ptr [esp + 01Ch]
pop edi
pop esi
pop ebp
mov dword ptr [ecx], edx
pop ebx
add esp, 010h
ret 038h
db 090h
.text ends
end
