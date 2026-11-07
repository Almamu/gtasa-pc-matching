.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CTaskTimer11IsOutOfTimeEv:near
extern _Z30RpAnimBlendClumpGetAssociationP7RpClumpj:near
extern _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf:near
extern _ZN20CDefaultAnimCallback13DefaultAnimCBEP21CAnimBlendAssociationPv:near
extern _ZN21CAnimBlendAssociation17SetDeleteCallbackEPFvPS_PvES1_:near
extern _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_:near
extern _ZN4CPed12SetMoveStateE10eMoveState:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern dummy_661160:near
public CTask_86FAF4__m1C
public loc_6648d0
public loc_6648e8
public loc_664914
public loc_664926
public loc_664941
public loc_66496d
public loc_66497f
public loc_6649a1
public loc_6649a8
public loc_6649bf
public loc_6649d1
public loc_664a05
public loc_664a0b
public loc_664a23
.text segment byte public use32 'CODE'
CTask_86FAF4__m1C:
push ebp
push esi
mov esi, ecx
mov eax, dword ptr [esi + 8]
test eax, eax
push edi
jne short loc_6648d0
mov byte ptr [esi + 02Ah], 1
loc_6648d0:
mov edi, dword ptr [esp + 010h]
mov dword ptr [edi + 0128h], eax
mov eax, dword ptr [esi + 014h]
or ebp, 0FFFFFFFFh
test eax, eax
je short loc_6648e8
movsx ebp, word ptr [eax + 02Ch]
loc_6648e8:
mov al, byte ptr [esi + 02Ah]
test al, al
jne short loc_664914
push 1
mov ecx, edi
call near ptr _ZN4CPed12SetMoveStateE10eMoveState
mov al, byte ptr [esi + 028h]
test al, al
je short loc_664926
mov eax, dword ptr [edi + 018h]
push 0131h
push eax
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
add esp, 8
test eax, eax
jne short loc_664926
loc_664914:
mov dword ptr [edi + 0128h], 0
pop edi
pop esi
mov al, 1
pop ebp
ret 4
loc_664926:
mov al, byte ptr [esi + 029h]
test al, al
je short loc_66497f
cmp ebp, 012Fh
jne short loc_664941
mov ecx, dword ptr [esi + 014h]
mov dword ptr [ecx + 01Ch], 0C1000000h
jmp short loc_66497f
loc_664941:
cmp ebp, 0130h
jne short loc_66496d
mov ecx, dword ptr [esi + 014h]
push 0
push offset _ZN20CDefaultAnimCallback13DefaultAnimCBEP21CAnimBlendAssociationPv
call near ptr _ZN21CAnimBlendAssociation17SetDeleteCallbackEPFvPS_PvES1_
mov edx, dword ptr [edi + 018h]
push 0447A0000h
push 0131h
push 034h
push edx
jmp near ptr loc_664a0b
loc_66496d:
cmp ebp, 0131h
jne short loc_66497f
mov eax, dword ptr [esi + 014h]
mov dword ptr [eax + 024h], 040400000h
loc_66497f:
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_6649d1
mov eax, dword ptr [esi + 018h]
cmp eax, -1
jne short loc_6649a1
mov al, byte ptr [esi + 010h]
test al, al
jne short loc_6649a8
push 040800000h
push 012Fh
jmp short loc_664a05
loc_6649a1:
cmp eax, 012Fh
jne short loc_664a23
loc_6649a8:
mov eax, dword ptr [esi + 0Ch]
test eax, eax
jl short loc_6649bf
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 01Ch], ecx
mov dword ptr [esi + 020h], eax
mov byte ptr [esi + 024h], 1
loc_6649bf:
mov edx, dword ptr [edi + 018h]
push 0447A0000h
push 0130h
push 034h
push edx
jmp short loc_664a0b
loc_6649d1:
mov al, byte ptr [esi + 024h]
test al, al
je short loc_664a23
lea ecx, [esi + 01Ch]
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
je short loc_664a23
mov ecx, dword ptr [esi + 014h]
cmp word ptr [ecx + 02Ch], 0131h
je short loc_664a23
push 0
push offset _ZN20CDefaultAnimCallback13DefaultAnimCBEP21CAnimBlendAssociationPv
call near ptr _ZN21CAnimBlendAssociation17SetDeleteCallbackEPFvPS_PvES1_
push 0447A0000h
push 0131h
loc_664a05:
mov eax, dword ptr [edi + 018h]
push 034h
push eax
loc_664a0b:
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
add esp, 010h
push esi
mov ecx, eax
push offset dummy_661160
mov dword ptr [esi + 014h], eax
call near ptr _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_
loc_664a23:
pop edi
pop esi
xor al, al
pop ebp
ret 4
db 090h,090h,090h,090h,090h
.text ends
end
