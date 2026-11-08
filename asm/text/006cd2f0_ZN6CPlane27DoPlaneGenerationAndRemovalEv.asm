.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CEventDanger__ctor:near
extern CEventDanger__dtor:near
extern CPed__GetWantedLevel:near
extern _ZN9CPhysical12SetMoveSpeedEfff:near
extern CPlaceable__SetPositionVector:near
extern _ZN8CVehicle11SetEngineOnEb:near
extern _CPool_CVehicle__atIndex:near
extern _Z13FindPlayerPedi:near
extern _Z15FindPlayerCoorsi:near
extern _Z17FindPlayerVehicleib:near
extern _ZN10CGameLogic17LaRiotsActiveHereEv:near
extern _ZN10CPedGroups12GetPedsGroupEPK4CPed:near
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN10CStreaming19SetModelIsDeletableEi:near
extern _ZN10CStreaming22SetModelTxdIsDeletableEi:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN11CTheScripts18IsPlayerOnAMissionEv:near
extern _ZN12CCutsceneMgr21ms_cutsceneProcessingE:byte
extern _ZN21CPedGroupIntelligence8AddEventER6CEvent:near
extern _ZN5CGame8currAreaE:byte
extern _ZN5CHeliC2Eih:near
extern _ZN6CPlane15GenPlane_ActiveE:byte
extern _ZN6CPlane15GenPlane_StatusE:byte
extern _ZN6CPlane18AreWeInNoPlaneZoneEv:near
extern _ZN6CPlane19CountPlanesAndHelisEv:near
extern _ZN6CPlane21AreWeInNoBigPlaneZoneEv:near
extern _ZN6CPlane22FindPlaneCreationCoorsEP7CVectorS1_PfS2_b:near
extern _ZN6CPlane26GenPlane_LastTimeGeneratedE:byte
extern _ZN6CPlane9SetGearUpEv:near
extern _ZN6CPlaneC2Eih:near
extern _ZN6CPools15ms_pVehiclePoolE:byte
extern _ZN6CTimer14m_FrameCounterE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld3AddEP7CEntity:near
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _ZN8CCarCtrl21JoinCarWithRoadSystemEP8CVehicle:near
extern _ZN8CVehiclenwEj:near
extern _ZN8CWeather13WeatherRegionE:byte
extern _ZN8CWeather14NewWeatherTypeE:byte
extern _ZN8CWeather14OldWeatherTypeE:byte
extern _ZNK4CPed8IsPlayerEv:near
extern _ZNK8CVehicle20GetVehicleAppearanceEv:near
extern _eh_handler_6cd2f0:near
extern _rand:near
extern _ZN6CPlane19GenPlane_ModelIndexE:byte
extern sub_566c90:near
extern sub_566da0:near
extern sub_6c4130:near
extern unk_862d68:byte
extern unk_8e4cd0:byte
extern unk_c0bc5c:byte
public _ZN6CPlane27DoPlaneGenerationAndRemovalEv
public loc_6cd37a
public loc_6cd3cc
public loc_6cd3ce
public loc_6cd49c
public loc_6cd4b8
public loc_6cd57e
public loc_6cd5d8
public loc_6cd5ee
public loc_6cd5fb
public loc_6cd678
public loc_6cd68a
public loc_6cd68c
public loc_6cd6df
public loc_6cd6e1
public loc_6cd7a5
public loc_6cd7b6
public loc_6cd7cc
public loc_6cd7f4
public loc_6cd81d
public loc_6cd8a9
public loc_6cd8f7
public loc_6cd90d
public loc_6cd937
public loc_6cd93c
public loc_6cd94e
public loc_6cd953
public loc_6cd984
public loc_6cd9e6
public loc_6cda0e
public loc_6cda31
public loc_6cda54
public def_6CDA07
public loc_6cda77
public loc_6cda84
public loc_6cdaab
public loc_6cdace
public loc_6cdadb
public loc_6cdb97
public loc_6cdbc9
public loc_6cdbd3
public loc_6cdbec
public loc_6cdbf6
public jpt_6CDA07
.text segment byte public use32 'CODE'
_ZN6CPlane27DoPlaneGenerationAndRemovalEv:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_6cd2f0
push eax
mov eax, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
mov dword ptr fs:[0], esp
sub esp, 064h
push ebx
push ebp
and eax, 01Fh
cmp al, 01Eh
push esi
push edi
db 0Fh,085h,0DAh,08h,00h,00h ; jne 0x6cdbf6
mov al, byte ptr ds:[_ZN6CPlane15GenPlane_ActiveE]
test al, al
db 0Fh,084h,0CDh,08h,00h,00h ; je 0x6cdbf6
call near ptr _ZN6CPlane19CountPlanesAndHelisEv
mov ecx, eax
mov eax, dword ptr ds:[_ZN6CPlane15GenPlane_StatusE]
xor ebp, ebp
sub eax, ebp
mov dword ptr [esp + 014h], ecx
je near ptr loc_6cd81d
dec eax
db 0Fh,085h,0ACh,08h,00h,00h ; jne 0x6cdbf6
mov eax, dword ptr ds:[_ZN6CPlane19GenPlane_ModelIndexE]
lea ecx, [eax + eax*4]
cmp byte ptr [ecx*4 + unk_8e4cd0], 1
je short loc_6cd37a
push 8
push eax
call near ptr _ZN10CStreaming12RequestModelEii
add esp, 8
mov ecx, dword ptr [esp + 074h]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebp
pop ebx
add esp, 070h
ret
loc_6cd37a:
cmp eax, 01F1h
jne near ptr loc_6cd678
push ebp
lea edx, [esp + 018h]
push edx
lea eax, [esp + 018h]
push eax
lea ecx, [esp + 040h]
push ecx
lea edx, [esp + 02Ch]
push edx
call near ptr _ZN6CPlane22FindPlaneCreationCoorsEP7CVectorS1_PfS2_b
push 0A18h
call near ptr _ZN8CVehiclenwEj
add esp, 018h
mov dword ptr [esp + 018h], eax
cmp eax, ebp
mov dword ptr [esp + 07Ch], ebp
je short loc_6cd3cc
mov ecx, dword ptr ds:[_ZN6CPlane19GenPlane_ModelIndexE]
push 1
push ecx
mov ecx, eax
call near ptr _ZN5CHeliC2Eih
mov esi, eax
jmp short loc_6cd3ce
loc_6cd3cc:
xor esi, esi
loc_6cd3ce:
lea edx, [esp + 01Ch]
push edx
mov ecx, esi
mov dword ptr [esp + 080h], 0FFFFFFFFh
call near ptr CPlaceable__SetPositionVector
mov eax, dword ptr [esp + 010h]
push eax
mov ecx, esi
call near ptr sub_6c4130
push esi
call near ptr _ZN8CCarCtrl21JoinCarWithRoadSystemEP8CVehicle
mov cl, byte ptr [esi + 036h]
and cl, 7
or cl, 018h
push esi
mov dword ptr [esi + 084Ch], 03E6147AEh
mov byte ptr [esi + 036h], cl
call near ptr _ZN6CWorld3AddEP7CEntity
fld dword ptr [esp + 018h]
fcos
mov eax, dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 018h]
add esp, 8
push ebp
sub esp, 8
mov ecx, eax
mov dword ptr [esi + 09B0h], ecx
mov ecx, esi
mov byte ptr [esi + 03BAh], 026h
mov dword ptr [esi + 09B4h], edx
mov dword ptr [esi + 09A8h], eax
fld dword ptr [esp + 01Ch]
fsin
fmul dword ptr ds:[unk_862d68]
fstp dword ptr [esp + 4]
fmul dword ptr ds:[unk_862d68]
fstp dword ptr [esp]
call near ptr _ZN9CPhysical12SetMoveSpeedEfff
mov bl, byte ptr [esi + 042Ch]
or bl, 040h
push 1
mov ecx, esi
mov byte ptr [esi + 042Ch], bl
mov word ptr [esi + 04A6h], 0FFh
mov byte ptr [esi + 03D0h], 032h
call near ptr _ZN8CVehicle11SetEngineOnEb
call near ptr _rand
and eax, 080000001h
jns short loc_6cd49c
dec eax
or eax, 0FFFFFFFEh
inc eax
loc_6cd49c:
sub eax, ebp
je near ptr loc_6cd5ee
dec eax
jne near ptr loc_6cd7f4
mov eax, dword ptr [esi + 014h]
cmp eax, ebp
lea edi, [eax + 030h]
jne short loc_6cd4b8
lea edi, [esi + 4]
loc_6cd4b8:
lea edx, [esp + 040h]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
mov edx, dword ptr [eax]
push ecx
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [edi]
mov dword ptr [ecx + 8], eax
mov eax, dword ptr [edi + 4]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [edi + 8]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
call near ptr sub_566da0
mov edi, eax
add esp, 018h
cmp edi, ebp
je near ptr loc_6cd7f4
lea eax, [esi + 041Ch]
push eax
mov ecx, edi
mov byte ptr [esi + 03BAh], 027h
mov dword ptr [eax], edi
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
mov cl, byte ptr [esi + 0988h]
mov al, byte ptr [esi + 03DBh]
mov ebx, 2
or cl, bl
or al, 0A0h
push edi
mov byte ptr [esi + 0988h], cl
mov byte ptr [esi + 03DBh], al
call near ptr _ZN10CPedGroups12GetPedsGroupEPK4CPed
mov ebp, eax
add esp, 4
test ebp, ebp
je short loc_6cd57e
cmp byte ptr [ebp + 02D0h], 1
je short loc_6cd57e
push 043480000h
push esi
lea ecx, [esp + 060h]
call near ptr CEventDanger__ctor
lea eax, [esp + 058h]
push eax
lea ecx, [ebp + 030h]
mov dword ptr [esp + 080h], 1
mov word ptr [esp + 06Ah], 05E1h
call near ptr _ZN21CPedGroupIntelligence8AddEventER6CEvent
jmp short loc_6cd5d8
loc_6cd57e:
mov ecx, edi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne near ptr loc_6cd7f4
cmp byte ptr [edi + 0484h], bl
je near ptr loc_6cd7f4
cmp dword ptr [edi + 0598h], 6
je near ptr loc_6cd7f4
push 043480000h
push esi
lea ecx, [esp + 060h]
call near ptr CEventDanger__ctor
mov edi, dword ptr [edi + 047Ch]
push 0
lea ecx, [esp + 05Ch]
push ecx
lea ecx, [edi + 068h]
mov dword ptr [esp + 084h], ebx
mov word ptr [esp + 06Eh], 038Fh
call near ptr _ZN11CEventGroup3AddER6CEventb
loc_6cd5d8:
lea ecx, [esp + 058h]
mov dword ptr [esp + 07Ch], 0FFFFFFFFh
call near ptr CEventDanger__dtor
jmp near ptr loc_6cd7f4
loc_6cd5ee:
mov eax, dword ptr [esi + 014h]
cmp eax, ebp
lea edi, [eax + 030h]
jne short loc_6cd5fb
lea edi, [esi + 4]
loc_6cd5fb:
lea edx, [esp + 04Ch]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
mov edx, dword ptr [eax]
push ecx
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [edi]
mov dword ptr [ecx + 8], eax
mov eax, dword ptr [edi + 4]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [edi + 8]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
call near ptr sub_566c90
add esp, 018h
cmp eax, ebp
je near ptr loc_6cd7f4
lea ecx, [esi + 041Ch]
mov dword ptr [ecx], eax
push ecx
mov ecx, eax
mov byte ptr [esi + 03BAh], 027h
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
mov cl, byte ptr [esi + 0988h]
mov al, byte ptr [esi + 03DBh]
or cl, 2
or al, 0A0h
mov byte ptr [esi + 0988h], cl
mov byte ptr [esi + 03DBh], al
jmp near ptr loc_6cd7f4
loc_6cd678:
cmp eax, 0241h
je short loc_6cd68a
cmp eax, 0250h
je short loc_6cd68a
xor bl, bl
jmp short loc_6cd68c
loc_6cd68a:
mov bl, 1
loc_6cd68c:
mov byte ptr [esp + 014h], bl
mov eax, dword ptr [esp + 014h]
push eax
lea ecx, [esp + 018h]
push ecx
lea edx, [esp + 018h]
push edx
lea eax, [esp + 040h]
push eax
lea ecx, [esp + 038h]
push ecx
call near ptr _ZN6CPlane22FindPlaneCreationCoorsEP7CVectorS1_PfS2_b
push 0A04h
call near ptr _ZN8CVehiclenwEj
add esp, 018h
mov dword ptr [esp + 018h], eax
cmp eax, ebp
mov dword ptr [esp + 07Ch], 3
je short loc_6cd6df
mov edx, dword ptr ds:[_ZN6CPlane19GenPlane_ModelIndexE]
push 1
push edx
mov ecx, eax
call near ptr _ZN6CPlaneC2Eih
mov esi, eax
jmp short loc_6cd6e1
loc_6cd6df:
xor esi, esi
loc_6cd6e1:
lea eax, [esp + 028h]
push eax
mov ecx, esi
mov dword ptr [esp + 080h], 0FFFFFFFFh
call near ptr CPlaceable__SetPositionVector
mov ecx, dword ptr [esp + 010h]
mov edx, ecx
mov dword ptr [esi + 09A4h], ecx
push edx
mov ecx, esi
call near ptr sub_6c4130
push esi
call near ptr _ZN8CCarCtrl21JoinCarWithRoadSystemEP8CVehicle
mov al, byte ptr [esi + 036h]
and al, 7
or al, 018h
push esi
mov byte ptr [esi + 036h], al
call near ptr _ZN6CWorld3AddEP7CEntity
fld dword ptr [esp + 018h]
fsin
add esp, 8
push ebp
sub esp, 8
mov ecx, dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 020h]
mov edx, ecx
mov dword ptr [esi + 09B4h], ecx
mov ecx, eax
mov dword ptr [esi + 09B0h], ecx
mov ecx, esi
mov byte ptr [esi + 03BAh], 024h
mov dword ptr [esi + 09B8h], edx
mov dword ptr [esi + 09A8h], eax
fmul dword ptr ds:[unk_862d68]
fstp dword ptr [esp + 4]
fld dword ptr [esp + 01Ch]
fcos
fmul dword ptr ds:[unk_862d68]
fstp dword ptr [esp]
call near ptr _ZN9CPhysical12SetMoveSpeedEfff
mov dl, byte ptr [esi + 042Ch]
or dl, 040h
test bl, bl
mov byte ptr [esi + 042Ch], dl
mov eax, 0208h
jne short loc_6cd7a5
cmp dword ptr ds:[_ZN6CPlane19GenPlane_ModelIndexE], eax
je short loc_6cd7a5
mov word ptr [esi + 04A6h], 096h
jmp short loc_6cd7b6
loc_6cd7a5:
test bl, bl
mov word ptr [esi + 04A6h], 0168h
je short loc_6cd7b6
and dword ptr [esi + 01Ch], 0FFFFFFFEh
loc_6cd7b6:
cmp dword ptr ds:[_ZN6CPlane19GenPlane_ModelIndexE], eax
jne short loc_6cd7cc
mov byte ptr [esi + 03BAh], 03Bh
mov word ptr [esi + 086Ch], bp
loc_6cd7cc:
mov ecx, esi
call near ptr _ZN6CPlane9SetGearUpEv
push 1
call near ptr _ZN8CVehicle11SetEngineOnEb
mov edx, dword ptr ds:[_ZN6CPlane19GenPlane_ModelIndexE]
push edx
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
mov eax, dword ptr ds:[_ZN6CPlane19GenPlane_ModelIndexE]
push eax
call near ptr _ZN10CStreaming22SetModelTxdIsDeletableEi
add esp, 8
loc_6cd7f4:
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr ds:[_ZN6CPlane26GenPlane_LastTimeGeneratedE], ecx
mov dword ptr ds:[_ZN6CPlane15GenPlane_StatusE], 0
mov ecx, dword ptr [esp + 074h]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebp
pop ebx
add esp, 070h
ret
loc_6cd81d:
cmp dword ptr ds:[_ZN5CGame8currAreaE], ebp
db 0Fh,085h,0C3h,03h,00h,00h ; jne 0x6cdbec
cmp ecx, 5
db 0Fh,08Dh,0BAh,03h,00h,00h ; jge 0x6cdbec
call near ptr _ZN6CPlane18AreWeInNoPlaneZoneEv
test al, al
db 0Fh,085h,0ADh,03h,00h,00h ; jne 0x6cdbec
mov al, byte ptr ds:[_ZN12CCutsceneMgr21ms_cutsceneProcessingE]
test al, al
db 0Fh,085h,0A0h,03h,00h,00h ; jne 0x6cdbec
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
mov ecx, eax
call near ptr CPed__GetWantedLevel
cmp eax, 3
jle near ptr loc_6cd94e
push ebp
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je near ptr loc_6cd94e
push ebp
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 0594h]
add esp, 8
cmp ecx, 4
je short loc_6cd8a9
push ebp
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 0594h]
add esp, 8
cmp ecx, 3
jne near ptr loc_6cd94e
loc_6cd8a9:
push ebp
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
cmp word ptr [eax + 022h], 0241h
je near ptr loc_6cd94e
push ebp
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
cmp word ptr [eax + 022h], 0250h
je short loc_6cd94e
mov edx, dword ptr ds:[_ZN6CPlane26GenPlane_LastTimeGeneratedE]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add edx, 0EA60h
cmp eax, edx
jbe short loc_6cd94e
mov edi, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
mov esi, dword ptr [edi + 8]
test esi, esi
je short loc_6cd937
mov bl, 03Bh
loc_6cd8f7:
dec esi
push esi
mov ecx, edi
call near ptr _CPool_CVehicle__atIndex
test eax, eax
je short loc_6cd90d
cmp byte ptr [eax + 03BAh], bl
jne short loc_6cd90d
inc ebp
loc_6cd90d:
test esi, esi
jne short loc_6cd8f7
mov edi, 1
cmp ebp, edi
jl short loc_6cd93c
cmp ebp, 2
jge short loc_6cd953
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
mov ecx, eax
call near ptr CPed__GetWantedLevel
cmp eax, 4
jle short loc_6cd953
jmp short loc_6cd93c
loc_6cd937:
mov edi, 1
loc_6cd93c:
mov dword ptr ds:[_ZN6CPlane19GenPlane_ModelIndexE], 0208h
mov dword ptr ds:[_ZN6CPlane15GenPlane_StatusE], edi
jmp short loc_6cd953
loc_6cd94e:
mov edi, 1
loc_6cd953:
cmp dword ptr [esp + 014h], edi
db 0Fh,08Dh,099h,02h,00h,00h ; jge 0x6cdbf6
mov eax, dword ptr ds:[_ZN6CPlane15GenPlane_StatusE]
test eax, eax
db 0Fh,085h,08Ch,02h,00h,00h ; jne 0x6cdbf6
mov ax, word ptr ds:[_ZN8CWeather13WeatherRegionE]
test ax, ax
mov esi, 013h
je short loc_6cd984
db 066h,03Dh,04h,00h ; cmp ax, 4
db 0Fh,085h,00h,01h,00h,00h ; jne 0x6cda84
loc_6cd984:
cmp word ptr ds:[_ZN8CWeather14OldWeatherTypeE], si
db 0Fh,084h,0F3h,00h,00h,00h ; je 0x6cda84
cmp word ptr ds:[_ZN8CWeather14NewWeatherTypeE], si
db 0Fh,084h,0E6h,00h,00h,00h ; je 0x6cda84
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_6cd9e6
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
mov ecx, eax
call near ptr _ZNK8CVehicle20GetVehicleAppearanceEv
cmp eax, 3
db 0Fh,084h,0ADh,00h,00h,00h ; je 0x6cda77
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
mov ecx, eax
call near ptr _ZNK8CVehicle20GetVehicleAppearanceEv
cmp eax, 5
db 0Fh,084h,091h,00h,00h,00h ; je 0x6cda77
loc_6cd9e6:
mov eax, dword ptr ds:[_ZN6CPlane26GenPlane_LastTimeGeneratedE]
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add eax, 01D4C0h
cmp ecx, eax
db 076h,07Dh ; jbe 0x6cda77
call near ptr _rand
and eax, 7
cmp eax, 7
db 077h,057h ; ja 0x6cda5e
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x6cdc0c]
dd offset jpt_6CDA07
loc_6cda0e:
mov dword ptr ds:[_ZN6CPlane19GenPlane_ModelIndexE], 01DCh
mov dword ptr ds:[_ZN6CPlane15GenPlane_StatusE], edi
mov ecx, dword ptr [esp + 074h]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebp
pop ebx
add esp, 070h
ret
loc_6cda31:
mov dword ptr ds:[_ZN6CPlane19GenPlane_ModelIndexE], 0200h
mov dword ptr ds:[_ZN6CPlane15GenPlane_StatusE], edi
mov ecx, dword ptr [esp + 074h]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebp
pop ebx
add esp, 070h
ret
loc_6cda54:
mov dword ptr ds:[_ZN6CPlane19GenPlane_ModelIndexE], 01FFh
def_6CDA07:
mov dword ptr ds:[_ZN6CPlane15GenPlane_StatusE], edi
mov ecx, dword ptr [esp + 074h]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebp
pop ebx
add esp, 070h
ret
loc_6cda77:
mov eax, dword ptr ds:[_ZN6CPlane15GenPlane_StatusE]
test eax, eax
jne near ptr loc_6cdbf6
loc_6cda84:
mov al, byte ptr ds:[unk_c0bc5c]
test al, al
je short loc_6cdadb
call near ptr _ZN11CTheScripts18IsPlayerOnAMissionEv
test al, al
jne short loc_6cdace
mov ecx, dword ptr ds:[_ZN6CPlane26GenPlane_LastTimeGeneratedE]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, 055730h
cmp eax, ecx
jbe short loc_6cdace
loc_6cdaab:
mov dword ptr ds:[_ZN6CPlane15GenPlane_StatusE], edi
mov dword ptr ds:[_ZN6CPlane19GenPlane_ModelIndexE], 01F1h
mov ecx, dword ptr [esp + 074h]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebp
pop ebx
add esp, 070h
ret
loc_6cdace:
mov eax, dword ptr ds:[_ZN6CPlane15GenPlane_StatusE]
test eax, eax
jne near ptr loc_6cdbf6
loc_6cdadb:
call near ptr _ZN10CGameLogic17LaRiotsActiveHereEv
test al, al
jne short loc_6cdaab
mov eax, dword ptr ds:[_ZN6CPlane15GenPlane_StatusE]
test eax, eax
jne near ptr loc_6cdbf6
mov ax, word ptr ds:[_ZN8CWeather13WeatherRegionE]
test ax, ax
je near ptr loc_6cdbf6
db 066h,03Dh,04h,00h ; cmp ax, 4
je near ptr loc_6cdbf6
mov al, byte ptr ds:[unk_c0bc5c]
test al, al
jne near ptr loc_6cdbf6
cmp word ptr ds:[_ZN8CWeather14OldWeatherTypeE], si
je near ptr loc_6cdbf6
cmp word ptr ds:[_ZN8CWeather14NewWeatherTypeE], si
je near ptr loc_6cdbf6
mov edx, dword ptr ds:[_ZN6CPlane26GenPlane_LastTimeGeneratedE]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add edx, 030D40h
cmp eax, edx
jbe near ptr loc_6cdbf6
call near ptr _ZN6CPlane21AreWeInNoBigPlaneZoneEv
test al, al
jne near ptr loc_6cdbf6
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_6cdb97
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
mov ecx, eax
call near ptr _ZNK8CVehicle20GetVehicleAppearanceEv
cmp eax, 3
je short loc_6cdbf6
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
mov ecx, eax
call near ptr _ZNK8CVehicle20GetVehicleAppearanceEv
cmp eax, 5
je short loc_6cdbf6
loc_6cdb97:
call near ptr _rand
and eax, edi
sub eax, 0
je short loc_6cdbc9
dec eax
jne short loc_6cdbd3
mov dword ptr ds:[_ZN6CPlane19GenPlane_ModelIndexE], 0250h
mov dword ptr ds:[_ZN6CPlane15GenPlane_StatusE], edi
mov ecx, dword ptr [esp + 074h]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebp
pop ebx
add esp, 070h
ret
loc_6cdbc9:
mov dword ptr ds:[_ZN6CPlane19GenPlane_ModelIndexE], 0241h
loc_6cdbd3:
mov dword ptr ds:[_ZN6CPlane15GenPlane_StatusE], edi
mov ecx, dword ptr [esp + 074h]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebp
pop ebx
add esp, 070h
ret
loc_6cdbec:
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr ds:[_ZN6CPlane26GenPlane_LastTimeGeneratedE], eax
loc_6cdbf6:
mov ecx, dword ptr [esp + 074h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 070h
ret
db 08Dh,049h,00h ; lea ecx, [ecx]
jpt_6CDA07:
dd offset loc_6cda0e
dd offset loc_6cda0e
dd offset loc_6cda0e
dd offset loc_6cda31
dd offset loc_6cda31
dd offset loc_6cda54
dd offset loc_6cda54
dd offset loc_6cda0e
nop
nop
nop
nop
.text ends
end
