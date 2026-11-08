.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf:near
extern _ZN12CAnimManager14ms_aAnimBlocksE:byte
extern _ZN12CAnimManager15AddAnimBlockRefEi:near
extern _ZN12CAnimManager16GetAnimBlockNameE12AssocGroupId:near
extern _ZN12CAnimManager17GetAnimationBlockEPKc:near
extern _ZN12CAnimManager18RemoveAnimBlockRefEi:near
extern _ZN12CAnimManager19ms_aAnimAssocGroupsE:byte
extern _ZN16CTaskSimpleFight17FinishMeleeAnimCBEP21CAnimBlendAssociationPv:near
extern _ZN20CDefaultAnimCallback13DefaultAnimCBEP21CAnimBlendAssociationPv:near
extern _ZN21CAnimBlendAssociation14SetCurrentTimeEf:near
extern _ZN21CAnimBlendAssociation17SetDeleteCallbackEPFvPS_PvES1_:near
extern _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_:near
extern _ZN4CPed12SetMoveStateE10eMoveState:near
extern _ZN6CStats23GetFatAndMuscleModifierE17eStatModAbilities:near
extern _ZNK16CPedIntelligence11GetTaskDuckEb:near
extern _ZNK4CPed8IsPlayerEv:near
extern fOne:byte
extern fZero:byte
extern _ZN16CTaskSimpleFight12m_aComboDataE:byte
extern sub_61c9b0:near
extern unk_c17114:byte
extern unk_c17155:byte
public sub_623b10
public loc_623b39
public loc_623b59
public loc_623bd9
public loc_623c1c
public loc_623c55
public loc_623c7f
public loc_623c9b
public loc_623cda
public loc_623ce5
public loc_623cec
public loc_623d0d
public loc_623d2c
public loc_623d2e
public loc_623d73
public loc_623d93
public loc_623d97
public loc_623de3
public loc_623e0c
public loc_623e21
public loc_623e4f
public loc_623e66
public loc_623e70
public loc_623e7a
public loc_623e7f
public loc_623e8c
public loc_623e92
public loc_623ec9
public loc_623ef7
public loc_623f19
public loc_623f68
public loc_623f9a
public loc_623fae
public loc_623fb7
public loc_623fc0
public loc_623fc2
public loc_623fd5
public loc_623fda
public loc_623fee
public loc_623ff3
public loc_624006
public loc_624012
public loc_624042
public loc_624047
public loc_624054
public loc_624069
public loc_62406d
public loc_624071
public loc_624073
public loc_62407a
public loc_624084
public loc_624098
.text segment byte public use32 'CODE'
sub_623b10:
mov eax, dword ptr [esp + 8]
test eax, eax
push esi
mov esi, ecx
db 0Fh,08Ch,05Bh,05h,00h,00h ; jl 0x62407a
mov ecx, dword ptr [esi + 01Ch]
test ecx, ecx
je short loc_623b39
push 0
push offset _ZN20CDefaultAnimCallback13DefaultAnimCBEP21CAnimBlendAssociationPv
call near ptr _ZN21CAnimBlendAssociation17SetDeleteCallbackEPFvPS_PvES1_
mov dword ptr [esi + 01Ch], 0
loc_623b39:
push ebx
mov bl, byte ptr [esi + 026h]
movsx eax, bl
cmp eax, 012h
db 0Fh,087h,02Ah,05h,00h,00h ; ja 0x624073
db 0Fh,0B6h,080h ; movzx eax, byte ptr [eax + 0x624098]
dd offset loc_624098
push ebp
push edi
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x624084]
dd offset loc_624084
loc_623b59:
movsx edx, byte ptr [esi + 024h]
mov al, byte ptr [esp + 018h]
mov edi, dword ptr [esp + 014h]
sub edx, 4
imul edx, edx, 088h
movsx ecx, al
push 041000000h
add ecx, 0D6h
mov byte ptr [esi + 025h], al
mov byte ptr [esi + 014h], 1
mov eax, dword ptr [edx + _ZN16CTaskSimpleFight12m_aComboDataE]
push ecx
mov ecx, dword ptr [edi + 018h]
push eax
push ecx
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
add esp, 010h
push esi
push offset _ZN16CTaskSimpleFight17FinishMeleeAnimCBEP21CAnimBlendAssociationPv
mov ecx, eax
mov dword ptr [esi + 01Ch], eax
call near ptr _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_
cmp byte ptr [esi + 025h], 3
jne short loc_623bd9
mov ecx, dword ptr [esi + 01Ch]
fld dword ptr [ecx + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp short loc_623bd9
movsx edx, byte ptr [esi + 024h]
sub edx, 4
imul edx, edx, 088h
mov eax, dword ptr [edx + unk_c17114]
push eax
call near ptr _ZN21CAnimBlendAssociation14SetCurrentTimeEf
loc_623bd9:
mov eax, dword ptr [edi + 0480h]
test eax, eax
je near ptr loc_624071
push 3
call near ptr _ZN6CStats23GetFatAndMuscleModifierE17eStatModAbilities
mov ecx, dword ptr [esi + 01Ch]
fstp dword ptr [ecx + 024h]
mov al, byte ptr [esi + 025h]
add esp, 4
cmp al, 4
jge near ptr loc_624071
push 1
mov ecx, edi
call near ptr _ZN4CPed12SetMoveStateE10eMoveState
mov cl, byte ptr [esi + 026h]
pop edi
pop ebp
pop ebx
mov byte ptr [esi + 027h], cl
mov byte ptr [esi + 026h], 0
pop esi
ret 8
loc_623c1c:
mov ebp, dword ptr [esp + 014h]
mov byte ptr [esi + 024h], 0
mov byte ptr [esi + 025h], 0
mov byte ptr [esi + 014h], 0
cmp dword ptr [ebp + 0534h], 4
jl short loc_623c55
mov ecx, ebp
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_623c55
mov cl, byte ptr [esi + 026h]
pop edi
pop ebp
pop ebx
mov byte ptr [esi + 8], 1
mov byte ptr [esi + 027h], cl
mov byte ptr [esi + 026h], 0
pop esi
ret 8
loc_623c55:
movsx edx, byte ptr [ebp + 0718h]
imul edx, edx, 01Ch
mov eax, dword ptr [edx + ebp*1 + 05A0h]
push 1
push eax
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov bl, byte ptr [eax + 06Eh]
add esp, 8
cmp bl, 4
jne short loc_623c7f
mov bl, byte ptr [ebp + 072Dh]
loc_623c7f:
movsx edi, bl
sub edi, 4
imul edi, edi, 088h
test byte ptr [edi + unk_c17155], 4
jne short loc_623c9b
mov cl, 4
jmp near ptr loc_623d2e
loc_623c9b:
mov ecx, dword ptr [edi + _ZN16CTaskSimpleFight12m_aComboDataE]
cmp ecx, 021h
je near ptr loc_623d2c
mov eax, dword ptr [esi + 0Ch]
cmp ecx, eax
je short loc_623ce5
mov cl, byte ptr [esi + 0Ah]
test cl, cl
je short loc_623cda
mov ecx, dword ptr ds:[_ZN12CAnimManager19ms_aAnimAssocGroupsE]
lea eax, [eax + eax*4]
mov edx, dword ptr [ecx + eax*4]
sub edx, offset _ZN12CAnimManager14ms_aAnimBlocksE
sar edx, 5
push edx
call near ptr _ZN12CAnimManager18RemoveAnimBlockRefEi
add esp, 4
mov byte ptr [esi + 0Ah], 0
loc_623cda:
mov eax, dword ptr [edi + _ZN16CTaskSimpleFight12m_aComboDataE]
mov dword ptr [esi + 0Ch], eax
jmp short loc_623cec
loc_623ce5:
mov al, byte ptr [esi + 0Ah]
test al, al
jne short loc_623d2c
loc_623cec:
mov ecx, dword ptr [esi + 0Ch]
mov eax, dword ptr ds:[_ZN12CAnimManager19ms_aAnimAssocGroupsE]
lea edx, [ecx + ecx*4]
mov eax, dword ptr [eax + edx*4]
test eax, eax
jne short loc_623d0d
push ecx
call near ptr _ZN12CAnimManager16GetAnimBlockNameE12AssocGroupId
push eax
call near ptr _ZN12CAnimManager17GetAnimationBlockEPKc
add esp, 8
loc_623d0d:
mov dl, byte ptr [eax + 010h]
mov ecx, eax
sub ecx, offset _ZN12CAnimManager14ms_aAnimBlocksE
sar ecx, 5
test dl, dl
je short loc_623d73
push ecx
call near ptr _ZN12CAnimManager15AddAnimBlockRefEi
add esp, 4
mov byte ptr [esi + 0Ah], 1
loc_623d2c:
mov cl, bl
loc_623d2e:
mov edx, dword ptr [esi + 020h]
test edx, edx
mov byte ptr [esi + 024h], cl
jne short loc_623d97
mov eax, dword ptr [ebp + 018h]
movsx ecx, cl
sub ecx, 4
imul ecx, ecx, 088h
mov edx, dword ptr [ecx + _ZN16CTaskSimpleFight12m_aComboDataE]
push 041000000h
push 0DFh
push edx
push eax
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
add esp, 010h
push esi
push offset _ZN16CTaskSimpleFight17FinishMeleeAnimCBEP21CAnimBlendAssociationPv
mov ecx, eax
mov dword ptr [esi + 020h], eax
call near ptr _ZN21CAnimBlendAssociation17SetDeleteCallbackEPFvPS_PvES1_
jmp short loc_623de3
loc_623d73:
add ecx, 063E7h
push 8
push ecx
call near ptr _ZN10CStreaming12RequestModelEii
mov al, byte ptr [esi + 026h]
add esp, 8
cmp al, 0Bh
jl short loc_623d93
cmp al, 0Eh
jg short loc_623d93
mov byte ptr [esi + 026h], 0Bh
loc_623d93:
mov cl, 4
jmp short loc_623d2e
loc_623d97:
fld dword ptr [edx + 018h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp short loc_623de3
fld dword ptr [edx + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp short loc_623de3
mov eax, dword ptr [ebp + 018h]
movsx ecx, cl
sub ecx, 4
imul ecx, ecx, 088h
mov edx, dword ptr [ecx + _ZN16CTaskSimpleFight12m_aComboDataE]
push 041000000h
push 0DFh
push edx
push eax
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
add esp, 010h
mov dword ptr [esi + 020h], eax
loc_623de3:
mov ecx, ebp
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_623e0c
mov eax, dword ptr [ebp + 0480h]
add eax, 0Ch
push ebp
mov ecx, esi
mov dword ptr [eax], 0
mov dword ptr [eax + 4], 0
call near ptr sub_61c9b0
loc_623e0c:
mov cl, byte ptr [esi + 026h]
pop edi
pop ebp
pop ebx
mov byte ptr [esi + 024h], 0
mov byte ptr [esi + 027h], cl
mov byte ptr [esi + 026h], 0
pop esi
ret 8
loc_623e21:
mov edi, dword ptr [esp + 014h]
mov ecx, edi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne near ptr loc_624071
mov byte ptr [esi + 014h], al
mov al, byte ptr [esi + 026h]
cmp al, 7
mov byte ptr [esi + 024h], 1
jne short loc_623e4f
push 041000000h
mov byte ptr [esi + 025h], 0
push 02Dh
jmp short loc_623e8c
loc_623e4f:
cmp al, 9
jne short loc_623e66
push 041000000h
push 02Eh
mov byte ptr [esi + 025h], 2
mov edx, dword ptr [edi + 018h]
push 0
push edx
jmp short loc_623e92
loc_623e66:
cmp al, 8
jne short loc_623e70
mov byte ptr [esi + 025h], 1
jmp short loc_623e7f
loc_623e70:
cmp al, 0Ah
jne short loc_623e7a
mov byte ptr [esi + 025h], 2
jmp short loc_623e7f
loc_623e7a:
sub al, 3
mov byte ptr [esi + 025h], al
loc_623e7f:
movsx eax, byte ptr [esi + 025h]
push 041000000h
add eax, 029h
push eax
loc_623e8c:
mov ecx, dword ptr [edi + 018h]
push 0
push ecx
loc_623e92:
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
add esp, 010h
mov dword ptr [esi + 01Ch], eax
cmp byte ptr [esi + 026h], 3
push esi
push offset _ZN16CTaskSimpleFight17FinishMeleeAnimCBEP21CAnimBlendAssociationPv
jne short loc_623ec9
mov ecx, dword ptr [esi + 01Ch]
call near ptr _ZN21CAnimBlendAssociation17SetDeleteCallbackEPFvPS_PvES1_
mov eax, dword ptr [esi + 01Ch]
or byte ptr [eax + 02Eh], 4
mov cl, byte ptr [esi + 026h]
pop edi
pop ebp
pop ebx
mov byte ptr [esi + 027h], cl
mov byte ptr [esi + 026h], 0
pop esi
ret 8
loc_623ec9:
mov eax, dword ptr [esi + 01Ch]
and byte ptr [eax + 02Eh], 0FDh
mov eax, dword ptr [esi + 01Ch]
and byte ptr [eax + 02Eh], 0DFh
mov eax, dword ptr [esi + 01Ch]
or byte ptr [eax + 02Eh], 8
mov ecx, dword ptr [esi + 01Ch]
call near ptr _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_
mov cl, byte ptr [esi + 026h]
pop edi
pop ebp
pop ebx
mov byte ptr [esi + 027h], cl
mov byte ptr [esi + 026h], 0
pop esi
ret 8
loc_623ef7:
movsx edx, byte ptr [esi + 024h]
sub edx, 4
imul edx, edx, 088h
mov byte ptr [esi + 025h], 0
mov byte ptr [esi + 014h], 0
test byte ptr [edx + unk_c17155], 2
jne short loc_623f19
mov byte ptr [esi + 024h], 4
loc_623f19:
movsx eax, byte ptr [esi + 024h]
mov edx, dword ptr [esp + 014h]
sub eax, 4
imul eax, eax, 088h
mov ecx, dword ptr [eax + _ZN16CTaskSimpleFight12m_aComboDataE]
mov eax, dword ptr [edx + 018h]
push 041000000h
push 0DEh
push ecx
push eax
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
add esp, 010h
push esi
push offset _ZN16CTaskSimpleFight17FinishMeleeAnimCBEP21CAnimBlendAssociationPv
mov ecx, eax
mov dword ptr [esi + 01Ch], eax
call near ptr _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_
mov cl, byte ptr [esi + 026h]
pop edi
pop ebp
pop ebx
mov byte ptr [esi + 027h], cl
mov byte ptr [esi + 026h], 0
pop esi
ret 8
loc_623f68:
mov edi, dword ptr [esp + 014h]
mov eax, dword ptr [edi + 0480h]
xor ebp, ebp
cmp eax, ebp
je short loc_623fae
push edi
mov ecx, esi
mov dword ptr [eax + 0Ch], ebp
mov dword ptr [eax + 010h], ebp
call near ptr sub_61c9b0
cmp bl, 011h
jne short loc_623f9a
mov ecx, dword ptr [edi + 0480h]
mov dword ptr [ecx + 014h], 040000000h
jmp short loc_623fda
loc_623f9a:
cmp bl, 010h
jne short loc_623fd5
mov edx, dword ptr [edi + 0480h]
mov dword ptr [edx + 014h], 03F800000h
jmp short loc_623ff3
loc_623fae:
cmp bl, 011h
jne short loc_623fb7
push 6
jmp short loc_623fc2
loc_623fb7:
cmp bl, 010h
jne short loc_623fc0
push 4
jmp short loc_623fc2
loc_623fc0:
push 1
loc_623fc2:
mov ecx, edi
call near ptr _ZN4CPed12SetMoveStateE10eMoveState
mov eax, dword ptr [edi + 0534h]
mov dword ptr [edi + 0538h], eax
loc_623fd5:
cmp bl, 011h
jne short loc_623fee
loc_623fda:
mov ecx, dword ptr [edi + 04D4h]
mov edx, dword ptr [edi + 018h]
push 041000000h
push 1
push ecx
push edx
jmp short loc_624054
loc_623fee:
cmp bl, 010h
jne short loc_624006
loc_623ff3:
mov eax, dword ptr [edi + 04D4h]
mov ecx, dword ptr [edi + 018h]
push 041000000h
push ebp
push eax
push ecx
jmp short loc_624054
loc_624006:
cmp bl, 0Fh
jne short loc_624012
push 040800000h
jmp short loc_624047
loc_624012:
cmp bl, 012h
jne short loc_624042
test dword ptr [edi + 046Ch], 04000000h
je short loc_624042
mov ecx, dword ptr [edi + 047Ch]
push 1
call near ptr _ZNK16CPedIntelligence11GetTaskDuckEb
test eax, eax
je short loc_624042
mov ecx, dword ptr [edi + 018h]
push 040800000h
push 037h
push ebp
push ecx
jmp short loc_624054
loc_624042:
push 040000000h
loc_624047:
mov edx, dword ptr [edi + 04D4h]
mov eax, dword ptr [edi + 018h]
push 3
push edx
push eax
loc_624054:
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
mov eax, dword ptr [esi + 020h]
add esp, 010h
cmp eax, ebp
je short loc_624069
and byte ptr [eax + 02Eh], 0FEh
jmp short loc_62406d
loc_624069:
mov byte ptr [esi + 8], 1
loc_62406d:
mov byte ptr [esi + 026h], 010h
loc_624071:
pop edi
pop ebp
loc_624073:
mov cl, byte ptr [esi + 026h]
mov byte ptr [esi + 027h], cl
pop ebx
loc_62407a:
mov byte ptr [esi + 026h], 0
pop esi
ret 8
mov edi, edi
loc_624084:
dd offset loc_623c1c
dd offset loc_623f68
dd offset loc_623ef7
dd offset loc_623e21
dd offset loc_623b59
loc_624098:
db 00h,01h,02h,03h,03h,03h,03h,03h,03h,03h,03h,04h,04h,04h,04h,01h
db 01h,01h,01h,090h,090h,090h,090h,090h
.text ends
end
