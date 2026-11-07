.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RpUVAnimMaterialGlobals:byte
extern _RwStreamWriteInt32:near
extern _Z13RwStreamWriteP8RwStreamPKvj:near
extern __rwStreamWriteVersionedChunkHeader:near
public _UVAnimWrite
public loc_7cbb93
public loc_7cbbac
public loc_7cbbd8
public loc_7cbbf1
public loc_7cbbf6
public loc_7cbc0d
.text segment byte public use32 'CODE'
_UVAnimWrite:
push ecx
mov eax, dword ptr [esp + 010h]
push ebx
push esi
mov esi, dword ptr ds:[_RpUVAnimMaterialGlobals]
push edi
mov dword ptr [esp + 0Ch], 0
lea esi, [esi + eax*1 + 8]
mov edx, 4
xor ecx, ecx
mov eax, esi
loc_7cbb93:
cmp dword ptr [eax], 0
je short loc_7cbbac
mov ebx, dword ptr [esp + 0Ch]
mov edi, 1
shl edi, cl
or ebx, edi
add edx, 020h
mov dword ptr [esp + 0Ch], ebx
loc_7cbbac:
inc ecx
add eax, 4
cmp ecx, 8
jb short loc_7cbb93
mov ebx, dword ptr [esp + 014h]
push 0FFFFh
push 036003h
push edx
push 1
push ebx
call near ptr __rwStreamWriteVersionedChunkHeader
add esp, 014h
test eax, eax
jne short loc_7cbbd8
pop edi
pop esi
pop ebx
pop ecx
ret
loc_7cbbd8:
lea ecx, [esp + 0Ch]
push 4
push ecx
push ebx
call near ptr _RwStreamWriteInt32
add esp, 0Ch
test eax, eax
jne short loc_7cbbf1
pop edi
pop esi
pop ebx
pop ecx
ret
loc_7cbbf1:
mov edi, 8
loc_7cbbf6:
mov eax, dword ptr [esi]
test eax, eax
je short loc_7cbc0d
mov edx, dword ptr [eax]
push 020h
mov eax, dword ptr [edx + 014h]
push eax
push ebx
call near ptr _Z13RwStreamWriteP8RwStreamPKvj
add esp, 0Ch
loc_7cbc0d:
add esi, 4
dec edi
jne short loc_7cbbf6
pop edi
mov eax, ebx
pop esi
pop ebx
pop ecx
ret
db 090h,090h,090h,090h,090h,090h
.text ends
end
