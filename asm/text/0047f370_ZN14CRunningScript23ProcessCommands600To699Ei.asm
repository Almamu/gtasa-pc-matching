.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ?atHandle@?$CPool@VCPed@@@@QAEPAVCVehicle@@I@Z:near
extern ?atHandle@?$CPool@VCVehicle@@@@QAEPAVCVehicle@@I@Z:near
extern _ZN10CPlaceable14SetOrientationEfff:near
extern CEntity__updateRwMatrix:near
extern CGarages__ActivateGarage:near
extern CGarages__DeActivateGarage:near
extern _ZN8CGarages15FindGarageIndexEPc:near
extern CPlaceable__SetPosition:near
extern ScriptParams:byte
extern TheCamera:byte
extern _CPool_CObject__handleOf:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CStreaming34SetMissionDoesntRequireSpecialCharEi:near
extern _ZN11CTheScripts12IsPedStoppedEP4CPed:near
extern _ZN11CTheScripts14MissionCleanUpE:byte
extern _ZN11CTheScripts21ScriptResourceManagerE:byte
extern _ZN11CTheScripts26ClearSpaceForMissionEntityERK7CVectorP7CEntity:near
extern _ZN14CRunningScript15StoreParametersEs:near
extern _ZN14CRunningScript17CollectParametersEs:near
extern _ZN14CRunningScript17UpdateCompareFlagEh:near
extern _ZN14CRunningScript23ReadTextLabelFromScriptEPch:near
extern _ZN14CRunningScript39CollectNextParameterWithoutIncreasingPCEv:near
extern _ZN15CMissionCleanup15AddEntityToListEih:near
extern _ZN6CPools11ms_pPedPoolE:byte
extern _ZN6CPools14ms_pObjectPoolE:byte
extern _ZN6CPools15ms_pVehiclePoolE:byte
extern _ZN6CRadar12SetCoordBlipE9eBlipType7CVectorj12eBlipDisplayPc:near
extern _ZN6CRadar13SetBlipSpriteEii:near
extern _ZN6CRadar23GetActualBlipArrayIndexEi:near
extern _ZN6CWorld19FindGroundZForCoordEff:near
extern _ZN6CWorld3AddEP7CEntity:near
extern _ZN7CCamera15SetWideScreenOnEv:near
extern _ZN7CCamera16SetWideScreenOffEv:near
extern _ZN7CDarkel25QueryModelsKilledByPlayerEii:near
extern _ZN7CDarkel25ResetModelsKilledByPlayerEi:near
extern _ZN7CEntity13UpdateRwFrameEv:near
extern _ZN7CEntity16SetupBigBuildingEv:near
extern _ZN7CObject6CreateEib:near
extern sub_470510:near
extern unk_859014:byte
extern unk_a43c7c:byte
extern unk_a43c80:byte
extern unk_a43c84:byte
extern unk_a43c88:byte
extern unk_a43c8c:byte
extern unk_a44b88:byte
public _ZN14CRunningScript23ProcessCommands600To699Ei
public @@opcode_0293
public @@opcode_0294
public loc_47f3f8
public @@opcode_0296
public @@opcode_0297
public @@opcode_0298
public @@opcode_0299
public @@opcode_029B
public loc_47f50f
public loc_47f543
public loc_47f54a
public loc_47f588
public loc_47f5c7
public @@opcode_02A0
public loc_47f66c
public @@opcode_02A3
public loc_47f6ac
public @@opcode_02A7
public loc_47f701
public @@opcode_02A8
public loc_47f7a4
public loc_47f7fb
public loc_47f815
public @@opcode_02A9
public loc_47f83c
public @@opcode_02AA
public loc_47f87a
public @@opcode_02AB
public loc_47f8aa
public loc_47f8bf
public loc_47f8c5
public loc_47f8dd
public loc_47f8e3
public @@opcode_02AC
public loc_47f925
public loc_47f92b
public loc_47f943
public loc_47f949
public loc_47f961
public @@opcode_02B9
public @@opcode_02A4
public @@opcode_default_06
public @@opcode_table_06
public @@opcode_xlat_table_06
.text segment byte public use32 'CODE'
_ZN14CRunningScript23ProcessCommands600To699Ei:
mov eax, dword ptr [esp + 4]
sub esp, 02Ch
push ebx
push ebp
push esi
add eax, 0FFFFFD6Dh
cmp eax, 026h
push edi
mov esi, ecx
db 0Fh,087h,022h,06h,00h,00h ; ja 0x47f9ad
db 0Fh,0B6h,080h ; movzx eax, byte ptr [eax + 0x47fa04]
dd offset @@opcode_xlat_table_06
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x47f9bc]
dd offset @@opcode_table_06
@@opcode_0293:
push 1
mov ecx, esi
mov dword ptr ds:[ScriptParams], 0
call near ptr _ZN14CRunningScript15StoreParametersEs
xor al, al
pop edi
pop esi
pop ebp
pop ebx
add esp, 02Ch
ret 4
@@opcode_0294:
push 2
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov ecx, dword ptr ds:[ScriptParams]
push ecx
mov ecx, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
call near ptr ?atHandle@?$CPool@VCVehicle@@@@QAEPAVCVehicle@@I@Z
mov ecx, dword ptr ds:[unk_a43c7c]
test ecx, ecx
mov cl, byte ptr [eax + 0868h]
je short loc_47f3f8
and cl, 0FDh
mov byte ptr [eax + 0868h], cl
xor al, al
pop edi
pop esi
pop ebp
pop ebx
add esp, 02Ch
ret 4
loc_47f3f8:
or cl, 2
mov byte ptr [eax + 0868h], cl
xor al, al
pop edi
pop esi
pop ebp
pop ebx
add esp, 02Ch
ret 4
@@opcode_0296:
push 1
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov eax, dword ptr ds:[ScriptParams]
dec eax
push esi
mov dword ptr ds:[ScriptParams], eax
push 2
add eax, 0122h
push eax
mov ecx, offset _ZN11CTheScripts21ScriptResourceManagerE
call near ptr sub_470510
test al, al
je near ptr @@opcode_02A4
mov edx, dword ptr ds:[ScriptParams]
push edx
call near ptr _ZN10CStreaming34SetMissionDoesntRequireSpecialCharEi
add esp, 4
xor al, al
pop edi
pop esi
pop ebp
pop ebx
add esp, 02Ch
ret 4
@@opcode_0297:
push 1
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov eax, dword ptr ds:[ScriptParams]
push eax
call near ptr _ZN7CDarkel25ResetModelsKilledByPlayerEi
add esp, 4
xor al, al
pop edi
pop esi
pop ebp
pop ebx
add esp, 02Ch
ret 4
@@opcode_0298:
push 2
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov ecx, dword ptr ds:[ScriptParams]
mov edx, dword ptr ds:[unk_a43c7c]
push ecx
push edx
call near ptr _ZN7CDarkel25QueryModelsKilledByPlayerEii
movsx eax, ax
add esp, 8
push 1
mov ecx, esi
mov dword ptr ds:[ScriptParams], eax
call near ptr _ZN14CRunningScript15StoreParametersEs
xor al, al
pop edi
pop esi
pop ebp
pop ebx
add esp, 02Ch
ret 4
@@opcode_0299:
push 8
lea ecx, [esp + 01Ch]
push ecx
mov ecx, esi
call near ptr _ZN14CRunningScript23ReadTextLabelFromScriptEPch
lea edx, [esp + 018h]
push edx
call near ptr _ZN8CGarages15FindGarageIndexEPc
movsx eax, ax
add esp, 4
test eax, eax
jl near ptr @@opcode_02A4
push eax
call near ptr CGarages__ActivateGarage
add esp, 4
xor al, al
pop edi
pop esi
pop ebp
pop ebx
add esp, 02Ch
ret 4
@@opcode_029B:
push 4
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov eax, dword ptr ds:[ScriptParams]
test eax, eax
jge short loc_47f50f
imul eax, eax, 01Ch
mov ecx, offset unk_a44b88
sub ecx, eax
mov eax, dword ptr [ecx]
loc_47f50f:
mov ebx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
push 0
push eax
mov byte ptr [ebx + 0Ch], 0FFh
call near ptr _ZN7CObject6CreateEib
mov edi, eax
mov al, byte ptr [esi + 0C7h]
add esp, 8
test al, al
jne short loc_47f543
cmp byte ptr [esi + 0C9h], 0FFh
jne short loc_47f543
mov byte ptr [edi + 013Ch], 2
jmp short loc_47f54a
loc_47f543:
mov byte ptr [edi + 013Ch], 6
loc_47f54a:
fld dword ptr ds:[unk_a43c84]
mov eax, dword ptr ds:[unk_a43c80]
mov edx, dword ptr ds:[unk_a43c7c]
fst dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_859014]
mov dword ptr [esp + 040h], eax
mov dword ptr [esp + 014h], edx
mov ebp, edx
fnstsw ax
test ah, 041h
jp short loc_47f588
mov ecx, dword ptr [esp + 040h]
push ecx
push ebp
call near ptr _ZN6CWorld19FindGroundZForCoordEff
fstp dword ptr [esp + 018h]
add esp, 8
loc_47f588:
mov edx, dword ptr [esp + 010h]
mov eax, dword ptr [esp + 040h]
push edx
push eax
push ebp
mov ecx, edi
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
je short loc_47f5c7
mov ecx, edi
call near ptr _ZN7CEntity16SetupBigBuildingEv
loc_47f5c7:
mov eax, dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 040h]
mov edx, dword ptr [esp + 010h]
mov dword ptr [esp + 030h], eax
lea eax, [esp + 030h]
push edi
push eax
mov dword ptr [esp + 03Ch], ecx
mov dword ptr [esp + 040h], edx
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
je near ptr loc_47f815
mov ecx, dword ptr ds:[ScriptParams]
push 3
push ecx
mov ecx, offset _ZN11CTheScripts14MissionCleanUpE
call near ptr _ZN15CMissionCleanup15AddEntityToListEih
xor al, al
pop edi
pop esi
pop ebp
pop ebx
add esp, 02Ch
ret 4
@@opcode_02A0:
push 1
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov edx, dword ptr ds:[ScriptParams]
mov ecx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
push edx
call near ptr ?atHandle@?$CPool@VCPed@@@@QAEPAVCVehicle@@I@Z
push eax
mov byte ptr [esp + 044h], 0
call near ptr _ZN11CTheScripts12IsPedStoppedEP4CPed
add esp, 4
test al, al
je short loc_47f66c
mov byte ptr [esp + 040h], 1
loc_47f66c:
mov eax, dword ptr [esp + 040h]
push eax
mov ecx, esi
call near ptr _ZN14CRunningScript17UpdateCompareFlagEh
xor al, al
pop edi
pop esi
pop ebp
pop ebx
add esp, 02Ch
ret 4
@@opcode_02A3:
push 1
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov eax, dword ptr ds:[ScriptParams]
test eax, eax
mov ecx, offset TheCamera
je short loc_47f6ac
call near ptr _ZN7CCamera15SetWideScreenOnEv
xor al, al
pop edi
pop esi
pop ebp
pop ebx
add esp, 02Ch
ret 4
loc_47f6ac:
call near ptr _ZN7CCamera16SetWideScreenOffEv
xor al, al
pop edi
pop esi
pop ebp
pop ebx
add esp, 02Ch
ret 4
@@opcode_02A7:
push 4
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
fld dword ptr ds:[unk_a43c80]
mov ecx, dword ptr ds:[ScriptParams]
fst dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_859014]
mov edx, dword ptr ds:[unk_a43c7c]
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 040h], edx
fnstsw ax
test ah, 041h
jp short loc_47f701
mov eax, edx
push eax
push ecx
call near ptr _ZN6CWorld19FindGroundZForCoordEff
fstp dword ptr [esp + 018h]
add esp, 8
loc_47f701:
mov ecx, esi
call near ptr _ZN14CRunningScript39CollectNextParameterWithoutIncreasingPCEv
push eax
call near ptr _ZN6CRadar23GetActualBlipArrayIndexEi
mov edx, dword ptr [esp + 018h]
mov eax, dword ptr [esp + 044h]
mov ecx, dword ptr [esp + 014h]
add esp, 4
mov dword ptr [esp + 024h], edx
lea edx, [esi + 8]
push edx
push 3
mov dword ptr [esp + 030h], eax
mov edx, dword ptr [esp + 030h]
push 2
sub esp, 0Ch
mov dword ptr [esp + 044h], ecx
mov ecx, dword ptr [esp + 03Ch]
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 044h]
mov dword ptr [eax + 4], edx
push 5
mov dword ptr [eax + 8], ecx
call near ptr _ZN6CRadar12SetCoordBlipE9eBlipType7CVectorj12eBlipDisplayPc
mov edx, dword ptr ds:[unk_a43c84]
push edx
jmp near ptr loc_47f7fb
@@opcode_02A8:
push 4
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
fld dword ptr ds:[unk_a43c80]
mov eax, dword ptr ds:[ScriptParams]
fst dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_859014]
mov ecx, dword ptr ds:[unk_a43c7c]
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 040h], ecx
fnstsw ax
test ah, 041h
jp short loc_47f7a4
mov eax, dword ptr [esp + 014h]
mov edx, ecx
push edx
push eax
call near ptr _ZN6CWorld19FindGroundZForCoordEff
fstp dword ptr [esp + 018h]
add esp, 8
loc_47f7a4:
mov ecx, esi
call near ptr _ZN14CRunningScript39CollectNextParameterWithoutIncreasingPCEv
push eax
call near ptr _ZN6CRadar23GetActualBlipArrayIndexEi
mov ecx, dword ptr [esp + 018h]
mov edx, dword ptr [esp + 044h]
mov eax, dword ptr [esp + 014h]
add esp, 4
mov dword ptr [esp + 024h], ecx
lea ecx, [esi + 8]
push ecx
push 3
mov dword ptr [esp + 030h], edx
mov ecx, dword ptr [esp + 030h]
push 5
sub esp, 0Ch
mov dword ptr [esp + 044h], eax
mov eax, dword ptr [esp + 03Ch]
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 044h]
mov dword ptr [edx + 4], ecx
push 4
mov dword ptr [edx + 8], eax
call near ptr _ZN6CRadar12SetCoordBlipE9eBlipType7CVectorj12eBlipDisplayPc
mov ecx, dword ptr ds:[unk_a43c84]
push ecx
loc_47f7fb:
mov edi, eax
push edi
call near ptr _ZN6CRadar13SetBlipSpriteEii
add esp, 024h
push 1
mov ecx, esi
mov dword ptr ds:[ScriptParams], edi
call near ptr _ZN14CRunningScript15StoreParametersEs
loc_47f815:
xor al, al
pop edi
pop esi
pop ebp
pop ebx
add esp, 02Ch
ret 4
@@opcode_02A9:
push 2
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov edx, dword ptr ds:[ScriptParams]
mov ecx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
push edx
call near ptr ?atHandle@?$CPool@VCPed@@@@QAEPAVCVehicle@@I@Z
loc_47f83c:
mov ecx, dword ptr ds:[unk_a43c7c]
test ecx, ecx
mov ecx, dword ptr [eax + 040h]
je short loc_47f87a
or ecx, 0400000h
mov dword ptr [eax + 040h], ecx
xor al, al
pop edi
pop esi
pop ebp
pop ebx
add esp, 02Ch
ret 4
@@opcode_02AA:
push 2
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov eax, dword ptr ds:[ScriptParams]
mov ecx, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
push eax
call near ptr ?atHandle@?$CPool@VCVehicle@@@@QAEPAVCVehicle@@I@Z
jmp short loc_47f83c
loc_47f87a:
and ecx, 0FFBFFFFFh
mov dword ptr [eax + 040h], ecx
xor al, al
pop edi
pop esi
pop ebp
pop ebx
add esp, 02Ch
ret 4
@@opcode_02AB:
push 6
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov ecx, dword ptr ds:[ScriptParams]
push ecx
mov ecx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
call near ptr ?atHandle@?$CPool@VCPed@@@@QAEPAVCVehicle@@I@Z
loc_47f8aa:
mov ecx, dword ptr ds:[unk_a43c7c]
test ecx, ecx
mov ecx, dword ptr [eax + 040h]
je short loc_47f925
or ecx, 040000h
jmp short loc_47f92b
loc_47f8bf:
and ecx, 0FFF7FFFFh
loc_47f8c5:
mov dword ptr [eax + 040h], ecx
mov ecx, dword ptr ds:[unk_a43c84]
test ecx, ecx
mov ecx, dword ptr [eax + 040h]
je short loc_47f943
or ecx, 0800000h
jmp short loc_47f949
loc_47f8dd:
and ecx, 0FFEFFFFFh
loc_47f8e3:
mov dword ptr [eax + 040h], ecx
mov ecx, dword ptr ds:[unk_a43c8c]
test ecx, ecx
mov ecx, dword ptr [eax + 040h]
je short loc_47f961
or ecx, 0200000h
mov dword ptr [eax + 040h], ecx
xor al, al
pop edi
pop esi
pop ebp
pop ebx
add esp, 02Ch
ret 4
@@opcode_02AC:
push 6
mov ecx, esi
call near ptr _ZN14CRunningScript17CollectParametersEs
mov edx, dword ptr ds:[ScriptParams]
mov ecx, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
push edx
call near ptr ?atHandle@?$CPool@VCVehicle@@@@QAEPAVCVehicle@@I@Z
jmp short loc_47f8aa
loc_47f925:
and ecx, 0FFFBFFFFh
loc_47f92b:
mov dword ptr [eax + 040h], ecx
mov ecx, dword ptr ds:[unk_a43c80]
test ecx, ecx
mov ecx, dword ptr [eax + 040h]
je short loc_47f8bf
or ecx, 080000h
jmp short loc_47f8c5
loc_47f943:
and ecx, 0FF7FFFFFh
loc_47f949:
mov dword ptr [eax + 040h], ecx
mov ecx, dword ptr ds:[unk_a43c88]
test ecx, ecx
mov ecx, dword ptr [eax + 040h]
je short loc_47f8dd
or ecx, 0100000h
jmp short loc_47f8e3
loc_47f961:
and ecx, 0FFDFFFFFh
mov dword ptr [eax + 040h], ecx
xor al, al
pop edi
pop esi
pop ebp
pop ebx
add esp, 02Ch
ret 4
@@opcode_02B9:
push 8
lea eax, [esp + 01Ch]
push eax
mov ecx, esi
call near ptr _ZN14CRunningScript23ReadTextLabelFromScriptEPch
lea ecx, [esp + 018h]
push ecx
call near ptr _ZN8CGarages15FindGarageIndexEPc
movsx eax, ax
add esp, 4
test eax, eax
jl short @@opcode_02A4
push eax
call near ptr CGarages__DeActivateGarage
add esp, 4
@@opcode_02A4:
xor al, al
pop edi
pop esi
pop ebp
pop ebx
add esp, 02Ch
ret 4
@@opcode_default_06:
pop edi
pop esi
pop ebp
or al, 0FFh
pop ebx
add esp, 02Ch
ret 4
db 08Dh,049h,00h ; lea ecx, [ecx]
@@opcode_table_06:
dd offset @@opcode_0293
dd offset @@opcode_0294
dd offset @@opcode_0296
dd offset @@opcode_0297
dd offset @@opcode_0298
dd offset @@opcode_0299
dd offset @@opcode_029B
dd offset @@opcode_02A0
dd offset @@opcode_02A3
dd offset @@opcode_02A4
dd offset @@opcode_02A7
dd offset @@opcode_02A8
dd offset @@opcode_02A9
dd offset @@opcode_02AA
dd offset @@opcode_02AB
dd offset @@opcode_02AC
dd offset @@opcode_02B9
dd offset @@opcode_default_06
@@opcode_xlat_table_06:
db 00h,01h,011h,02h,03h,04h,05h,011h,06h,011h,011h,011h,011h,07h,011h,011h
db 08h,09h,09h,011h,0Ah,0Bh,0Ch,0Dh,0Eh,0Fh,011h,011h,011h,011h,011h,011h
db 011h,011h,011h,011h,011h,011h,010h,090h,090h,090h,090h,090h
.text ends
end
