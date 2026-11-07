.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CAnimManager__AddAnimation:near
extern _ZN18CTaskSimpleChoking11UpdateChokeEP4CPedS1_h:near
extern CTaskComplexDie__ctor:near
extern CTaskComplexFallAndGetUp__ctor:near
extern _ZN16CTaskSimpleBeHitC2EP4CPed14ePedPieceTypesii:near
extern CTask_86DA74__constructor:near
extern _ZN18CTaskSimpleChokingC2EP4CPedh:near
extern _Z30RpAnimBlendClumpGetAssociationP7RpClumpj:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf:near
extern _ZN12CEventDamage16IsSameEventForAIEPS_:near
extern _ZN12CEventDamage17ComputeDamageAnimEP4CPedb:near
extern _ZN13CEventHandler12RegisterKillEPK4CPedPK7CEntity11eWeaponTypeb:near
extern _ZN13CEventHandler27ComputeKnockOffBikeResponseEP6CEventP5CTaskS3_:near
extern _ZN18CInterestingEvents3AddENS_5ETypeEP7CEntity:near
extern _ZN21CAnimBlendAssociation14SetCurrentTimeEf:near
extern _ZN25CEventGotKnockedOverByCarC2EP8CVehicle:near
extern _ZN25CEventGotKnockedOverByCarD2Ev:near
extern _ZN4CPed11SetPedStateE9ePedState:near
extern _ZN4Fx_c8AddBloodER7CVectorS1_if:near
extern _ZN5CTasknwEj:near
extern _ZNK12CEventDamage13ProcessDamageEP4CPed:near
extern _ZNK12CTaskManager13GetActiveTaskEv:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern _ZNK16CPedIntelligence13GetTaskUseGunEv:near
extern _ZNK4CPed7IsAliveEv:near
extern _ZNK4CPed8IsPlayerEv:near
extern __ftol2:near
extern _eh_handler_4c0170:near
extern dummy_600DC0:near
extern fOne:byte
extern fZero:byte
extern g_InterestingEvents:byte
extern g_blendDist_:byte
extern g_fx:byte
extern randomf:near
extern sub_4abca0:near
extern sub_4add60:near
extern sub_4b3a60:near
extern sub_4bf9b0:near
extern sub_4d3a60:near
extern sub_4d6a70:near
extern sub_6796c0:near
extern unk_858b8c:byte
extern unk_858c4c:byte
extern unk_859038:byte
public _ZN13CEventHandler21ComputeDamageResponseEP6CEventP5CTaskS3_S3_
public loc_4c01cd
public loc_4c01d7
public loc_4c01ed
public loc_4c01fe
public loc_4c0236
public loc_4c025b
public loc_4c0281
public loc_4c0290
public loc_4c02bc
public loc_4c02d1
public loc_4c02e8
public loc_4c02fa
public loc_4c031f
public loc_4c03bb
public loc_4c03bd
public loc_4c03d6
public loc_4c03ec
public loc_4c0403
public loc_4c042b
public loc_4c0488
public loc_4c0500
public loc_4c0524
public loc_4c0559
public loc_4c059a
public loc_4c059c
public loc_4c05b9
public loc_4c05f4
public loc_4c0620
public loc_4c0622
public loc_4c0625
public loc_4c062d
public loc_4c063d
public loc_4c0647
public loc_4c065b
public loc_4c0669
public loc_4c06d7
public loc_4c070b
public loc_4c074f
public loc_4c0751
public loc_4c0768
public loc_4c078d
public loc_4c07d0
public loc_4c07ff
public loc_4c0814
public loc_4c0870
public loc_4c087e
public loc_4c0881
public loc_4c08e8
public loc_4c0938
public loc_4c097b
public loc_4c0987
public loc_4c09dd
public loc_4c0a07
public loc_4c0a0e
public loc_4c0a1c
public loc_4c0a2d
public loc_4c0a39
public loc_4c0a46
public loc_4c0a4f
public loc_4c0a51
public loc_4c0a89
public loc_4c0aa2
public loc_4c0aca
public loc_4c0b2f
public loc_4c0b31
public loc_4c0b75
public loc_4c0b86
public loc_4c0bb1
public loc_4c0bb4
.text segment byte public use32 'CODE'
_ZN13CEventHandler21ComputeDamageResponseEP6CEventP5CTaskS3_S3_:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_4c0170
push eax
mov dword ptr fs:[0], esp
sub esp, 04Ch
push edi
mov edi, ecx
mov ecx, dword ptr [edi]
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je near ptr loc_4c0bb4
push ebx
push ebp
push esi
mov esi, dword ptr [esp + 06Ch]
mov al, byte ptr [esi + 0Ch]
test al, al
mov ebx, dword ptr [esi + 014h]
mov ebp, dword ptr [esi + 01Ch]
mov dword ptr [esp + 010h], ebx
mov dword ptr [esp + 06Ch], ebp
jne near ptr loc_4c025b
mov eax, dword ptr [edi + 0Ch]
test eax, eax
mov byte ptr [esp + 074h], 0
jne short loc_4c01cd
mov eax, dword ptr [edi + 8]
test eax, eax
je short loc_4c01fe
loc_4c01cd:
mov eax, dword ptr [edi + 0Ch]
test eax, eax
jne short loc_4c01d7
mov eax, dword ptr [edi + 8]
loc_4c01d7:
mov edx, dword ptr [eax]
mov ecx, eax
call dword ptr [edx + 4]
cmp eax, 9
jne short loc_4c01fe
mov eax, dword ptr [edi + 0Ch]
test eax, eax
jne short loc_4c01ed
mov eax, dword ptr [edi + 8]
loc_4c01ed:
push eax
mov ecx, esi
call near ptr _ZN12CEventDamage16IsSameEventForAIEPS_
test al, al
je short loc_4c01fe
mov byte ptr [esp + 074h], 1
loc_4c01fe:
mov eax, dword ptr [edi]
mov eax, dword ptr [eax + 047Ch]
push 03EEh
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
jne near ptr loc_4c0bb1
mov ecx, dword ptr [edi]
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne near ptr loc_4c0bb1
mov al, byte ptr [esp + 074h]
test al, al
jne near ptr loc_4c0bb1
loc_4c0236:
test ebx, ebx
je near ptr loc_4c0bb1
mov cl, byte ptr [ebx + 036h]
and cl, 7
cmp cl, 3
jne near ptr loc_4c0bb1
push ebx
push esi
mov ecx, edi
call near ptr sub_4bf9b0
jmp near ptr loc_4c0bb1
loc_4c025b:
mov edx, dword ptr [edi]
push edx
mov ecx, esi
call near ptr _ZNK12CEventDamage13ProcessDamageEP4CPed
cmp ebp, 031h
mov byte ptr [esp + 01Ch], 0
mov byte ptr [esp + 014h], 0
mov dword ptr [esp + 018h], 0
je short loc_4c0281
cmp ebp, 032h
jne short loc_4c0290
loc_4c0281:
mov eax, dword ptr [edi]
push eax
push 0Fh
mov ecx, offset g_InterestingEvents
call near ptr _ZN18CInterestingEvents3AddENS_5ETypeEP7CEntity
loc_4c0290:
mov edx, dword ptr [edi]
mov ecx, dword ptr [edx + 046Ch]
shr ecx, 8
and ecx, 1
je short loc_4c02e8
mov eax, dword ptr [edx + 058Ch]
test eax, eax
je short loc_4c02e8
cmp dword ptr [eax + 0590h], 9
je short loc_4c02bc
cmp dword ptr [eax + 0594h], 2
jne short loc_4c02e8
loc_4c02bc:
test byte ptr [esi + 025h], 2
jne short loc_4c02d1
mov ecx, esi
call near ptr sub_4abca0
test al, al
je near ptr loc_4c0236
loc_4c02d1:
mov edx, dword ptr [esp + 074h]
mov eax, dword ptr [esp + 070h]
push edx
push eax
push esi
mov ecx, edi
call near ptr _ZN13CEventHandler27ComputeKnockOffBikeResponseEP6CEventP5CTaskS3_
jmp near ptr loc_4c0bb1
loc_4c02e8:
mov al, byte ptr [esi + 040h]
test al, al
je short loc_4c02fa
mov al, byte ptr [esi + 0Ch]
test al, al
jne near ptr loc_4c07d0
loc_4c02fa:
fld dword ptr [edx + 0540h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jnp near ptr loc_4c07d0
test ecx, ecx
je short loc_4c031f
test byte ptr [esi + 025h], 2
jne near ptr loc_4c07d0
loc_4c031f:
test ebx, ebx
je near ptr loc_4c0bb1
cmp ebp, 02Fh
jge near ptr loc_4c06d7
test ecx, ecx
jne near ptr loc_4c062d
mov cl, byte ptr [ebx + 036h]
xor ebp, ebp
and cl, 7
cmp cl, 3
mov dword ptr [esp + 074h], ebp
jne near ptr loc_4c03d6
mov eax, dword ptr [ebx + 047Ch]
mov ebp, ebx
lea ecx, [eax + 4]
mov dword ptr [esp + 074h], ebp
call near ptr _ZNK12CTaskManager13GetActiveTaskEv
test eax, eax
je short loc_4c03d6
mov eax, dword ptr [ebx + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager13GetActiveTaskEv
mov edx, dword ptr [eax]
mov ecx, eax
call dword ptr [edx + 010h]
cmp eax, 0403h
jne short loc_4c03d6
push 020h
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 074h], esi
test esi, esi
mov dword ptr [esp + 064h], 1
je short loc_4c03bb
mov eax, dword ptr [ebx + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager13GetActiveTaskEv
mov eax, dword ptr [eax + 010h]
push eax
push ebx
push 0
mov ecx, esi
call near ptr CTask_86DA74__constructor
jmp short loc_4c03bd
loc_4c03bb:
xor eax, eax
loc_4c03bd:
mov ecx, dword ptr [edi]
push 038h
mov dword ptr [esp + 068h], 0FFFFFFFFh
mov dword ptr [edi + 020h], eax
call near ptr _ZN4CPed11SetPedStateE9ePedState
jmp near ptr loc_4c0bb1
loc_4c03d6:
mov eax, dword ptr [esi + 02Ch]
cmp eax, 0BFh
jne short loc_4c03ec
mov eax, dword ptr [edi]
push 0
push eax
mov ecx, esi
call near ptr _ZN12CEventDamage17ComputeDamageAnimEP4CPedb
loc_4c03ec:
mov eax, dword ptr [esp + 06Ch]
cmp eax, 029h
mov ebx, 011h
je short loc_4c0403
cmp eax, 02Ah
je short loc_4c0403
cmp eax, ebx
jne short loc_4c042b
loc_4c0403:
mov ecx, dword ptr [ebp + 047Ch]
call near ptr _ZNK16CPedIntelligence13GetTaskUseGunEv
test eax, eax
je near ptr loc_4c05b9
mov ecx, dword ptr [ebp + 047Ch]
call near ptr _ZNK16CPedIntelligence13GetTaskUseGunEv
cmp byte ptr [eax + 010h], 5
jne near ptr loc_4c05b9
loc_4c042b:
test byte ptr [esi + 025h], 2
je short loc_4c0488
push 018h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 070h], eax
test eax, eax
mov dword ptr [esp + 064h], 3
je near ptr loc_4c0620
mov ecx, dword ptr [edi]
movzx edx, byte ptr [ecx + 0719h]
mov dword ptr [esp + 074h], edx
mov ebx, dword ptr [esi + 028h]
fild dword ptr [esp + 074h]
mov ebp, dword ptr [esi + 02Ch]
fmul dword ptr ds:[unk_859038]
fdivr dword ptr ds:[unk_858c4c]
call near ptr __ftol2
mov ecx, dword ptr [esp + 070h]
push eax
push ebx
push ebp
call near ptr CTaskComplexFallAndGetUp__ctor
jmp near ptr loc_4c0622
loc_4c0488:
mov eax, dword ptr [esi + 02Ch]
cmp eax, 0BFh
je near ptr loc_4c062d
cmp eax, 0C0h
je near ptr loc_4c062d
mov ecx, dword ptr [esi + 028h]
push eax
push ecx
call near ptr sub_4d3a60
movzx eax, word ptr [eax + 0Ah]
shr eax, 0Ah
add esp, 8
test al, 1
je near ptr loc_4c0559
mov al, byte ptr [esi + 025h]
mov bl, 4
db 084h,0C3h ; test bl, al
jne near ptr loc_4c062d
mov eax, dword ptr [esi + 02Ch]
cmp eax, 01Ch
jl short loc_4c0524
cmp eax, 01Fh
jg short loc_4c0524
mov ecx, dword ptr [edi]
mov edx, dword ptr [ecx + 018h]
push eax
push edx
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
add esp, 8
test eax, eax
jne short loc_4c0500
mov eax, dword ptr [esi + 02Ch]
mov ecx, dword ptr [esi + 028h]
push eax
mov eax, dword ptr [edi]
push ecx
mov ecx, dword ptr [eax + 018h]
push ecx
call near ptr CAnimManager__AddAnimation
add esp, 0Ch
loc_4c0500:
mov dword ptr [eax + 018h], 0
fld dword ptr [esi + 030h]
fstp dword ptr [eax + 01Ch]
fld dword ptr [esi + 034h]
push 0
fstp dword ptr [eax + 024h]
mov ecx, eax
call near ptr _ZN21CAnimBlendAssociation14SetCurrentTimeEf
or byte ptr [esi + 025h], bl
jmp near ptr loc_4c062d
loc_4c0524:
mov edx, dword ptr [esi + 030h]
mov ecx, dword ptr [esi + 028h]
push edx
push eax
mov eax, dword ptr [edi]
push ecx
mov ecx, dword ptr [eax + 018h]
push ecx
mov dword ptr [esp + 084h], edx
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
fld dword ptr [esi + 034h]
add esp, 010h
fstp dword ptr [eax + 024h]
push 0
mov ecx, eax
call near ptr _ZN21CAnimBlendAssociation14SetCurrentTimeEf
or byte ptr [esi + 025h], bl
jmp near ptr loc_4c062d
loc_4c0559:
push 028h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 070h], eax
test eax, eax
mov dword ptr [esp + 064h], 4
je short loc_4c059a
fld dword ptr [esi + 03Ch]
mov bl, byte ptr [esi + 024h]
fadd dword ptr [esi + 038h]
mov ebp, dword ptr [esi + 020h]
call near ptr __ftol2
mov ecx, dword ptr [esp + 070h]
push eax
mov eax, dword ptr [esp + 078h]
movzx edx, bl
push edx
push ebp
push eax
call near ptr _ZN16CTaskSimpleBeHitC2EP4CPed14ePedPieceTypesii
jmp short loc_4c059c
loc_4c059a:
xor eax, eax
loc_4c059c:
mov dword ptr [edi + 020h], eax
mov cl, byte ptr [esi + 025h]
mov edx, dword ptr [esi + 028h]
mov ebx, dword ptr [esi + 02Ch]
shr cl, 2
and cl, 1
mov dword ptr [eax + 010h], ebx
mov dword ptr [eax + 014h], edx
mov byte ptr [eax + 0Dh], cl
jmp short loc_4c0625
loc_4c05b9:
mov ecx, dword ptr [edi]
mov eax, dword ptr [ecx + 047Ch]
mov ecx, dword ptr [eax + 4]
test ecx, ecx
je short loc_4c05f4
mov eax, ecx
mov edx, dword ptr [eax]
call dword ptr [edx + 010h]
cmp eax, 0107h
jne short loc_4c05f4
mov ecx, dword ptr [esp + 06Ch]
mov eax, dword ptr [edi]
mov edx, dword ptr [eax + 047Ch]
cmp ecx, ebx
sete cl
push ecx
mov ecx, dword ptr [edx + 4]
push ebp
push eax
call near ptr _ZN18CTaskSimpleChoking11UpdateChokeEP4CPedS1_h
jmp short loc_4c062d
loc_4c05f4:
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 074h], eax
test eax, eax
mov dword ptr [esp + 064h], 2
je short loc_4c0620
cmp dword ptr [esp + 06Ch], ebx
sete cl
push ecx
push ebp
mov ecx, eax
call near ptr _ZN18CTaskSimpleChokingC2EP4CPedh
jmp short loc_4c0622
loc_4c0620:
xor eax, eax
loc_4c0622:
mov dword ptr [edi + 020h], eax
loc_4c0625:
mov dword ptr [esp + 064h], 0FFFFFFFFh
loc_4c062d:
mov eax, dword ptr [edi + 0Ch]
xor bl, bl
test eax, eax
jne short loc_4c063d
mov eax, dword ptr [edi + 8]
test eax, eax
je short loc_4c0669
loc_4c063d:
mov ecx, dword ptr [edi + 0Ch]
test ecx, ecx
jne short loc_4c0647
mov ecx, dword ptr [edi + 8]
loc_4c0647:
mov edx, dword ptr [ecx]
call dword ptr [edx + 4]
cmp eax, 9
jne short loc_4c0669
mov eax, dword ptr [edi + 0Ch]
test eax, eax
jne short loc_4c065b
mov eax, dword ptr [edi + 8]
loc_4c065b:
push eax
mov ecx, esi
call near ptr _ZN12CEventDamage16IsSameEventForAIEPS_
test al, al
je short loc_4c0669
mov bl, 1
loc_4c0669:
mov eax, dword ptr [edi]
mov eax, dword ptr [eax + 047Ch]
push 03EEh
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
jne near ptr loc_4c0bb1
mov ecx, dword ptr [edi]
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne near ptr loc_4c0bb1
test bl, bl
jne near ptr loc_4c0bb1
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 028h]
test eax, eax
je near ptr loc_4c0bb1
mov eax, dword ptr [esi]
mov ecx, esi
call dword ptr [eax + 028h]
mov cl, byte ptr [eax + 036h]
and cl, 7
cmp cl, 3
jne near ptr loc_4c0bb1
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 028h]
push eax
push esi
mov ecx, edi
call near ptr sub_4bf9b0
jmp near ptr loc_4c0bb1
loc_4c06d7:
test ecx, ecx
jne near ptr loc_4c0bb1
mov eax, dword ptr [esi + 02Ch]
cmp eax, 0BFh
je near ptr loc_4c0bb1
cmp eax, 0C0h
je near ptr loc_4c0bb1
cmp ebp, 031h
je short loc_4c070b
cmp ebp, 032h
je short loc_4c070b
cmp ebp, 036h
jne near ptr loc_4c0bb1
loc_4c070b:
push 018h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 074h], eax
test eax, eax
mov dword ptr [esp + 064h], 5
je short loc_4c074f
mov ecx, dword ptr [edi]
mov edx, dword ptr [ecx + 0480h]
mov ebp, dword ptr [esi + 028h]
mov esi, dword ptr [esi + 02Ch]
neg edx
sbb edx, edx
and edx, 0FFFFFE0Ch
add edx, 03E8h
push edx
push ebp
push esi
mov ecx, eax
call near ptr CTaskComplexFallAndGetUp__ctor
jmp short loc_4c0751
loc_4c074f:
xor eax, eax
loc_4c0751:
mov dword ptr [edi + 020h], eax
mov al, byte ptr [ebx + 036h]
or esi, 0FFFFFFFFh
and al, 7
cmp al, 2
mov dword ptr [esp + 064h], esi
jne short loc_4c0768
mov eax, ebx
jmp short loc_4c078d
loc_4c0768:
cmp al, 3
jne near ptr loc_4c0bb1
mov eax, dword ptr [ebx + 046Ch]
test ah, 1
je near ptr loc_4c0bb1
mov eax, dword ptr [ebx + 058Ch]
test eax, eax
je near ptr loc_4c0bb1
loc_4c078d:
test eax, eax
je near ptr loc_4c0bb1
push eax
lea ecx, [esp + 048h]
call near ptr _ZN25CEventGotKnockedOverByCarC2EP8CVehicle
mov edx, dword ptr [edi]
mov eax, dword ptr [edx + 047Ch]
push 0
lea ecx, [esp + 048h]
push ecx
lea ecx, [eax + 068h]
mov dword ptr [esp + 06Ch], 6
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 044h]
mov dword ptr [esp + 064h], esi
call near ptr _ZN25CEventGotKnockedOverByCarD2Ev
jmp near ptr loc_4c0bb1
loc_4c07d0:
mov eax, dword ptr [edx + 046Ch]
test ah, 1
je short loc_4c07ff
mov edx, dword ptr [edx + 058Ch]
test edx, edx
je short loc_4c07ff
cmp dword ptr [edx + 0590h], 9
je near ptr loc_4c02d1
cmp dword ptr [edx + 0594h], 2
je near ptr loc_4c02d1
loc_4c07ff:
mov eax, dword ptr [esi + 02Ch]
cmp eax, 0BFh
je short loc_4c0814
cmp eax, 0C0h
jne near ptr loc_4c0aa2
loc_4c0814:
mov ebx, dword ptr [esp + 074h]
xor ebp, ebp
cmp ebx, ebp
je near ptr loc_4c0a1c
mov edx, dword ptr [ebx]
mov ecx, ebx
call dword ptr [edx + 010h]
cmp eax, 0CFh
jne near ptr loc_4c0987
cmp dword ptr [esi + 01Ch], 036h
jne near ptr loc_4c08e8
fld dword ptr [esi + 03Ch]
fadd dword ptr [esi + 038h]
fcomp dword ptr ds:[g_blendDist_]
fnstsw ax
test ah, 041h
jne near ptr loc_4c08e8
mov dword ptr [esp + 038h], ebp
mov dword ptr [esp + 03Ch], ebp
mov dword ptr [esp + 040h], 040000000h
mov ebp, 0Ah
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_4c0870:
mov eax, dword ptr [edi]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_4c087e
lea eax, [ecx + 030h]
jmp short loc_4c0881
loc_4c087e:
add eax, 4
loc_4c0881:
mov ecx, dword ptr [eax]
mov dword ptr [esp + 02Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 030h], edx
mov eax, dword ptr [eax + 8]
push 03F000000h
push 0BF000000h
mov dword ptr [esp + 03Ch], eax
call near ptr randomf
fadd dword ptr [esp + 034h]
push 03F000000h
push 0BF000000h
fstp dword ptr [esp + 03Ch]
call near ptr randomf
fadd dword ptr [esp + 040h]
mov ecx, dword ptr [edi]
add esp, 010h
lea eax, [esp + 038h]
fstp dword ptr [esp + 030h]
mov edx, dword ptr [ecx + 012Ch]
push edx
push 0Ah
push eax
lea ecx, [esp + 038h]
push ecx
mov ecx, offset g_fx
call near ptr _ZN4Fx_c8AddBloodER7CVectorS1_if
dec ebp
jne short loc_4c0870
loc_4c08e8:
mov ecx, dword ptr [ebx + 014h]
test ecx, ecx
je short loc_4c0938
fld dword ptr [ecx + 018h]
fcomp dword ptr ds:[unk_858b8c]
fnstsw ax
test ah, 041h
jne short loc_4c0938
fld dword ptr [ecx + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 1
jne short loc_4c0938
mov edx, dword ptr [ecx + 014h]
fld dword ptr [ecx + 020h]
fld dword ptr [edx + 010h]
fxch st(1)
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_4c0938
movsx eax, word ptr [ecx + 02Ch]
movsx ecx, word ptr [ecx + 0Eh]
mov dword ptr [esi + 028h], ecx
mov dword ptr [esi + 02Ch], eax
jmp near ptr loc_4c0a0e
loc_4c0938:
mov al, byte ptr [ebx + 8]
test al, al
je near ptr loc_4c0a1c
mov eax, dword ptr [edi]
mov ecx, dword ptr [eax + 018h]
push 0800h
push ecx
call near ptr sub_4d6a70
add esp, 8
test eax, eax
mov dword ptr [esi + 034h], 03F800000h
mov dword ptr [esi + 030h], 040800000h
mov dword ptr [esi + 028h], 0
je short loc_4c097b
mov dword ptr [esi + 02Ch], 027h
jmp near ptr loc_4c0a1c
loc_4c097b:
mov dword ptr [esi + 02Ch], 024h
jmp near ptr loc_4c0a1c
loc_4c0987:
mov edx, dword ptr [ebx]
mov ecx, ebx
call dword ptr [edx + 010h]
cmp eax, 0CDh
jne near ptr loc_4c0a1c
mov ecx, dword ptr [ebx + 0Ch]
cmp ecx, ebp
je short loc_4c09dd
mov eax, dword ptr [ecx + 014h]
fld dword ptr [ecx + 020h]
fld dword ptr [eax + 010h]
fxch st(1)
fdiv st(0), st(1)
fcomp dword ptr ds:[unk_858b8c]
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_4c09dd
cmp word ptr [ecx + 02Ch], 073h
mov dword ptr [esi + 034h], 03F800000h
mov dword ptr [esi + 030h], 040800000h
mov dword ptr [esi + 028h], ebp
jne short loc_4c097b
mov dword ptr [esi + 02Ch], 027h
jmp short loc_4c0a1c
loc_4c09dd:
mov al, byte ptr [ebx + 8]
test al, al
jne short loc_4c0a1c
mov ecx, dword ptr [edi]
mov edx, dword ptr [ecx + 018h]
push 0800h
push edx
call near ptr sub_4d6a70
add esp, 8
test eax, eax
mov dword ptr [esi + 028h], ebp
je short loc_4c0a07
mov dword ptr [esi + 02Ch], 027h
jmp short loc_4c0a0e
loc_4c0a07:
mov dword ptr [esi + 02Ch], 024h
loc_4c0a0e:
mov dword ptr [esi + 030h], 040800000h
mov dword ptr [esi + 034h], 03F800000h
loc_4c0a1c:
mov eax, dword ptr [esi + 02Ch]
cmp eax, 0BFh
je short loc_4c0a2d
cmp eax, 0C0h
jne short loc_4c0a39
loc_4c0a2d:
mov eax, dword ptr [edi]
push 0
push eax
mov ecx, esi
call near ptr sub_4b3a60
loc_4c0a39:
mov eax, dword ptr [esi + 01Ch]
cmp eax, 016h
jl short loc_4c0a46
cmp eax, 021h
jle short loc_4c0a4f
loc_4c0a46:
cmp eax, 026h
je short loc_4c0a4f
xor bl, bl
jmp short loc_4c0a51
loc_4c0a4f:
mov bl, 1
loc_4c0a51:
mov ecx, dword ptr [edi]
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne short loc_4c0aa2
mov eax, dword ptr [esp + 010h]
test eax, eax
je short loc_4c0aa2
test bl, bl
je short loc_4c0aa2
mov ecx, eax
mov dl, byte ptr [ecx + 036h]
and dl, 7
cmp dl, 3
jne short loc_4c0aa2
mov ebx, eax
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne short loc_4c0a89
cmp byte ptr [ebx + 0484h], 2
jne short loc_4c0aa2
loc_4c0a89:
mov edx, dword ptr [edi]
lea eax, [esp + 014h]
push eax
lea ecx, [esp + 01Ch]
push ecx
push edx
call near ptr sub_6796c0
add esp, 0Ch
mov byte ptr [esp + 01Ch], al
loc_4c0aa2:
mov ebp, dword ptr [esp + 070h]
test ebp, ebp
mov byte ptr [esp + 074h], 0
je short loc_4c0aca
mov eax, dword ptr [ebp]
mov ecx, ebp
call dword ptr [eax + 010h]
cmp eax, 0403h
jne short loc_4c0aca
mov al, byte ptr [ebp + 8]
test al, al
sete cl
mov byte ptr [esp + 074h], cl
loc_4c0aca:
push 028h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 028h], eax
test eax, eax
mov ebx, dword ptr [esp + 06Ch]
mov dword ptr [esp + 064h], 0
je short loc_4c0b2f
mov ecx, dword ptr [esi + 030h]
mov edx, dword ptr [esi + 034h]
mov ebp, dword ptr [esi + 028h]
mov dword ptr [esp + 024h], ecx
mov ecx, dword ptr [esp + 014h]
push ecx
mov ecx, dword ptr [esp + 01Ch]
push ecx
mov ecx, dword ptr [esp + 024h]
push ecx
mov ecx, dword ptr [esp + 080h]
push ecx
mov dword ptr [esp + 080h], edx
mov ecx, dword ptr [esp + 080h]
mov edx, dword ptr [esi + 02Ch]
push ecx
mov ecx, dword ptr [esp + 038h]
push ecx
push edx
push ebp
push ebx
mov ecx, eax
call near ptr CTaskComplexDie__ctor
jmp short loc_4c0b31
loc_4c0b2f:
xor eax, eax
loc_4c0b31:
mov edx, dword ptr [edi]
push edx
push 01Ch
mov ecx, offset g_InterestingEvents
mov dword ptr [esp + 06Ch], 0FFFFFFFFh
mov dword ptr [edi + 024h], eax
call near ptr _ZN18CInterestingEvents3AddENS_5ETypeEP7CEntity
mov eax, dword ptr [edi]
mov ecx, dword ptr [eax + 047Ch]
mov ecx, dword ptr [ecx + 4]
test ecx, ecx
je short loc_4c0b86
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 0107h
jne short loc_4c0b75
cmp ebx, 029h
je short loc_4c0b86
cmp ebx, 02Ah
je short loc_4c0b86
cmp ebx, 011h
je short loc_4c0b86
loc_4c0b75:
mov eax, dword ptr [edi]
mov ecx, dword ptr [eax + 047Ch]
push 0
push 0
call near ptr dummy_600DC0
loc_4c0b86:
lea ecx, [esp + 020h]
push ecx
mov ecx, esi
mov byte ptr [esp + 024h], 0
call near ptr sub_4add60
mov eax, dword ptr [esp + 010h]
test eax, eax
je short loc_4c0bb1
mov edx, dword ptr [esp + 020h]
push edx
push ebx
push eax
mov eax, dword ptr [edi]
push eax
call near ptr _ZN13CEventHandler12RegisterKillEPK4CPedPK7CEntity11eWeaponTypeb
add esp, 010h
loc_4c0bb1:
pop esi
pop ebp
pop ebx
loc_4c0bb4:
mov ecx, dword ptr [esp + 050h]
pop edi
mov dword ptr fs:[0], ecx
add esp, 058h
ret 010h
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
