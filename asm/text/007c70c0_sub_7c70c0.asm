.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _SkinFindNumUsedBones
public loc_7c70f0
public loc_7c7107
public loc_7c712d
public loc_7c713b
public loc_7c7145
public loc_7c7167
public loc_7c718a
.text segment byte public use32 'CODE'
_SkinFindNumUsedBones:
push ecx
mov eax, dword ptr [esp + 01Ch]
push ebp
mov ebp, dword ptr [esp + 01Ch]
mov dword ptr [esp + 4], 0
test eax, eax
mov dword ptr [ebp], 0
jbe near ptr loc_7c718a
mov eax, dword ptr [esp + 014h]
push ebx
mov ebx, dword ptr [esp + 01Ch]
push esi
push edi
mov dword ptr [esp + 020h], eax
loc_7c70f0:
mov ecx, dword ptr [esp + 018h]
xor edi, edi
mov dword ptr [esp + 024h], edi
cmp dword ptr [ecx + 010h], edi
jbe short loc_7c7167
mov edx, dword ptr [esp + 020h]
mov dword ptr [esp + 028h], edx
loc_7c7107:
mov eax, dword ptr [esp + 028h]
cmp dword ptr [eax], 0
je short loc_7c7145
mov ecx, dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 010h]
mov esi, dword ptr [ebp]
mov eax, dword ptr [ecx + edx*4]
mov ecx, edi
shr eax, cl
xor edx, edx
and eax, 0FFh
test esi, esi
jbe short loc_7c713b
loc_7c712d:
xor ecx, ecx
mov cl, byte ptr [edx + ebx*1]
cmp eax, ecx
je short loc_7c7145
inc edx
cmp edx, esi
jb short loc_7c712d
loc_7c713b:
mov byte ptr [esi + ebx*1], al
mov eax, dword ptr [ebp]
inc eax
mov dword ptr [ebp], eax
loc_7c7145:
mov edx, dword ptr [esp + 018h]
mov eax, dword ptr [esp + 024h]
mov esi, dword ptr [esp + 028h]
inc eax
mov ecx, dword ptr [edx + 010h]
add esi, 4
add edi, 8
cmp eax, ecx
mov dword ptr [esp + 024h], eax
mov dword ptr [esp + 028h], esi
jb short loc_7c7107
loc_7c7167:
mov eax, dword ptr [esp + 010h]
mov edx, dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 02Ch]
inc eax
add edx, 010h
cmp eax, ecx
mov dword ptr [esp + 010h], eax
mov dword ptr [esp + 020h], edx
jb near ptr loc_7c70f0
pop edi
pop esi
pop ebx
loc_7c718a:
pop ebp
pop ecx
ret
db 090h,090h,090h
.text ends
end
