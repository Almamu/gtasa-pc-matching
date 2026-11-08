.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN12CAnimManager14ms_aAnimBlocksE:byte
extern _ZN12CAnimManager15AddAnimBlockRefEi:near
extern _ZN12CAnimManager16GetAnimBlockNameE12AssocGroupId:near
extern _ZN12CAnimManager17GetAnimationBlockEPKc:near
extern _ZN12CAnimManager18RemoveAnimBlockRefEi:near
extern _ZN12CAnimManager19ms_aAnimAssocGroupsE:byte
extern _ZN16CTaskSimpleFight12m_aComboDataE:byte
extern unk_c17155:byte
public sub_61c7f0
public loc_61c82a
public loc_61c846
public loc_61c84d
public loc_61c860
public loc_61c89b
public loc_61c8a8
public loc_61c8b4
public loc_61c8d1
public loc_61c921
public loc_61c928
public loc_61c92f
public loc_61c951
public loc_61c97a
public loc_61c99a
public loc_61c99c
.text segment byte public use32 'CODE'
sub_61c7f0:
push ebx
mov bl, byte ptr [esp + 0Ch]
test bl, bl
push edi
mov edi, ecx
jge short loc_61c84d
mov ecx, dword ptr [edi + 0Ch]
cmp ecx, 021h
je short loc_61c846
mov al, byte ptr [edi + 0Ah]
test al, al
jne short loc_61c846
mov edx, dword ptr ds:[_ZN12CAnimManager19ms_aAnimAssocGroupsE]
lea eax, [ecx + ecx*4]
mov eax, dword ptr [edx + eax*4]
test eax, eax
jne short loc_61c82a
push ecx
call near ptr _ZN12CAnimManager16GetAnimBlockNameE12AssocGroupId
push eax
call near ptr _ZN12CAnimManager17GetAnimationBlockEPKc
add esp, 8
loc_61c82a:
mov cl, byte ptr [eax + 010h]
test cl, cl
je short loc_61c846
sub eax, offset _ZN12CAnimManager14ms_aAnimBlocksE
sar eax, 5
push eax
call near ptr _ZN12CAnimManager15AddAnimBlockRefEi
add esp, 4
mov byte ptr [edi + 0Ah], 1
loc_61c846:
pop edi
xor al, al
pop ebx
ret 8
loc_61c84d:
cmp bl, 2
je short loc_61c860
test bl, bl
je short loc_61c860
cmp bl, 0Bh
jl short loc_61c846
cmp bl, 0Eh
jg short loc_61c846
loc_61c860:
push esi
mov esi, dword ptr [esp + 010h]
movsx eax, byte ptr [esi + 0718h]
imul eax, eax, 01Ch
mov eax, dword ptr [eax + esi*1 + 05A0h]
push 1
push eax
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov al, byte ptr [eax + 06Eh]
add esp, 8
cmp bl, 0Ch
mov byte ptr [esp + 014h], al
jne short loc_61c89b
mov cl, byte ptr [esi + 072Dh]
mov byte ptr [esp + 014h], cl
mov al, cl
jmp short loc_61c8d1
loc_61c89b:
cmp al, 4
jne short loc_61c8b4
cmp bl, 2
je short loc_61c8a8
test bl, bl
jne short loc_61c8d1
loc_61c8a8:
mov dl, byte ptr [esi + 072Dh]
mov byte ptr [esp + 014h], dl
mov al, dl
loc_61c8b4:
test bl, bl
jne short loc_61c8d1
movsx ecx, al
sub ecx, 4
imul ecx, ecx, 088h
test byte ptr [ecx + unk_c17155], 4
je near ptr loc_61c99a
loc_61c8d1:
movsx esi, al
sub esi, 4
imul esi, esi, 088h
mov edx, dword ptr [esi + _ZN16CTaskSimpleFight12m_aComboDataE]
cmp edx, 021h
lea esi, [esi + _ZN16CTaskSimpleFight12m_aComboDataE]
je near ptr loc_61c99c
mov ecx, dword ptr [edi + 0Ch]
cmp edx, ecx
je short loc_61c928
mov al, byte ptr [edi + 0Ah]
test al, al
je short loc_61c921
mov eax, dword ptr ds:[_ZN12CAnimManager19ms_aAnimAssocGroupsE]
lea edx, [ecx + ecx*4]
mov ecx, dword ptr [eax + edx*4]
sub ecx, offset _ZN12CAnimManager14ms_aAnimBlocksE
sar ecx, 5
push ecx
call near ptr _ZN12CAnimManager18RemoveAnimBlockRefEi
add esp, 4
mov byte ptr [edi + 0Ah], 0
loc_61c921:
mov edx, dword ptr [esi]
mov dword ptr [edi + 0Ch], edx
jmp short loc_61c92f
loc_61c928:
mov cl, byte ptr [edi + 0Ah]
test cl, cl
jne short loc_61c99c
loc_61c92f:
mov ecx, dword ptr [edi + 0Ch]
mov edx, dword ptr ds:[_ZN12CAnimManager19ms_aAnimAssocGroupsE]
lea eax, [ecx + ecx*4]
mov eax, dword ptr [edx + eax*4]
test eax, eax
jne short loc_61c951
push ecx
call near ptr _ZN12CAnimManager16GetAnimBlockNameE12AssocGroupId
push eax
call near ptr _ZN12CAnimManager17GetAnimationBlockEPKc
add esp, 8
loc_61c951:
mov dl, byte ptr [eax + 010h]
mov ecx, eax
sub ecx, offset _ZN12CAnimManager14ms_aAnimBlocksE
sar ecx, 5
test dl, dl
je short loc_61c97a
push ecx
call near ptr _ZN12CAnimManager15AddAnimBlockRefEi
mov al, byte ptr [esp + 018h]
add esp, 4
pop esi
mov byte ptr [edi + 0Ah], 1
pop edi
pop ebx
ret 8
loc_61c97a:
add ecx, 063E7h
push 8
push ecx
call near ptr _ZN10CStreaming12RequestModelEii
mov al, byte ptr [edi + 026h]
add esp, 8
cmp al, 0Bh
jl short loc_61c99a
cmp al, 0Eh
jg short loc_61c99a
mov byte ptr [edi + 026h], 0Bh
loc_61c99a:
mov al, 4
loc_61c99c:
pop esi
pop edi
pop ebx
ret 8
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
