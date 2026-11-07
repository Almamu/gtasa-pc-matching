.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RwEngineInstance:byte
public _SkinCreateSkinData
public loc_7c722c
public loc_7c723f
public loc_7c7258
public loc_7c7273
public loc_7c7293
public loc_7c7298
.text segment byte public use32 'CODE'
_SkinCreateSkinData:
mov eax, dword ptr [esp + 010h]
push ebx
mov ebx, dword ptr [esp + 010h]
push ebp
push esi
mov esi, dword ptr [esp + 014h]
mov edx, dword ptr ds:[_RwEngineInstance]
lea eax, [eax + eax*4]
shl esi, 6
push edi
push 030116h
lea ecx, [esi + eax*4]
lea ebp, [ecx + ebx*1 + 0Fh]
push ebp
call dword ptr [edx + 0134h]
mov edx, dword ptr [esp + 01Ch]
mov edi, eax
add esp, 8
xor eax, eax
test edi, edi
mov dword ptr [edx + 03Ch], edi
je near ptr loc_7c7298
mov ecx, ebp
shr ecx, 2
rep stosd
mov ecx, ebp
and ecx, 3
rep stosb
mov eax, dword ptr [esp + 018h]
mov edi, dword ptr [edx + 03Ch]
mov ecx, dword ptr [esp + 020h]
mov dword ptr [edx], eax
lea eax, [edi + ebx*1 + 0Fh]
mov dword ptr [edx + 4], ebx
and al, 0F0h
lea ebp, [ecx*4]
mov dword ptr [edx + 0Ch], eax
add eax, esi
mov esi, dword ptr [esp + 024h]
mov dword ptr [edx + 014h], eax
add eax, ebp
mov dword ptr [edx + 8], edi
test esi, esi
mov dword ptr [edx + 018h], eax
je short loc_7c722c
test ebx, ebx
je short loc_7c722c
mov ecx, ebx
mov eax, ecx
shr ecx, 2
rep movsd
mov ecx, eax
and ecx, 3
rep movsb
loc_7c722c:
mov eax, dword ptr [esp + 030h]
test eax, eax
je short loc_7c7258
mov ebx, dword ptr [edx]
test ebx, ebx
je short loc_7c7258
mov eax, ebx
shl eax, 6
loc_7c723f:
mov ecx, dword ptr [esp + 030h]
mov edi, dword ptr [edx + 0Ch]
sub eax, 040h
add edi, eax
dec ebx
lea esi, [eax + ecx*1]
mov ecx, 010h
rep movsd
jne short loc_7c723f
loc_7c7258:
mov esi, dword ptr [esp + 02Ch]
test esi, esi
je short loc_7c7273
mov edi, dword ptr [edx + 014h]
mov ecx, ebp
mov eax, ecx
shr ecx, 2
rep movsd
mov ecx, eax
and ecx, 3
rep movsb
loc_7c7273:
mov esi, dword ptr [esp + 028h]
test esi, esi
je short loc_7c7293
mov ecx, dword ptr [esp + 020h]
mov edi, dword ptr [edx + 018h]
shl ecx, 4
mov edx, ecx
shr ecx, 2
rep movsd
mov ecx, edx
and ecx, 3
rep movsb
loc_7c7293:
mov eax, 1
loc_7c7298:
pop edi
pop esi
pop ebp
pop ebx
ret
db 090h,090h,090h
.text ends
end
