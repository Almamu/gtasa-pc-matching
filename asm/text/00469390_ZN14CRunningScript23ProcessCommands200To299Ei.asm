.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ?atHandle@?$CPool@VCPed@@@@QAEPAVCVehicle@@I@Z:near
extern ?atHandle@?$CPool@VCVehicle@@@@QAEPAVCVehicle@@I@Z:near
extern _ZN10CPlaceable14SetOrientationEfff:near
extern CEntity__updateRwMatrix:near
extern CPlaceable__SetPosition:near
extern ScriptParams:byte
extern _CPool_CObject__atHandle:near
extern _CPool_CObject__handleOf:near
extern _CPool_CPed__handleOf:near
extern _CPool_CVehicle__handleOf:near
extern _Z16FindPlayerWantedi:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CPlayerPed14SetWantedLevelEi:near
extern _ZN10CPlayerPed20SetWantedLevelNoDropEi:near
extern _ZN11CPopulation20ms_nTotalMissionPedsE:byte
extern _ZN11CTheScripts11ScriptSpaceE:byte
extern _ZN11CTheScripts14MissionCleanUpE:byte
extern _ZN11CTheScripts14StartNewScriptEPh:near
extern _ZN11CTheScripts17StoreVehicleIndexE:byte
extern _ZN11CTheScripts21StoreVehicleWasRandomE:byte
extern _ZN11CTheScripts26ClearSpaceForMissionEntityERK7CVectorP7CEntity:near
extern _ZN12CCivilianPedC2E8ePedTypej:near
extern _ZN13CEmergencyPedC2Ejj:near
extern _ZN14CRunningScript11GetPadStateEtt:near
extern _ZN14CRunningScript15StoreParametersEs:near
extern _ZN14CRunningScript17CollectParametersEs:near
extern _ZN14CRunningScript17LocateCharCommandEi:near
extern _ZN14CRunningScript17UpdateCompareFlagEh:near
extern _ZN14CRunningScript21LocateCharCharCommandEi:near
extern _ZN14CRunningScript46GetCorrectPedModelIndexForEmergencyServiceTypeEiPi:near
extern _ZN14CRunningScript9IsPedDeadEP4CPed:near
extern _ZN15CMissionCleanup15AddEntityToListEih:near
extern _ZN15CMissionCleanup20RemoveEntityFromListEih:near
extern _ZN15CMissionCleanup7ProcessEv:near
extern _ZN30CTaskSimpleCarSetPedInAsDriver10ProcessPedEP4CPed:near
extern _ZN30CTaskSimpleCarSetPedInAsDriverC2EP8CVehicleP28CTaskUtilityLineUpPedWithCar:near
extern _ZN30CTaskSimpleCarSetPedInAsDriverD2Ev:near
extern _ZN4CPad6GetPadEi:near
extern _ZN4CPad7GetHornEv:near
extern _ZN4CPed16SetCharCreatedByEh:near
extern _ZN4CPed9GrantAmmoE11eWeaponTypej:near
extern _ZN4CPednwEj:near
extern _ZN6CPools11ms_pPedPoolE:byte
extern _ZN6CPools14ms_pObjectPoolE:byte
extern _ZN6CPools15ms_pVehiclePoolE:byte
extern _ZN6CWorld19FindGroundZForCoordEff:near
extern _ZN6CWorld31RemoveReferencesToDeletedObjectEP7CEntity:near
extern _ZN6CWorld3AddEP7CEntity:near
extern _ZN6CWorld6RemoveEP7CEntity:near
extern _ZN6CWorld7PlayersE:byte
extern _ZN7CCopPedC2E8eCopType:near
extern _ZN7CEntity13UpdateRwFrameEv:near
extern _ZN7CEntity16SetupBigBuildingEv:near
extern _ZN7CEntity40GetDistanceFromCentreOfMassToBaseOfModelEv:near
extern _ZN7CObject6CreateEib:near
extern _ZN8CCarCtrl32RemoveFromInterestingVehicleListEP8CVehicle:near
extern _ZN8CVehicle19SetVehicleCreatedByEi:near
extern _eh_handler_469390:near
extern unk_859014:byte
extern unk_a43c7c:byte
extern unk_a43c80:byte
extern unk_a43c84:byte
extern unk_a44b88:byte
extern unk_b7ce50:byte
extern unk_b7ce74:byte
public _ZN14CRunningScript23ProcessCommands200To299Ei
public @@opcode_00D6
public loc_469410
public loc_46942c
public @@opcode_00D7
public @@opcode_00D8
public @@opcode_00D9
public loc_4694ab
public loc_4694ad
public loc_469524
public loc_46953e
public loc_469563
public loc_469588
public def_469537
public @@opcode_00DB
public loc_4695f6
public loc_4695fb
public @@opcode_00DD
public loc_46964f
public loc_469654
public @@opcode_00DF
public loc_4696a0
public @@opcode_00E1
public loc_4696fd
public @@opcode_00E2
public @@opcode_00EC
public @@opcode_00F2
public @@opcode_0107
public loc_46978d
public loc_4697c1
public loc_4697c8
public loc_469806
public loc_469854
public @@opcode_0108
public loc_4698fa
public @@opcode_0109
public @@opcode_010A
public @@opcode_010B
public @@opcode_010D
public @@opcode_010E
public @@opcode_010F
public @@opcode_0110
public @@opcode_0111
public @@opcode_0112
public @@opcode_0114
public @@opcode_0117
public loc_469afc
public loc_469b00
public loc_469b0c
public @@opcode_0118
public loc_469b55
public @@opcode_0119
public loc_469bb9
public @@opcode_0122
public loc_469c22
public @@opcode_0129
public loc_469ca4
public loc_469ce2
public loc_469d16
public loc_469d18
public @@opcode_010C
public @@opcode_default_02
public loc_469dbf
public @@opcode_table_02
public @@opcode_xlat_table_02
public jpt_469537
.text segment byte public use32 'CODE'
_ZN14CRunningScript23ProcessCommands200To299Ei:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_469390
push eax
mov eax, dword ptr [esp + 010h]
mov dword ptr fs:[0], esp
sub esp, 030h
push ebx
push ebp
push esi
mov esi, ecx
lea ecx, [eax - 0D6h]
cmp ecx, 053h
push edi
db 0Fh,087h,0FCh,09h,00h,00h ; ja 0x469dbd
db 0Fh,0B6h,089h ; movzx ecx, byte ptr [ecx + 0x469e4c]
dd offset @@opcode_xlat_table_02
db 0FFh,024h,08Dh ; jmp dword ptr [ecx*4 + 0x469dd4]
dd offset @@opcode_table_02
@@opcode_00D6:
push 1
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov dx, word ptr ds:[ScriptParams]
mov ax, dx
test ax, ax
mov word ptr [esi + 0D0h], dx
je short loc_46942c
db 066h,03Dh,01h,00h ; cmp ax, 1
jb short loc_469410
db 066h,03Dh,08h,00h ; cmp ax, 8
ja short loc_469410
inc eax
mov word ptr [esi + 0D0h], ax
mov byte ptr [esi + 0C5h], 1
xor al, al
db 0E9h,0AFh,09h,00h,00h ; jmp 0x469dbf
loc_469410:
db 066h,03Dh,015h,00h ; cmp ax, 0x15
db 0Fh,082h,0F2h,06h,00h,00h ; jb 0x469b0c
db 066h,03Dh,01Ch,00h ; cmp ax, 0x1c
db 0Fh,087h,0E8h,06h,00h,00h ; ja 0x469b0c
inc eax
mov word ptr [esi + 0D0h], ax
loc_46942c:
mov byte ptr [esi + 0C5h], 0
xor al, al
db 0E9h,085h,09h,00h,00h ; jmp 0x469dbf
@@opcode_00D7:
push 1
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov eax, dword ptr ds:[ScriptParams]
lea ecx, [eax + _ZN11CTheScripts11ScriptSpaceE]
push ecx
call near ptr _ZN11CTheScripts14StartNewScriptEPh
add esp, 4
xor al, al
db 0E9h,061h,09h,00h,00h ; jmp 0x469dbf
@@opcode_00D8:
mov al, byte ptr [esi + 0C6h]
test al, al
db 0Fh,084h,0A0h,06h,00h,00h ; je 0x469b0c
mov ecx, offset _ZN11CTheScripts14MissionCleanUpE
call near ptr _ZN15CMissionCleanup7ProcessEv
xor al, al
db 0E9h,042h,09h,00h,00h ; jmp 0x469dbf
@@opcode_00D9:
push 1
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov edx, dword ptr ds:[ScriptParams]
mov ecx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
push edx
call near ptr ?atHandle@?$CPool@VCPed@@@@QAEPAVCVehicle@@I@Z
mov ecx, dword ptr [eax + 046Ch]
test ch, 1
je short loc_4694ab
mov ebp, dword ptr [eax + 058Ch]
jmp short loc_4694ad
loc_4694ab:
xor ebp, ebp
loc_4694ad:
mov edi, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
push ebp
mov ecx, edi
call near ptr _CPool_CVehicle__handleOf
mov ebx, eax
mov eax, dword ptr ds:[_ZN11CTheScripts17StoreVehicleIndexE]
cmp ebx, eax
db 0Fh,084h,0C5h,00h,00h,00h ; je 0x46958f
mov cl, byte ptr [esi + 0C6h]
test cl, cl
db 0Fh,084h,0B7h,00h,00h,00h ; je 0x46958f
push eax
mov ecx, edi
call near ptr ?atHandle@?$CPool@VCVehicle@@@@QAEPAVCVehicle@@I@Z
mov edi, eax
test edi, edi
je short loc_469524
push edi
call near ptr _ZN8CCarCtrl32RemoveFromInterestingVehicleListEP8CVehicle
mov al, byte ptr [edi + 04A4h]
add esp, 4
cmp al, 2
jne short loc_469524
mov al, byte ptr ds:[_ZN11CTheScripts21StoreVehicleWasRandomE]
test al, al
je short loc_469524
push 1
mov ecx, edi
call near ptr _ZN8CVehicle19SetVehicleCreatedByEi
and byte ptr [edi + 0428h], 0F7h
mov eax, dword ptr ds:[_ZN11CTheScripts17StoreVehicleIndexE]
push 1
push eax
mov ecx, offset _ZN11CTheScripts14MissionCleanUpE
call near ptr _ZN15CMissionCleanup20RemoveEntityFromListEih
loc_469524:
mov dword ptr ds:[_ZN11CTheScripts17StoreVehicleIndexE], ebx
movzx eax, byte ptr [ebp + 04A4h]
dec eax
cmp eax, 3
db 077h,058h ; ja 0x46958f
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x469ea0]
dd offset jpt_469537
loc_46953e:
push 2
mov ecx, ebp
call near ptr _ZN8CVehicle19SetVehicleCreatedByEi
mov ecx, dword ptr ds:[_ZN11CTheScripts17StoreVehicleIndexE]
push 1
push ecx
mov ecx, offset _ZN11CTheScripts14MissionCleanUpE
mov byte ptr ds:[_ZN11CTheScripts21StoreVehicleWasRandomE], 1
call near ptr _ZN15CMissionCleanup15AddEntityToListEih
jmp short def_469537
loc_469563:
push 2
mov ecx, ebp
call near ptr _ZN8CVehicle19SetVehicleCreatedByEi
mov edx, dword ptr ds:[_ZN11CTheScripts17StoreVehicleIndexE]
push 1
push edx
mov ecx, offset _ZN11CTheScripts14MissionCleanUpE
mov byte ptr ds:[_ZN11CTheScripts21StoreVehicleWasRandomE], 1
call near ptr _ZN15CMissionCleanup15AddEntityToListEih
jmp short def_469537
loc_469588:
mov byte ptr ds:[_ZN11CTheScripts21StoreVehicleWasRandomE], 0
def_469537:
mov eax, dword ptr ds:[_ZN11CTheScripts17StoreVehicleIndexE]
push 1
mov ecx, esi
mov dword ptr ds:[ScriptParams], eax
call near ptr _ZN14CRunningScript15StoreParametersEs
xor al, al
jmp near ptr loc_469dbf
@@opcode_00DB:
push 2
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov ecx, dword ptr ds:[ScriptParams]
push ecx
mov ecx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
call near ptr ?atHandle@?$CPool@VCPed@@@@QAEPAVCVehicle@@I@Z
mov edx, dword ptr ds:[unk_a43c7c]
mov ecx, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
push edx
mov edi, eax
call near ptr ?atHandle@?$CPool@VCVehicle@@@@QAEPAVCVehicle@@I@Z
mov ecx, dword ptr [edi + 046Ch]
test ch, 1
je short loc_4695f6
mov edi, dword ptr [edi + 058Ch]
test edi, edi
je short loc_4695f6
cmp edi, eax
mov byte ptr [esp + 050h], 1
je short loc_4695fb
loc_4695f6:
mov byte ptr [esp + 050h], 0
loc_4695fb:
mov eax, dword ptr [esp + 050h]
push eax
mov ecx, esi
call near ptr _ZN14CRunningScript17UpdateCompareFlagEh
xor al, al
jmp near ptr loc_469dbf
@@opcode_00DD:
push 2
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov ecx, dword ptr ds:[ScriptParams]
push ecx
mov ecx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
call near ptr ?atHandle@?$CPool@VCPed@@@@QAEPAVCVehicle@@I@Z
mov ecx, dword ptr [eax + 046Ch]
test ch, 1
je short loc_46964f
mov eax, dword ptr [eax + 058Ch]
test eax, eax
je short loc_46964f
movsx edx, word ptr [eax + 022h]
cmp edx, dword ptr ds:[unk_a43c7c]
mov byte ptr [esp + 050h], 1
je short loc_469654
loc_46964f:
mov byte ptr [esp + 050h], 0
loc_469654:
mov eax, dword ptr [esp + 050h]
push eax
mov ecx, esi
call near ptr _ZN14CRunningScript17UpdateCompareFlagEh
xor al, al
jmp near ptr loc_469dbf
@@opcode_00DF:
push 1
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov ecx, dword ptr ds:[ScriptParams]
push ecx
mov ecx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
call near ptr ?atHandle@?$CPool@VCPed@@@@QAEPAVCVehicle@@I@Z
mov ecx, dword ptr [eax + 046Ch]
test ch, 1
je short loc_4696a0
mov ecx, dword ptr [eax + 058Ch]
test ecx, ecx
mov byte ptr [esp + 050h], 1
jne near ptr loc_469b00
loc_4696a0:
mov byte ptr [esp + 050h], 0
mov edx, dword ptr [esp + 050h]
push edx
mov ecx, esi
call near ptr _ZN14CRunningScript17UpdateCompareFlagEh
xor al, al
jmp near ptr loc_469dbf
@@opcode_00E1:
push 2
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
xor eax, eax
mov ax, word ptr ds:[unk_a43c7c]
xor ecx, ecx
mov cx, word ptr ds:[ScriptParams]
push eax
push ecx
mov ecx, esi
call near ptr _ZN14CRunningScript11GetPadStateEtt
test ax, ax
je short loc_4696fd
push 0
call near ptr _ZN4CPad6GetPadEi
mov cl, byte ptr [eax + 0117h]
add esp, 4
test cl, cl
mov byte ptr [esp + 050h], 1
je near ptr loc_469b00
loc_4696fd:
mov byte ptr [esp + 050h], 0
mov edx, dword ptr [esp + 050h]
push edx
mov ecx, esi
call near ptr _ZN14CRunningScript17UpdateCompareFlagEh
xor al, al
jmp near ptr loc_469dbf
@@opcode_00E2:
push 2
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
xor eax, eax
mov ax, word ptr ds:[unk_a43c7c]
xor ecx, ecx
mov cx, word ptr ds:[ScriptParams]
push eax
push ecx
mov ecx, esi
call near ptr _ZN14CRunningScript11GetPadStateEtt
movsx edx, ax
push 1
mov ecx, esi
mov dword ptr ds:[ScriptParams], edx
call near ptr _ZN14CRunningScript15StoreParametersEs
xor al, al
jmp near ptr loc_469dbf
@@opcode_00EC:
push eax
mov ecx, esi
call near ptr _ZN14CRunningScript17LocateCharCommandEi
xor al, al
jmp near ptr loc_469dbf
@@opcode_00F2:
push eax
mov ecx, esi
call near ptr _ZN14CRunningScript21LocateCharCharCommandEi
xor al, al
jmp near ptr loc_469dbf
@@opcode_0107:
push 4
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov eax, dword ptr ds:[ScriptParams]
test eax, eax
jge short loc_46978d
imul eax, eax, 01Ch
mov ecx, offset unk_a44b88
sub ecx, eax
mov eax, dword ptr [ecx]
loc_46978d:
mov ebx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
push 0
push eax
mov byte ptr [ebx + 0Ch], 0FFh
call near ptr _ZN7CObject6CreateEib
mov edi, eax
mov al, byte ptr [esi + 0C7h]
add esp, 8
test al, al
jne short loc_4697c1
cmp byte ptr [esi + 0C9h], 0FFh
jne short loc_4697c1
mov byte ptr [edi + 013Ch], 2
jmp short loc_4697c8
loc_4697c1:
mov byte ptr [edi + 013Ch], 6
loc_4697c8:
fld dword ptr ds:[unk_a43c84]
mov eax, dword ptr ds:[unk_a43c80]
mov edx, dword ptr ds:[unk_a43c7c]
fst dword ptr [esp + 050h]
fcomp dword ptr ds:[unk_859014]
mov dword ptr [esp + 010h], eax
mov dword ptr [esp + 014h], edx
mov ebp, edx
fnstsw ax
test ah, 041h
jp short loc_469806
mov ecx, dword ptr [esp + 010h]
push ecx
push ebp
call near ptr _ZN6CWorld19FindGroundZForCoordEff
fstp dword ptr [esp + 058h]
add esp, 8
loc_469806:
mov ecx, edi
call near ptr _ZN7CEntity40GetDistanceFromCentreOfMassToBaseOfModelEv
fadd dword ptr [esp + 050h]
mov eax, dword ptr [esp + 010h]
mov ecx, edi
fstp dword ptr [esp + 050h]
mov edx, dword ptr [esp + 050h]
push edx
push eax
push ebp
call near ptr CPlaceable__SetPosition
push 0
push 0
push 0
mov ecx, edi
call near ptr _ZN10CPlaceable14SetOrientationEfff
mov ecx, edi
call near ptr CEntity__updateRwMatrix
mov ecx, edi
call near ptr _ZN7CEntity13UpdateRwFrameEv
mov edx, dword ptr [ebx]
mov ecx, ebx
call dword ptr [edx + 0Ch]
test eax, eax
je short loc_469854
mov ecx, edi
call near ptr _ZN7CEntity16SetupBigBuildingEv
loc_469854:
mov eax, dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 010h]
mov edx, dword ptr [esp + 050h]
mov dword ptr [esp + 018h], eax
lea eax, [esp + 018h]
push edi
push eax
mov dword ptr [esp + 024h], ecx
mov dword ptr [esp + 028h], edx
call near ptr _ZN11CTheScripts26ClearSpaceForMissionEntityERK7CVectorP7CEntity
push edi
call near ptr _ZN6CWorld3AddEP7CEntity
mov ecx, dword ptr ds:[_ZN6CPools14ms_pObjectPoolE]
add esp, 0Ch
push edi
call near ptr _CPool_CObject__handleOf
push 1
mov ecx, esi
mov dword ptr ds:[ScriptParams], eax
call near ptr _ZN14CRunningScript15StoreParametersEs
mov al, byte ptr [esi + 0C6h]
test al, al
je near ptr loc_469b0c
mov ecx, dword ptr ds:[ScriptParams]
push 3
push ecx
mov ecx, offset _ZN11CTheScripts14MissionCleanUpE
call near ptr _ZN15CMissionCleanup15AddEntityToListEih
xor al, al
jmp near ptr loc_469dbf
@@opcode_0108:
push 1
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov edx, dword ptr ds:[ScriptParams]
mov ecx, dword ptr ds:[_ZN6CPools14ms_pObjectPoolE]
push edx
call near ptr _CPool_CObject__atHandle
mov edi, eax
test edi, edi
je short loc_4698fa
push edi
call near ptr _ZN6CWorld6RemoveEP7CEntity
push edi
call near ptr _ZN6CWorld31RemoveReferencesToDeletedObjectEP7CEntity
mov eax, dword ptr [edi]
add esp, 8
push 1
mov ecx, edi
call dword ptr [eax]
loc_4698fa:
mov al, byte ptr [esi + 0C6h]
test al, al
je near ptr loc_469b0c
mov ecx, dword ptr ds:[ScriptParams]
push 3
push ecx
mov ecx, offset _ZN11CTheScripts14MissionCleanUpE
call near ptr _ZN15CMissionCleanup20RemoveEntityFromListEih
xor al, al
jmp near ptr loc_469dbf
@@opcode_0109:
push 2
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov eax, dword ptr ds:[ScriptParams]
mov edx, dword ptr ds:[unk_a43c7c]
imul eax, eax, 0190h
add eax, offset _ZN6CWorld7PlayersE
add dword ptr [eax + 0B8h], edx
xor al, al
jmp near ptr loc_469dbf
@@opcode_010A:
push 2
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov eax, dword ptr ds:[ScriptParams]
mov edx, dword ptr ds:[unk_a43c7c]
imul eax, eax, 0190h
mov ecx, dword ptr [eax + unk_b7ce50]
cmp ecx, edx
setg dl
mov byte ptr [esp + 050h], dl
mov eax, dword ptr [esp + 050h]
push eax
mov ecx, esi
call near ptr _ZN14CRunningScript17UpdateCompareFlagEh
xor al, al
jmp near ptr loc_469dbf
@@opcode_010B:
push 1
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov ecx, dword ptr ds:[ScriptParams]
imul ecx, ecx, 0190h
mov edx, dword ptr [ecx + unk_b7ce50]
push 1
mov ecx, esi
mov dword ptr ds:[ScriptParams], edx
call near ptr _ZN14CRunningScript15StoreParametersEs
xor al, al
jmp near ptr loc_469dbf
@@opcode_010D:
push 2
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov ecx, dword ptr ds:[ScriptParams]
mov eax, dword ptr ds:[unk_a43c7c]
imul ecx, ecx, 0190h
mov ecx, dword ptr [ecx + _ZN6CWorld7PlayersE]
push eax
call near ptr _ZN10CPlayerPed14SetWantedLevelEi
xor al, al
jmp near ptr loc_469dbf
@@opcode_010E:
push 2
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov eax, dword ptr ds:[ScriptParams]
mov edx, dword ptr ds:[unk_a43c7c]
imul eax, eax, 0190h
mov ecx, dword ptr [eax + _ZN6CWorld7PlayersE]
push edx
call near ptr _ZN10CPlayerPed20SetWantedLevelNoDropEi
xor al, al
jmp near ptr loc_469dbf
@@opcode_010F:
push 2
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov ecx, dword ptr ds:[ScriptParams]
push ecx
call near ptr _Z16FindPlayerWantedi
mov edx, dword ptr [eax + 02Ch]
mov ecx, dword ptr ds:[unk_a43c7c]
add esp, 4
cmp edx, ecx
setg al
mov byte ptr [esp + 050h], al
mov ecx, dword ptr [esp + 050h]
push ecx
mov ecx, esi
call near ptr _ZN14CRunningScript17UpdateCompareFlagEh
xor al, al
jmp near ptr loc_469dbf
@@opcode_0110:
push 1
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov edx, dword ptr ds:[ScriptParams]
imul edx, edx, 0190h
mov ecx, dword ptr [edx + _ZN6CWorld7PlayersE]
push 0
call near ptr _ZN10CPlayerPed14SetWantedLevelEi
xor al, al
jmp near ptr loc_469dbf
@@opcode_0111:
push 1
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
cmp dword ptr ds:[ScriptParams], 1
sete al
mov byte ptr [esi + 0D3h], al
xor al, al
jmp near ptr loc_469dbf
@@opcode_0112:
mov cl, byte ptr [esi + 0D4h]
test cl, cl
setne cl
jmp short loc_469afc
@@opcode_0114:
push 3
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov eax, dword ptr ds:[unk_a43c80]
mov ecx, dword ptr ds:[unk_a43c7c]
mov edx, dword ptr ds:[ScriptParams]
push eax
push ecx
mov ecx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
push edx
call near ptr ?atHandle@?$CPool@VCPed@@@@QAEPAVCVehicle@@I@Z
mov ecx, eax
call near ptr _ZN4CPed9GrantAmmoE11eWeaponTypej
xor al, al
jmp near ptr loc_469dbf
@@opcode_0117:
push 1
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov eax, dword ptr ds:[ScriptParams]
imul eax, eax, 0190h
cmp byte ptr [eax + unk_b7ce74], 1
sete cl
loc_469afc:
mov byte ptr [esp + 050h], cl
loc_469b00:
mov edx, dword ptr [esp + 050h]
push edx
mov ecx, esi
call near ptr _ZN14CRunningScript17UpdateCompareFlagEh
loc_469b0c:
xor al, al
jmp near ptr loc_469dbf
@@opcode_0118:
push 1
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov eax, dword ptr ds:[ScriptParams]
mov ecx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
push eax
call near ptr ?atHandle@?$CPool@VCPed@@@@QAEPAVCVehicle@@I@Z
test eax, eax
je short loc_469b55
push eax
mov ecx, esi
call near ptr _ZN14CRunningScript9IsPedDeadEP4CPed
test al, al
setne cl
mov byte ptr [esp + 050h], cl
mov edx, dword ptr [esp + 050h]
push edx
mov ecx, esi
call near ptr _ZN14CRunningScript17UpdateCompareFlagEh
xor al, al
jmp near ptr loc_469dbf
loc_469b55:
mov byte ptr [esp + 050h], 1
mov edx, dword ptr [esp + 050h]
push edx
mov ecx, esi
call near ptr _ZN14CRunningScript17UpdateCompareFlagEh
xor al, al
jmp near ptr loc_469dbf
@@opcode_0119:
push 1
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov eax, dword ptr ds:[ScriptParams]
mov ecx, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
push eax
call near ptr ?atHandle@?$CPool@VCVehicle@@@@QAEPAVCVehicle@@I@Z
test eax, eax
je short loc_469bb9
mov cl, byte ptr [eax + 036h]
and cl, 0F8h
cmp cl, 028h
je short loc_469bb9
mov dl, byte ptr [eax + 042Bh]
shr dl, 6
and dl, 1
mov byte ptr [esp + 050h], dl
mov eax, dword ptr [esp + 050h]
push eax
mov ecx, esi
call near ptr _ZN14CRunningScript17UpdateCompareFlagEh
xor al, al
jmp near ptr loc_469dbf
loc_469bb9:
mov byte ptr [esp + 050h], 1
mov eax, dword ptr [esp + 050h]
push eax
mov ecx, esi
call near ptr _ZN14CRunningScript17UpdateCompareFlagEh
xor al, al
jmp near ptr loc_469dbf
@@opcode_0122:
push 1
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov eax, dword ptr ds:[ScriptParams]
mov ecx, eax
imul ecx, ecx, 0190h
mov edx, dword ptr [ecx + _ZN6CWorld7PlayersE]
cmp dword ptr [edx + 0530h], 032h
jne short loc_469c22
push eax
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad7GetHornEv
test al, al
setne al
mov byte ptr [esp + 050h], al
mov ecx, dword ptr [esp + 050h]
push ecx
mov ecx, esi
call near ptr _ZN14CRunningScript17UpdateCompareFlagEh
xor al, al
jmp near ptr loc_469dbf
loc_469c22:
mov byte ptr [esp + 050h], 0
mov ecx, dword ptr [esp + 050h]
push ecx
mov ecx, esi
call near ptr _ZN14CRunningScript17UpdateCompareFlagEh
xor al, al
jmp near ptr loc_469dbf
@@opcode_0129:
push 3
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov edx, dword ptr ds:[ScriptParams]
mov ecx, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
push edx
call near ptr ?atHandle@?$CPool@VCVehicle@@@@QAEPAVCVehicle@@I@Z
mov ebx, eax
mov eax, dword ptr ds:[unk_a43c7c]
push offset unk_a43c80
push eax
mov ecx, esi
call near ptr _ZN14CRunningScript46GetCorrectPedModelIndexForEmergencyServiceTypeEiPi
mov eax, dword ptr ds:[unk_a43c7c]
cmp eax, 6
jne short loc_469ca4
push 07C4h
call near ptr _ZN4CPednwEj
add esp, 4
mov dword ptr [esp + 050h], eax
test eax, eax
mov dword ptr [esp + 048h], 0
je near ptr loc_469d16
mov ecx, dword ptr ds:[unk_a43c80]
push ecx
mov ecx, eax
call near ptr _ZN7CCopPedC2E8eCopType
jmp short loc_469d18
loc_469ca4:
cmp eax, 012h
je short loc_469ce2
cmp eax, 013h
je short loc_469ce2
push 079Ch
call near ptr _ZN4CPednwEj
add esp, 4
mov dword ptr [esp + 050h], eax
test eax, eax
mov dword ptr [esp + 048h], 2
je short loc_469d16
mov edx, dword ptr ds:[unk_a43c80]
mov ecx, dword ptr ds:[unk_a43c7c]
push edx
push ecx
mov ecx, eax
call near ptr _ZN12CCivilianPedC2E8ePedTypej
jmp short loc_469d18
loc_469ce2:
push 079Ch
call near ptr _ZN4CPednwEj
add esp, 4
mov dword ptr [esp + 050h], eax
test eax, eax
mov dword ptr [esp + 048h], 1
je short loc_469d16
mov edx, dword ptr ds:[unk_a43c80]
mov ecx, dword ptr ds:[unk_a43c7c]
push edx
push ecx
mov ecx, eax
call near ptr _ZN13CEmergencyPedC2Ejj
jmp short loc_469d18
loc_469d16:
xor eax, eax
loc_469d18:
mov edi, eax
or ebp, 0FFFFFFFFh
push 2
mov ecx, edi
mov dword ptr [esp + 04Ch], ebp
call near ptr _ZN4CPed16SetCharCreatedByEh
mov ecx, dword ptr [edi + 046Ch]
and ecx, 07FFFFFFFh
push 0
mov dword ptr [edi + 046Ch], ecx
push ebx
lea ecx, [esp + 02Ch]
call near ptr _ZN30CTaskSimpleCarSetPedInAsDriverC2EP8CVehicleP28CTaskUtilityLineUpPedWithCar
push edi
lea ecx, [esp + 028h]
mov dword ptr [esp + 04Ch], 3
mov byte ptr [esp + 040h], 1
call near ptr _ZN30CTaskSimpleCarSetPedInAsDriver10ProcessPedEP4CPed
lea ecx, [esp + 024h]
mov dword ptr [esp + 048h], ebp
call near ptr _ZN30CTaskSimpleCarSetPedInAsDriverD2Ev
push edi
call near ptr _ZN6CWorld3AddEP7CEntity
mov ebx, dword ptr ds:[_ZN11CPopulation20ms_nTotalMissionPedsE]
mov ecx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
add esp, 4
inc ebx
push edi
mov dword ptr ds:[_ZN11CPopulation20ms_nTotalMissionPedsE], ebx
call near ptr _CPool_CPed__handleOf
push 1
mov ecx, esi
mov dword ptr ds:[ScriptParams], eax
call near ptr _ZN14CRunningScript15StoreParametersEs
mov al, byte ptr [esi + 0C6h]
test al, al
je short @@opcode_010C
mov edx, dword ptr ds:[ScriptParams]
push 2
push edx
mov ecx, offset _ZN11CTheScripts14MissionCleanUpE
call near ptr _ZN15CMissionCleanup15AddEntityToListEih
@@opcode_010C:
xor al, al
jmp short loc_469dbf
@@opcode_default_02:
or al, 0FFh
loc_469dbf:
mov ecx, dword ptr [esp + 040h]
pop edi
pop esi
pop ebp
pop ebx
mov dword ptr fs:[0], ecx
add esp, 03Ch
ret 4
@@opcode_table_02:
dd offset @@opcode_00D6
dd offset @@opcode_00D7
dd offset @@opcode_00D8
dd offset @@opcode_00D9
dd offset @@opcode_00DB
dd offset @@opcode_00DD
dd offset @@opcode_00DF
dd offset @@opcode_00E1
dd offset @@opcode_00E2
dd offset @@opcode_00EC
dd offset @@opcode_00F2
dd offset @@opcode_0107
dd offset @@opcode_0108
dd offset @@opcode_0109
dd offset @@opcode_010A
dd offset @@opcode_010B
dd offset @@opcode_010C
dd offset @@opcode_010D
dd offset @@opcode_010E
dd offset @@opcode_010F
dd offset @@opcode_0110
dd offset @@opcode_0111
dd offset @@opcode_0112
dd offset @@opcode_0114
dd offset @@opcode_0117
dd offset @@opcode_0118
dd offset @@opcode_0119
dd offset @@opcode_0122
dd offset @@opcode_0129
dd offset @@opcode_default_02
@@opcode_xlat_table_02:
db 00h,01h,02h,03h,01Dh,04h,01Dh,05h,01Dh,06h,01Dh,07h,08h,01Dh,01Dh,01Dh
db 01Dh,01Dh,01Dh,01Dh,01Dh,01Dh,09h,09h,09h,09h,09h,09h,0Ah,0Ah,0Ah,01Dh
db 01Dh,01Dh,01Dh,01Dh,01Dh,01Dh,01Dh,01Dh,09h,09h,09h,09h,09h,09h,0Ah,0Ah
db 0Ah,0Bh,0Ch,0Dh,0Eh,0Fh,010h,011h,012h,013h,014h,015h,016h,01Dh,017h,01Dh
db 01Dh,018h,019h,01Ah,01Dh,01Dh,01Dh,01Dh,01Dh,01Dh,01Dh,01Dh,01Bh,01Dh,01Dh,01Dh
db 01Dh,01Dh,01Dh,01Ch
jpt_469537:
dd offset loc_46953e
dd offset loc_469588
dd offset loc_469563
dd offset loc_469588
.text ends
end
