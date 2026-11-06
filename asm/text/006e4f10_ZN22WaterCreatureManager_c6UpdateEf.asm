.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CCamera__IsSphereVisible:near
extern TheCamera:byte
extern _Z13FindPlayerPedi:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld6RemoveEP7CEntity:near
extern _ZN6List_c10RemoveHeadEv:near
extern _ZN6List_c10RemoveItemEP10ListItem_c:near
extern _ZN6List_c11GetNumItemsEv:near
extern _ZN6List_c7AddItemEP10ListItem_c:near
extern _ZN7CObject14nNoTempObjectsE:byte
extern _ZN7CVector9NormaliseEv:near
extern _rand:near
extern fOne:byte
extern random:near
extern sub_6e4040:near
extern sub_6e4160:near
extern sub_6e4510:near
extern sub_6e4670:near
extern sub_6ea960:near
extern unk_858b48:byte
extern unk_858c7c:byte
extern unk_858fe8:byte
extern unk_863214:byte
extern unk_8d3698:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_c1f930:byte
extern unk_c1f93c:byte
public _ZN22WaterCreatureManager_c6UpdateEf
public loc_6e500b
public loc_6e5010
public loc_6e50f6
public loc_6e5100
public loc_6e513e
public loc_6e5146
public loc_6e5151
public loc_6e5156
public loc_6e515a
public loc_6e5170
public loc_6e517f
public loc_6e5190
public loc_6e51c9
public loc_6e51d3
public loc_6e51d9
.text segment byte public use32 'CODE'
_ZN22WaterCreatureManager_c6UpdateEf:
sub esp, 048h
push ebx
push ebp
push esi
push edi
mov edi, ecx
push 0
mov dword ptr [esp + 014h], edi
call near ptr _Z13FindPlayerPedi
mov eax, dword ptr [eax + 0480h]
mov cl, byte ptr [eax + 08Eh]
add esp, 4
cmp cl, 032h
jbe near ptr loc_6e515a
mov esi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov edx, dword ptr [edi + 01A18h]
mov ecx, esi
sub ecx, edx
cmp ecx, 03E8h
jle near ptr loc_6e515a
lea ebp, [edi + 01A00h]
mov ecx, ebp
call near ptr _ZN6List_c11GetNumItemsEv
test eax, eax
jle near ptr loc_6e515a
mov dword ptr [edi + 01A18h], esi
call near ptr _rand
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858c7c]
db 0DCh,0C0h ; fadd st(0), st(0)
fsub dword ptr ds:[fOne]
fstp dword ptr [esp + 020h]
call near ptr _rand
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
lea ecx, [esp + 020h]
mov dword ptr [esp + 028h], 0
fmul dword ptr ds:[unk_858c7c]
db 0DCh,0C0h ; fadd st(0), st(0)
fsub dword ptr ds:[fOne]
fstp dword ptr [esp + 024h]
call near ptr _ZN7CVector9NormaliseEv
call near ptr _rand
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_858b48]
fadd dword ptr ds:[unk_858fe8]
fld dword ptr [esp + 020h]
fmul st(0), st(1)
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 024h]
fmul st(0), st(1)
fstp dword ptr [esp + 024h]
fmul dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
je short loc_6e500b
add eax, 030h
jmp short loc_6e5010
loc_6e500b:
mov eax, offset unk_b6f02c
loc_6e5010:
fld dword ptr [esp + 020h]
push 040400000h
fadd dword ptr [eax]
lea edx, [esp + 024h]
push edx
mov ecx, offset TheCamera
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 02Ch]
fadd dword ptr [eax + 4]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 030h]
fadd dword ptr [eax + 8]
fstp dword ptr [esp + 030h]
call near ptr CCamera__IsSphereVisible
test al, al
jne near ptr loc_6e515a
push 0
lea eax, [esp + 01Ch]
push eax
lea ecx, [esp + 01Ch]
push ecx
lea edx, [esp + 02Ch]
push edx
call near ptr sub_6ea960
add esp, 010h
test al, al
je near ptr loc_6e515a
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_863214]
fnstsw ax
test ah, 041h
jne near ptr loc_6e515a
mov ecx, edi
call near ptr sub_6e4040
mov ecx, dword ptr [esp + 020h]
mov edx, dword ptr [esp + 024h]
mov esi, eax
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 034h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
push esi
mov ecx, edi
mov dword ptr [esp + 02Ch], esi
call near ptr sub_6e4510
test al, al
je near ptr loc_6e515a
imul esi, esi, 02Ch
add esi, offset unk_8d3698
mov ecx, 0Bh
lea edi, [esp + 02Ch]
rep movsd
movzx edx, byte ptr [esp + 031h]
movzx eax, byte ptr [esp + 030h]
push edx
push eax
call near ptr random
add esp, 8
mov ecx, ebp
mov ebx, eax
call near ptr _ZN6List_c11GetNumItemsEv
cmp eax, ebx
jge short loc_6e50f6
mov ecx, ebp
call near ptr _ZN6List_c11GetNumItemsEv
mov ebx, eax
loc_6e50f6:
xor edi, edi
xor ebp, ebp
test ebx, ebx
jle short loc_6e5156
mov edi, edi
loc_6e5100:
mov ecx, dword ptr [esp + 010h]
add ecx, 01A00h
call near ptr _ZN6List_c10RemoveHeadEv
mov ecx, dword ptr [esp + 014h]
mov edx, dword ptr [esp + 018h]
push ecx
mov ecx, dword ptr [esp + 020h]
push edx
mov esi, eax
push edi
lea eax, [esp + 02Ch]
push eax
push ecx
mov ecx, esi
call near ptr sub_6e4160
test al, al
mov ecx, dword ptr [esp + 010h]
push esi
je short loc_6e513e
add ecx, 01A0Ch
jmp short loc_6e5146
loc_6e513e:
mov ebx, ebp
add ecx, 01A00h
loc_6e5146:
call near ptr _ZN6List_c7AddItemEP10ListItem_c
test edi, edi
jne short loc_6e5151
mov edi, esi
loc_6e5151:
inc ebp
cmp ebp, ebx
jl short loc_6e5100
loc_6e5156:
mov edi, dword ptr [esp + 010h]
loc_6e515a:
mov ecx, dword ptr [edi + 01A0Ch]
xor ebp, ebp
cmp ecx, ebp
je short loc_6e517f
mov ebx, dword ptr [esp + 05Ch]
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_6e5170:
mov esi, dword ptr [ecx + 4]
push ebx
call near ptr sub_6e4670
cmp esi, ebp
mov ecx, esi
jne short loc_6e5170
loc_6e517f:
mov esi, dword ptr [edi + 01A0Ch]
cmp esi, ebp
je short loc_6e51d9
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_6e5190:
mov al, byte ptr [esi + 0Dh]
test al, al
mov edi, dword ptr [esi + 4]
je short loc_6e51d3
push esi
mov ecx, offset unk_c1f93c
call near ptr _ZN6List_c10RemoveItemEP10ListItem_c
push esi
mov ecx, offset unk_c1f930
call near ptr _ZN6List_c7AddItemEP10ListItem_c
mov edx, dword ptr [esi + 8]
push edx
call near ptr _ZN6CWorld6RemoveEP7CEntity
mov ecx, dword ptr [esi + 8]
add esp, 4
cmp ecx, ebp
je short loc_6e51c9
mov eax, dword ptr [ecx]
push 1
call dword ptr [eax]
loc_6e51c9:
mov dword ptr [esi + 8], ebp
dec word ptr ds:[_ZN7CObject14nNoTempObjectsE]
loc_6e51d3:
cmp edi, ebp
mov esi, edi
jne short loc_6e5190
loc_6e51d9:
pop edi
pop esi
pop ebp
pop ebx
add esp, 048h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
