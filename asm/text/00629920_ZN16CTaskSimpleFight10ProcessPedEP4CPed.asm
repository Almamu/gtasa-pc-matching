.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__Scale_0:near
extern _ZN10CPlayerPed16GetPadFromPlayerEv:near
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf:near
extern _ZN12CAnimManager14ms_aAnimBlocksE:byte
extern _ZN12CAnimManager15AddAnimBlockRefEi:near
extern _ZN12CAnimManager16GetAnimBlockNameE12AssocGroupId:near
extern _ZN12CAnimManager17GetAnimationBlockEPKc:near
extern _ZN12CAnimManager18RemoveAnimBlockRefEi:near
extern _ZN12CAnimManager19ms_aAnimAssocGroupsE:byte
extern _ZN16CTaskSimpleFight11FightStrikeEP4CPedR7CVector:near
extern _ZN16CTaskSimpleFight17FinishMeleeAnimCBEP21CAnimBlendAssociationPv:near
extern _ZN17CAEPedAudioEntity13AddAudioEventEiffP9CPhysicalhij:near
extern _ZN20CDefaultAnimCallback13DefaultAnimCBEP21CAnimBlendAssociationPv:near
extern _ZN21CAnimBlendAssociation14SetCurrentTimeEf:near
extern _ZN21CAnimBlendAssociation17SetDeleteCallbackEPFvPS_PvES1_:near
extern _ZN23CAEPedWeaponAudioEntity13AddAudioEventEi:near
extern _ZN4CPad9GetTargetEv:near
extern _ZN4CPed12SetMoveStateE10eMoveState:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN7CCamera20m_bUseMouse3rdPersonE:byte
extern _ZNK4CPed8IsPlayerEv:near
extern _ZmlRK7CMatrixRK7CVector:near
extern __ftol2:near
extern _vectorOpPlus:near
extern fZero:byte
extern _ZN16CTaskSimpleFight12m_aComboDataE:byte
extern _ZN16CTaskSimpleFight12m_aHitOffsetE:byte
extern sub_61c7f0:near
extern sub_61c9b0:near
extern sub_623b10:near
extern sub_624710:near
extern sub_624a40:near
extern unk_858b38:byte
extern unk_858c20:byte
extern unk_858c4c:byte
extern unk_858c58:byte
extern unk_859c3c:byte
extern unk_8d2e3c:byte
extern unk_8d2e94:byte
extern unk_b6f32c:byte
extern unk_b6f330:byte
extern unk_b6f334:byte
extern unk_c17155:byte
public _ZN16CTaskSimpleFight10ProcessPedEP4CPed
public loc_629983
public loc_629986
public loc_629990
public loc_6299a4
public loc_6299bf
public loc_6299e2
public loc_629a0a
public loc_629a13
public loc_629a3c
public loc_629a6f
public loc_629a73
public loc_629aca
public loc_629ad5
public loc_629adc
public loc_629afd
public loc_629b22
public loc_629b42
public loc_629b44
public loc_629b9b
public loc_629bb2
public loc_629be2
public loc_629bf4
public loc_629c2d
public loc_629c3d
public loc_629c4e
public loc_629c87
public loc_629c9a
public loc_629ccf
public loc_629ce6
public loc_629d09
public loc_629d40
public loc_629d5d
public loc_629d6f
public loc_629d73
public loc_629da3
public loc_629dba
public loc_629dcd
public loc_629e79
public loc_629e88
public loc_629ee5
public loc_629ef7
public loc_629f5d
public loc_629f93
public loc_629fbc
public loc_629fc4
public loc_629fe9
public loc_629fee
public loc_629fef
public loc_629ff1
public loc_629ff7
public loc_62a00b
public loc_62a017
public loc_62a01a
public loc_62a02e
public loc_62a07d
public loc_62a083
public loc_62a089
.text segment byte public use32 'CODE'
_ZN16CTaskSimpleFight10ProcessPedEP4CPed:
sub esp, 018h
push ebp
push esi
mov esi, ecx
mov al, byte ptr [esi + 8]
xor ebp, ebp
test al, al
je short loc_629990
mov ecx, dword ptr [esi + 020h]
cmp ecx, ebp
je short loc_629986
push ebp
push offset _ZN20CDefaultAnimCallback13DefaultAnimCBEP21CAnimBlendAssociationPv
call near ptr _ZN21CAnimBlendAssociation17SetDeleteCallbackEPFvPS_PvES1_
mov ecx, dword ptr [esi + 020h]
fld dword ptr [ecx + 018h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_629983
fld dword ptr [ecx + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 1
jne short loc_629983
mov eax, dword ptr [esp + 024h]
mov ecx, dword ptr [eax + 04D4h]
mov edx, dword ptr [eax + 018h]
push 041000000h
push 3
push ecx
push edx
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
add esp, 010h
loc_629983:
mov dword ptr [esi + 020h], ebp
loc_629986:
pop esi
mov al, 1
pop ebp
add esp, 018h
ret 4
loc_629990:
mov al, byte ptr [esi + 024h]
test al, al
je short loc_6299a4
mov al, byte ptr [esi + 9]
test al, al
je short loc_6299a4
mov word ptr [esi + 012h], bp
jmp short loc_6299bf
loc_6299a4:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_858b38]
fmul dword ptr ds:[unk_858c4c]
call near ptr __ftol2
add word ptr [esi + 012h], ax
loc_6299bf:
mov al, byte ptr [esi + 9]
test al, al
jne short loc_6299e2
cmp byte ptr [esi + 026h], 1
jl near ptr loc_62a089
mov eax, dword ptr [esi + 01Ch]
cmp eax, ebp
je short loc_6299e2
cmp word ptr [eax + 02Ch], 02Fh
je near ptr loc_62a089
loc_6299e2:
mov eax, dword ptr [esi + 020h]
cmp eax, ebp
push ebx
mov ebx, dword ptr [esp + 028h]
push edi
jne near ptr loc_629b9b
mov cl, byte ptr [esi + 027h]
cmp cl, 1
je short loc_629a0a
cmp cl, 0Fh
je short loc_629a0a
cmp cl, 010h
je short loc_629a0a
cmp cl, 011h
jne short loc_629a13
loc_629a0a:
mov byte ptr [esi + 8], 1
jmp near ptr loc_629b9b
loc_629a13:
cmp eax, ebp
jne near ptr loc_629b9b
cmp dword ptr [esi + 01Ch], ebp
jne near ptr loc_629b9b
cmp dword ptr [ebx + 0534h], 4
jle short loc_629a3c
mov ecx, ebx
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne near ptr loc_629b9b
loc_629a3c:
movsx eax, byte ptr [ebx + 0718h]
imul eax, eax, 01Ch
mov eax, dword ptr [eax + ebx*1 + 05A0h]
push 1
push eax
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov al, byte ptr [eax + 06Eh]
add esp, 8
cmp al, 4
mov byte ptr [esp + 02Ch], al
jne short loc_629a6f
mov al, byte ptr [ebx + 072Dh]
mov byte ptr [esp + 02Ch], al
jmp short loc_629a73
loc_629a6f:
mov al, byte ptr [esp + 02Ch]
loc_629a73:
movsx edi, al
sub edi, 4
imul edi, edi, 088h
test byte ptr [edi + unk_c17155], 4
je near ptr loc_629b42
mov edx, dword ptr [edi + _ZN16CTaskSimpleFight12m_aComboDataE]
cmp edx, 021h
je near ptr loc_629b44
mov ecx, dword ptr [esi + 0Ch]
cmp edx, ecx
je short loc_629ad5
mov al, byte ptr [esi + 0Ah]
test al, al
je short loc_629aca
mov edx, dword ptr ds:[_ZN12CAnimManager19ms_aAnimAssocGroupsE]
lea ecx, [ecx + ecx*4]
mov eax, dword ptr [edx + ecx*4]
sub eax, offset _ZN12CAnimManager14ms_aAnimBlocksE
sar eax, 5
push eax
call near ptr _ZN12CAnimManager18RemoveAnimBlockRefEi
add esp, 4
mov byte ptr [esi + 0Ah], 0
loc_629aca:
mov ecx, dword ptr [edi + _ZN16CTaskSimpleFight12m_aComboDataE]
mov dword ptr [esi + 0Ch], ecx
jmp short loc_629adc
loc_629ad5:
mov cl, byte ptr [esi + 0Ah]
test cl, cl
jne short loc_629b44
loc_629adc:
mov ecx, dword ptr [esi + 0Ch]
mov eax, dword ptr ds:[_ZN12CAnimManager19ms_aAnimAssocGroupsE]
lea edx, [ecx + ecx*4]
mov eax, dword ptr [eax + edx*4]
cmp eax, ebp
jne short loc_629afd
push ecx
call near ptr _ZN12CAnimManager16GetAnimBlockNameE12AssocGroupId
push eax
call near ptr _ZN12CAnimManager17GetAnimationBlockEPKc
add esp, 8
loc_629afd:
mov dl, byte ptr [eax + 010h]
mov ecx, eax
sub ecx, offset _ZN12CAnimManager14ms_aAnimBlocksE
sar ecx, 5
test dl, dl
je short loc_629b22
push ecx
call near ptr _ZN12CAnimManager15AddAnimBlockRefEi
mov al, byte ptr [esp + 030h]
add esp, 4
mov byte ptr [esi + 0Ah], 1
jmp short loc_629b44
loc_629b22:
add ecx, 063E7h
push 8
push ecx
call near ptr _ZN10CStreaming12RequestModelEii
mov al, byte ptr [esi + 026h]
add esp, 8
cmp al, 0Bh
jl short loc_629b42
cmp al, 0Eh
jg short loc_629b42
mov byte ptr [esi + 026h], 0Bh
loc_629b42:
mov al, 4
loc_629b44:
movsx ecx, al
sub ecx, 4
imul ecx, ecx, 088h
push 040800000h
mov byte ptr [esi + 024h], al
mov edx, dword ptr [ecx + _ZN16CTaskSimpleFight12m_aComboDataE]
mov eax, dword ptr [ebx + 018h]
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
push 1
mov ecx, ebx
call near ptr _ZN4CPed12SetMoveStateE10eMoveState
mov dword ptr [ebx + 0538h], 1
mov byte ptr [esi + 024h], 0
mov byte ptr [esi + 027h], 0
loc_629b9b:
cmp dword ptr [esi + 0Ch], 021h
je short loc_629bb2
mov al, byte ptr [esi + 0Ah]
test al, al
jne short loc_629bb2
push -1
push ebx
mov ecx, esi
call near ptr sub_61c7f0
loc_629bb2:
cmp dword ptr [esi + 01Ch], ebp
jne near ptr loc_629c4e
mov ecx, ebx
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_629be2
mov cx, word ptr [esi + 012h]
cmp cx, word ptr [esi + 010h]
jbe short loc_629be2
mov al, byte ptr [esi + 026h]
test al, al
jne short loc_629be2
mov al, byte ptr [esi + 024h]
test al, al
jne short loc_629be2
mov byte ptr [esi + 026h], 1
loc_629be2:
mov al, byte ptr [esi + 026h]
test al, al
jne short loc_629bf4
mov cl, byte ptr [esi + 024h]
test cl, cl
je near ptr loc_629ff7
loc_629bf4:
cmp byte ptr [esi + 027h], 010h
je near ptr loc_629ff7
push eax
push ebx
mov ecx, esi
call near ptr sub_61c7f0
mov ecx, ebx
mov byte ptr [esi + 024h], al
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_629c3d
mov al, byte ptr [esi + 026h]
cmp al, 3
jl short loc_629c2d
cmp al, 6
jg short loc_629c2d
push ebx
mov ecx, esi
call near ptr sub_61c9b0
jmp near ptr loc_629ff7
loc_629c2d:
push ebx
mov ecx, esi
call near ptr sub_624710
movsx edx, ax
jmp near ptr loc_629fee
loc_629c3d:
push ebx
mov ecx, esi
call near ptr sub_624a40
movsx eax, ax
push eax
jmp near ptr loc_629fef
loc_629c4e:
movsx edi, byte ptr [esi + 024h]
movsx ecx, byte ptr [ebx + 0718h]
sub edi, 4
imul ecx, ecx, 01Ch
mov eax, dword ptr [ecx + ebx*1 + 05A0h]
imul edi, edi, 088h
add edi, offset _ZN16CTaskSimpleFight12m_aComboDataE
cmp eax, 9
jne short loc_629c87
push 09Ah
lea ecx, [ebx + 0394h]
call near ptr _ZN23CAEPedWeaponAudioEntity13AddAudioEventEi
loc_629c87:
cmp byte ptr [esi + 024h], 4
jge short loc_629d09
mov dl, byte ptr [esi + 027h]
cmp dl, 8
je short loc_629c9a
cmp dl, 0Ah
jne short loc_629ccf
loc_629c9a:
mov ecx, dword ptr [esi + 01Ch]
fld dword ptr [ecx + 020h]
mov eax, dword ptr [ecx + 014h]
fdiv dword ptr [eax + 010h]
fcomp dword ptr ds:[unk_8d2e94]
fnstsw ax
test ah, 041h
jne short loc_629ccf
fld dword ptr [ecx + 01Ch]
fcomp dword ptr ds:[unk_859c3c]
fnstsw ax
test ah, 041h
jne short loc_629ccf
mov dword ptr [ecx + 01Ch], 0C0800000h
jmp near ptr loc_629ff7
loc_629ccf:
cmp dl, 3
jne near ptr loc_629ff7
cmp byte ptr [esi + 026h], dl
jne short loc_629ce6
mov byte ptr [esi + 026h], 0
jmp near ptr loc_629ff7
loc_629ce6:
mov ecx, dword ptr [esi + 01Ch]
fld dword ptr [ecx + 01Ch]
fcomp dword ptr ds:[unk_859c3c]
fnstsw ax
test ah, 041h
jne near ptr loc_629ff7
mov dword ptr [ecx + 01Ch], 0C0800000h
jmp near ptr loc_629ff7
loc_629d09:
cmp byte ptr [esi + 027h], 2
jne near ptr loc_629dcd
mov al, byte ptr [esi + 026h]
cmp al, 2
jne short loc_629d73
mov ecx, dword ptr [esi + 01Ch]
test byte ptr [ecx + 02Eh], 1
je short loc_629d6f
fld dword ptr [ecx + 020h]
fcomp dword ptr [edi + 048h]
fnstsw ax
test ah, 5
jp short loc_629d40
fld dword ptr [ecx + 028h]
fadd dword ptr [ecx + 020h]
fcomp dword ptr [edi + 048h]
fnstsw ax
test ah, 1
je short loc_629d5d
loc_629d40:
fld dword ptr [ecx + 020h]
fcomp dword ptr [edi + 04Ch]
fnstsw ax
test ah, 5
jp short loc_629dba
fld dword ptr [ecx + 028h]
fadd dword ptr [ecx + 020h]
fcomp dword ptr [edi + 04Ch]
fnstsw ax
test ah, 1
jne short loc_629dba
loc_629d5d:
and byte ptr [ecx + 02Eh], 0FEh
mov ecx, dword ptr [edi + 048h]
push ecx
mov ecx, dword ptr [esi + 01Ch]
call near ptr _ZN21CAnimBlendAssociation14SetCurrentTimeEf
jmp short loc_629dba
loc_629d6f:
cmp al, 2
je short loc_629dba
loc_629d73:
mov ecx, dword ptr [esi + 01Ch]
test byte ptr [ecx + 02Eh], 1
jne short loc_629da3
fld dword ptr [ecx + 018h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_629da3
fld dword ptr [ecx + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 1
jne short loc_629da3
mov dword ptr [ecx + 01Ch], 0C0800000h
loc_629da3:
cmp byte ptr [esi + 026h], 0Bh
jl short loc_629dba
mov ecx, dword ptr [esi + 01Ch]
push ebp
push offset _ZN20CDefaultAnimCallback13DefaultAnimCBEP21CAnimBlendAssociationPv
call near ptr _ZN21CAnimBlendAssociation17SetDeleteCallbackEPFvPS_PvES1_
mov dword ptr [esi + 01Ch], ebp
loc_629dba:
cmp byte ptr [esi + 026h], 2
jne near ptr loc_629ff7
mov byte ptr [esi + 026h], 0
jmp near ptr loc_629ff7
loc_629dcd:
mov edx, dword ptr [esi + 01Ch]
fld dword ptr [edx + 018h]
fcomp dword ptr ds:[unk_858c20]
fnstsw ax
test ah, 041h
jne near ptr loc_629ff7
fld dword ptr [edx + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 1
jne near ptr loc_629ff7
movsx ecx, byte ptr [esi + 025h]
fld dword ptr [edx + 020h]
fcomp dword ptr [edi + ecx*4 + 8]
fnstsw ax
test ah, 041h
jne near ptr loc_629ef7
fld dword ptr [edx + 028h]
fsubr dword ptr [edx + 020h]
fcomp dword ptr [edi + ecx*4 + 8]
fnstsw ax
test ah, 5
jp near ptr loc_629ef7
mov edx, dword ptr [edi + ecx*4 + 05Ch]
push 0
push edx
push 0
push 0
push 03F800000h
push 0
lea ebp, [ebx + 0138h]
push 03Ch
mov ecx, ebp
call near ptr _ZN17CAEPedAudioEntity13AddAudioEventEiffP9CPhysicalhij
cmp byte ptr [esi + 024h], 5
jne short loc_629e79
mov al, byte ptr [esi + 025h]
test al, al
jl short loc_629e79
cmp al, 2
jg short loc_629e79
movsx eax, al
mov ecx, dword ptr [eax*4 + unk_8d2e3c]
mov edx, dword ptr [edi + eax*4 + 05Ch]
push ecx
push edx
push 0
push 0
push 03F800000h
push 0
push 03Ch
mov ecx, ebp
call near ptr _ZN17CAEPedAudioEntity13AddAudioEventEiffP9CPhysicalhij
loc_629e79:
mov al, byte ptr [esi + 026h]
cmp al, 0Bh
jl short loc_629e88
cmp al, 0Eh
jg short loc_629e88
mov byte ptr [esi + 026h], 0
loc_629e88:
movsx eax, byte ptr [esi + 025h]
mov cl, byte ptr [eax + edi*1 + 050h]
cmp cl, 7
lea eax, [eax + edi*1 + 050h]
je near ptr loc_629ff7
movzx eax, cl
lea ecx, [eax + eax*2]
mov eax, dword ptr [ebx + 014h]
lea edx, [ecx*4 + _ZN16CTaskSimpleFight12m_aHitOffsetE]
push edx
push eax
lea ecx, [esp + 018h]
push ecx
call near ptr _ZmlRK7CMatrixRK7CVector
mov al, byte ptr [esi + 025h]
add esp, 0Ch
cmp al, 4
jne short loc_629ee5
mov edx, dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
push edx
lea eax, [ebx + 044h]
push eax
lea ecx, [esp + 024h]
push ecx
call near ptr CVector__Scale_0
add esp, 0Ch
push eax
lea ecx, [esp + 014h]
call near ptr _vectorOpPlus
loc_629ee5:
lea edx, [esp + 010h]
push edx
push ebx
mov ecx, esi
call near ptr _ZN16CTaskSimpleFight11FightStrikeEP4CPedR7CVector
jmp near ptr loc_629ff7
loc_629ef7:
fld dword ptr [edx + 020h]
fcomp dword ptr [edi + ecx*4 + 01Ch]
fnstsw ax
test ah, 1
jne near ptr loc_629ff7
mov al, byte ptr [esi + 026h]
cmp al, 0Bh
jl near ptr loc_629ff7
cmp al, 0Eh
jg near ptr loc_629ff7
mov cl, byte ptr [esi + 025h]
test cl, cl
je near ptr loc_629fc4
cmp cl, 1
je near ptr loc_629fc4
cmp cl, 3
jne short loc_629f5d
mov ecx, ebx
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je near ptr loc_629ff7
push ebx
mov ecx, esi
call near ptr sub_624710
db 066h,03Dh,03h,00h ; cmp ax, 3
jne near ptr loc_629ff7
push 3
jmp near ptr loc_629fef
loc_629f5d:
cmp cl, 4
jne near ptr loc_629ff7
cmp byte ptr [esi + 024h], 0Ch
jne short loc_629f93
mov ecx, ebx
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_629f93
movsx eax, byte ptr [esi + 025h]
push ecx
mov ecx, dword ptr [esi + 01Ch]
fld dword ptr [edi + eax*4 + 8]
fsub dword ptr ds:[unk_858c58]
fstp dword ptr [esp]
call near ptr _ZN21CAnimBlendAssociation14SetCurrentTimeEf
jmp short loc_629ff7
loc_629f93:
xor ecx, ecx
mov cl, byte ptr [esi + 026h]
push ecx
push ebx
mov ecx, esi
call near ptr sub_61c7f0
mov ecx, ebx
mov byte ptr [esi + 024h], al
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
mov ecx, esi
je short loc_629fbc
push ebx
call near ptr sub_624710
movsx edx, ax
jmp short loc_629fee
loc_629fbc:
movsx eax, byte ptr [esi + 025h]
inc eax
push eax
jmp short loc_629ff1
loc_629fc4:
push eax
push ebx
mov ecx, esi
call near ptr sub_61c7f0
mov ecx, ebx
mov byte ptr [esi + 024h], al
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_629fe9
push ebx
mov ecx, esi
call near ptr sub_624710
movsx ecx, ax
push ecx
jmp short loc_629fef
loc_629fe9:
movsx edx, byte ptr [esi + 025h]
inc edx
loc_629fee:
push edx
loc_629fef:
mov ecx, esi
loc_629ff1:
push ebx
call near ptr sub_623b10
loc_629ff7:
mov ecx, dword ptr [esi + 018h]
test ecx, ecx
je short loc_62a02e
mov eax, dword ptr [ebx + 014h]
test eax, eax
lea edx, [eax + 030h]
jne short loc_62a00b
lea edx, [ebx + 4]
loc_62a00b:
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_62a017
add eax, 030h
jmp short loc_62a01a
loc_62a017:
lea eax, [ecx + 4]
loc_62a01a:
fld dword ptr [eax]
fsub dword ptr [edx]
fld dword ptr [eax + 4]
fsub dword ptr [edx + 4]
fxch st(1)
fchs
fxch st(1)
fpatan
jmp short loc_62a07d
loc_62a02e:
mov ecx, ebx
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_62a083
mov al, byte ptr ds:[_ZN7CCamera20m_bUseMouse3rdPersonE]
test al, al
je short loc_62a083
mov ecx, ebx
call near ptr _ZN10CPlayerPed16GetPadFromPlayerEv
mov ecx, eax
call near ptr _ZN4CPad9GetTargetEv
test al, al
je short loc_62a083
mov eax, dword ptr ds:[unk_b6f32c]
mov ecx, dword ptr ds:[unk_b6f330]
mov edx, dword ptr ds:[unk_b6f334]
mov dword ptr [esp + 010h], eax
fld dword ptr [esp + 010h]
fchs
mov dword ptr [esp + 014h], ecx
fld dword ptr [esp + 014h]
mov dword ptr [esp + 018h], edx
fpatan
loc_62a07d:
fstp dword ptr [ebx + 055Ch]
loc_62a083:
pop edi
mov byte ptr [esi + 9], 0
pop ebx
loc_62a089:
pop esi
xor al, al
pop ebp
add esp, 018h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
