.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RwEngineInstance:byte
extern _RwStreamReadInt32:near
extern _RwStreamReadReal:near
extern _SkinCreateSkinData:near
extern _Z12RwStreamReadP8RwStreamPvj:near
extern _Z12RwStreamSkipP8RwStreamj:near
extern __rpSkinDeinitialize:near
extern __rpSkinGeometryNativeRead:near
extern __rpSkinInitialize:near
extern __rpSkinSplitDataStreamRead:near
extern _SkinFindNumUsedBones:near
extern unk_c978a8:byte
extern unk_c978b8:byte
public _SkinGeometryRead
public loc_7c6d64
public loc_7c6dde
public loc_7c6e20
public loc_7c6e35
public loc_7c6e83
public loc_7c6ecc
public loc_7c6edd
public loc_7c6f03
public loc_7c6f09
public loc_7c6f10
public loc_7c6f34
public loc_7c6f56
public loc_7c6f6c
public loc_7c6fad
public loc_7c6fbd
public loc_7c6fcf
public loc_7c6fe3
public loc_7c6fe8
public loc_7c7006
public loc_7c702b
public loc_7c704a
public loc_7c706f
public loc_7c7088
public loc_7c709d
public loc_7c70aa
public loc_7c70b1
.text segment byte public use32 'CODE'
_SkinGeometryRead:
sub esp, 0214h
push ebx
push ebp
push esi
mov esi, dword ptr [esp + 022Ch]
push edi
test dword ptr [esi + 8], 01000000h
jne near ptr loc_7c7088
mov ecx, dword ptr [esp + 0228h]
lea eax, [esp + 01Ch]
push 4
push eax
push ecx
call near ptr _RwStreamReadInt32
add esp, 0Ch
test eax, eax
jne short loc_7c6d64
pop edi
pop esi
pop ebp
pop ebx
add esp, 0214h
ret
loc_7c6d64:
mov eax, dword ptr [esp + 01Ch]
mov ecx, dword ptr [esi + 014h]
xor edx, edx
mov ebx, eax
mov dl, ah
xor eax, eax
mov al, byte ptr [esp + 01Eh]
and ebx, 0FFh
test eax, eax
mov ebp, edx
mov dword ptr [esp + 020h], eax
mov dword ptr [esp + 010h], ecx
push 030116h
jne near ptr loc_7c6e35
mov edx, dword ptr ds:[unk_c978b8]
mov eax, dword ptr ds:[_RwEngineInstance]
push edx
mov dword ptr [esp + 01Ch], ebx
call dword ptr [eax + 0144h]
mov esi, eax
mov ebp, dword ptr [esp + 018h]
mov ecx, 010h
xor eax, eax
mov edi, esi
add esp, 8
rep stosd
mov eax, dword ptr [esp + 014h]
test eax, eax
jne short loc_7c6dde
lea ecx, [esp + 014h]
push ebp
lea edx, [esp + 028h]
push ecx
push edx
push 0
push 0
push esi
call near ptr _SkinFindNumUsedBones
add esp, 018h
loc_7c6dde:
mov ecx, dword ptr [esp + 014h]
push 0
push 0
lea eax, [esp + 02Ch]
push 0
push eax
push ebp
push ecx
push ebx
push esi
call near ptr _SkinCreateSkinData
add esp, 020h
test eax, eax
jne short loc_7c6e20
mov edx, dword ptr ds:[unk_c978b8]
mov eax, dword ptr ds:[_RwEngineInstance]
push esi
push edx
call dword ptr [eax + 0148h]
add esp, 8
xor eax, eax
pop edi
pop esi
pop ebp
pop ebx
add esp, 0214h
ret
loc_7c6e20:
test esi, esi
jne near ptr loc_7c6f09
pop edi
pop esi
pop ebp
xor eax, eax
pop ebx
add esp, 0214h
ret
loc_7c6e35:
mov ecx, dword ptr ds:[unk_c978b8]
mov edx, dword ptr ds:[_RwEngineInstance]
push ecx
mov dword ptr [esp + 020h], ebp
call dword ptr [edx + 0144h]
mov esi, eax
mov ecx, 010h
xor eax, eax
mov edi, esi
rep stosd
mov eax, dword ptr [esp + 020h]
add esp, 8
test eax, eax
jne short loc_7c6e83
mov eax, dword ptr [esp + 010h]
lea ecx, [esp + 018h]
push eax
lea edx, [esp + 0128h]
push ecx
push edx
push 0
push 0
push esi
call near ptr _SkinFindNumUsedBones
add esp, 018h
loc_7c6e83:
mov ecx, dword ptr [esp + 010h]
mov edx, dword ptr [esp + 018h]
push 0
push 0
lea eax, [esp + 012Ch]
push 0
push eax
push ecx
push edx
push ebx
push esi
call near ptr _SkinCreateSkinData
add esp, 020h
test eax, eax
jne short loc_7c6ecc
mov eax, dword ptr ds:[unk_c978b8]
mov ecx, dword ptr ds:[_RwEngineInstance]
push esi
push eax
call dword ptr [ecx + 0148h]
add esp, 8
xor eax, eax
pop edi
pop esi
pop ebp
pop ebx
add esp, 0214h
ret
loc_7c6ecc:
test esi, esi
jne short loc_7c6edd
pop edi
pop esi
pop ebp
xor eax, eax
pop ebx
add esp, 0214h
ret
loc_7c6edd:
mov edx, dword ptr [esi + 8]
mov edi, dword ptr [esp + 0228h]
push ebp
push edx
push edi
call near ptr _Z12RwStreamReadP8RwStreamPvj
add esp, 0Ch
cmp eax, ebp
je short loc_7c6f03
pop edi
pop esi
pop ebp
xor eax, eax
pop ebx
add esp, 0214h
ret
loc_7c6f03:
mov ebp, dword ptr [esp + 010h]
jmp short loc_7c6f10
loc_7c6f09:
mov edi, dword ptr [esp + 0228h]
loc_7c6f10:
mov ecx, dword ptr [esi + 014h]
lea eax, [ebp*4]
push eax
push ecx
push edi
call near ptr _RwStreamReadInt32
add esp, 0Ch
test eax, eax
jne short loc_7c6f34
pop edi
pop esi
pop ebp
pop ebx
add esp, 0214h
ret
loc_7c6f34:
mov eax, dword ptr [esi + 018h]
mov edx, ebp
shl edx, 4
push edx
push eax
push edi
call near ptr _RwStreamReadReal
add esp, 0Ch
test eax, eax
jne short loc_7c6f56
pop edi
pop esi
pop ebp
pop ebx
add esp, 0214h
ret
loc_7c6f56:
mov eax, dword ptr [esp + 020h]
test eax, eax
jne near ptr loc_7c704a
mov eax, dword ptr [esi]
xor ebx, ebx
test eax, eax
jbe short loc_7c6fad
xor edi, edi
loc_7c6f6c:
mov ebp, dword ptr [esp + 0228h]
push 4
push ebp
call near ptr _Z12RwStreamSkipP8RwStreamj
add esp, 8
test eax, eax
je near ptr loc_7c709d
mov ecx, dword ptr [esi + 0Ch]
push 040h
add ecx, edi
push ecx
push ebp
call near ptr _RwStreamReadReal
add esp, 0Ch
test eax, eax
je near ptr loc_7c709d
mov eax, dword ptr [esi]
inc ebx
add edi, 040h
cmp ebx, eax
jb short loc_7c6f6c
mov ebp, dword ptr [esp + 010h]
loc_7c6fad:
mov edi, dword ptr [esi + 018h]
xor edx, edx
test ebp, ebp
mov dword ptr [esi + 010h], 1
jbe short loc_7c6fe8
loc_7c6fbd:
mov eax, dword ptr [esi + 010h]
mov ebx, 4
cmp eax, ebx
jae short loc_7c6fe3
lea ecx, [eax + edx*4]
lea ecx, [edi + ecx*4]
loc_7c6fcf:
cmp dword ptr [ecx], 0
je short loc_7c6fe3
inc dword ptr [esi + 010h]
cmp dword ptr [esi + 010h], ebx
je short loc_7c6fe8
inc eax
add ecx, ebx
cmp eax, ebx
jb short loc_7c6fcf
loc_7c6fe3:
inc edx
cmp edx, ebp
jb short loc_7c6fbd
loc_7c6fe8:
mov eax, dword ptr [esi + 8]
mov ecx, dword ptr [esi + 014h]
lea edx, [esi + 4]
push ebp
push edx
push eax
push edi
push ecx
push esi
call near ptr _SkinFindNumUsedBones
mov edi, dword ptr [esp + 0240h]
add esp, 018h
loc_7c7006:
mov ebx, dword ptr [esp + 0230h]
mov ecx, dword ptr ds:[unk_c978a8]
mov eax, dword ptr [ecx + ebx*1]
cmp esi, eax
je near ptr loc_7c70b1
test eax, eax
je short loc_7c702b
push ebx
call near ptr __rpSkinDeinitialize
add esp, 4
loc_7c702b:
mov edx, dword ptr ds:[unk_c978a8]
push ebx
mov dword ptr [edx + ebx*1], esi
call near ptr __rpSkinInitialize
add esp, 4
mov eax, edi
pop edi
pop esi
pop ebp
pop ebx
add esp, 0214h
ret
loc_7c704a:
mov edx, dword ptr [esi]
mov dword ptr [esi + 010h], eax
mov eax, dword ptr [esi + 0Ch]
shl edx, 6
push edx
push eax
push edi
call near ptr _RwStreamReadReal
add esp, 0Ch
test eax, eax
jne short loc_7c706f
pop edi
pop esi
pop ebp
pop ebx
add esp, 0214h
ret
loc_7c706f:
push esi
push edi
call near ptr __rpSkinSplitDataStreamRead
add esp, 8
test eax, eax
jne short loc_7c7006
pop edi
pop esi
pop ebp
pop ebx
add esp, 0214h
ret
loc_7c7088:
mov eax, dword ptr [esp + 0228h]
push esi
push eax
call near ptr __rpSkinGeometryNativeRead
add esp, 8
test eax, eax
jne short loc_7c70aa
loc_7c709d:
pop edi
pop esi
pop ebp
xor eax, eax
pop ebx
add esp, 0214h
ret
loc_7c70aa:
mov edi, dword ptr [esp + 0228h]
loc_7c70b1:
mov eax, edi
pop edi
pop esi
pop ebp
pop ebx
add esp, 0214h
ret
db 090h,090h
.text ends
end
