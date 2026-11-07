.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf:near
extern _ZN20CDefaultAnimCallback13DefaultAnimCBEP21CAnimBlendAssociationPv:near
extern _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _ZN7CEntity19CleanUpOldReferenceEPPS_:near
extern __ftol2:near
extern _rand:near
extern dummy_620480:near
extern unk_858b14:byte
extern unk_858c24:byte
extern unk_858c7c:byte
extern unk_858c98:byte
extern unk_859948:byte
public _ZN18CTaskSimpleChoking11UpdateChokeEP4CPedS1_h
public loc_620684
public loc_620692
public loc_62069d
public loc_62074c
.text segment byte public use32 'CODE'
_ZN18CTaskSimpleChoking11UpdateChokeEP4CPedS1_h:
mov al, byte ptr [esp + 0Ch]
push ebx
mov ebx, dword ptr [esp + 0Ch]
push esi
mov esi, ecx
mov ecx, dword ptr [esi + 8]
cmp ebx, ecx
push edi
lea edi, [esi + 8]
mov byte ptr [esi + 018h], al
je short loc_620692
test ecx, ecx
je short loc_620684
push edi
call near ptr _ZN7CEntity19CleanUpOldReferenceEPPS_
loc_620684:
test ebx, ebx
mov dword ptr [edi], ebx
je short loc_620692
push edi
mov ecx, ebx
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
loc_620692:
mov al, byte ptr [esi + 019h]
test al, al
je short loc_62069d
mov byte ptr [esi + 019h], 0
loc_62069d:
mov ecx, dword ptr [esi + 0Ch]
test ecx, ecx
je near ptr loc_62074c
cmp word ptr [ecx + 02Ch], 015h
je near ptr loc_62074c
push 0
push offset _ZN20CDefaultAnimCallback13DefaultAnimCBEP21CAnimBlendAssociationPv
call near ptr _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_
mov ecx, dword ptr [esp + 010h]
mov edx, dword ptr [ecx + 018h]
push 040800000h
push 015h
push 0
push edx
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
add esp, 010h
push esi
push offset dummy_620480
mov ecx, eax
mov dword ptr [esi + 0Ch], eax
call near ptr _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_
call near ptr _rand
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
mov eax, dword ptr [esi + 0Ch]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_858c24]
fadd dword ptr ds:[unk_858c98]
fstp dword ptr [eax + 024h]
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
sub ecx, dword ptr [esi + 010h]
mov dword ptr [esi + 014h], ecx
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_859948]
call near ptr __ftol2
mov edx, 03E8h
sub edx, eax
pop edi
mov dword ptr [esi + 010h], edx
pop esi
pop ebx
ret 0Ch
loc_62074c:
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_859948]
call near ptr __ftol2
mov ecx, 03E8h
sub ecx, eax
pop edi
mov dword ptr [esi + 010h], ecx
pop esi
pop ebx
ret 0Ch
db 090h
.text ends
end
