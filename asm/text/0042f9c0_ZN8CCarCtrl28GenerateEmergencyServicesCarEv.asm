.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN8CCarCtrl20MaxNumberOfCarsInUseE:byte
extern _Z13FindPlayerPedi:near
extern _Z15FindPlayerCoorsi:near
extern _ZN12CFireManager15FindNearestFireERK7CVectorbb:near
extern _ZN12CFireManager22GetNumOfNonScriptFiresEv:near
extern _ZN5CGame8currAreaE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN8CCarCtrl13NumParkedCarsE:byte
extern _ZN8CCarCtrl13NumRandomCarsE:byte
extern _ZN8CCarCtrl14NumMissionCarsE:byte
extern _ZN8CCarCtrl18NumLawEnforcerCarsE:byte
extern _ZN8CCarCtrl19NumAmbulancesOnDutyE:byte
extern _ZN8CCarCtrl19NumFireTrucksOnDutyE:byte
extern _ZN8CCarCtrl24LastTimeAmbulanceCreatedE:byte
extern _ZN8CCarCtrl24LastTimeFireTruckCreatedE:byte
extern _ZN8CCarCtrl31GenerateOneEmergencyServicesCarEj7CVector:near
extern _ZN8CCarCtrl34bAllowEmergencyServicesToBeCreatedE:byte
extern _ZN9CGangWars22GangWarFightingGoingOnEv:near
extern _ZN9CTheZones11m_CurrLevelE:byte
extern _getAmbulanceModelId:near
extern _getFiretruckModelId:near
extern _reloadFiremanModels:near
extern _reloadMedicModels:near
extern gFireManager:byte
extern sub_56cee0:near
extern sub_56cf20:near
extern sub_56d050:near
public _ZN8CCarCtrl28GenerateEmergencyServicesCarEv
public loc_42f9f6
public loc_42f9f8
public loc_42fac8
public loc_42facb
public loc_42fb00
public loc_42fb08
public loc_42fba4
public loc_42fbae
.text segment byte public use32 'CODE'
_ZN8CCarCtrl28GenerateEmergencyServicesCarEv:
mov al, byte ptr ds:[_ZN8CCarCtrl34bAllowEmergencyServicesToBeCreatedE]
sub esp, 0Ch
test al, al
push esi
je near ptr loc_42fbae
call near ptr _ZN9CGangWars22GangWarFightingGoingOnEv
test al, al
jne near ptr loc_42fbae
push -1
call near ptr _Z13FindPlayerPedi
mov eax, dword ptr [eax + 0480h]
add esp, 4
test eax, eax
je short loc_42f9f6
mov eax, dword ptr [eax]
jmp short loc_42f9f8
loc_42f9f6:
xor eax, eax
loc_42f9f8:
cmp dword ptr [eax + 02Ch], 3
jg near ptr loc_42fbae
mov eax, dword ptr ds:[_ZN5CGame8currAreaE]
test eax, eax
jne near ptr loc_42fbae
mov eax, dword ptr ds:[_ZN9CTheZones11m_CurrLevelE]
test eax, eax
je near ptr loc_42fbae
mov eax, dword ptr ds:[_ZN8CCarCtrl19NumAmbulancesOnDutyE]
mov ecx, dword ptr ds:[_ZN8CCarCtrl19NumFireTrucksOnDutyE]
mov edx, dword ptr ds:[_ZN8CCarCtrl13NumParkedCarsE]
mov esi, dword ptr ds:[_ZN8CCarCtrl14NumMissionCarsE]
add ecx, eax
add ecx, edx
mov edx, dword ptr ds:[_ZN8CCarCtrl18NumLawEnforcerCarsE]
add ecx, esi
mov esi, dword ptr ds:[_ZN8CCarCtrl13NumRandomCarsE]
add ecx, edx
mov edx, dword ptr ds:[_ZN8CCarCtrl20MaxNumberOfCarsInUseE]
add ecx, esi
cmp ecx, edx
jg near ptr loc_42fbae
test eax, eax
jne near ptr loc_42fb08
call near ptr sub_56cf20
mov ecx, eax
call near ptr sub_56cee0
cmp eax, 2
push 0
jl near ptr loc_42fb00
lea edx, [esp + 8]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
call near ptr sub_56cf20
mov ecx, eax
call near ptr sub_56d050
mov esi, eax
test esi, esi
je short loc_42fb08
push 1
call near ptr _reloadMedicModels
add esp, 4
test al, al
je short loc_42fb08
mov eax, dword ptr ds:[_ZN8CCarCtrl24LastTimeAmbulanceCreatedE]
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add eax, 07530h
cmp ecx, eax
jbe short loc_42fb08
mov eax, dword ptr [esi]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_42fac8
lea eax, [ecx + 030h]
jmp short loc_42facb
loc_42fac8:
add eax, 4
loc_42facb:
mov edx, dword ptr [eax]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
call near ptr _getAmbulanceModelId
push eax
call near ptr _ZN8CCarCtrl31GenerateOneEmergencyServicesCarEj7CVector
add esp, 010h
test eax, eax
je short loc_42fb08
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr ds:[_ZN8CCarCtrl24LastTimeAmbulanceCreatedE], ecx
jmp short loc_42fb08
loc_42fb00:
call near ptr _reloadMedicModels
add esp, 4
loc_42fb08:
mov eax, dword ptr ds:[_ZN8CCarCtrl19NumFireTrucksOnDutyE]
test eax, eax
jne near ptr loc_42fbae
mov ecx, offset gFireManager
call near ptr _ZN12CFireManager22GetNumOfNonScriptFiresEv
db 066h,03Dh,03h,00h ; cmp ax, 3
jb short loc_42fba4
push 1
push 1
lea edx, [esp + 0Ch]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
mov ecx, offset gFireManager
call near ptr _ZN12CFireManager15FindNearestFireERK7CVectorbb
mov esi, eax
test esi, esi
je short loc_42fbae
push 1
call near ptr _reloadFiremanModels
add esp, 4
test al, al
je short loc_42fbae
mov eax, dword ptr ds:[_ZN8CCarCtrl24LastTimeFireTruckCreatedE]
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add eax, 088B8h
cmp ecx, eax
jbe short loc_42fbae
add esi, 4
mov edx, dword ptr [esi]
mov eax, dword ptr [esi + 4]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esi + 8]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
call near ptr _getFiretruckModelId
push eax
call near ptr _ZN8CCarCtrl31GenerateOneEmergencyServicesCarEj7CVector
add esp, 010h
test eax, eax
je short loc_42fbae
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr ds:[_ZN8CCarCtrl24LastTimeFireTruckCreatedE], eax
pop esi
add esp, 0Ch
ret
loc_42fba4:
push 0
call near ptr _reloadFiremanModels
add esp, 4
loc_42fbae:
pop esi
add esp, 0Ch
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
