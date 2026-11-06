.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6List_c7AddItemEP10ListItem_c:near
extern g_currSubGroupId:byte
extern g_subGroupStore:byte
public sub_5910e0
public loc_591129
.text segment byte public use32 'CODE'
sub_5910e0:
mov dx, word ptr ds:[g_currSubGroupId]
cmp dx, 080h
jae short loc_591129
movzx eax, dx
imul eax, eax, 01Ch
add eax, offset g_subGroupStore
inc dx
mov word ptr ds:[g_currSubGroupId], dx
mov edx, dword ptr [esp + 4]
mov dword ptr [eax + 8], edx
mov dl, byte ptr [esp + 018h]
mov byte ptr [eax + 018h], dl
mov dl, byte ptr [esp + 01Ch]
mov byte ptr [eax + 019h], dl
mov dl, byte ptr [esp + 020h]
push eax
mov byte ptr [eax + 01Ah], dl
call near ptr _ZN6List_c7AddItemEP10ListItem_c
mov al, 1
ret 020h
loc_591129:
xor al, al
ret 020h
db 090h,090h
.text ends
end
