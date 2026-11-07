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
public sub_593340
public loc_59338a
public loc_5933b0
public loc_5933b4
public loc_5933e4
public loc_5933f1
public loc_593413
public loc_59342b
public loc_593442
public loc_593444
public loc_59347e
public loc_593480
public loc_59348a
public loc_593498
public loc_5934a2
public loc_5934ac
public loc_5934ba
.text segment byte public use32 'CODE'
sub_593340:
sub esp, 8
mov edx, dword ptr [esp + 014h]
push ebx
push ebp
mov ebp, ecx
mov eax, dword ptr [ebp + 014h]
xor ecx, ecx
mov cl, byte ptr [eax + 01Fh]
mov eax, dword ptr [esp + 018h]
push esi
push edi
push ecx
mov ecx, dword ptr [esp + 020h]
push edx
push eax
push ecx
mov ecx, offset g_furnitureMan
call near ptr _ZN18FurnitureManager_c12GetFurnitureEiish
mov ecx, dword ptr [esp + 030h]
cmp ecx, -1
mov ebx, eax
mov dword ptr [esp + 01Ch], ecx
mov dword ptr [esp + 024h], 014h
je short loc_59338a
mov dword ptr [esp + 024h], 1
loc_59338a:
test ebx, ebx
je near ptr loc_59347e
mov eax, dword ptr [esp + 024h]
test eax, eax
mov dword ptr [esp + 020h], 0
jle near ptr loc_59347e
mov edi, dword ptr [esp + 030h]
mov esi, dword ptr [esp + 030h]
jmp short loc_5933b4
loc_5933b0:
mov ecx, dword ptr [esp + 030h]
loc_5933b4:
cmp dword ptr [esp + 01Ch], -1
jne short loc_5933e4
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 030h], eax
fild dword ptr [esp + 030h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_858b90]
call near ptr __ftol2
mov dword ptr [esp + 030h], eax
mov ecx, eax
loc_5933e4:
cmp ecx, 1
jne short loc_5933f1
mov edi, dword ptr [esp + 034h]
xor esi, esi
jmp short loc_593444
loc_5933f1:
cmp ecx, 3
jne short loc_593413
mov eax, dword ptr [ebp + 014h]
movzx edi, byte ptr [eax + 2]
movzx edx, byte ptr [ebx + 0Dh]
mov esi, dword ptr [esp + 034h]
sub edi, edx
sub edi, esi
movzx esi, byte ptr [eax + 3]
movzx eax, byte ptr [ebx + 0Ch]
jmp short loc_593442
loc_593413:
cmp ecx, 2
jne short loc_59342b
mov eax, dword ptr [ebp + 014h]
movzx edx, byte ptr [ebx + 0Ch]
movzx edi, byte ptr [eax + 2]
mov esi, dword ptr [esp + 034h]
sub edi, edx
jmp short loc_593444
loc_59342b:
test ecx, ecx
jne short loc_593444
mov eax, dword ptr [ebp + 014h]
movzx esi, byte ptr [eax + 3]
movzx edx, byte ptr [ebx + 0Dh]
mov eax, dword ptr [esp + 034h]
xor edi, edi
sub esi, edx
loc_593442:
sub esi, eax
loc_593444:
push 0
lea edx, [esp + 018h]
push edx
mov edx, dword ptr [esp + 030h]
lea eax, [esp + 018h]
push eax
push ecx
mov ecx, dword ptr [esp + 03Ch]
push ecx
push edx
push esi
push edi
push ebx
mov ecx, ebp
call near ptr _ZN10Interior_c14PlaceFurnitureEP11Furniture_ciifiiPiS2_h
test eax, eax
jne short loc_59348a
mov eax, dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 024h]
inc eax
cmp eax, ecx
mov dword ptr [esp + 020h], eax
jl near ptr loc_5933b0
loc_59347e:
xor eax, eax
loc_593480:
pop edi
pop esi
pop ebp
pop ebx
add esp, 8
ret 030h
loc_59348a:
mov ecx, dword ptr [esp + 038h]
test ecx, ecx
je short loc_593498
mov edx, dword ptr [esp + 030h]
mov dword ptr [ecx], edx
loc_593498:
mov ecx, dword ptr [esp + 03Ch]
test ecx, ecx
je short loc_5934a2
mov dword ptr [ecx], edi
loc_5934a2:
mov ecx, dword ptr [esp + 040h]
test ecx, ecx
je short loc_5934ac
mov dword ptr [ecx], esi
loc_5934ac:
mov ecx, dword ptr [esp + 044h]
test ecx, ecx
je short loc_5934ba
mov edx, dword ptr [esp + 010h]
mov dword ptr [ecx], edx
loc_5934ba:
mov ecx, dword ptr [esp + 048h]
test ecx, ecx
je short loc_593480
mov edx, dword ptr [esp + 014h]
pop edi
pop esi
pop ebp
mov dword ptr [ecx], edx
pop ebx
add esp, 8
ret 030h
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
