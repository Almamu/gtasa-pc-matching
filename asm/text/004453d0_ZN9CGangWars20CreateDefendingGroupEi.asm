.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CPathFind__FindNthNodeClosestToCoors:near
extern CPathNode__GetCoors:near
extern GangColorsBlue:byte
extern GangColorsGreen:byte
extern GangColorsRed:byte
extern GangPedsGrp:byte
extern MI_PICKUP_BODYARMOUR:byte
extern MI_PICKUP_HEALTH:byte
extern PctTerritoriesOwnedsBeforeWar:byte
extern ThePaths:byte
extern _Z13FindPlayerPedi:near
extern _Z15FindPlayerCoorsi:near
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN11CAutomobile19PlaceOnRoadProperlyEv:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN12CCivilianPedC2E8ePedTypej:near
extern _ZN13CAcquaintance17SetAsAcquaintanceEij:near
extern _ZN19CEventScriptCommandC2EiP5CTaskb:near
extern _ZN19CEventScriptCommandD2Ev:near
extern _ZN25CTaskComplexKillPedOnFootC2EP4CPedijjji:near
extern _ZN4CPed16SetCharCreatedByEh:near
extern _ZN4CPed16SetCurrentWeaponE11eWeaponType:near
extern _ZN4CPed17GiveDelayedWeaponE11eWeaponTypej:near
extern _ZN4CPednwEj:near
extern _ZN5CTasknwEj:near
extern _ZN6CPools11ms_pPedPoolE:byte
extern _ZN6CRadar13SetEntityBlipE9eBlipTypeij12eBlipDisplayPc:near
extern _ZN6CRadar15ChangeBlipScaleEii:near
extern _ZN6CRadar16ChangeBlipColourEij:near
extern _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity:near
extern _ZN6CWorld3AddEP7CEntity:near
extern _ZN7CMatrix14SetRotateZOnlyEf:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CCarCtrl18CreateCarForScriptEi7CVectorh:near
extern _ZN8CPedType10GetPedFlagEi:near
extern _ZN8CPickups14GenerateNewOneE7CVectorjhjjbPc:near
extern _ZN8CVehicle19SetVehicleCreatedByEi:near
extern _ZN9CGangWars13PointOfAttackE:byte
extern _ZN9CGangWars24PedStreamedInForThisGangEi:near
extern _ZN9CGangWars28PickStreamedInPedForThisGangEiPi:near
extern _ZN9CGangWars5Gang1E:byte
extern _ZN9CPathFind22FindNodeClosestToCoorsE7CVectorhfbbbbb:near
extern __ftol2:near
extern _eh_handler_4453d0:near
extern _rand:near
extern _twoPi:byte
extern aCodegw3:byte
extern fOne:byte
extern sub_44dd10:near
extern sub_614490:near
extern unk_85862c:byte
extern unk_858a10:byte
extern unk_858b34:byte
extern unk_858b3c:byte
extern unk_858b90:byte
extern unk_858c48:byte
extern unk_858c7c:byte
extern unk_858ca0:byte
extern unk_858cc8:byte
extern unk_858ee8:byte
extern unk_858f34:byte
extern unk_858fe8:byte
extern unk_85991c:byte
extern unk_8e4cd0:byte
extern unk_96abcc:byte
extern unk_96abd0:byte
extern unk_96f854:byte
extern unk_c0f358:byte
public _ZN9CGangWars20CreateDefendingGroupEi
public loc_44541e
public loc_445433
public loc_445540
public loc_44563f
public loc_445667
public loc_44567c
public loc_4456a3
public loc_4456aa
public loc_4456f1
public loc_4456f3
public loc_445768
public loc_445774
public loc_445786
public loc_445798
public loc_4457aa
public loc_4457ba
public def_44576D
public loc_445859
public loc_445866
public loc_445870
public loc_445a2c
public loc_445ade
public jpt_44576D
.text segment byte public use32 'CODE'
_ZN9CGangWars20CreateDefendingGroupEi:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_4453d0
push eax
mov dword ptr fs:[0], esp
sub esp, 05Ch
push ebx
push ebp
push esi
mov esi, dword ptr ds:[_ZN9CGangWars5Gang1E]
push edi
push esi
call near ptr _ZN9CGangWars24PedStreamedInForThisGangEi
add esp, 4
test al, al
jne short loc_445433
lea eax, [esi + esi*2]
mov ecx, dword ptr [eax*4 + GangPedsGrp]
imul ecx, ecx, 02Ah
movzx edx, word ptr [ecx + unk_c0f358]
push 8
push edx
call near ptr _ZN10CStreaming12RequestModelEii
add esp, 8
loc_44541e:
xor al, al
mov ecx, dword ptr [esp + 06Ch]
mov dword ptr fs:[0], ecx
pop edi
pop esi
pop ebp
pop ebx
add esp, 068h
ret
loc_445433:
mov eax, dword ptr ds:[unk_96abcc]
push eax
push eax
mov eax, dword ptr ds:[_ZN9CGangWars13PointOfAttackE]
push eax
push eax
mov ecx, offset ThePaths
call near ptr sub_44dd10
test al, al
je short loc_44541e
mov ecx, dword ptr ds:[_ZN9CGangWars13PointOfAttackE]
mov edx, dword ptr ds:[unk_96abcc]
push 1
push 0
push 0
push 0
push 0
push 043C80000h
push 0
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr ds:[unk_96abd0]
mov dword ptr [eax + 4], edx
lea edx, [esp + 048h]
mov dword ptr [eax + 8], ecx
push edx
mov ecx, offset ThePaths
call near ptr _ZN9CPathFind22FindNodeClosestToCoorsE7CVectorhfbbbbb
mov eax, dword ptr [eax]
db 066h,03Dh,0FFh,0FFh ; cmp ax, 0xffff
mov dword ptr [esp + 018h], eax
je short loc_44541e
lea ecx, [esp + 048h]
push ecx
mov ecx, eax
shr ecx, 010h
imul ecx, ecx, 01Ch
movzx edx, ax
add ecx, dword ptr [edx*4 + unk_96f854]
call near ptr CPathNode__GetCoors
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 030h], ecx
or ebp, 0FFFFFFFFh
lea ecx, [esp + 048h]
push ebp
push ecx
mov dword ptr [esp + 03Ch], edx
mov dword ptr [esp + 040h], eax
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [esp + 03Ch]
add esp, 8
fsub dword ptr [eax + 4]
fld dword ptr [esp + 030h]
fsub dword ptr [eax]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fstp st(2)
fstp st(0)
fsqrt
fcomp dword ptr ds:[unk_858a10]
fnstsw ax
test ah, 041h
jne near ptr loc_44541e
fld dword ptr ds:[PctTerritoriesOwnedsBeforeWar]
fmul dword ptr ds:[unk_858ee8]
fadd dword ptr ds:[unk_858cc8]
fmul dword ptr ds:[unk_85862c]
call near ptr __ftol2
mov esi, eax
xor ebx, ebx
test esi, esi
mov dword ptr [esp + 018h], esi
mov dword ptr [esp + 014h], ebx
db 0Fh,08Eh,02Ch,03h,00h,00h ; jle 0x445866
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_445540:
mov eax, dword ptr ds:[_ZN9CGangWars5Gang1E]
lea edx, [esp + 020h]
push edx
push eax
call near ptr _ZN9CGangWars28PickStreamedInPedForThisGangEiPi
add esp, 8
test al, al
db 0Fh,084h,0FEh,02h,00h,00h ; je 0x445859
mov ecx, dword ptr [esp + 030h]
mov edx, dword ptr [esp + 034h]
mov eax, dword ptr [esp + 038h]
mov dword ptr [esp + 024h], ecx
mov dword ptr [esp + 028h], edx
mov dword ptr [esp + 02Ch], eax
call near ptr _rand
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858c7c]
fild dword ptr [esp + 014h]
fmul dword ptr ds:[_twoPi]
fidiv dword ptr [esp + 018h]
fst dword ptr [esp + 014h]
fsin
fxch st(1)
fmul dword ptr ds:[unk_858b3c]
fadd dword ptr ds:[unk_858ca0]
fmulp st(1), st(0)
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 024h]
call near ptr _rand
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 024h]
xor esi, esi
fmul dword ptr ds:[unk_858c7c]
push esi
fld dword ptr [esp + 018h]
push esi
fcos
push ecx
fxch st(1)
fmul dword ptr ds:[unk_858b3c]
fadd dword ptr ds:[unk_858ca0]
fmulp st(1), st(0)
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 034h]
fld dword ptr [esp + 038h]
fadd dword ptr ds:[unk_858ca0]
fstp dword ptr [esp]
push ecx
push edx
call near ptr _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity
fadd dword ptr ds:[fOne]
push 079Ch
fstp dword ptr [esp + 044h]
call near ptr _ZN4CPednwEj
add esp, 018h
mov dword ptr [esp + 01Ch], eax
cmp eax, esi
mov dword ptr [esp + 074h], esi
je short loc_44563f
mov ecx, dword ptr [esp + 020h]
mov edx, dword ptr ds:[_ZN9CGangWars5Gang1E]
push ecx
add edx, 7
push edx
mov ecx, eax
call near ptr _ZN12CCivilianPedC2E8ePedTypej
mov esi, eax
loc_44563f:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov dword ptr [esp + 074h], ebp
je short loc_445667
mov ecx, dword ptr [esp + 024h]
mov dword ptr [eax + 030h], ecx
mov edx, dword ptr [esi + 014h]
mov eax, dword ptr [esp + 028h]
mov dword ptr [edx + 034h], eax
mov ecx, dword ptr [esi + 014h]
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [ecx + 038h], edx
jmp short loc_44567c
loc_445667:
mov eax, dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 028h]
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [esi + 4], eax
mov dword ptr [esi + 8], ecx
mov dword ptr [esi + 0Ch], edx
loc_44567c:
mov eax, dword ptr [esp + 014h]
mov ecx, eax
mov dword ptr [esi + 055Ch], ecx
mov ecx, dword ptr [esi + 014h]
test ecx, ecx
mov edx, eax
mov dword ptr [esp + 010h], eax
mov dword ptr [esi + 0558h], edx
je short loc_4456a3
push eax
call near ptr _ZN7CMatrix14SetRotateZOnlyEf
jmp short loc_4456aa
loc_4456a3:
mov ecx, dword ptr [esp + 010h]
mov dword ptr [esi + 010h], ecx
loc_4456aa:
push 2
mov ecx, esi
call near ptr _ZN4CPed16SetCharCreatedByEh
push esi
call near ptr _ZN6CWorld3AddEP7CEntity
push 038h
call near ptr _ZN5CTasknwEj
mov edi, eax
add esp, 8
mov dword ptr [esp + 01Ch], edi
test edi, edi
mov dword ptr [esp + 074h], 1
je short loc_4456f1
push 2
push 0
push 0
push 0
push ebp
push ebp
call near ptr _Z13FindPlayerPedi
add esp, 4
push eax
mov ecx, edi
call near ptr _ZN25CTaskComplexKillPedOnFootC2EP4CPedijjji
jmp short loc_4456f3
loc_4456f1:
xor eax, eax
loc_4456f3:
push 0
push eax
push 3
lea ecx, [esp + 060h]
mov dword ptr [esp + 080h], ebp
call near ptr _ZN19CEventScriptCommandC2EiP5CTaskb
mov eax, dword ptr [esi + 047Ch]
push 0
lea edx, [esp + 058h]
push edx
lea ecx, [eax + 068h]
mov dword ptr [esp + 07Ch], 2
call near ptr _ZN11CEventGroup3AddER6CEventb
fld dword ptr ds:[PctTerritoriesOwnedsBeforeWar]
fmul dword ptr ds:[unk_858b34]
fsubr dword ptr ds:[unk_85991c]
call near ptr __ftol2
push 0
mov byte ptr [esi + 071Ah], al
call near ptr _ZN8CPedType10GetPedFlagEi
add esp, 4
push eax
push 4
lea ecx, [esi + 04E0h]
call near ptr _ZN13CAcquaintance17SetAsAcquaintanceEij
mov eax, ebx
and eax, 080000003h
jns short loc_445768
dec eax
or eax, 0FFFFFFFCh
inc eax
loc_445768:
cmp eax, 3
db 077h,054h ; ja 0x4457c1
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x445b20]
dd offset jpt_44576D
loc_445774:
push 01388h
push 016h
mov ecx, esi
call near ptr _ZN4CPed17GiveDelayedWeaponE11eWeaponTypej
push 016h
jmp short loc_4457ba
loc_445786:
push 01388h
push 01Ch
mov ecx, esi
call near ptr _ZN4CPed17GiveDelayedWeaponE11eWeaponTypej
push 01Ch
jmp short loc_4457ba
loc_445798:
push 01388h
push 019h
mov ecx, esi
call near ptr _ZN4CPed17GiveDelayedWeaponE11eWeaponTypej
push 019h
jmp short loc_4457ba
loc_4457aa:
push 01388h
push 01Dh
mov ecx, esi
call near ptr _ZN4CPed17GiveDelayedWeaponE11eWeaponTypej
push 01Dh
loc_4457ba:
mov ecx, esi
call near ptr _ZN4CPed16SetCurrentWeaponE11eWeaponType
def_44576D:
mov edi, dword ptr [esi + 0474h]
xor ecx, ecx
or edi, 03000h
mov dword ptr [esi + 0474h], edi
mov eax, dword ptr ds:[_ZN9CGangWars5Gang1E]
mov ch, byte ptr [eax + GangColorsRed]
movzx edx, byte ptr [eax + GangColorsBlue]
push offset aCodegw3
push 2
mov cl, byte ptr [eax + GangColorsGreen]
mov eax, 041EE7CA7h
shl ecx, 8
or ecx, edx
shl ecx, 8
or ecx, 0FFh
mov edi, ecx
mov ecx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
mov edx, dword ptr [ecx]
mov ecx, dword ptr [ecx + 4]
sub esi, edx
imul esi
sar edx, 9
mov eax, edx
shr eax, 01Fh
add edx, eax
movzx eax, byte ptr [ecx + edx*1]
shl edx, 8
push edi
add eax, edx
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
lea ecx, [esp + 054h]
mov dword ptr [esp + 074h], ebp
call near ptr _ZN19CEventScriptCommandD2Ev
mov esi, dword ptr [esp + 018h]
loc_445859:
inc ebx
cmp ebx, esi
mov dword ptr [esp + 014h], ebx
db 0Fh,08Ch,0DAh,0FCh,0FFh,0FFh ; jl 0x445540
loc_445866:
xor edi, edi
mov bl, 0F7h
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_445870:
mov edx, dword ptr ds:[_ZN9CGangWars13PointOfAttackE]
mov eax, dword ptr ds:[unk_96abcc]
push 0
push 1
push 0
inc edi
push edi
push 0
push 0
push 042C80000h
push 0
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr ds:[unk_96abd0]
mov dword ptr [ecx + 4], eax
lea eax, [esp + 044h]
mov dword ptr [ecx + 8], edx
push eax
mov ecx, offset ThePaths
call near ptr CPathFind__FindNthNodeClosestToCoors
movzx eax, word ptr [esp + 01Ah]
movzx ecx, word ptr [esp + 018h]
imul eax, eax, 01Ch
mov edx, dword ptr [ecx*4 + unk_96f854]
movsx ecx, word ptr [eax + edx*1 + 0Ah]
add eax, edx
movsx edx, word ptr [eax + 8]
mov dword ptr [esp + 020h], edx
movsx edx, word ptr [eax + 0Ch]
fild dword ptr [esp + 020h]
mov dword ptr [esp + 020h], ecx
fmul dword ptr ds:[unk_858c48]
lea eax, [esp + 054h]
push ebp
fstp dword ptr [esp + 028h]
push eax
fild dword ptr [esp + 028h]
mov dword ptr [esp + 028h], edx
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 030h]
fild dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 034h]
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [eax]
fsub dword ptr [esp + 02Ch]
add esp, 8
fld dword ptr [eax + 4]
fsub dword ptr [esp + 028h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr ds:[unk_858fe8]
fnstsw ax
test ah, 041h
jne near ptr loc_445a2c
mov ecx, dword ptr ds:[_ZN9CGangWars5Gang1E]
push ecx
call near ptr sub_614490
mov esi, eax
add esp, 4
test esi, esi
jl near ptr loc_445a2c
lea edx, [esi + esi*4]
cmp byte ptr [edx*4 + unk_8e4cd0], 1
jne near ptr loc_445a2c
fld dword ptr [esp + 028h]
lea ecx, [esp + 03Ch]
fsub dword ptr [esp + 034h]
mov dword ptr [esp + 044h], 0
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 024h]
fstp dword ptr [esp + 040h]
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [esp + 024h]
mov edx, dword ptr [esp + 028h]
push 0
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [eax + 4], edx
push esi
mov dword ptr [eax + 8], ecx
call near ptr _ZN8CCarCtrl18CreateCarForScriptEi7CVectorh
mov esi, eax
mov edx, dword ptr [esi + 014h]
mov eax, dword ptr [esp + 050h]
add edx, 010h
mov dword ptr [edx], eax
mov ecx, dword ptr [esp + 054h]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [esp + 058h]
mov dword ptr [edx + 8], eax
fld dword ptr [esp + 050h]
mov ecx, dword ptr [esp + 054h]
fchs
mov edx, dword ptr [esi + 014h]
mov eax, ecx
mov dword ptr [esp + 05Ch], ecx
mov dword ptr [edx], eax
fstp dword ptr [esp + 060h]
mov ecx, dword ptr [esp + 060h]
mov dword ptr [edx + 4], ecx
mov dword ptr [esp + 064h], 0
mov eax, dword ptr [esp + 064h]
add esp, 014h
mov ecx, esi
mov dword ptr [edx + 8], eax
call near ptr _ZN11CAutomobile19PlaceOnRoadProperlyEv
mov dl, byte ptr [esi + 0428h]
and dl, bl
push 2
mov ecx, esi
mov byte ptr [esi + 0428h], dl
call near ptr _ZN8CVehicle19SetVehicleCreatedByEi
or byte ptr [esi + 042Dh], 8
loc_445a2c:
cmp edi, 3
jl near ptr loc_445870
mov ecx, dword ptr [esp + 030h]
mov edx, dword ptr [esp + 034h]
mov eax, dword ptr [esp + 038h]
mov dword ptr [esp + 024h], ecx
mov dword ptr [esp + 028h], edx
mov dword ptr [esp + 02Ch], eax
call near ptr _rand
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_858b90]
fadd dword ptr [esp + 030h]
fsub dword ptr ds:[unk_858ca0]
fstp dword ptr [esp + 024h]
call near ptr _rand
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 020h]
mov edi, dword ptr [esp + 024h]
push 0
fmul dword ptr ds:[unk_858c7c]
push 0
push ecx
fmul dword ptr ds:[unk_858b90]
fadd dword ptr [esp + 034h]
fsub dword ptr ds:[unk_858ca0]
fstp dword ptr [esp + 034h]
mov esi, dword ptr [esp + 034h]
fld dword ptr [esp + 038h]
fadd dword ptr ds:[fOne]
fstp dword ptr [esp]
push esi
push edi
call near ptr _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity
fadd dword ptr ds:[unk_858f34]
add esp, 014h
fstp dword ptr [esp + 02Ch]
call near ptr _rand
test al, 1
mov ax, word ptr ds:[MI_PICKUP_HEALTH]
jne short loc_445ade
mov ax, word ptr ds:[MI_PICKUP_BODYARMOUR]
loc_445ade:
push 0
push 0
push 0
push 0
movzx ecx, ax
mov eax, dword ptr [esp + 03Ch]
push 5
push ecx
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], edi
mov dword ptr [edx + 4], esi
mov dword ptr [edx + 8], eax
call near ptr _ZN8CPickups14GenerateNewOneE7CVectorjhjjbPc
mov ecx, dword ptr [esp + 090h]
add esp, 024h
pop edi
pop esi
pop ebp
mov al, 1
mov dword ptr fs:[0], ecx
pop ebx
add esp, 068h
ret
db 08Dh,049h,00h ; lea ecx, [ecx]
jpt_44576D:
dd offset loc_445774
dd offset loc_445786
dd offset loc_445798
dd offset loc_4457aa
.text ends
end
