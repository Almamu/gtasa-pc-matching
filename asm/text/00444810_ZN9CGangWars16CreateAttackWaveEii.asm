.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ?CCarCtrl__JoinCarWithRoadSystemGotoCoors:near
extern CCamera__IsSphereVisible:near
extern CPlaceable__SetPositionVector:near
extern gaGangColoursB:byte
extern gaGangColoursG:byte
extern gaGangColoursR:byte
extern GangPedsGrp:byte
extern GangVehicle:byte
extern MI_PICKUP_BODYARMOUR:byte
extern MI_PICKUP_HEALTH:byte
extern PctTerritoriesOwnedsBeforeWar:byte
extern TheCamera:byte
extern ThePaths:byte
extern _CPool_CPed__handleOf:near
extern _Z13FindPlayerPedi:near
extern _Z15FindPlayerCoorsi:near
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN12CCivilianPedC2E8ePedTypej:near
extern _ZN16CPedIntelligence23SetPedDecisionMakerTypeEi:near
extern _ZN19CEventScriptCommandC2EiP5CTaskb:near
extern _ZN19CEventScriptCommandD2Ev:near
extern _ZN22CTaskSimpleGangDriveByC2EP7CEntityPK7CVectorfaab:near
extern _ZN25CTaskComplexKillPedOnFootC2EP4CPedijjji:near
extern _ZN4CPed10GiveWeaponE11eWeaponTypejb:near
extern _ZN4CPed16SetCharCreatedByEh:near
extern _ZN4CPed16SetCurrentWeaponE11eWeaponType:near
extern _ZN4CPed17GiveDelayedWeaponE11eWeaponTypej:near
extern _ZN4CPednwEj:near
extern _ZN5CGame8currAreaE:byte
extern _ZN5CTasknwEj:near
extern _ZN6CPools11ms_pPedPoolE:byte
extern _ZN6CRadar13SetEntityBlipE9eBlipTypeij12eBlipDisplayPc:near
extern _ZN6CRadar15ChangeBlipScaleEii:near
extern _ZN6CRadar16ChangeBlipColourEij:near
extern _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity:near
extern _ZN6CWorld3AddEP7CEntity:near
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CCarCtrl25GenerateCarCreationCoors2E7CVectorfffbffPS0_P12CNodeAddressS3_Pfbb:near
extern _ZN8CCarCtrl31GenerateOneEmergencyServicesCarEj7CVector:near
extern _ZN8CCarCtrl34SetUpDriverAndPassengersForVehicleEP8CVehicleiibbi:near
extern _ZN8CPickups14GenerateNewOneE7CVectorjhjjbPc:near
extern _ZN9CGangWars16bTrainingMissionE:byte
extern _ZN9CGangWars24PedStreamedInForThisGangEi:near
extern _ZN9CGangWars28PickStreamedInPedForThisGangEiPi:near
extern _ZN9CGangWars5Gang1E:byte
extern _ZN9CGangWars5Gang2E:byte
extern __ftol2:near
extern _eh_handler_444810:near
extern _rand:near
extern aCodegw2:byte
extern aCodegw3:byte
extern fOne:byte
extern fVehicleLODDistance:byte
extern g_blendDist_:byte
extern randomf:near
extern sub_406e80:near
extern sub_44dd10:near
extern sub_614490:near
extern unk_858b3c:byte
extern unk_858b48:byte
extern unk_858b90:byte
extern unk_858c24:byte
extern unk_858c7c:byte
extern unk_858ca0:byte
extern unk_858cb0:byte
extern unk_858ce8:byte
extern unk_858f08:byte
extern unk_858f34:byte
extern unk_858f4c:byte
extern unk_858fe8:byte
extern unk_859918:byte
extern unk_8e4cd0:byte
extern unk_c0f358:byte
public _ZN9CGangWars16CreateAttackWaveEii
public loc_4448f0
public loc_444928
public loc_44494d
public loc_444964
public loc_444978
public loc_444990
public loc_4449ac
public loc_4449c2
public def_444946
public loc_4449e6
public loc_444a10
public loc_444a21
public loc_444a30
public loc_444aa9
public loc_444ab0
public loc_444ac0
public loc_444aca
public loc_444ad1
public loc_444bc1
public loc_444bdf
public loc_444bf0
public loc_444c9d
public loc_444ca9
public loc_444cb1
public loc_444cd0
public loc_444e0b
public loc_444e0d
public loc_444e64
public loc_444e66
public loc_444ecd
public loc_444f84
public loc_444f9d
public loc_445057
public loc_44505c
public loc_44506d
public loc_44507c
public loc_4450a0
public loc_445220
public loc_445230
public loc_4452a2
public loc_4452f4
public loc_44537f
public loc_445383
public loc_445396
public loc_445398
public jpt_444946
.text segment byte public use32 'CODE'
_ZN9CGangWars16CreateAttackWaveEii:
push -1
push offset _eh_handler_444810
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 0C0h
push ebx
push ebp
push esi
push edi
lea eax, [esp + 050h]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
push -1
call near ptr _Z13FindPlayerPedi
mov dword ptr [esp + 050h], eax
mov eax, dword ptr ds:[_ZN5CGame8currAreaE]
add esp, 0Ch
test eax, eax
db 0Fh,085h,040h,0Bh,00h,00h ; jne 0x445396
fld dword ptr [esp + 058h]
fcomp dword ptr ds:[unk_858f4c]
fnstsw ax
test ah, 041h
db 0Fh,084h,02Bh,0Bh,00h,00h ; je 0x445396
fld dword ptr [esp + 054h]
sub esp, 010h
fadd dword ptr ds:[g_blendDist_]
mov ecx, offset ThePaths
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 064h]
fsub dword ptr ds:[g_blendDist_]
fstp dword ptr [esp + 8]
fld dword ptr [esp + 060h]
fadd dword ptr ds:[g_blendDist_]
fstp dword ptr [esp + 4]
fld dword ptr [esp + 060h]
fsub dword ptr ds:[g_blendDist_]
fstp dword ptr [esp]
call near ptr sub_44dd10
test al, al
db 0Fh,084h,0DFh,0Ah,00h,00h ; je 0x445396
mov ebp, dword ptr ds:[_ZN9CGangWars5Gang1E]
push ebp
call near ptr _ZN9CGangWars24PedStreamedInForThisGangEi
add esp, 4
test al, al
jne short loc_4448f0
lea ecx, [ebp + ebp*2]
mov edx, dword ptr [ecx*4 + GangPedsGrp]
imul edx, edx, 02Ah
movzx eax, word ptr [edx + unk_c0f358]
push 8
push eax
call near ptr _ZN10CStreaming12RequestModelEii
mov ebp, dword ptr ds:[_ZN9CGangWars5Gang1E]
add esp, 8
loc_4448f0:
mov esi, dword ptr ds:[_ZN9CGangWars5Gang2E]
cmp ebp, esi
je short loc_444928
push esi
call near ptr _ZN9CGangWars24PedStreamedInForThisGangEi
add esp, 4
test al, al
jne short loc_444928
push 8
push 0
push 0
add esi, 012h
push esi
call near ptr sub_406e80
add esp, 0Ch
push eax
call near ptr _ZN10CStreaming12RequestModelEii
mov ebp, dword ptr ds:[_ZN9CGangWars5Gang1E]
add esp, 8
loc_444928:
mov edx, dword ptr [esp + 0E0h]
mov edi, 5
cmp edx, edi
mov ecx, 01Ch
mov ebx, 016h
db 0Fh,087h,098h,00h,00h,00h ; ja 0x4449de
db 0FFh,024h,095h ; jmp dword ptr [edx*4 + 0x4453b4]
dd offset jpt_444946
loc_44494d:
mov eax, 0150h
mov dword ptr [esp + 014h], edi
mov esi, 015Ah
mov dword ptr [esp + 018h], ebx
jmp near ptr loc_4449e6
loc_444964:
mov eax, 015Ah
mov dword ptr [esp + 014h], ebx
mov esi, 0160h
mov dword ptr [esp + 018h], ecx
jmp short loc_4449e6
loc_444978:
mov eax, 0160h
mov dword ptr [esp + 014h], ecx
mov esi, 0161h
mov dword ptr [esp + 018h], 01Dh
jmp short loc_4449e6
loc_444990:
mov eax, 0161h
mov dword ptr [esp + 014h], 01Dh
mov esi, 0163h
mov dword ptr [esp + 018h], 01Eh
jmp short loc_4449e6
loc_4449ac:
mov ecx, 01Eh
mov eax, 0163h
mov dword ptr [esp + 014h], ecx
mov esi, eax
mov dword ptr [esp + 018h], ecx
jmp short loc_4449e6
loc_4449c2:
mov eax, 015Ch
mov dword ptr [esp + 014h], 018h
mov esi, 0163h
mov dword ptr [esp + 018h], 01Eh
jmp short loc_4449e6
def_444946:
mov eax, dword ptr [esp + 044h]
mov esi, dword ptr [esp + 044h]
loc_4449e6:
mov cl, byte ptr ds:[_ZN9CGangWars16bTrainingMissionE]
test cl, cl
je short loc_444a30
mov eax, edx
sub eax, 0
je short loc_444a21
dec eax
je short loc_444a10
mov ecx, 020h
mov eax, 0174h
mov dword ptr [esp + 014h], ecx
mov esi, eax
mov dword ptr [esp + 018h], ecx
jmp short loc_444a30
loc_444a10:
mov eax, 015Ah
mov dword ptr [esp + 014h], ebx
mov esi, eax
mov dword ptr [esp + 018h], ebx
jmp short loc_444a30
loc_444a21:
mov eax, 0150h
mov dword ptr [esp + 014h], edi
mov esi, eax
mov dword ptr [esp + 018h], edi
loc_444a30:
lea ecx, [eax + eax*4]
cmp byte ptr [ecx*4 + unk_8e4cd0], 1
jne near ptr loc_445383
lea edx, [esi + esi*4]
cmp byte ptr [edx*4 + unk_8e4cd0], 1
jne near ptr loc_445383
push ebp
call near ptr _ZN9CGangWars24PedStreamedInForThisGangEi
add esp, 4
test al, al
je near ptr loc_445396
mov eax, dword ptr ds:[_ZN9CGangWars5Gang2E]
push eax
call near ptr _ZN9CGangWars24PedStreamedInForThisGangEi
add esp, 4
test al, al
je near ptr loc_445396
mov dword ptr [esp + 08Ch], 0497423FEh
mov dword ptr [esp + 090h], 0497423FEh
mov dword ptr [esp + 094h], 0497423FEh
mov byte ptr [esp + 013h], 0
mov dword ptr [esp + 020h], 0
jmp short loc_444ab0
loc_444aa9:
mov ebp, dword ptr ds:[_ZN9CGangWars5Gang1E]
nop
loc_444ab0:
mov eax, dword ptr [esp + 020h]
xor bl, bl
test eax, eax
jne short loc_444ac0
mov dword ptr [esp + 048h], ebp
jmp short loc_444aca
loc_444ac0:
mov ecx, dword ptr ds:[_ZN9CGangWars5Gang2E]
mov dword ptr [esp + 048h], ecx
loc_444aca:
xor esi, esi
mov edi, 0FFFFh
loc_444ad1:
push 1
push 0
lea edx, [esp + 0B0h]
push edx
lea eax, [esp + 0ACh]
push eax
lea ecx, [esp + 0A8h]
push ecx
mov ecx, dword ptr [esp + 064h]
lea edx, [esp + 070h]
push edx
mov edx, dword ptr [esp + 06Ch]
push 042480000h
push 042480000h
push 1
push 0BF800000h
push 0
push 03F800000h
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 094h]
mov dword ptr [eax + 4], edx
mov word ptr [esp + 0D4h], di
mov word ptr [esp + 0DCh], di
inc esi
mov dword ptr [eax + 8], ecx
call near ptr _ZN8CCarCtrl25GenerateCarCreationCoors2E7CVectorfffbffPS0_P12CNodeAddressS3_Pfbb
add esp, 03Ch
test al, al
je near ptr loc_444bdf
push 040E00000h
lea edx, [esp + 060h]
push edx
mov ecx, offset TheCamera
call near ptr CCamera__IsSphereVisible
test al, al
jne short loc_444bc1
fld dword ptr [esp + 094h]
mov eax, dword ptr [esp + 05Ch]
fsub dword ptr [esp + 064h]
mov ecx, dword ptr [esp + 060h]
fld dword ptr [esp + 090h]
mov edx, dword ptr [esp + 064h]
fsub dword ptr [esp + 060h]
mov dword ptr [esp + 068h], eax
fld dword ptr [esp + 08Ch]
mov bl, 1
fsub dword ptr [esp + 05Ch]
mov dword ptr [esp + 06Ch], ecx
mov dword ptr [esp + 070h], edx
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fstp st(3)
fstp st(0)
fstp st(0)
fsqrt
fcomp dword ptr ds:[unk_858b48]
fnstsw ax
test ah, 041h
je short loc_444bf0
jmp short loc_444bdf
loc_444bc1:
test bl, bl
jne short loc_444bdf
mov eax, dword ptr [esp + 05Ch]
mov ecx, dword ptr [esp + 060h]
mov edx, dword ptr [esp + 064h]
mov dword ptr [esp + 068h], eax
mov dword ptr [esp + 06Ch], ecx
mov dword ptr [esp + 070h], edx
mov bl, 1
loc_444bdf:
cmp esi, 014h
jl near ptr loc_444ad1
test bl, bl
je near ptr loc_4450a0
loc_444bf0:
fld dword ptr [esp + 068h]
mov ecx, dword ptr [esp + 06Ch]
fsub dword ptr [esp + 050h]
mov eax, dword ptr [esp + 068h]
fld dword ptr [esp + 054h]
mov edx, dword ptr [esp + 070h]
fsub dword ptr [esp + 06Ch]
mov dword ptr [esp + 090h], ecx
lea ecx, [esp + 038h]
mov dword ptr [esp + 08Ch], eax
fstp dword ptr [esp + 038h]
mov dword ptr [esp + 094h], edx
mov dword ptr [esp + 040h], 0
fstp dword ptr [esp + 03Ch]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 038h]
mov esi, dword ptr [esp + 0E0h]
fmul dword ptr ds:[unk_858f08]
lea eax, [esi + 3]
mov dword ptr [esp + 028h], eax
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 03Ch]
fmul dword ptr ds:[unk_858f08]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 040h]
fmul dword ptr ds:[unk_858f08]
fstp dword ptr [esp + 040h]
fld dword ptr ds:[PctTerritoriesOwnedsBeforeWar]
fmul dword ptr ds:[unk_858c24]
fadd dword ptr ds:[unk_858cb0]
fimul dword ptr [esp + 028h]
call near ptr __ftol2
mov ecx, eax
mov al, byte ptr ds:[_ZN9CGangWars16bTrainingMissionE]
test al, al
je short loc_444c9d
mov ecx, 2
loc_444c9d:
cmp esi, 5
jne short loc_444ca9
mov ecx, 0Ah
jmp short loc_444cb1
loc_444ca9:
test ecx, ecx
jle near ptr loc_444f9d
loc_444cb1:
mov ebx, dword ptr [esp + 048h]
mov eax, ecx
cdq
sub eax, edx
sar eax, 1
neg eax
shl eax, 1
mov dword ptr [esp + 04Ch], eax
mov dword ptr [esp + 028h], ecx
or ebp, 0FFFFFFFFh
mov edi, 2
loc_444cd0:
fild dword ptr [esp + 04Ch]
fld dword ptr [esp + 040h]
fmul st(0), st(1)
fld dword ptr [esp + 03Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 038h]
fmul st(0), st(2)
fstp dword ptr [esp + 0ACh]
fld dword ptr [esp + 070h]
fadd st(0), st(1)
fst dword ptr [esp + 01Ch]
fstp st(2)
fstp st(0)
fld dword ptr [esp + 024h]
fadd dword ptr [esp + 06Ch]
fstp dword ptr [esp + 09Ch]
fld dword ptr [esp + 0ACh]
fadd dword ptr [esp + 068h]
fstp dword ptr [esp + 080h]
fstp dword ptr [esp + 088h]
call near ptr _rand
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_858b3c]
fadd dword ptr [esp + 080h]
fsub dword ptr ds:[unk_858ce8]
fstp dword ptr [esp + 080h]
call near ptr _rand
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
lea ecx, [esp + 0A4h]
push ecx
push ebx
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_858b3c]
fadd dword ptr [esp + 0A4h]
fsub dword ptr ds:[unk_858ce8]
fstp dword ptr [esp + 08Ch]
call near ptr _ZN9CGangWars28PickStreamedInPedForThisGangEiPi
add esp, 8
test al, al
je near ptr loc_444f84
fld dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 084h]
fadd dword ptr ds:[unk_858ca0]
mov eax, dword ptr [esp + 080h]
push 0
push 0
push ecx
fstp dword ptr [esp]
push edx
push eax
call near ptr _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity
fadd dword ptr ds:[unk_859918]
push 079Ch
fstp dword ptr [esp + 0A0h]
call near ptr _ZN4CPednwEj
add esp, 018h
mov dword ptr [esp + 01Ch], eax
test eax, eax
mov dword ptr [esp + 0D8h], 0
je short loc_444e0b
mov ecx, dword ptr [esp + 0A4h]
mov edx, dword ptr ds:[_ZN9CGangWars5Gang1E]
push ecx
add edx, 7
push edx
mov ecx, eax
call near ptr _ZN12CCivilianPedC2E8ePedTypej
mov esi, eax
jmp short loc_444e0d
loc_444e0b:
xor esi, esi
loc_444e0d:
lea eax, [esp + 080h]
push eax
mov ecx, esi
mov dword ptr [esp + 0DCh], ebp
call near ptr CPlaceable__SetPositionVector
push edi
mov ecx, esi
call near ptr _ZN4CPed16SetCharCreatedByEh
push esi
call near ptr _ZN6CWorld3AddEP7CEntity
push 038h
call near ptr _ZN5CTasknwEj
add esp, 8
mov dword ptr [esp + 01Ch], eax
test eax, eax
mov dword ptr [esp + 0D8h], 1
je short loc_444e64
mov ecx, dword ptr [esp + 044h]
push edi
push 0
push 0
push 0
push ebp
push ecx
mov ecx, eax
call near ptr _ZN25CTaskComplexKillPedOnFootC2EP4CPedijjji
jmp short loc_444e66
loc_444e64:
xor eax, eax
loc_444e66:
push 0
push eax
push 3
lea ecx, [esp + 0C4h]
mov dword ptr [esp + 0E4h], ebp
call near ptr _ZN19CEventScriptCommandC2EiP5CTaskb
mov eax, dword ptr [esi + 047Ch]
push 0
lea edx, [esp + 0BCh]
push edx
lea ecx, [eax + 068h]
mov dword ptr [esp + 0E0h], edi
call near ptr _ZN11CEventGroup3AddER6CEventb
push 03FA66666h
push 0BE99999Ah
call near ptr randomf
fcomp dword ptr ds:[PctTerritoriesOwnedsBeforeWar]
mov edi, dword ptr [esp + 01Ch]
add esp, 8
push 0
fnstsw ax
mov ecx, esi
push 01388h
test ah, 041h
je short loc_444ecd
mov edi, dword ptr [esp + 020h]
loc_444ecd:
push edi
call near ptr _ZN4CPed10GiveWeaponE11eWeaponTypejb
mov ecx, esi
push edi
call near ptr _ZN4CPed16SetCurrentWeaponE11eWeaponType
fld dword ptr ds:[PctTerritoriesOwnedsBeforeWar]
fmul dword ptr ds:[unk_858fe8]
fadd dword ptr ds:[fVehicleLODDistance]
call near ptr __ftol2
mov byte ptr [esi + 071Ah], al
or dword ptr [esi + 0474h], 03000h
mov eax, 042F00000h
mov dword ptr [esi + 0544h], eax
mov dword ptr [esi + 0540h], eax
movzx ecx, byte ptr [ebx + gaGangColoursB]
xor eax, eax
mov ah, byte ptr [ebx + gaGangColoursR]
push offset aCodegw2
push 2
mov al, byte ptr [ebx + gaGangColoursG]
shl eax, 8
or eax, ecx
mov ecx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
shl eax, 8
or eax, 0FFh
mov edi, eax
push edi
push esi
call near ptr _CPool_CPed__handleOf
push eax
push 2
call near ptr _ZN6CRadar13SetEntityBlipE9eBlipTypeij12eBlipDisplayPc
mov esi, eax
push 2
push esi
call near ptr _ZN6CRadar15ChangeBlipScaleEii
push edi
push esi
call near ptr _ZN6CRadar16ChangeBlipColourEij
add esp, 024h
lea ecx, [esp + 0B8h]
mov byte ptr [esp + 013h], 1
mov dword ptr [esp + 0D8h], ebp
call near ptr _ZN19CEventScriptCommandD2Ev
mov edi, 2
loc_444f84:
mov ecx, dword ptr [esp + 04Ch]
mov eax, dword ptr [esp + 028h]
add ecx, edi
dec eax
mov dword ptr [esp + 04Ch], ecx
mov dword ptr [esp + 028h], eax
jne near ptr loc_444cd0
loc_444f9d:
mov edx, dword ptr [esp + 068h]
mov eax, dword ptr [esp + 06Ch]
mov ecx, dword ptr [esp + 070h]
mov dword ptr [esp + 02Ch], edx
mov dword ptr [esp + 030h], eax
mov dword ptr [esp + 034h], ecx
call near ptr _rand
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_858b90]
fadd dword ptr [esp + 068h]
fsub dword ptr ds:[unk_858ca0]
fstp dword ptr [esp + 02Ch]
call near ptr _rand
mov edi, dword ptr [esp + 02Ch]
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
push 0
push 0
fmul dword ptr ds:[unk_858c7c]
push ecx
fmul dword ptr ds:[unk_858b90]
fadd dword ptr [esp + 03Ch]
fsub dword ptr ds:[unk_858ca0]
fstp dword ptr [esp + 03Ch]
mov esi, dword ptr [esp + 03Ch]
fld dword ptr [esp + 040h]
fadd dword ptr ds:[fOne]
fstp dword ptr [esp]
push esi
push edi
call near ptr _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity
fadd dword ptr ds:[unk_858f34]
mov eax, dword ptr [esp + 0F8h]
add esp, 014h
sub eax, 0
fstp dword ptr [esp + 034h]
je short loc_44506d
dec eax
je short loc_44505c
dec eax
jne short loc_4450a0
mov eax, dword ptr [esp + 020h]
test eax, eax
mov ax, word ptr ds:[MI_PICKUP_HEALTH]
je short loc_445057
mov ax, word ptr ds:[MI_PICKUP_BODYARMOUR]
loc_445057:
movzx edx, ax
jmp short loc_44507c
loc_44505c:
mov eax, dword ptr [esp + 020h]
test eax, eax
jne short loc_4450a0
movzx edx, word ptr ds:[MI_PICKUP_BODYARMOUR]
jmp short loc_44507c
loc_44506d:
mov eax, dword ptr [esp + 020h]
test eax, eax
jne short loc_4450a0
movzx edx, word ptr ds:[MI_PICKUP_HEALTH]
loc_44507c:
mov ecx, dword ptr [esp + 034h]
push 0
push 0
push 0
push 0
push 5
push edx
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], edi
mov dword ptr [eax + 4], esi
mov dword ptr [eax + 8], ecx
call near ptr _ZN8CPickups14GenerateNewOneE7CVectorjhjjbPc
add esp, 024h
loc_4450a0:
mov eax, dword ptr [esp + 020h]
inc eax
cmp eax, 2
mov dword ptr [esp + 020h], eax
jl near ptr loc_444aa9
mov al, byte ptr [esp + 013h]
test al, al
je near ptr loc_445396
mov al, byte ptr ds:[_ZN9CGangWars16bTrainingMissionE]
test al, al
jne near ptr loc_44537f
mov eax, dword ptr ds:[GangVehicle]
test eax, eax
jne near ptr loc_44537f
mov edx, dword ptr ds:[_ZN9CGangWars5Gang1E]
push edx
call near ptr sub_614490
mov esi, eax
add esp, 4
test esi, esi
jl near ptr loc_44537f
lea eax, [esi + esi*4]
cmp byte ptr [eax*4 + unk_8e4cd0], 1
jne near ptr loc_44537f
lea ecx, [esp + 0ACh]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
push ecx
mov ecx, dword ptr [eax]
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 4], ecx
push esi
mov dword ptr [edx + 8], eax
call near ptr _ZN8CCarCtrl31GenerateOneEmergencyServicesCarEj7CVector
add esp, 010h
test eax, eax
mov dword ptr ds:[GangVehicle], eax
je near ptr loc_44537f
push offset GangVehicle
mov ecx, eax
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
push 0
push 0
lea ecx, [esp + 0B4h]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
mov edx, dword ptr ds:[GangVehicle]
add esp, 8
push eax
push edx
call near ptr ?CCarCtrl__JoinCarWithRoadSystemGotoCoors
mov eax, dword ptr ds:[GangVehicle]
or byte ptr [eax + 042Dh], 8
mov eax, dword ptr ds:[GangVehicle]
mov byte ptr [eax + 03BAh], 03Dh
mov ecx, dword ptr ds:[GangVehicle]
push -1
mov byte ptr [ecx + 03D0h], 0Ah
call near ptr _Z13FindPlayerPedi
mov edx, dword ptr ds:[GangVehicle]
mov dword ptr [edx + 041Ch], eax
mov eax, dword ptr ds:[GangVehicle]
mov byte ptr [eax + 03B9h], 2
mov eax, dword ptr ds:[GangVehicle]
mov cl, byte ptr [eax + 036h]
and cl, 7
or cl, 018h
mov byte ptr [eax + 036h], cl
mov eax, dword ptr ds:[GangVehicle]
mov bl, byte ptr [eax + 042Ch]
push 1
or bl, 040h
mov byte ptr [eax + 042Ch], bl
mov edx, dword ptr ds:[GangVehicle]
push 0
mov byte ptr [edx + 03DDh], 01Eh
mov eax, dword ptr ds:[_ZN9CGangWars5Gang1E]
mov ecx, dword ptr ds:[GangVehicle]
push 0
push 1
add eax, 0Eh
push eax
push ecx
call near ptr _ZN8CCarCtrl34SetUpDriverAndPassengersForVehicleEP8CVehicleiibbi
mov eax, dword ptr ds:[GangVehicle]
mov ecx, dword ptr [eax + 0460h]
add esp, 02Ch
test ecx, ecx
je short loc_445220
mov ecx, dword ptr [ecx + 047Ch]
push -1
call near ptr _ZN16CPedIntelligence23SetPedDecisionMakerTypeEi
mov eax, dword ptr ds:[GangVehicle]
loc_445220:
xor ebx, ebx
mov esi, 0464h
mov ebp, 4
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_445230:
mov ecx, dword ptr [esi + eax*1]
test ecx, ecx
je near ptr loc_4452f4
push 05DCh
push 01Ch
call near ptr _ZN4CPed17GiveDelayedWeaponE11eWeaponTypej
mov edx, dword ptr ds:[GangVehicle]
mov ecx, dword ptr [esi + edx*1]
push 01Ch
call near ptr _ZN4CPed16SetCurrentWeaponE11eWeaponType
push 044h
call near ptr _ZN5CTasknwEj
mov edi, eax
add esp, 4
mov dword ptr [esp + 0A8h], edi
xor eax, eax
test edi, edi
mov dword ptr [esp + 0D8h], 3
je short loc_4452a2
mov al, bl
not al
and eax, 0FFFFFF01h
push eax
push 8
push 032h
push 042C80000h
push 0
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
push eax
mov ecx, edi
call near ptr _ZN22CTaskSimpleGangDriveByC2EP7CEntityPK7CVectorfaab
loc_4452a2:
push 0
push eax
or edi, 0FFFFFFFFh
push 3
lea ecx, [esp + 074h]
mov dword ptr [esp + 0E4h], edi
call near ptr _ZN19CEventScriptCommandC2EiP5CTaskb
mov ecx, dword ptr ds:[GangVehicle]
mov edx, dword ptr [esi + ecx*1]
mov eax, dword ptr [edx + 047Ch]
push 0
lea ecx, [esp + 06Ch]
push ecx
lea ecx, [eax + 068h]
mov dword ptr [esp + 0E0h], ebp
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 068h]
mov dword ptr [esp + 0D8h], edi
call near ptr _ZN19CEventScriptCommandD2Ev
mov eax, dword ptr ds:[GangVehicle]
loc_4452f4:
add esi, ebp
inc ebx
cmp esi, 0484h
jl near ptr loc_445230
mov ecx, dword ptr [esp + 048h]
xor edx, edx
mov dh, byte ptr [ecx + gaGangColoursR]
push offset aCodegw3
push 2
mov dl, byte ptr [ecx + gaGangColoursG]
movzx ecx, byte ptr [ecx + gaGangColoursB]
shl edx, 8
or edx, ecx
mov ecx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
shl edx, 8
or edx, 0FFh
mov esi, edx
mov edx, dword ptr [eax + 0460h]
push esi
push edx
call near ptr _CPool_CPed__handleOf
push eax
push 2
call near ptr _ZN6CRadar13SetEntityBlipE9eBlipTypeij12eBlipDisplayPc
mov edi, eax
push 3
push edi
call near ptr _ZN6CRadar15ChangeBlipScaleEii
push esi
push edi
call near ptr _ZN6CRadar16ChangeBlipColourEij
mov eax, dword ptr ds:[GangVehicle]
mov eax, dword ptr [eax + 0460h]
mov ecx, dword ptr [eax + 0474h]
add esp, 024h
or ecx, 02000h
mov dword ptr [eax + 0474h], ecx
loc_44537f:
mov al, 1
jmp short loc_445398
loc_445383:
push 0
push eax
call near ptr _ZN10CStreaming12RequestModelEii
push 0
push esi
call near ptr _ZN10CStreaming12RequestModelEii
add esp, 010h
loc_445396:
xor al, al
loc_445398:
mov ecx, dword ptr [esp + 0D0h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0CCh
ret
db 08Dh,049h,00h ; lea ecx, [ecx]
jpt_444946:
dd offset loc_44494d
dd offset loc_444964
dd offset loc_444978
dd offset loc_444990
dd offset loc_4449ac
dd offset loc_4449c2
nop
nop
nop
nop
.text ends
end
