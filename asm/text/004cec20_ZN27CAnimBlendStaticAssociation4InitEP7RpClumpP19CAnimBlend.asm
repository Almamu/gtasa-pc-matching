.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern dummy_4CE960:near
extern ClumpOffset:byte
extern sub_4d6370:near
extern sub_4d6400:near
public _ZN27CAnimBlendStaticAssociation4InitEP7RpClumpP19CAnimBlendHierarchy
public loc_4cec3c
public loc_4cec70
public loc_4cec93
public loc_4ceca0
public loc_4cecca
public loc_4cece6
.text segment byte public use32 'CODE'
_ZN27CAnimBlendStaticAssociation4InitEP7RpClumpP19CAnimBlendHierarchy:
push ecx
mov eax, dword ptr [esp + 8]
push esi
xor esi, esi
cmp eax, esi
push edi
mov edi, ecx
jne short loc_4cec3c
mov eax, dword ptr [esp + 014h]
mov dword ptr [edi + 010h], eax
pop edi
pop esi
pop ecx
ret 8
loc_4cec3c:
mov ecx, dword ptr ds:[ClumpOffset]
push ebx
push ebp
mov ebp, dword ptr [ecx + eax*1]
mov eax, dword ptr [ebp + 8]
movsx edx, ax
push edx
mov ecx, edi
mov word ptr [edi + 4], ax
call near ptr dummy_4CE960
mov ebx, dword ptr [esp + 01Ch]
mov dword ptr [edi + 010h], ebx
cmp word ptr [ebx + 8], si
mov dword ptr [esp + 010h], esi
jle short loc_4cece6
mov dword ptr [esp + 01Ch], esi
mov edi, edi
loc_4cec70:
mov eax, dword ptr [esp + 01Ch]
mov esi, dword ptr [ebx + 4]
add esi, eax
mov al, byte ptr [esi + 4]
shr al, 4
test al, 1
je short loc_4cec93
movsx ecx, word ptr [esi]
mov edx, dword ptr [esp + 018h]
push ecx
push edx
call near ptr sub_4d6400
jmp short loc_4ceca0
loc_4cec93:
mov eax, dword ptr [esi]
push eax
mov eax, dword ptr [esp + 01Ch]
push eax
call near ptr sub_4d6370
loc_4ceca0:
add esp, 8
test eax, eax
je short loc_4cecca
cmp word ptr [esi + 6], 0
jle short loc_4cecca
sub eax, dword ptr [ebp + 010h]
mov ecx, eax
mov eax, 02AAAAAABh
imul ecx
mov eax, dword ptr [edi + 0Ch]
sar edx, 2
mov ecx, edx
shr ecx, 01Fh
add edx, ecx
mov dword ptr [eax + edx*4], esi
loc_4cecca:
mov eax, dword ptr [esp + 010h]
mov esi, dword ptr [esp + 01Ch]
movsx ecx, word ptr [ebx + 8]
inc eax
add esi, 0Ch
cmp eax, ecx
mov dword ptr [esp + 010h], eax
mov dword ptr [esp + 01Ch], esi
jl short loc_4cec70
loc_4cece6:
pop ebp
pop ebx
pop edi
pop esi
pop ecx
ret 8
db 090h,090h
.text ends
end
