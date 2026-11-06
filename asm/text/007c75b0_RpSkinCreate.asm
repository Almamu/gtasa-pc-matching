.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RwEngineInstance:byte
extern _SkinFindNumUsedBones:near
extern unk_c978b8:byte
public _RpSkinCreate
public loc_7c75fd
public loc_7c7612
public loc_7c762e
public loc_7c7633
public loc_7c76f9
public loc_7c770f
public loc_7c772b
public loc_7c7747
public loc_7c776d
public loc_7c777a
.text segment byte public use32 'CODE'
_RpSkinCreate:
sub esp, 0104h
mov eax, dword ptr ds:[unk_c978b8]
mov ecx, dword ptr ds:[_RwEngineInstance]
push ebx
push ebp
push esi
push edi
push 030116h
push eax
mov dword ptr [esp + 018h], 0
call dword ptr [ecx + 0144h]
mov ebx, eax
mov ecx, 010h
xor eax, eax
mov edi, ebx
rep stosd
mov edi, dword ptr [esp + 0120h]
add esp, 8
xor edx, edx
mov dword ptr [ebx + 010h], 1
test edi, edi
jbe short loc_7c7633
loc_7c75fd:
mov eax, dword ptr [ebx + 010h]
cmp eax, 4
jae short loc_7c762e
mov esi, dword ptr [esp + 0120h]
lea ecx, [eax + edx*4]
lea ecx, [esi + ecx*4]
loc_7c7612:
cmp dword ptr [ecx], 0
je short loc_7c762e
mov ebp, dword ptr [ebx + 010h]
inc ebp
mov esi, ebp
mov dword ptr [ebx + 010h], ebp
cmp esi, 4
je short loc_7c7633
inc eax
add ecx, 4
cmp eax, 4
jb short loc_7c7612
loc_7c762e:
inc edx
cmp edx, edi
jb short loc_7c75fd
loc_7c7633:
mov ecx, dword ptr [esp + 0120h]
lea edx, [esp + 010h]
push edi
lea eax, [esp + 018h]
push edx
mov edx, dword ptr [esp + 012Ch]
push eax
push ecx
push edx
push ebx
call near ptr _SkinFindNumUsedBones
mov esi, dword ptr [esp + 0134h]
mov ebp, dword ptr [esp + 028h]
mov edx, dword ptr ds:[_RwEngineInstance]
lea eax, [edi + edi*4]
shl esi, 6
push 030116h
lea ecx, [esi + eax*4]
lea eax, [ecx + ebp*1 + 0Fh]
push eax
mov dword ptr [esp + 030h], eax
call dword ptr [edx + 0134h]
mov edi, eax
add esp, 020h
test edi, edi
mov dword ptr [ebx + 03Ch], edi
je near ptr loc_7c777a
mov ecx, dword ptr [esp + 010h]
xor eax, eax
mov edx, ecx
shr ecx, 2
rep stosd
mov ecx, edx
and ecx, 3
rep stosb
mov eax, dword ptr [esp + 011Ch]
mov edi, dword ptr [ebx + 03Ch]
mov ecx, dword ptr [esp + 0118h]
mov dword ptr [ebx], eax
lea eax, [edi + ebp*1 + 0Fh]
mov dword ptr [ebx + 4], ebp
and al, 0F0h
lea edx, [ecx*4]
mov dword ptr [ebx + 0Ch], eax
add eax, esi
mov dword ptr [ebx + 014h], eax
add eax, edx
mov dword ptr [ebx + 018h], eax
lea eax, [esp + 014h]
test eax, eax
mov dword ptr [ebx + 8], edi
je short loc_7c76f9
test ebp, ebp
je short loc_7c76f9
mov ecx, ebp
lea esi, [esp + 014h]
mov eax, ecx
shr ecx, 2
rep movsd
mov ecx, eax
and ecx, 3
rep movsb
loc_7c76f9:
mov eax, dword ptr [esp + 0128h]
test eax, eax
je short loc_7c772b
mov ebp, dword ptr [ebx]
test ebp, ebp
je short loc_7c772b
mov eax, ebp
shl eax, 6
loc_7c770f:
mov ecx, dword ptr [esp + 0128h]
mov edi, dword ptr [ebx + 0Ch]
sub eax, 040h
add edi, eax
dec ebp
lea esi, [eax + ecx*1]
mov ecx, 010h
rep movsd
jne short loc_7c770f
loc_7c772b:
mov esi, dword ptr [esp + 0124h]
test esi, esi
je short loc_7c7747
mov edi, dword ptr [ebx + 014h]
mov ecx, edx
shr ecx, 2
rep movsd
mov ecx, edx
and ecx, 3
rep movsb
loc_7c7747:
mov esi, dword ptr [esp + 0120h]
test esi, esi
je short loc_7c776d
mov ecx, dword ptr [esp + 0118h]
mov edi, dword ptr [ebx + 018h]
shl ecx, 4
mov eax, ecx
shr ecx, 2
rep movsd
mov ecx, eax
and ecx, 3
rep movsb
loc_7c776d:
pop edi
pop esi
mov eax, ebx
pop ebp
pop ebx
add esp, 0104h
ret
loc_7c777a:
mov ecx, dword ptr ds:[unk_c978b8]
mov edx, dword ptr ds:[_RwEngineInstance]
push ebx
push ecx
call dword ptr [edx + 0148h]
add esp, 8
xor eax, eax
pop edi
pop esi
pop ebp
pop ebx
add esp, 0104h
ret
db 090h,090h
.text ends
end
