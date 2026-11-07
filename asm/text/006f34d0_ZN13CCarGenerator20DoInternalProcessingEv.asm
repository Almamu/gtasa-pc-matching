.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPlaceable14SetOrientationEfff:near
extern CPlaceable__SetPosition:near
extern CVector__Scale:near
extern CVector__Sub:near
extern ThePaths:byte
extern _Z15FindPlayerCoorsi:near
extern _ZN10CModelInfo11IsBoatModelEi:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN11CAutomobileC2Eihh:near
extern _ZN11CPopulation23m_AppropriateLoadedCarsE:byte
extern _ZN11CPopulation6AddPedE8ePedTypejRK7CVectorb:near
extern _ZN11CTheScripts16ScriptsForBrainsE:byte
extern _ZN13CMonsterTruckC2Eih:near
extern _ZN15CLoadedCarGroup13PickRandomCarEbb:near
extern _ZN17CScriptsForBrains27CheckIfNewEntityNeedsScriptEP7CEntityaP13CPedGenerator:near
extern _ZN17CTheCarGenerators17CarGeneratorArrayE:byte
extern _ZN17CVehicleModelInfo21SetCustomCarPlateTextEPc:near
extern _ZN18CVisibilityPlugins13SetClumpAlphaEP7RpClumpi:near
extern _ZN4CBmxC2Eih:near
extern _ZN4CPed17AttachPedToEntityEP7CEntity7CVectortf11eWeaponType:near
extern _ZN5CBikeC2Eih:near
extern _ZN5CBoatC2Eih:near
extern _ZN5CHeliC2Eih:near
extern _ZN6CClock18ms_nGameClockHoursE:byte
extern _ZN6CPlaneC2Eih:near
extern _ZN6CPools15ms_pVehiclePoolE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CTrainC2Eih:near
extern _ZN6CWorld19FindGroundZForCoordEff:near
extern _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly:near
extern _ZN6CWorld3AddEP7CEntity:near
extern _ZN7CEntity40GetDistanceFromCentreOfMassToBaseOfModelEv:near
extern _ZN8CCarCtrl13NumParkedCarsE:byte
extern _ZN8CCarCtrl34SetUpDriverAndPassengersForVehicleEP8CVehicleiibbi:near
extern _ZN8CTrailerC2Eih:near
extern _ZN8CVehicle19SetVehicleCreatedByEi:near
extern _ZN8CVehiclenwEj:near
extern _ZN9CPathFind22FindNodeClosestToCoorsE7CVectorhfbbbbb:near
extern _ZN9CQuadBikeC2Eih:near
extern _ZN9CTheZones11GetZoneInfoEPK7CVectorPP5CZone:near
extern _eh_handler_6f34d0:near
extern fOne:byte
extern random:near
extern sub_6d0ca0:near
extern sub_6f2d30:near
extern sub_6f32e0:near
extern unk_858c48:byte
extern unk_859000:byte
extern unk_859014:byte
extern unk_859bbc:byte
extern unk_8e4cd0:byte
extern unk_8e59f0:byte
extern unk_96f854:byte
extern unk_96fa94:byte
extern unk_c279d8:byte
extern unk_c2b968:byte
extern unk_c2b96c:byte
extern unk_c2b970:byte
extern unk_c2b974:byte
public _ZN13CCarGenerator20DoInternalProcessingEv
public loc_6f3500
public loc_6f3505
public loc_6f3526
public loc_6f3528
public loc_6f352e
public loc_6f355f
public loc_6f35c4
public loc_6f35d3
public loc_6f35df
public loc_6f35f9
public loc_6f3635
public loc_6f3661
public loc_6f36ed
public loc_6f36f7
public loc_6f376b
public loc_6f3785
public loc_6f37b8
public loc_6f37eb
public loc_6f381a
public loc_6f384d
public loc_6f3883
public loc_6f38b9
public loc_6f38c7
public loc_6f38f3
public def_6F377E
public loc_6f3949
public loc_6f394b
public loc_6f3990
public loc_6f39ed
public loc_6f3a26
public loc_6f3a5f
public loc_6f3a70
public loc_6f3a74
public loc_6f3ad1
public loc_6f3ada
public loc_6f3ba8
public loc_6f3bb4
public loc_6f3bb7
public loc_6f3c87
public loc_6f3c8b
public loc_6f3cab
public loc_6f3cda
public loc_6f3d3f
public loc_6f3d7b
public loc_6f3d98
public loc_6f3db6
public loc_6f3dd4
public loc_6f3dec
public loc_6f3e39
public loc_6f3e45
public jpt_6F377E
.text segment byte public use32 'CODE'
_ZN13CCarGenerator20DoInternalProcessingEv:
push -1
push offset _eh_handler_6f34d0
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 070h
mov al, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
cmp al, 015h
push ebx
push ebp
push esi
push edi
mov edi, ecx
mov byte ptr [esp + 013h], 0
ja short loc_6f3500
cmp al, 7
jae short loc_6f3505
loc_6f3500:
mov byte ptr [esp + 013h], 1
loc_6f3505:
test byte ptr [edi + 0Dh], 010h
mov ebx, 5
mov esi, 0Ah
jne short loc_6f352e
mov al, byte ptr [esp + 013h]
test al, al
mov eax, dword ptr ds:[_ZN8CCarCtrl13NumParkedCarsE]
je short loc_6f3526
cmp eax, esi
jmp short loc_6f3528
loc_6f3526:
cmp eax, ebx
loc_6f3528:
db 0Fh,08Dh,017h,09h,00h,00h ; jge 0x6f3e45
loc_6f352e:
mov ax, word ptr [edi]
test ax, ax
jge near ptr loc_6f35f9
db 066h,03Dh,0FFh,0FFh ; cmp ax, 0xffff
je short loc_6f355f
movsx eax, ax
lea ecx, [eax + eax*4]
shl ecx, 2
mov edx, offset unk_8e4cd0
sub edx, ecx
cmp byte ptr [edx], 1
jne short loc_6f355f
neg eax
mov ebp, eax
mov dword ptr [esp + 014h], ebp
jmp short loc_6f35d3
loc_6f355f:
lea eax, [esp + 024h]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
lea ecx, [esp + 02Ch]
push 0
push ecx
call near ptr _ZN9CTheZones11GetZoneInfoEPK7CVectorPP5CZone
add esp, 010h
push 1
push 1
mov ecx, offset _ZN11CPopulation23m_AppropriateLoadedCarsE
call near ptr _ZN15CLoadedCarGroup13PickRandomCarEbb
mov ebp, eax
test ebp, ebp
mov dword ptr [esp + 014h], ebp
db 0Fh,08Ch,0AFh,08h,00h,00h ; jl 0x6f3e45
mov eax, dword ptr [ebp*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
cmp byte ptr [eax + 04Dh], bl
db 0Fh,084h,09Fh,08h,00h,00h ; je 0x6f3e45
mov eax, dword ptr [eax + 014h]
test eax, eax
je short loc_6f35c4
fld dword ptr [eax + 010h]
fsub dword ptr [eax + 4]
fcomp dword ptr ds:[unk_859000]
fnstsw ax
test ah, 041h
db 0Fh,084h,081h,08h,00h,00h ; je 0x6f3e45
loc_6f35c4:
mov edx, ebp
neg edx
mov word ptr [edi], dx
mov byte ptr [edi + 2], 0FFh
mov byte ptr [edi + 3], 0FFh
loc_6f35d3:
push ebp
mov ecx, edi
call near ptr sub_6f32e0
test al, al
je short loc_6f3635
loc_6f35df:
add dword ptr [edi + 014h], 4
mov ecx, dword ptr [esp + 080h]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebp
pop ebx
add esp, 07Ch
ret
loc_6f35f9:
movsx eax, ax
push eax
mov ecx, edi
call near ptr sub_6f32e0
test al, al
jne short loc_6f35df
movsx ecx, word ptr [edi]
push 8
push ecx
call near ptr _ZN10CStreaming12RequestModelEii
mov ax, word ptr [edi]
movsx ebp, ax
add esp, 8
cmp ax, 024Ch
mov dword ptr [esp + 014h], ebp
jne short loc_6f3635
push 8
push 0A8h
call near ptr _ZN10CStreaming12RequestModelEii
add esp, 8
loc_6f3635:
lea edx, [ebp + ebp*4]
cmp byte ptr [edx*4 + unk_8e4cd0], 1
db 0Fh,085h,0FEh,07h,00h,00h ; jne 0x6f3e45
cmp ebp, 024Ch
jne short loc_6f3661
cmp word ptr [edi], bp
jne short loc_6f3661
cmp byte ptr ds:[unk_8e59f0], 1
db 0Fh,085h,0E4h,07h,00h,00h ; jne 0x6f3e45
loc_6f3661:
push ebp
call near ptr _ZN10CModelInfo11IsBoatModelEi
add esp, 4
test al, al
db 0Fh,085h,01Eh,03h,00h,00h ; jne 0x6f3990
cmp ebp, 01CCh
db 0Fh,084h,012h,03h,00h,00h ; je 0x6f3990
cmp ebp, 01BFh
db 0Fh,084h,06h,03h,00h,00h ; je 0x6f3990
cmp ebp, 01A1h
db 0Fh,084h,0FAh,02h,00h,00h ; je 0x6f3990
movsx eax, word ptr [edi + 8]
movsx ecx, word ptr [edi + 4]
movsx edx, word ptr [edi + 6]
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
mov dword ptr [esp + 018h], ecx
fmul dword ptr ds:[unk_858c48]
fild dword ptr [esp + 018h]
mov dword ptr [esp + 018h], edx
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 030h]
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 034h]
fcom dword ptr ds:[unk_859014]
fnstsw ax
test ah, 041h
jp short loc_6f36ed
fstp st(0)
mov dword ptr [esp + 038h], 0447A0000h
jmp short loc_6f36f7
loc_6f36ed:
fadd dword ptr ds:[fOne]
fstp dword ptr [esp + 038h]
loc_6f36f7:
push 0
push 0
push 0
push 0
push 0
push 0
push 1
lea eax, [esp + 038h]
push eax
lea ecx, [esp + 074h]
push ecx
lea edx, [esp + 054h]
push 0C47A0000h
push edx
call near ptr _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly
add esp, 02Ch
test al, al
db 0Fh,084h,01Ch,07h,00h,00h ; je 0x6f3e45
mov eax, dword ptr [esp + 05Ch]
mov dword ptr [esp + 018h], eax
mov eax, edi
sub eax, offset _ZN17CTheCarGenerators17CarGeneratorArrayE
lea ecx, [esp + 024h]
push ecx
shr eax, 5
push eax
mov ecx, offset unk_c279d8
call near ptr sub_6f2d30
mov al, byte ptr [esp + 024h]
test al, al
je short loc_6f376b
mov ecx, dword ptr [ebp*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [ecx + 024h]
test eax, eax
je short loc_6f376b
lea edx, [esp + 024h]
push edx
call near ptr _ZN17CVehicleModelInfo21SetCustomCarPlateTextEPc
loc_6f376b:
mov eax, dword ptr [ebp*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [eax + 03Ch]
dec eax
cmp eax, esi
db 0Fh,087h,09Dh,01h,00h,00h ; ja 0x6f391b
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x6f3e5c]
dd offset jpt_6F377E
loc_6f3785:
push 099Ch
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 088h], 3
je near ptr loc_6f3949
push 3
push ebp
mov ecx, eax
call near ptr _ZN13CMonsterTruckC2Eih
jmp near ptr loc_6f394b
loc_6f37b8:
push 09BCh
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 088h], 4
je near ptr loc_6f3949
push 3
push ebp
mov ecx, eax
call near ptr _ZN9CQuadBikeC2Eih
jmp near ptr loc_6f394b
loc_6f37eb:
push 0A18h
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 088h], ebx
je near ptr loc_6f3949
push 3
push ebp
mov ecx, eax
call near ptr _ZN5CHeliC2Eih
jmp near ptr loc_6f394b
loc_6f381a:
push 0A04h
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 088h], 6
je near ptr loc_6f3949
push 3
push ebp
mov ecx, eax
call near ptr _ZN6CPlaneC2Eih
jmp near ptr loc_6f394b
loc_6f384d:
push 0814h
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 088h], 7
je short loc_6f38b9
push 3
push ebp
mov ecx, eax
call near ptr _ZN5CBikeC2Eih
or byte ptr [eax + 0614h], 010h
jmp near ptr loc_6f394b
loc_6f3883:
push 0838h
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 088h], 8
je short loc_6f38b9
push 3
push ebp
mov ecx, eax
call near ptr _ZN4CBmxC2Eih
or byte ptr [eax + 0614h], 010h
jmp near ptr loc_6f394b
loc_6f38b9:
xor eax, eax
or byte ptr [eax + 0614h], 010h
jmp near ptr loc_6f394b
loc_6f38c7:
push 09F4h
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 088h], 9
je short loc_6f3949
push 3
push ebp
mov ecx, eax
call near ptr _ZN8CTrailerC2Eih
jmp short loc_6f394b
loc_6f38f3:
push 06ACh
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 088h], esi
je short loc_6f3949
push 3
push ebp
mov ecx, eax
call near ptr _ZN6CTrainC2Eih
jmp short loc_6f394b
def_6F377E:
push 0988h
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 088h], 0Bh
je short loc_6f3949
push 1
push 3
push ebp
mov ecx, eax
call near ptr _ZN11CAutomobileC2Eihh
jmp short loc_6f394b
loc_6f3949:
xor eax, eax
loc_6f394b:
mov esi, eax
mov ecx, esi
mov dword ptr [esp + 088h], 0FFFFFFFFh
call near ptr _ZN7CEntity40GetDistanceFromCentreOfMassToBaseOfModelEv
fstp st(0)
mov bl, byte ptr [esi + 04A8h]
mov dl, byte ptr [esi + 0428h]
and bl, 0E7h
and dl, 0BFh
mov byte ptr [esi + 04A8h], bl
mov byte ptr [esi + 0428h], dl
mov eax, dword ptr [esp + 079h]
push eax
mov ecx, esi
call near ptr sub_6d0ca0
jmp near ptr loc_6f3ada
loc_6f3990:
mov eax, dword ptr [ebp*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [eax + 03Ch]
sub eax, 3
je near ptr loc_6f3a26
dec eax
je short loc_6f39ed
dec eax
jne near ptr loc_6f3a70
push 07E8h
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 088h], 2
je near ptr loc_6f3a5f
push 3
push ebp
mov ecx, eax
call near ptr _ZN5CBoatC2Eih
mov dword ptr [esp + 088h], 0FFFFFFFFh
mov esi, eax
jmp near ptr loc_6f3a74
loc_6f39ed:
push 0A04h
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 088h], 1
je short loc_6f3a5f
push 3
push ebp
mov ecx, eax
call near ptr _ZN6CPlaneC2Eih
mov dword ptr [esp + 088h], 0FFFFFFFFh
mov esi, eax
jmp short loc_6f3a74
loc_6f3a26:
push 0A18h
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 088h], 0
je short loc_6f3a5f
push 3
push ebp
mov ecx, eax
call near ptr _ZN5CHeliC2Eih
mov dword ptr [esp + 088h], 0FFFFFFFFh
mov esi, eax
jmp short loc_6f3a74
loc_6f3a5f:
xor eax, eax
mov dword ptr [esp + 088h], 0FFFFFFFFh
mov esi, eax
jmp short loc_6f3a74
loc_6f3a70:
mov esi, dword ptr [esp + 020h]
loc_6f3a74:
movsx ecx, word ptr [edi + 8]
mov dword ptr [esp + 018h], ecx
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858c48]
fst dword ptr [esp + 018h]
fcomp dword ptr ds:[unk_859014]
fnstsw ax
test ah, 041h
jp short loc_6f3ad1
movsx edx, word ptr [edi + 6]
movsx eax, word ptr [edi + 4]
mov dword ptr [esp + 018h], edx
sub esp, 8
fild dword ptr [esp + 020h]
mov dword ptr [esp + 020h], eax
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 4]
fild dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp]
call near ptr _ZN6CWorld19FindGroundZForCoordEff
fstp dword ptr [esp + 020h]
add esp, 8
loc_6f3ad1:
mov word ptr [esi + 04A6h], 0FFh
loc_6f3ada:
mov edx, dword ptr [esi]
push 0
mov ecx, esi
call dword ptr [edx + 010h]
mov al, byte ptr [esi + 0428h]
and al, 0EFh
mov ecx, esi
mov byte ptr [esi + 0428h], al
call near ptr _ZN7CEntity40GetDistanceFromCentreOfMassToBaseOfModelEv
fadd dword ptr [esp + 018h]
movsx eax, word ptr [edi + 6]
movsx ecx, word ptr [edi + 4]
sub esp, 0Ch
mov dword ptr [esp + 024h], eax
fstp dword ptr [esp + 8]
fild dword ptr [esp + 024h]
mov dword ptr [esp + 024h], ecx
mov ecx, esi
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 4]
fild dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp]
call near ptr CPlaceable__SetPosition
movzx edx, byte ptr [edi + 0Ah]
mov dword ptr [esp + 018h], edx
push ecx
fild dword ptr [esp + 01Ch]
mov ecx, esi
fmul dword ptr ds:[unk_859bbc]
fstp dword ptr [esp]
push 0
push 0
call near ptr _ZN10CPlaceable14SetOrientationEfff
mov al, byte ptr [esi + 036h]
and al, 7
or al, 020h
mov byte ptr [esi + 036h], al
mov al, byte ptr [esi + 042Ah]
mov dword ptr [esi + 04F8h], 1
mov cl, byte ptr [edi + 0Dh]
shr cl, 2
xor cl, al
and cl, 2
mov dl, al
mov al, byte ptr [esp + 013h]
xor dl, cl
or ebx, 0FFFFFFFFh
test al, al
mov byte ptr [esi + 042Ah], dl
jne near ptr loc_6f3c8b
mov ax, word ptr [esi + 022h]
cmp ax, 0213h
je short loc_6f3ba8
cmp ax, 0214h
jne near ptr loc_6f3c8b
loc_6f3ba8:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_6f3bb4
add eax, 030h
jmp short loc_6f3bb7
loc_6f3bb4:
lea eax, [esi + 4]
loc_6f3bb7:
mov ecx, dword ptr [eax]
push 1
push 0
push 0
push 0
push 0
push 041A00000h
push 0
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 4], ecx
lea ecx, [esp + 040h]
push ecx
mov ecx, offset ThePaths
mov dword ptr [edx + 8], eax
call near ptr _ZN9CPathFind22FindNodeClosestToCoorsE7CVectorhfbbbbb
mov eax, dword ptr [esp + 018h]
db 066h,03Dh,0FFh,0FFh ; cmp ax, 0xffff
je near ptr loc_6f3c8b
movzx ecx, ax
movzx eax, word ptr [esp + 01Ah]
imul eax, eax, 01Ch
shl ecx, 2
add eax, dword ptr [ecx + unk_96f854]
test byte ptr [eax + 018h], 0Fh
jbe short loc_6f3c8b
movsx edx, word ptr [eax + 010h]
mov eax, dword ptr [ecx + unk_96fa94]
mov ebp, dword ptr [eax + edx*4]
movzx ecx, bp
mov eax, dword ptr [ecx*4 + unk_96f854]
test eax, eax
je short loc_6f3c87
push 1
mov ecx, esi
call near ptr _ZN8CVehicle19SetVehicleCreatedByEi
mov dl, byte ptr [esi + 036h]
mov cl, byte ptr [esi + 042Ch]
mov eax, dword ptr [esp + 018h]
and dl, 7
or dl, 018h
or cl, 040h
mov dword ptr [esi + 0390h], eax
mov byte ptr [esi + 03D0h], 7
mov byte ptr [esi + 03BAh], 1
mov byte ptr [esi + 036h], dl
mov dword ptr [esi + 0394h], ebp
mov byte ptr [esi + 042Ch], cl
mov word ptr [esi + 04A6h], 0FFh
mov al, byte ptr [edi + 0Dh]
or al, 1
mov ebx, 4
mov byte ptr [edi + 0Dh], al
loc_6f3c87:
mov ebp, dword ptr [esp + 014h]
loc_6f3c8b:
push esi
call near ptr _ZN6CWorld3AddEP7CEntity
add esp, 4
cmp ebx, -1
je short loc_6f3cab
push 063h
push 0
push 0
push 0
push ebx
push esi
call near ptr _ZN8CCarCtrl34SetUpDriverAndPassengersForVehicleEP8CVehicleiibbi
add esp, 018h
loc_6f3cab:
cmp ebp, 024Ch
jne near ptr loc_6f3d7b
cmp word ptr [edi], bp
jne near ptr loc_6f3d7b
cmp byte ptr ds:[unk_8e59f0], 1
jne near ptr loc_6f3d7b
mov eax, dword ptr [esi + 014h]
test eax, eax
lea ebx, [eax + 030h]
jne short loc_6f3cda
lea ebx, [esi + 4]
loc_6f3cda:
push 0
push eax
lea ecx, [esp + 044h]
push 040400000h
push ecx
call near ptr CVector__Scale
push eax
lea edx, [esp + 05Ch]
push ebx
push edx
call near ptr CVector__Sub
add esp, 018h
push eax
push 0A8h
push 4
call near ptr _ZN11CPopulation6AddPedE8ePedTypejRK7CVectorb
mov ebp, eax
add esp, 010h
test ebp, ebp
je short loc_6f3d7b
test byte ptr ds:[unk_c2b974], 1
jne short loc_6f3d3f
or dword ptr ds:[unk_c2b974], 1
mov dword ptr ds:[unk_c2b968], 0
mov dword ptr ds:[unk_c2b96c], 0
mov dword ptr ds:[unk_c2b970], 03F19999Ah
loc_6f3d3f:
mov ecx, dword ptr ds:[unk_c2b968]
mov edx, dword ptr ds:[unk_c2b96c]
push 0
push 0
push 3
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr ds:[unk_c2b970]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
push esi
mov ecx, ebp
call near ptr _ZN4CPed17AttachPedToEntityEP7CEntity7CVectortf11eWeaponType
push 0
push 0
push ebp
mov ecx, offset _ZN11CTheScripts16ScriptsForBrainsE
call near ptr _ZN17CScriptsForBrains27CheckIfNewEntityNeedsScriptEP7CEntityaP13CPedGenerator
loc_6f3d7b:
push 064h
push 0
call near ptr random
movzx edx, byte ptr [edi + 0Bh]
add esp, 8
cmp eax, edx
jge short loc_6f3d98
mov word ptr [esi + 045Ch], 0FFFFh
loc_6f3d98:
push 064h
push 0
call near ptr random
movzx ecx, byte ptr [edi + 0Ch]
add esp, 8
cmp eax, ecx
jge short loc_6f3db6
mov dword ptr [esi + 04F8h], 2
loc_6f3db6:
mov al, byte ptr [edi + 2]
cmp al, 0FFh
je short loc_6f3dd4
cmp byte ptr [edi + 3], 0FFh
je short loc_6f3dd4
mov byte ptr [esi + 0434h], al
mov dl, byte ptr [edi + 3]
mov byte ptr [esi + 0435h], dl
jmp short loc_6f3dec
loc_6f3dd4:
cmp word ptr [edi], -1
jge short loc_6f3dec
mov al, byte ptr [esi + 0434h]
mov byte ptr [edi + 2], al
mov cl, byte ptr [esi + 0435h]
mov byte ptr [edi + 3], cl
loc_6f3dec:
mov edx, dword ptr [esi + 018h]
push 0
push edx
call near ptr _ZN18CVisibilityPlugins13SetClumpAlphaEP7RpClumpi
mov ecx, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
mov ebp, dword ptr [ecx]
mov ecx, dword ptr [ecx + 4]
sub esi, ebp
mov eax, 06572EC3h
imul esi
sar edx, 6
mov eax, edx
shr eax, 01Fh
add edx, eax
movzx ax, byte ptr [ecx + edx*1]
shl edx, 8
add esp, 8
add eax, edx
mov word ptr [edi + 018h], ax
xor eax, eax
mov ax, word ptr [edi + 01Ah]
movzx ecx, ax
cmp ecx, -1
jge short loc_6f3e39
dec eax
mov word ptr [edi + 01Ah], ax
loc_6f3e39:
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add edx, 4
mov dword ptr [edi + 014h], edx
loc_6f3e45:
mov ecx, dword ptr [esp + 080h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 07Ch
ret
nop
jpt_6F377E:
dd offset loc_6f3785
dd offset loc_6f37b8
dd offset loc_6f37eb
dd offset loc_6f381a
dd offset def_6F377E
dd offset loc_6f38f3
dd offset def_6F377E
dd offset def_6F377E
dd offset loc_6f384d
dd offset loc_6f3883
dd offset loc_6f38c7
nop
nop
nop
nop
nop
nop
nop
nop
.text ends
end
