.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CTaskTimer11IsOutOfTimeEv:near
extern AudioEngine:byte
extern CEventCarUndriveable__ctor:near
extern CEventCarUndriveable__dtor:near
extern _Z13FindPlayerPedi:near
extern _Z19GetEventGlobalGroupv:near
extern _Z30RpAnimBlendClumpGetAssociationP7RpClumpj:near
extern _ZN10CGameLogic17IsCoopGameGoingOnEv:near
extern _ZN10CPedGroups12GetPedsGroupEPK4CPed:near
extern _ZN10CPlayerPed16GetPadFromPlayerEv:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN11CTheScripts14UpsideDownCarsE:byte
extern _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf:near
extern _ZN12CAudioEngine25HasRadioRetuneJustStartedEv:near
extern _ZN16IKChainManager_c11AbortLookAtEP4CPedi:near
extern _ZN16IKChainManager_c9IsLookingEP4CPed:near
extern _ZN19CEventScriptCommandC2EiP5CTaskb:near
extern _ZN19CEventScriptCommandD2Ev:near
extern _ZN19CTaskSimpleCarDrive14ProcessBoppingEP4CPedh:near
extern _ZN19CTaskSimpleCarDrive9TriggerIKEP4CPed:near
extern _ZN19CUpsideDownCarCheck15IsCarUpsideDownEPK8CVehicle:near
extern _ZN20CTaskComplexLeaveCarC2EP8CVehicleiibb:near
extern _ZN20CTaskComplexSequence7AddTaskEP5CTask:near
extern _ZN20CTaskComplexSequenceC2Ev:near
extern _ZN22CTaskSimpleGangDriveByC2EP7CEntityPK7CVectorfaab:near
extern _ZN23CEventCopCarBeingStolenC2EP4CPedP8CVehicle:near
extern _ZN23CEventCopCarBeingStolenD2Ev:near
extern _ZN26CTaskComplexCarDriveWanderC2EP8CVehicleif:near
extern _ZN4CPad13GetAccelerateEv:near
extern _ZN4CPad20GetSteeringLeftRightEv:near
extern _ZN4CPad8GetBrakeEv:near
extern _ZN4CPed29GetEntityThatThisPedIsHoldingEv:near
extern _ZN4CPed3SayEtjfhhh:near
extern _ZN5CTasknwEj:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer14m_FrameCounterE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _ZN7CEntity19CleanUpOldReferenceEPPS_:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern _ZNK14CDamageManager13GetDoorStatusE6eDoors:near
extern _ZNK19CPedGroupMembership8IsLeaderEPK4CPed:near
extern _ZNK4CPed8IsPlayerEv:near
extern _ZNK5CDoor8IsClosedEv:near
extern _ZNK8CVehicle13CanPedLeanOutEP4CPed:near
extern _ZNK8CVehicle23IsLawEnforcementVehicleEv:near
extern __ftol2:near
extern _eh_handler_644470:near
extern _miCjCiggy:byte
extern dummy_639FC0:near
extern dummy_691720:near
extern dummy_6D3020:near
extern fZero:byte
extern g_ikChainMan:byte
extern random:near
extern sub_642700:near
extern sub_6d1bd0:near
extern unk_858b1c:byte
extern unk_858b38:byte
extern unk_858c4c:byte
extern unk_858cb0:byte
extern unk_969179:byte
extern unk_b6f081:byte
extern unk_b6f1a8:byte
public _ZN19CTaskSimpleCarDrive10ProcessPedEP4CPed
public loc_6444d1
public loc_6444e4
public loc_64456f
public loc_644572
public loc_644583
public loc_6445e4
public loc_6445ee
public loc_644618
public loc_644662
public loc_644685
public loc_64468f
public loc_644716
public loc_644718
public loc_644757
public loc_6447f6
public loc_644832
public loc_64491a
public loc_64493a
public loc_64493e
public loc_64497c
public loc_64498b
public loc_64498e
public loc_6449ab
public loc_6449fd
public loc_644a01
public loc_644a84
public loc_644ab9
public loc_644abb
public loc_644af7
public loc_644b62
public loc_644b67
public loc_644b6c
public loc_644ba0
public loc_644baf
public loc_644bb9
public loc_644c0e
public loc_644c43
public loc_644c45
public loc_644c78
public loc_644c7a
public loc_644cb4
public loc_644cb6
public loc_644cfc
public loc_644d00
public loc_644d7e
public loc_644dbc
public loc_644dd2
public loc_644dd6
public loc_644e07
public loc_644e09
.text segment byte public use32 'CODE'
_ZN19CTaskSimpleCarDrive10ProcessPedEP4CPed:
push -1
push offset _eh_handler_644470
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 034h
push ebx
push ebp
push esi
push edi
mov edi, ecx
mov ecx, offset AudioEngine
call near ptr _ZN12CAudioEngine25HasRadioRetuneJustStartedEv
mov esi, dword ptr [esp + 054h]
mov byte ptr [esp + 010h], al
test byte ptr [edi + 05Ch], 4
mov ebx, 0100h
je short loc_6444e4
test dword ptr [esi + 046Ch], ebx
je short loc_6444e4
mov eax, dword ptr [esi + 058Ch]
test eax, eax
je short loc_6444e4
mov ecx, dword ptr [edi + 8]
cmp eax, ecx
lea ebp, [edi + 8]
je short loc_6444e4
test ecx, ecx
je short loc_6444d1
push ebp
call near ptr _ZN7CEntity19CleanUpOldReferenceEPPS_
loc_6444d1:
mov ecx, dword ptr [esi + 058Ch]
test ecx, ecx
mov dword ptr [ebp], ecx
je short loc_6444e4
push ebp
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
loc_6444e4:
mov eax, dword ptr [edi + 8]
test eax, eax
je near ptr loc_644dd6
test dword ptr [esi + 046Ch], ebx
je near ptr loc_644dd6
push esi
call near ptr _ZN10CPedGroups12GetPedsGroupEPK4CPed
mov ebp, eax
mov eax, dword ptr [edi + 8]
add esp, 4
push eax
mov ecx, offset _ZN11CTheScripts14UpsideDownCarsE
call near ptr _ZN19CUpsideDownCarCheck15IsCarUpsideDownEPK8CVehicle
test al, al
je near ptr loc_6445e4
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
cmp esi, eax
je short loc_64456f
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 046Ch]
add esp, 4
db 085h,0CBh ; test ebx, ecx
je short loc_64456f
or ebx, 0FFFFFFFFh
push ebx
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 058Ch]
mov eax, dword ptr [edi + 8]
add esp, 4
cmp ecx, eax
jne short loc_644572
push 0
push 0
push 0
push 03F800000h
push 0
push 022h
mov ecx, esi
call near ptr _ZN4CPed3SayEtjfhhh
jmp short loc_644572
loc_64456f:
or ebx, 0FFFFFFFFh
loc_644572:
test ebp, ebp
je short loc_644583
push esi
lea ecx, [ebp + 8]
call near ptr _ZNK19CPedGroupMembership8IsLeaderEPK4CPed
test al, al
je short loc_6445ee
loc_644583:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_858b38]
fmul dword ptr ds:[unk_858c4c]
call near ptr __ftol2
mov ecx, dword ptr [edi + 04Ch]
add ecx, eax
mov eax, ecx
cmp eax, 07D0h
mov dword ptr [edi + 04Ch], ecx
jbe short loc_6445ee
mov edx, dword ptr [edi + 8]
push edx
lea ecx, [esp + 018h]
call near ptr CEventCarUndriveable__ctor
mov eax, dword ptr [esi + 047Ch]
push 0
lea ecx, [esp + 018h]
push ecx
lea ecx, [eax + 068h]
mov dword ptr [esp + 054h], 0
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 014h]
mov dword ptr [esp + 04Ch], ebx
call near ptr CEventCarUndriveable__dtor
jmp short loc_6445ee
loc_6445e4:
mov dword ptr [edi + 04Ch], 0
or ebx, 0FFFFFFFFh
loc_6445ee:
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_644662
mov ecx, dword ptr [edi + 8]
call near ptr _ZNK8CVehicle23IsLawEnforcementVehicleEv
test al, al
je short loc_644662
mov al, byte ptr [edi + 058h]
test al, al
je short loc_644618
lea ecx, [edi + 050h]
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
je short loc_644662
loc_644618:
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [edi + 050h], edx
mov dword ptr [edi + 054h], 07D0h
mov byte ptr [edi + 058h], 1
mov eax, dword ptr [edi + 8]
push eax
push esi
lea ecx, [esp + 01Ch]
call near ptr _ZN23CEventCopCarBeingStolenC2EP4CPedP8CVehicle
lea ecx, [esp + 014h]
push 0
push ecx
mov dword ptr [esp + 054h], 1
call near ptr _Z19GetEventGlobalGroupv
mov ecx, eax
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 014h]
mov dword ptr [esp + 04Ch], ebx
call near ptr _ZN23CEventCopCarBeingStolenD2Ev
loc_644662:
mov eax, dword ptr [edi + 8]
mov ecx, dword ptr [eax + 0590h]
cmp ecx, 9
mov ebp, 2
je short loc_644685
cmp dword ptr [eax + 0594h], ebp
je short loc_644685
cmp word ptr [eax + 022h], 0213h
jne short loc_64468f
loc_644685:
or dword ptr [esi + 0478h], 0100000h
loc_64468f:
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je near ptr loc_6449ab
mov edx, dword ptr [edi + 8]
cmp dword ptr [edx + 0460h], esi
jne near ptr loc_6449ab
mov ecx, esi
call near ptr _ZN10CPlayerPed16GetPadFromPlayerEv
mov ebx, eax
mov al, byte ptr ds:[unk_969179]
test al, al
je near ptr loc_644757
mov eax, dword ptr [esi + 0610h]
test eax, eax
je near ptr loc_644757
mov eax, dword ptr [esi + 061Ch]
test eax, eax
jle short loc_644757
mov ecx, dword ptr [edi + 8]
push esi
call near ptr _ZNK8CVehicle13CanPedLeanOutEP4CPed
test al, al
je short loc_644757
push 044h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 054h], eax
test eax, eax
mov dword ptr [esp + 04Ch], ebp
je short loc_644716
push 0
push 8
push 064h
push 042C80000h
push 0
push 0
mov ecx, eax
call near ptr _ZN22CTaskSimpleGangDriveByC2EP7CEntityPK7CVectorfaab
jmp short loc_644718
loc_644716:
xor eax, eax
loc_644718:
push 0
push eax
or ebp, 0FFFFFFFFh
push 3
lea ecx, [esp + 020h]
mov dword ptr [esp + 058h], ebp
call near ptr _ZN19CEventScriptCommandC2EiP5CTaskb
mov eax, dword ptr [esi + 047Ch]
push 0
lea ecx, [esp + 018h]
push ecx
lea ecx, [eax + 068h]
mov dword ptr [esp + 054h], 3
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 014h]
mov dword ptr [esp + 04Ch], ebp
call near ptr _ZN19CEventScriptCommandD2Ev
loc_644757:
mov eax, dword ptr [esi + 058Ch]
cmp word ptr [eax + 022h], 023Ah
je near ptr loc_644832
cmp dword ptr [eax + 0590h], 6
jne near ptr loc_644832
lea ecx, [eax + 0608h]
call near ptr _ZNK5CDoor8IsClosedEv
test al, al
jne near ptr loc_644832
test ebx, ebx
je short loc_6447f6
mov ecx, ebx
call near ptr _ZN4CPad13GetAccelerateEv
movsx edx, ax
mov dword ptr [esp + 054h], edx
fild dword ptr [esp + 054h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp near ptr loc_644af7
mov ecx, ebx
call near ptr _ZN4CPad20GetSteeringLeftRightEv
movsx eax, ax
mov dword ptr [esp + 054h], eax
fild dword ptr [esp + 054h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp near ptr loc_644af7
mov ecx, ebx
call near ptr _ZN4CPad8GetBrakeEv
movsx ecx, ax
mov dword ptr [esp + 054h], ecx
fild dword ptr [esp + 054h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp near ptr loc_644af7
loc_6447f6:
mov edx, dword ptr [edi + 8]
mov eax, dword ptr [edx + 0384h]
movzx ecx, byte ptr [eax + 0DEh]
push 0182h
push ecx
call near ptr dummy_639FC0
mov ecx, dword ptr [esi + 058Ch]
mov edx, dword ptr [ecx]
add esp, 8
push 03F800000h
push 0182h
push eax
push 0Ah
push esi
call dword ptr [edx + 070h]
jmp near ptr loc_644af7
loc_644832:
mov eax, dword ptr [esi + 058Ch]
mov ecx, dword ptr [eax + 0590h]
test ecx, ecx
jne near ptr loc_64498b
push 2
lea ecx, [eax + 05A0h]
call near ptr _ZNK14CDamageManager13GetDoorStatusE6eDoors
cmp eax, 1
jne near ptr loc_64498b
mov ecx, dword ptr [esi + 058Ch]
mov eax, dword ptr [ecx]
push 2
call dword ptr [eax + 098h]
test al, al
jne near ptr loc_644af7
mov ecx, dword ptr [esi + 018h]
push 0182h
push ecx
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
mov ebp, eax
mov eax, dword ptr [esi + 058Ch]
mov cl, byte ptr [eax + 0487h]
add esp, 8
test cl, 1
jne near ptr loc_64493a
test byte ptr [eax + 0486h], 1
jne near ptr loc_64493a
test ebp, ebp
jne near ptr loc_64493e
test ebx, ebx
je short loc_64491a
mov ecx, ebx
call near ptr _ZN4CPad13GetAccelerateEv
movsx edx, ax
mov dword ptr [esp + 054h], edx
fild dword ptr [esp + 054h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp near ptr loc_64497c
mov ecx, ebx
call near ptr _ZN4CPad20GetSteeringLeftRightEv
movsx eax, ax
mov dword ptr [esp + 054h], eax
fild dword ptr [esp + 054h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp near ptr loc_64497c
mov ecx, ebx
call near ptr _ZN4CPad8GetBrakeEv
movsx ecx, ax
mov dword ptr [esp + 054h], ecx
fild dword ptr [esp + 054h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_64497c
loc_64491a:
mov ecx, dword ptr [esi + 058Ch]
push 1
call near ptr dummy_6D3020
or byte ptr [edi + 05Ch], 020h
push esi
mov ecx, edi
call near ptr sub_642700
xor al, al
jmp near ptr loc_644e09
loc_64493a:
test ebp, ebp
je short loc_64497c
loc_64493e:
movsx edx, word ptr [ebp + 02Ch]
mov eax, dword ptr [edi + 8]
mov ecx, dword ptr [eax + 0384h]
push edx
movzx edx, byte ptr [ecx + 0DEh]
push edx
call near ptr dummy_639FC0
mov ecx, dword ptr [ebp + 020h]
add esp, 8
mov dword ptr [esp + 054h], ecx
mov ebx, dword ptr [esp + 054h]
mov ecx, dword ptr [esi + 058Ch]
mov edx, dword ptr [ecx]
push ebx
push 0182h
push eax
push 0Ah
push esi
call dword ptr [edx + 070h]
loc_64497c:
push 0
push esi
mov ecx, edi
call near ptr _ZN19CTaskSimpleCarDrive14ProcessBoppingEP4CPedh
jmp near ptr loc_644af7
loc_64498b:
mov ecx, dword ptr [edi + 8]
loc_64498e:
mov edx, dword ptr [esp + 010h]
mov eax, dword ptr [ecx]
push edx
push esi
call dword ptr [eax + 0B8h]
push 1
push esi
mov ecx, edi
call near ptr _ZN19CTaskSimpleCarDrive14ProcessBoppingEP4CPedh
jmp near ptr loc_644af7
loc_6449ab:
mov ecx, dword ptr [edi + 8]
cmp dword ptr [ecx + 0460h], esi
je short loc_64498e
push esi
call near ptr sub_6d1bd0
test al, al
je near ptr loc_644af7
test byte ptr [edi + 05Ch], 018h
jne short loc_644a01
mov ecx, dword ptr [edi + 8]
mov eax, dword ptr [ecx]
call dword ptr [eax + 0BCh]
test eax, eax
je short loc_6449fd
mov ecx, dword ptr [edi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 0BCh]
mov eax, dword ptr [eax]
mov ecx, dword ptr [esi + 018h]
push 041000000h
push 0CDh
push eax
push ecx
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
add esp, 010h
loc_6449fd:
or byte ptr [edi + 05Ch], 010h
loc_644a01:
push 1
push esi
mov ecx, edi
call near ptr _ZN19CTaskSimpleCarDrive14ProcessBoppingEP4CPedh
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je near ptr loc_644af7
call near ptr _ZN10CGameLogic17IsCoopGameGoingOnEv
test al, al
je near ptr loc_644af7
mov eax, dword ptr [esi + 0610h]
test eax, eax
je near ptr loc_644af7
mov eax, dword ptr [esi + 061Ch]
test eax, eax
jle near ptr loc_644af7
mov ecx, dword ptr [edi + 8]
push esi
call near ptr _ZNK8CVehicle13CanPedLeanOutEP4CPed
test al, al
je near ptr loc_644af7
movzx edx, byte ptr ds:[unk_b6f081]
imul edx, edx, 0238h
cmp word ptr [edx + unk_b6f1a8], 031h
jne near ptr loc_644af7
mov eax, dword ptr [edi + 8]
cmp dword ptr [eax + 0468h], esi
mov byte ptr [esp + 054h], 1
jne short loc_644a84
mov byte ptr [esp + 054h], 0
loc_644a84:
push 044h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 010h], eax
test eax, eax
mov dword ptr [esp + 04Ch], 4
je short loc_644ab9
mov ecx, dword ptr [esp + 054h]
push ecx
push 8
push 064h
push 042C80000h
push 0
push 0
mov ecx, eax
call near ptr _ZN22CTaskSimpleGangDriveByC2EP7CEntityPK7CVectorfaab
jmp short loc_644abb
loc_644ab9:
xor eax, eax
loc_644abb:
push 0
push eax
push 3
lea ecx, [esp + 020h]
mov dword ptr [esp + 058h], ebx
call near ptr _ZN19CEventScriptCommandC2EiP5CTaskb
mov eax, dword ptr [esi + 047Ch]
push 0
lea edx, [esp + 018h]
push edx
lea ecx, [eax + 068h]
mov dword ptr [esp + 054h], 5
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 014h]
mov dword ptr [esp + 04Ch], ebx
call near ptr _ZN19CEventScriptCommandD2Ev
loc_644af7:
mov ecx, esi
call near ptr _ZN4CPed29GetEntityThatThisPedIsHoldingEv
test eax, eax
je short loc_644b6c
movsx eax, word ptr [eax + 022h]
movzx ecx, word ptr ds:[_miCjCiggy]
cmp eax, ecx
jne short loc_644b6c
push esi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
jne short loc_644b6c
push 03Ch
push 0
call near ptr random
add esp, 8
cmp eax, 0Fh
jne short loc_644b6c
mov eax, dword ptr [esi + 047Ch]
push 0133h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
mov ebp, eax
test ebp, ebp
je short loc_644b6c
mov ecx, dword ptr [edi + 8]
push esi
call near ptr sub_6d1bd0
test al, al
mov ecx, ebp
push 0
je short loc_644b62
push 0AAh
jmp short loc_644b67
loc_644b62:
push 0A9h
loc_644b67:
call near ptr dummy_691720
loc_644b6c:
mov edx, dword ptr [esi + 018h]
push 0A9h
push edx
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
add esp, 8
test eax, eax
push esi
je short loc_644baf
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
je short loc_644ba0
push 0FAh
push esi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c11AbortLookAtEP4CPedi
loc_644ba0:
mov eax, dword ptr [edi + 020h]
or ebx, 0FFFFFFFFh
cmp eax, ebx
je short loc_644bb9
mov dword ptr [edi + 020h], ebx
jmp short loc_644bb9
loc_644baf:
mov ecx, edi
call near ptr _ZN19CTaskSimpleCarDrive9TriggerIKEP4CPed
or ebx, 0FFFFFFFFh
loc_644bb9:
cmp byte ptr [esi + 0484h], 1
jne near ptr loc_644d00
push esi
call near ptr _ZN10CPedGroups12GetPedsGroupEPK4CPed
add esp, 4
test eax, eax
jne near ptr loc_644d00
mov eax, dword ptr [edi + 8]
mov ecx, dword ptr [eax + 0460h]
test ecx, ecx
jne near ptr loc_644cfc
cmp dword ptr [eax + 0464h], esi
jne near ptr loc_644cfc
mov al, byte ptr [edi + 01Ch]
test al, al
jne short loc_644c0e
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [edi + 014h], eax
mov dword ptr [edi + 018h], 0FA0h
mov byte ptr [edi + 01Ch], 1
loc_644c0e:
lea ecx, [edi + 014h]
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
je near ptr loc_644d00
push 040h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 054h], eax
test eax, eax
mov dword ptr [esp + 04Ch], 6
je short loc_644c43
mov ecx, eax
call near ptr _ZN20CTaskComplexSequenceC2Ev
mov ebp, eax
jmp short loc_644c45
loc_644c43:
xor ebp, ebp
loc_644c45:
push 034h
mov dword ptr [esp + 050h], ebx
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 054h], eax
test eax, eax
mov dword ptr [esp + 04Ch], 7
je short loc_644c78
mov ecx, dword ptr [edi + 8]
push 0
push 1
push 0
push 0
push ecx
mov ecx, eax
call near ptr _ZN20CTaskComplexLeaveCarC2EP8CVehicleiibb
jmp short loc_644c7a
loc_644c78:
xor eax, eax
loc_644c7a:
push eax
mov ecx, ebp
mov dword ptr [esp + 050h], ebx
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
push 024h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 054h], eax
test eax, eax
mov dword ptr [esp + 04Ch], 8
je short loc_644cb4
mov edx, dword ptr [edi + 8]
push 041200000h
push 0
push edx
mov ecx, eax
call near ptr _ZN26CTaskComplexCarDriveWanderC2EP8CVehicleif
jmp short loc_644cb6
loc_644cb4:
xor eax, eax
loc_644cb6:
push eax
mov ecx, ebp
mov dword ptr [esp + 050h], ebx
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
push 0
push ebp
push 3
lea ecx, [esp + 038h]
call near ptr _ZN19CEventScriptCommandC2EiP5CTaskb
mov eax, dword ptr [esi + 047Ch]
push 0
lea ecx, [esp + 030h]
push ecx
lea ecx, [eax + 068h]
mov dword ptr [esp + 054h], 9
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 02Ch]
mov dword ptr [esp + 04Ch], ebx
call near ptr _ZN19CEventScriptCommandD2Ev
jmp short loc_644d00
loc_644cfc:
mov byte ptr [edi + 01Ch], 0
loc_644d00:
mov ecx, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
xor edx, edx
mov dx, word ptr [esi + 020h]
add edx, ecx
test edx, 03FFFh
jne near ptr loc_644dd2
mov eax, dword ptr [edi + 8]
mov ecx, dword ptr [eax + 0460h]
test ecx, ecx
je near ptr loc_644dd2
cmp ecx, esi
je near ptr loc_644dd2
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je near ptr loc_644dd2
mov eax, dword ptr [edi + 8]
fld dword ptr [eax + 048h]
add eax, 044h
fld dword ptr [eax]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr ds:[unk_858cb0]
fnstsw ax
test ah, 041h
jne short loc_644d7e
push 0
push 0
push 0
push 03F800000h
push 0
push 020h
mov ecx, esi
call near ptr _ZN4CPed3SayEtjfhhh
loc_644d7e:
mov edi, dword ptr [edi + 8]
fld dword ptr [edi + 048h]
add edi, 044h
fld dword ptr [edi]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 5
jp short loc_644dbc
push 0
push 0
push 0
push 03F800000h
push 0
push 027h
mov ecx, esi
call near ptr _ZN4CPed3SayEtjfhhh
loc_644dbc:
push 0
push 0
push 0
push 03F800000h
push 0
push 029h
mov ecx, esi
call near ptr _ZN4CPed3SayEtjfhhh
loc_644dd2:
xor al, al
jmp short loc_644e09
loc_644dd6:
mov edi, dword ptr [esi + 046Ch]
and edi, 0FFFFFEFFh
push esi
mov ecx, offset g_ikChainMan
mov dword ptr [esi + 046Ch], edi
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
je short loc_644e07
push 0FAh
push esi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c11AbortLookAtEP4CPedi
loc_644e07:
mov al, 1
loc_644e09:
mov ecx, dword ptr [esp + 044h]
pop edi
pop esi
pop ebp
pop ebx
mov dword ptr fs:[0], ecx
add esp, 040h
ret 4
db 090h,090h
.text ends
end
