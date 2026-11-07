.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN9CPhysical15AddToMovingListEv:near
extern MI_OBJECTFORMAGNOCRANE3:byte
extern MI_OBJECTFORMAGNOCRANE1:byte
extern MI_OBJECTFORMAGNOCRANE2:byte
public _Z13TrainHitStuffR8CPtrListP7CEntity
public loc_6f5d01
public loc_6f5d2e
public loc_6f5d53
public loc_6f5d6a
public loc_6f5d70
.text segment byte public use32 'CODE'
_Z13TrainHitStuffR8CPtrListP7CEntity:
mov eax, dword ptr [esp + 4]
push edi
mov edi, dword ptr [eax]
test edi, edi
je short loc_6f5d70
push ebp
mov ebp, dword ptr [esp + 010h]
push esi
loc_6f5d01:
mov esi, dword ptr [edi]
cmp esi, ebp
mov edi, dword ptr [edi + 4]
je short loc_6f5d6a
mov eax, dword ptr [esi + 040h]
mov cl, byte ptr [esi + 036h]
or eax, 0800h
and cl, 7
cmp cl, 4
mov dword ptr [esi + 040h], eax
jne short loc_6f5d6a
mov eax, dword ptr [esi + 01Ch]
db 084h,0C1h ; test cl, al
jne short loc_6f5d2e
test eax, 040000h
je short loc_6f5d6a
loc_6f5d2e:
movsx eax, word ptr [esi + 022h]
movzx edx, word ptr ds:[MI_OBJECTFORMAGNOCRANE1]
cmp eax, edx
je short loc_6f5d53
movzx ecx, word ptr ds:[MI_OBJECTFORMAGNOCRANE2]
cmp eax, ecx
je short loc_6f5d53
movzx edx, word ptr ds:[MI_OBJECTFORMAGNOCRANE3]
cmp eax, edx
jne short loc_6f5d6a
loc_6f5d53:
mov eax, dword ptr [esi]
push 0
mov ecx, esi
call dword ptr [eax + 010h]
mov ecx, esi
call near ptr _ZN9CPhysical15AddToMovingListEv
mov byte ptr [esi + 0B8h], 0
loc_6f5d6a:
test edi, edi
jne short loc_6f5d01
pop esi
pop ebp
loc_6f5d70:
pop edi
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
