.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CTaskTimer11IsOutOfTimeEv:near
extern _Z30RpAnimBlendClumpGetAssociationP7RpClumpj:near
extern _ZN18CTaskSimpleRunAnimC2E12AssocGroupId11AnimationIdfiPKcb:near
extern _ZN23CTaskSimplePlayerOnFoot18PlayerControlZeldaEP10CPlayerPedb:near
extern _ZN26CTaskComplexUseMobilePhone16RemovePhoneModelEP4CPed:near
extern _ZN4CPed14AddWeaponModelEi:near
extern _ZN5CTasknwEj:near
extern _ZNK16CPedIntelligence14FindTaskByTypeEi:near
extern _eh_handler_634d60:near
extern aPhoneout:byte
extern fZero:byte
extern unk_862e1c:byte
extern unk_86e4a0:byte
public CTaskComplexUseMobilePhone__m28
public loc_634d93
public loc_634df2
public loc_634e23
public loc_634e6a
public loc_634e6c
public loc_634e76
public loc_634ea4
public loc_634ebf
public loc_634ecc
.text segment byte public use32 'CODE'
CTaskComplexUseMobilePhone__m28:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_634d60
push eax
mov dword ptr fs:[0], esp
push ebx
push ebp
push esi
mov esi, dword ptr [esp + 01Ch]
mov eax, dword ptr [esi + 0480h]
test eax, eax
push edi
mov edi, ecx
mov ebx, dword ptr [edi + 8]
je short loc_634d93
mov byte ptr [eax + 085h], 1
loc_634d93:
mov ecx, dword ptr [edi + 8]
mov eax, dword ptr [ecx]
call dword ptr [eax + 010h]
cmp eax, 0CAh
je near ptr loc_634e76
mov ecx, dword ptr [esi + 018h]
push 091h
push ecx
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
mov edx, dword ptr [esi + 018h]
push 092h
push edx
mov ebp, eax
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
add esp, 010h
test ebp, ebp
mov ecx, eax
je short loc_634df2
fld dword ptr [ebp + 020h]
fcomp dword ptr ds:[unk_862e1c]
fnstsw ax
test ah, 1
jne near ptr loc_634e76
push 014Ah
mov ecx, esi
call near ptr _ZN4CPed14AddWeaponModelEi
jmp near ptr loc_634e76
loc_634df2:
test ecx, ecx
je short loc_634e23
fld dword ptr [ecx + 020h]
fcomp qword ptr ds:[unk_86e4a0]
fnstsw ax
test ah, 1
jne short loc_634e76
fld dword ptr [ecx + 028h]
fsubr dword ptr [ecx + 020h]
fcomp qword ptr ds:[unk_86e4a0]
fnstsw ax
test ah, 5
jp short loc_634e76
push esi
mov ecx, edi
call near ptr _ZN26CTaskComplexUseMobilePhone16RemovePhoneModelEP4CPed
jmp short loc_634e76
loc_634e23:
lea ecx, [edi + 010h]
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
je short loc_634e76
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 018h], 0
je short loc_634e6a
push 0
push offset aPhoneout
push 0643h
push 040800000h
push 092h
push 0
mov ecx, eax
call near ptr _ZN18CTaskSimpleRunAnimC2E12AssocGroupId11AnimationIdfiPKcb
jmp short loc_634e6c
loc_634e6a:
xor eax, eax
loc_634e6c:
mov dword ptr [esp + 018h], 0FFFFFFFFh
mov ebx, eax
loc_634e76:
mov eax, dword ptr [esi + 0480h]
test eax, eax
je short loc_634ecc
mov byte ptr [eax + 084h], 1
mov ecx, dword ptr [esi + 0480h]
fld dword ptr [ecx + 018h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_634ea4
mov dword ptr [ecx + 018h], 0
loc_634ea4:
mov ecx, dword ptr [esi + 047Ch]
push 0
call near ptr _ZNK16CPedIntelligence14FindTaskByTypeEi
test eax, eax
je short loc_634ebf
push 1
push esi
mov ecx, eax
call near ptr _ZN23CTaskSimplePlayerOnFoot18PlayerControlZeldaEP10CPlayerPedb
loc_634ebf:
mov eax, dword ptr [esi + 0480h]
mov byte ptr [eax + 084h], 0
loc_634ecc:
mov ecx, dword ptr [esp + 010h]
pop edi
pop esi
pop ebp
mov eax, ebx
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0Ch
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
