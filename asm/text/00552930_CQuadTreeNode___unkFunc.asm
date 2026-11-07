.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN18CPtrListSingleLink3AddEPv:near
extern sub_552640:near
public _ZN13CQuadTreeNode14GetAllMatchingERK9CVector2DR18CPtrListSingleLink
public loc_552940
public loc_552947
public loc_552958
public loc_552971
.text segment byte public use32 'CODE'
_ZN13CQuadTreeNode14GetAllMatchingERK9CVector2DR18CPtrListSingleLink:
push ebx
mov ebx, dword ptr [esp + 0Ch]
push ebp
mov ebp, dword ptr [esp + 0Ch]
push esi
push edi
mov edi, ecx
mov edi, edi
loc_552940:
mov esi, dword ptr [edi + 010h]
test esi, esi
je short loc_552958
loc_552947:
mov eax, dword ptr [esi]
push eax
mov ecx, ebx
call near ptr _ZN18CPtrListSingleLink3AddEPv
mov esi, dword ptr [esi + 4]
test esi, esi
jne short loc_552947
loc_552958:
push ebp
mov ecx, edi
call near ptr sub_552640
cmp eax, -1
je short loc_552971
mov eax, dword ptr [edi + eax*4 + 014h]
test eax, eax
je short loc_552971
mov edi, eax
jmp short loc_552940
loc_552971:
pop edi
pop esi
pop ebp
pop ebx
ret 8
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
