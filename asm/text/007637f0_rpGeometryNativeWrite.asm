.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Id:byte
extern _Z13RwStreamWriteP8RwStreamPKvj:near
extern _Z32_rpMaterialListFindMaterialIndexPK14RpMaterialListPK10RpMaterial:near
extern __rpMaterialListGetMaterial:near
extern __rwStreamWriteVersionedChunkHeader:near
public __rpGeometryNativeWrite
public loc_763841
public loc_763849
public loc_76385b
public loc_76386b
public loc_763889
public loc_7638b5
public loc_7638d4
public loc_7638fc
public loc_76391f
public loc_76393e
public loc_763967
public loc_7639a9
public loc_7639b6
public loc_7639bd
public loc_763a17
public loc_763a3c
public loc_763a5d
public loc_763a64
.text segment byte public use32 'CODE'
__rpGeometryNativeWrite:
mov eax, dword ptr [esp + 8]
sub esp, 0ACh
mov ecx, dword ptr [eax + 8]
push ebx
push ebp
push esi
test ecx, 01000000h
push edi
je near ptr loc_763a5d
mov eax, dword ptr [eax + 058h]
lea edx, [esp + 014h]
push edx
lea edx, [esp + 020h]
mov edi, dword ptr [eax + 8]
lea esi, [eax + 018h]
push edx
add edi, 8
mov eax, dword ptr [esi + 034h]
push eax
mov ecx, dword ptr [eax]
call dword ptr [ecx + 010h]
mov eax, dword ptr [esp + 014h]
lea ebx, [edi + eax*8 + 4]
mov eax, dword ptr [esi + 8]
test eax, eax
je short loc_763841
mov ecx, dword ptr [esi + 038h]
lea ebx, [ebx + ecx*2]
loc_763841:
lea eax, [esi + 018h]
mov ecx, 2
loc_763849:
mov edx, dword ptr [eax - 8]
add ebx, 010h
test edx, edx
je short loc_76385b
mov edx, dword ptr [esi + 03Ch]
imul edx, dword ptr [eax]
add ebx, edx
loc_76385b:
add eax, 010h
dec ecx
jne short loc_763849
mov ebp, dword ptr [esi + 4]
test ebp, ebp
je short loc_763889
lea edi, [esi + 048h]
loc_76386b:
mov eax, dword ptr [edi]
mov ecx, dword ptr [esp + 0C4h]
push eax
lea eax, [ecx + 020h]
push eax
call near ptr _Z32_rpMaterialListFindMaterialIndexPK14RpMaterialListPK10RpMaterial
mov dword ptr [edi], eax
add esp, 8
add edi, 024h
dec ebp
jne short loc_76386b
loc_763889:
mov ebp, dword ptr [esp + 0C0h]
push 0FFFFh
push 036003h
push ebx
push 1
push ebp
call near ptr __rwStreamWriteVersionedChunkHeader
add esp, 014h
test eax, eax
jne short loc_7638b5
pop edi
pop esi
pop ebp
pop ebx
add esp, 0ACh
ret
loc_7638b5:
push 4
push offset _Id
push ebp
call near ptr _Z13RwStreamWriteP8RwStreamPKvj
add esp, 0Ch
test eax, eax
jne short loc_7638d4
pop edi
pop esi
pop ebp
pop ebx
add esp, 0ACh
ret
loc_7638d4:
mov edi, dword ptr [esp + 0C4h]
push 4
mov edx, dword ptr [edi + 058h]
add edx, 8
push edx
push ebp
call near ptr _Z13RwStreamWriteP8RwStreamPKvj
add esp, 0Ch
test eax, eax
jne short loc_7638fc
pop edi
pop esi
pop ebp
pop ebx
add esp, 0ACh
ret
loc_7638fc:
mov eax, dword ptr [edi + 058h]
mov ecx, dword ptr [eax + 8]
add eax, 018h
push ecx
push eax
push ebp
call near ptr _Z13RwStreamWriteP8RwStreamPKvj
add esp, 0Ch
test eax, eax
jne short loc_76391f
pop edi
pop esi
pop ebp
pop ebx
add esp, 0ACh
ret
loc_76391f:
lea edx, [esp + 014h]
push 4
push edx
push ebp
call near ptr _Z13RwStreamWriteP8RwStreamPKvj
add esp, 0Ch
test eax, eax
jne short loc_76393e
pop edi
pop esi
pop ebp
pop ebx
add esp, 0ACh
ret
loc_76393e:
mov eax, dword ptr [esp + 014h]
lea edx, [esp + 01Ch]
lea ecx, [eax*8]
push ecx
push edx
push ebp
call near ptr _Z13RwStreamWriteP8RwStreamPKvj
add esp, 0Ch
test eax, eax
jne short loc_763967
pop edi
pop esi
pop ebp
pop ebx
add esp, 0ACh
ret
loc_763967:
mov eax, dword ptr [esi + 8]
xor ebx, ebx
cmp eax, ebx
je short loc_7639b6
lea edx, [esp + 010h]
push ebx
push edx
mov dword ptr [esp + 018h], ebx
mov ecx, dword ptr [eax]
push ebx
push ebx
push eax
call dword ptr [ecx + 02Ch]
mov eax, dword ptr [esp + 010h]
cmp eax, ebx
je short loc_7639a9
mov ecx, dword ptr [esi + 038h]
add ecx, ecx
push ecx
push eax
push ebp
call near ptr _Z13RwStreamWriteP8RwStreamPKvj
mov edi, eax
mov eax, dword ptr [esi + 8]
add esp, 0Ch
mov edx, dword ptr [eax]
push eax
call dword ptr [edx + 030h]
cmp edi, ebx
jne short loc_7639b6
loc_7639a9:
pop edi
pop esi
pop ebp
xor eax, eax
pop ebx
add esp, 0ACh
ret
loc_7639b6:
mov dword ptr [esp + 010h], ebx
lea edi, [esi + 010h]
loc_7639bd:
push 010h
push edi
push ebp
call near ptr _Z13RwStreamWriteP8RwStreamPKvj
add esp, 0Ch
test eax, eax
je short loc_7639a9
mov eax, dword ptr [edi]
test eax, eax
je short loc_763a17
lea edx, [esp + 018h]
push 0800h
push edx
mov edx, dword ptr [edi + 8]
imul edx, dword ptr [esi + 03Ch]
mov ecx, dword ptr [eax]
push edx
mov edx, dword ptr [edi + 4]
push edx
push eax
call dword ptr [ecx + 02Ch]
test eax, eax
jne short loc_7639a9
mov eax, dword ptr [edi + 8]
mov ecx, dword ptr [esp + 018h]
imul eax, dword ptr [esi + 03Ch]
push eax
push ecx
push ebp
call near ptr _Z13RwStreamWriteP8RwStreamPKvj
mov ebx, eax
mov eax, dword ptr [edi]
add esp, 0Ch
mov edx, dword ptr [eax]
push eax
call dword ptr [edx + 030h]
test ebx, ebx
je short loc_7639a9
loc_763a17:
mov eax, dword ptr [esp + 010h]
add edi, 010h
inc eax
cmp eax, 2
mov dword ptr [esp + 010h], eax
jb short loc_7639bd
mov edi, dword ptr [esi + 4]
test edi, edi
je short loc_763a64
mov eax, dword ptr [esp + 0C4h]
add esi, 048h
lea ebx, [eax + 020h]
loc_763a3c:
mov ecx, dword ptr [esi]
push ecx
push ebx
call near ptr __rpMaterialListGetMaterial
mov dword ptr [esi], eax
add esp, 8
add esi, 024h
dec edi
jne short loc_763a3c
pop edi
mov eax, ebp
pop esi
pop ebp
pop ebx
add esp, 0ACh
ret
loc_763a5d:
mov ebp, dword ptr [esp + 0C0h]
loc_763a64:
pop edi
mov eax, ebp
pop esi
pop ebp
pop ebx
add esp, 0ACh
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
