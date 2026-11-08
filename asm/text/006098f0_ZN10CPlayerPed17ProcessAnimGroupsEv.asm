.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CPlayerPed__ReApplyMoveAnims:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN12CAnimManager14ms_aAnimBlocksE:byte
extern _ZN12CAnimManager15AddAnimBlockRefEi:near
extern _ZN12CAnimManager16GetAnimBlockNameE12AssocGroupId:near
extern _ZN12CAnimManager17GetAnimationBlockEPKc:near
extern _ZN12CAnimManager18RemoveAnimBlockRefEi:near
extern _ZN12CAnimManager19ms_aAnimAssocGroupsE:byte
extern _ZN15CPedClothesDesc21GetIsWearingBalaclavaEv:near
extern _ZN18CVisibilityPlugins17GetClumpModelInfoEP7RpClump:near
extern _ZN4CCam22Using3rdPersonMouseCamEv:near
extern _ZN4CPed14GetWeaponSkillEv:near
extern _ZN4CPed23CanStrafeOrMouseControlEv:near
extern _ZNK16CPedIntelligence14GetTaskJetPackEv:near
extern _ZN16CTaskSimpleFight12m_aComboDataE:byte
extern sub_5a81b0:near
extern unk_86d1d0:byte
extern unk_86d1d4:byte
extern unk_b6f081:byte
extern unk_b6f19c:byte
public _ZN10CPlayerPed17ProcessAnimGroupsEv
public loc_609922
public loc_60994d
public loc_609989
public loc_6099a2
public loc_6099f7
public loc_6099fe
public loc_609a05
public loc_609a0c
public loc_609a13
public loc_609a1a
public loc_609a1f
public loc_609a3b
public loc_609a44
public loc_609a59
public loc_609acd
public loc_609aec
public loc_609b12
public loc_609b31
public loc_609b3e
public loc_609b74
public loc_609b93
public loc_609bbb
public loc_609bbf
public loc_609bf2
public loc_609c2f
public loc_609c34
public loc_609c5a
public loc_609c73
.text segment byte public use32 'CODE'
_ZN10CPlayerPed17ProcessAnimGroupsEv:
push ecx
push ebp
push esi
mov esi, ecx
mov ecx, dword ptr [esi + 0480h]
fld dword ptr [ecx + 050h]
push edi
fcomp dword ptr ds:[unk_86d1d4]
mov edi, dword ptr [esi + 04D4h]
fnstsw ax
test ah, 041h
jne short loc_609922
fld dword ptr [ecx + 050h]
fcomp dword ptr ds:[unk_86d1d0]
fnstsw ax
test ah, 5
jnp short loc_60994d
loc_609922:
movzx ecx, byte ptr ds:[unk_b6f081]
imul ecx, ecx, 0238h
add ecx, offset unk_b6f19c
call near ptr _ZN4CCam22Using3rdPersonMouseCamEv
test al, al
je short loc_60994d
mov ecx, esi
call near ptr _ZN4CPed23CanStrafeOrMouseControlEv
test al, al
jne near ptr loc_609a1a
loc_60994d:
mov eax, dword ptr [esi + 04F4h]
xor edi, edi
test eax, eax
je short loc_609989
push eax
call near ptr _ZN18CVisibilityPlugins17GetClumpModelInfoEP7RpClump
mov ebp, eax
add esp, 4
test ebp, ebp
je short loc_609989
mov eax, dword ptr [ebp]
mov ecx, ebp
call dword ptr [eax + 010h]
cmp al, 4
jne short loc_609989
mov edi, dword ptr [ebp + 024h]
cmp edi, 023h
je near ptr loc_609a13
cmp edi, 024h
je near ptr loc_609a13
loc_609989:
mov ecx, dword ptr [esi + 047Ch]
call near ptr _ZNK16CPedIntelligence14GetTaskJetPackEv
test eax, eax
je short loc_6099a2
mov eax, 046h
jmp near ptr loc_609a44
loc_6099a2:
cmp edi, 5
je short loc_609a0c
cmp edi, 6
je short loc_609a0c
cmp edi, 7
je short loc_609a0c
cmp edi, 9
je short loc_609a05
cmp edi, 025h
je short loc_609a05
cmp edi, 026h
je short loc_609a05
cmp edi, 01Fh
je short loc_6099fe
cmp edi, 01Eh
je short loc_6099fe
cmp edi, 01Bh
je short loc_6099fe
cmp edi, 019h
je short loc_6099fe
cmp edi, 022h
je short loc_6099fe
cmp edi, 021h
je short loc_6099fe
mov eax, dword ptr [esi + 0480h]
mov ecx, dword ptr [eax + 4]
call near ptr _ZN15CPedClothesDesc21GetIsWearingBalaclavaEv
test al, al
je short loc_6099f7
mov eax, 045h
jmp short loc_609a44
loc_6099f7:
mov edi, 036h
jmp short loc_609a1f
loc_6099fe:
mov edi, 03Ch
jmp short loc_609a3b
loc_609a05:
mov edi, 042h
jmp short loc_609a3b
loc_609a0c:
mov edi, 03Fh
jmp short loc_609a3b
loc_609a13:
mov edi, 039h
jmp short loc_609a3b
loc_609a1a:
cmp edi, 036h
jne short loc_609a3b
loc_609a1f:
cmp dword ptr [esi + 0598h], 1
jne short loc_609a3b
movsx ecx, word ptr [esi + 022h]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [edx + 024h]
cmp eax, 036h
jne short loc_609a44
loc_609a3b:
call near ptr sub_5a81b0
lea eax, [edi + eax*1 - 036h]
loc_609a44:
cmp dword ptr [esi + 04D4h], eax
je short loc_609a59
mov ecx, esi
mov dword ptr [esi + 04D4h], eax
call near ptr CPlayerPed__ReApplyMoveAnims
loc_609a59:
movsx eax, byte ptr [esi + 0718h]
imul eax, eax, 01Ch
mov edi, dword ptr [eax + esi*1 + 05A0h]
push ebx
mov ecx, esi
call near ptr _ZN4CPed14GetWeaponSkillEv
push eax
push edi
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov ecx, dword ptr [eax]
xor bl, bl
xor ebp, ebp
add esp, 8
cmp ecx, ebp
mov byte ptr [esp + 013h], bl
jne near ptr loc_609c73
mov ecx, dword ptr [esi + 046Ch]
test ch, 1
jne near ptr loc_609c73
mov al, byte ptr [eax + 06Eh]
cmp al, 4
je near ptr loc_609b31
mov edx, dword ptr [esi + 0480h]
movsx ecx, al
mov eax, dword ptr [edx + 048h]
sub ecx, 4
imul ecx, ecx, 088h
mov edi, dword ptr [ecx + _ZN16CTaskSimpleFight12m_aComboDataE]
cmp edi, eax
je short loc_609b3e
cmp eax, ebp
je short loc_609acd
mov bl, 1
loc_609acd:
mov ecx, dword ptr ds:[_ZN12CAnimManager19ms_aAnimAssocGroupsE]
lea eax, [edi + edi*4]
mov eax, dword ptr [ecx + eax*4]
cmp eax, ebp
jne short loc_609aec
push edi
call near ptr _ZN12CAnimManager16GetAnimBlockNameE12AssocGroupId
push eax
call near ptr _ZN12CAnimManager17GetAnimationBlockEPKc
add esp, 8
loc_609aec:
mov dl, byte ptr [eax + 010h]
mov ecx, eax
sub ecx, offset _ZN12CAnimManager14ms_aAnimBlocksE
sar ecx, 5
cmp dl, 1
je short loc_609b12
add ecx, 063E7h
push 8
push ecx
call near ptr _ZN10CStreaming12RequestModelEii
add esp, 8
jmp short loc_609b3e
loc_609b12:
mov edx, dword ptr [esi + 0480h]
cmp dword ptr [edx + 048h], ebp
jne short loc_609b3e
push ecx
call near ptr _ZN12CAnimManager15AddAnimBlockRefEi
mov eax, dword ptr [esi + 0480h]
add esp, 4
mov dword ptr [eax + 048h], edi
jmp short loc_609b3e
loc_609b31:
mov ecx, dword ptr [esi + 0480h]
cmp dword ptr [ecx + 048h], ebp
je short loc_609b3e
mov bl, 1
loc_609b3e:
mov al, byte ptr [esi + 072Dh]
cmp al, 4
je near ptr loc_609c5a
movzx edx, al
mov eax, dword ptr [esi + 0480h]
mov eax, dword ptr [eax + 04Ch]
sub edx, 4
imul edx, edx, 088h
mov edi, dword ptr [edx + _ZN16CTaskSimpleFight12m_aComboDataE]
cmp edi, eax
je short loc_609bbb
cmp eax, ebp
je short loc_609b74
mov byte ptr [esp + 013h], 1
loc_609b74:
mov edx, dword ptr ds:[_ZN12CAnimManager19ms_aAnimAssocGroupsE]
lea ecx, [edi + edi*4]
mov eax, dword ptr [edx + ecx*4]
cmp eax, ebp
jne short loc_609b93
push edi
call near ptr _ZN12CAnimManager16GetAnimBlockNameE12AssocGroupId
push eax
call near ptr _ZN12CAnimManager17GetAnimationBlockEPKc
add esp, 8
loc_609b93:
mov dl, byte ptr [eax + 010h]
mov ecx, eax
sub ecx, offset _ZN12CAnimManager14ms_aAnimBlocksE
sar ecx, 5
cmp dl, 1
je near ptr loc_609c34
add ecx, 063E7h
push 8
push ecx
call near ptr _ZN10CStreaming12RequestModelEii
add esp, 8
loc_609bbb:
test bl, bl
je short loc_609bf2
loc_609bbf:
mov eax, dword ptr [esi + 0480h]
mov eax, dword ptr [eax + 048h]
cmp eax, ebp
je short loc_609bf2
mov edx, dword ptr ds:[_ZN12CAnimManager19ms_aAnimAssocGroupsE]
lea ecx, [eax + eax*4]
mov eax, dword ptr [edx + ecx*4]
sub eax, offset _ZN12CAnimManager14ms_aAnimBlocksE
sar eax, 5
push eax
call near ptr _ZN12CAnimManager18RemoveAnimBlockRefEi
mov ecx, dword ptr [esi + 0480h]
add esp, 4
mov dword ptr [ecx + 048h], ebp
loc_609bf2:
mov al, byte ptr [esp + 013h]
test al, al
pop ebx
je short loc_609c2f
mov edx, dword ptr [esi + 0480h]
mov eax, dword ptr [edx + 04Ch]
cmp eax, ebp
je short loc_609c2f
mov ecx, dword ptr ds:[_ZN12CAnimManager19ms_aAnimAssocGroupsE]
lea eax, [eax + eax*4]
mov edx, dword ptr [ecx + eax*4]
sub edx, offset _ZN12CAnimManager14ms_aAnimBlocksE
sar edx, 5
push edx
call near ptr _ZN12CAnimManager18RemoveAnimBlockRefEi
mov eax, dword ptr [esi + 0480h]
add esp, 4
mov dword ptr [eax + 04Ch], ebp
loc_609c2f:
pop edi
pop esi
pop ebp
pop ecx
ret
loc_609c34:
mov eax, dword ptr [esi + 0480h]
cmp dword ptr [eax + 04Ch], ebp
jne near ptr loc_609bbb
push ecx
call near ptr _ZN12CAnimManager15AddAnimBlockRefEi
mov ecx, dword ptr [esi + 0480h]
add esp, 4
mov dword ptr [ecx + 04Ch], edi
jmp near ptr loc_609bbb
loc_609c5a:
mov edx, dword ptr [esi + 0480h]
cmp dword ptr [edx + 04Ch], ebp
je near ptr loc_609bbb
mov byte ptr [esp + 013h], 1
jmp near ptr loc_609bbb
loc_609c73:
mov byte ptr [esp + 013h], 1
jmp near ptr loc_609bbf
db 090h,090h,090h
.text ends
end
