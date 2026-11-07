.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ClumpOffset:byte
extern sub_4ce9f0:near
extern sub_4d6370:near
extern sub_4d6400:near
public sub_4ced50
public loc_4ced81
public loc_4ced94
public loc_4cedb0
public loc_4cedd3
public loc_4cede0
public loc_4cee0e
public loc_4cee2a
.text segment byte public use32 'CODE'
sub_4ced50:
push ecx
mov eax, dword ptr ds:[ClumpOffset]
push ebx
push ebp
push esi
push edi
mov edi, ecx
mov ecx, dword ptr [esp + 018h]
mov ebp, dword ptr [eax + ecx*1]
mov eax, dword ptr [ebp + 8]
movsx edx, ax
push edx
mov ecx, edi
mov word ptr [edi + 0Ch], ax
call near ptr sub_4ce9f0
xor edx, edx
xor eax, eax
cmp word ptr [edi + 0Ch], dx
jle short loc_4ced94
xor ecx, ecx
loc_4ced81:
mov esi, dword ptr [edi + 010h]
mov dword ptr [esi + ecx*1 + 014h], edi
movsx esi, word ptr [edi + 0Ch]
inc eax
add ecx, 018h
cmp eax, esi
jl short loc_4ced81
loc_4ced94:
mov ebx, dword ptr [esp + 01Ch]
mov dword ptr [edi + 014h], ebx
cmp word ptr [ebx + 8], dx
mov dword ptr [esp + 010h], edx
jle near ptr loc_4cee2a
mov dword ptr [esp + 01Ch], edx
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_4cedb0:
mov eax, dword ptr [esp + 01Ch]
mov esi, dword ptr [ebx + 4]
add esi, eax
mov al, byte ptr [esi + 4]
shr al, 4
test al, 1
je short loc_4cedd3
movsx ecx, word ptr [esi]
mov edx, dword ptr [esp + 018h]
push ecx
push edx
call near ptr sub_4d6400
jmp short loc_4cede0
loc_4cedd3:
mov eax, dword ptr [esi]
push eax
mov eax, dword ptr [esp + 01Ch]
push eax
call near ptr sub_4d6370
loc_4cede0:
add esp, 8
test eax, eax
je short loc_4cee0e
cmp word ptr [esi + 6], 0
jle short loc_4cee0e
sub eax, dword ptr [ebp + 010h]
mov ecx, eax
mov eax, 02AAAAAABh
imul ecx
mov eax, dword ptr [edi + 010h]
sar edx, 2
mov ecx, edx
shr ecx, 01Fh
add edx, ecx
lea edx, [edx + edx*2]
mov dword ptr [eax + edx*8 + 010h], esi
loc_4cee0e:
mov eax, dword ptr [esp + 010h]
mov esi, dword ptr [esp + 01Ch]
movsx ecx, word ptr [ebx + 8]
inc eax
add esi, 0Ch
cmp eax, ecx
mov dword ptr [esp + 010h], eax
mov dword ptr [esp + 01Ch], esi
jl short loc_4cedb0
loc_4cee2a:
pop edi
pop esi
pop ebp
pop ebx
pop ecx
ret 8
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
