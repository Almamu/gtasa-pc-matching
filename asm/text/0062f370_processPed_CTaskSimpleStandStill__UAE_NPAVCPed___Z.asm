.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z30RpAnimBlendClumpGetAssociationP7RpClumpj:near
extern _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf:near
extern _ZN15CTaskSimpleDuck15ControlDuckMoveE9CVector2D:near
extern _ZN4CPed12SetMoveStateE10eMoveState:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZNK16CPedIntelligence11GetTaskDuckEb:near
extern unk_862cd0:byte
public _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed
public loc_62f410
public loc_62f429
public loc_62f43a
public loc_62f487
public loc_62f490
public loc_62f4c3
public loc_62f4e5
public loc_62f50a
.text segment byte public use32 'CODE'
_ZN21CTaskSimpleStandStill9ProcessPedEP4CPed:
sub esp, 8
push esi
mov esi, dword ptr [esp + 010h]
push edi
mov edi, ecx
mov al, byte ptr [edi + 014h]
test al, al
jne near ptr loc_62f43a
mov eax, dword ptr [edi + 8]
test eax, eax
jl near ptr loc_62f43a
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [edi + 0Ch], ecx
mov dword ptr [edi + 010h], eax
mov byte ptr [edi + 014h], 1
mov eax, dword ptr [esi + 046Ch]
test ah, 1
jne near ptr loc_62f43a
push 1
mov ecx, esi
call near ptr _ZN4CPed12SetMoveStateE10eMoveState
test dword ptr [esi + 046Ch], 04000000h
mov dword ptr [esi + 0538h], 1
je short loc_62f410
mov ecx, dword ptr [esi + 047Ch]
push 0
call near ptr _ZNK16CPedIntelligence11GetTaskDuckEb
test eax, eax
je short loc_62f410
mov ecx, dword ptr [esi + 047Ch]
mov dword ptr [esp + 0Ch], 0
mov edx, dword ptr [esp + 0Ch]
push edx
mov dword ptr [esp + 0Ch], 0
mov eax, dword ptr [esp + 0Ch]
push eax
push 0
call near ptr _ZNK16CPedIntelligence11GetTaskDuckEb
mov ecx, eax
call near ptr _ZN15CTaskSimpleDuck15ControlDuckMoveE9CVector2D
jmp short loc_62f429
loc_62f410:
mov ecx, dword ptr [edi + 01Ch]
mov edx, dword ptr [esi + 04D4h]
mov eax, dword ptr [esi + 018h]
push ecx
push 3
push edx
push eax
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
add esp, 010h
loc_62f429:
mov eax, dword ptr [esi + 0480h]
test eax, eax
je short loc_62f43a
mov dword ptr [eax + 014h], 0
loc_62f43a:
test dword ptr [esi + 046Ch], 04000000h
je short loc_62f487
mov ecx, dword ptr [esi + 047Ch]
push 0
call near ptr _ZNK16CPedIntelligence11GetTaskDuckEb
test eax, eax
je short loc_62f487
mov ecx, dword ptr [esi + 047Ch]
mov dword ptr [esp + 0Ch], 0
mov edx, dword ptr [esp + 0Ch]
push edx
mov dword ptr [esp + 0Ch], 0
mov eax, dword ptr [esp + 0Ch]
push eax
push 0
call near ptr _ZNK16CPedIntelligence11GetTaskDuckEb
mov ecx, eax
call near ptr _ZN15CTaskSimpleDuck15ControlDuckMoveE9CVector2D
jmp short loc_62f490
loc_62f487:
push 1
mov ecx, esi
call near ptr _ZN4CPed12SetMoveStateE10eMoveState
loc_62f490:
mov al, byte ptr [edi + 019h]
test al, al
je short loc_62f4c3
mov ecx, dword ptr [esi + 018h]
push 3
push ecx
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
add esp, 8
test eax, eax
je short loc_62f4c3
fld dword ptr [eax + 018h]
fcomp dword ptr ds:[unk_862cd0]
fnstsw ax
test ah, 041h
jne short loc_62f4c3
pop edi
mov al, 1
pop esi
add esp, 8
ret 4
loc_62f4c3:
mov al, byte ptr [edi + 018h]
test al, al
jne short loc_62f50a
mov al, byte ptr [edi + 014h]
test al, al
je short loc_62f50a
mov al, byte ptr [edi + 015h]
test al, al
je short loc_62f4e5
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [edi + 0Ch], edx
mov byte ptr [edi + 015h], 0
loc_62f4e5:
mov eax, dword ptr [edi + 010h]
mov ecx, dword ptr [edi + 0Ch]
mov esi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add eax, ecx
cmp esi, eax
sbb al, al
inc al
test al, al
je short loc_62f50a
pop edi
mov eax, 1
pop esi
add esp, 8
ret 4
loc_62f50a:
pop edi
xor eax, eax
pop esi
add esp, 8
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
