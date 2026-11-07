.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RwEngineInstance:byte
extern _RwStreamReadInt32:near
extern _RwStreamReadReal:near
extern _SkinCreateSkinData:near
extern _Z12RwStreamSkipP8RwStreamj:near
extern __rpSkinDeinitialize:near
extern __rpSkinInitialize:near
extern _SkinFindNumUsedBones:near
extern unk_c978a8:byte
extern unk_c978b8:byte
public _SkinAtomicRead
public loc_7c72ee
public loc_7c7348
public loc_7c737c
public loc_7c739d
public loc_7c73c1
public loc_7c73e3
public loc_7c73ed
public loc_7c7427
public loc_7c7437
public loc_7c7445
public loc_7c745c
public loc_7c7461
public loc_7c7496
public loc_7c74b4
public loc_7c74d0
public loc_7c74dd
public loc_7c74e4
.text segment byte public use32 'CODE'
_SkinAtomicRead:
sub esp, 0110h
mov eax, dword ptr [esp + 011Ch]
mov ecx, dword ptr ds:[unk_c978a8]
push ebx
push ebp
push esi
mov esi, dword ptr [eax + 018h]
push edi
mov dword ptr [esp + 01Ch], esi
cmp dword ptr [ecx + esi*1], 0
jne near ptr loc_7c74b4
mov eax, dword ptr [esp + 0124h]
lea edx, [esp + 018h]
push 4
push edx
push eax
call near ptr _RwStreamReadInt32
add esp, 0Ch
test eax, eax
jne short loc_7c72ee
pop edi
pop esi
pop ebp
pop ebx
add esp, 0110h
ret
loc_7c72ee:
mov edx, dword ptr ds:[unk_c978b8]
mov ecx, dword ptr [esi + 014h]
mov ebx, dword ptr [esp + 018h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 030116h
push edx
mov dword ptr [esp + 018h], ecx
mov dword ptr [esp + 01Ch], ebx
mov ebp, ebx
call dword ptr [eax + 0144h]
mov esi, eax
mov ecx, 010h
xor eax, eax
mov edi, esi
add esp, 8
rep stosd
mov edi, dword ptr [esp + 010h]
test ebx, ebx
jne short loc_7c7348
lea ecx, [esp + 014h]
push edi
lea edx, [esp + 024h]
push ecx
push edx
push eax
push eax
push esi
call near ptr _SkinFindNumUsedBones
mov ebx, dword ptr [esp + 02Ch]
add esp, 018h
loc_7c7348:
push 0
push 0
lea eax, [esp + 028h]
push 0
push eax
push edi
push ebx
push ebp
push esi
call near ptr _SkinCreateSkinData
add esp, 020h
test eax, eax
jne short loc_7c737c
mov ecx, dword ptr ds:[unk_c978b8]
mov edx, dword ptr ds:[_RwEngineInstance]
push esi
push ecx
call dword ptr [edx + 0148h]
add esp, 8
xor esi, esi
loc_7c737c:
mov ebp, dword ptr [esp + 0124h]
push 4
push ebp
call near ptr _Z12RwStreamSkipP8RwStreamj
add esp, 8
test eax, eax
jne short loc_7c739d
pop edi
pop esi
pop ebp
pop ebx
add esp, 0110h
ret
loc_7c739d:
mov ecx, dword ptr [esi + 014h]
lea eax, [edi*4]
push eax
push ecx
push ebp
call near ptr _RwStreamReadInt32
add esp, 0Ch
test eax, eax
jne short loc_7c73c1
pop edi
pop esi
pop ebp
pop ebx
add esp, 0110h
ret
loc_7c73c1:
mov eax, dword ptr [esi + 018h]
mov edx, edi
shl edx, 4
push edx
push eax
push ebp
call near ptr _RwStreamReadReal
add esp, 0Ch
test eax, eax
jne short loc_7c73e3
pop edi
pop esi
pop ebp
pop ebx
add esp, 0110h
ret
loc_7c73e3:
mov eax, dword ptr [esi]
xor ebx, ebx
test eax, eax
jbe short loc_7c7427
xor edi, edi
loc_7c73ed:
push 0Ch
push ebp
call near ptr _Z12RwStreamSkipP8RwStreamj
add esp, 8
test eax, eax
je near ptr loc_7c74d0
mov ecx, dword ptr [esi + 0Ch]
push 040h
add ecx, edi
push ecx
push ebp
call near ptr _RwStreamReadReal
add esp, 0Ch
test eax, eax
je near ptr loc_7c74d0
mov eax, dword ptr [esi]
inc ebx
add edi, 040h
cmp ebx, eax
jb short loc_7c73ed
mov edi, dword ptr [esp + 010h]
loc_7c7427:
mov ebx, dword ptr [esi + 018h]
xor edx, edx
test edi, edi
mov dword ptr [esi + 010h], 1
jbe short loc_7c7461
loc_7c7437:
mov eax, dword ptr [esi + 010h]
cmp eax, 4
jae short loc_7c745c
lea ecx, [eax + edx*4]
lea ecx, [ebx + ecx*4]
loc_7c7445:
cmp dword ptr [ecx], 0
je short loc_7c745c
inc dword ptr [esi + 010h]
cmp dword ptr [esi + 010h], 4
je short loc_7c7461
inc eax
add ecx, 4
cmp eax, 4
jb short loc_7c7445
loc_7c745c:
inc edx
cmp edx, edi
jb short loc_7c7437
loc_7c7461:
mov eax, dword ptr [esi + 8]
mov ecx, dword ptr [esi + 014h]
lea edx, [esi + 4]
push edi
push edx
push eax
push ebx
push ecx
push esi
call near ptr _SkinFindNumUsedBones
mov edi, dword ptr [esp + 034h]
mov edx, dword ptr ds:[unk_c978a8]
add esp, 018h
mov eax, dword ptr [edx + edi*1]
cmp esi, eax
je short loc_7c74e4
test eax, eax
je short loc_7c7496
push edi
call near ptr __rpSkinDeinitialize
add esp, 4
loc_7c7496:
mov eax, dword ptr ds:[unk_c978a8]
push edi
mov dword ptr [eax + edi*1], esi
call near ptr __rpSkinInitialize
add esp, 4
mov eax, ebp
pop edi
pop esi
pop ebp
pop ebx
add esp, 0110h
ret
loc_7c74b4:
mov ecx, dword ptr [esp + 0134h]
mov edx, dword ptr [esp + 0124h]
push ecx
push edx
call near ptr _Z12RwStreamSkipP8RwStreamj
add esp, 8
test eax, eax
jne short loc_7c74dd
loc_7c74d0:
pop edi
pop esi
pop ebp
xor eax, eax
pop ebx
add esp, 0110h
ret
loc_7c74dd:
mov ebp, dword ptr [esp + 0124h]
loc_7c74e4:
pop edi
mov eax, ebp
pop esi
pop ebp
pop ebx
add esp, 0110h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
