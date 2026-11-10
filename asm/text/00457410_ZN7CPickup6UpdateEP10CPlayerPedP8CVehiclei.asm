.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AudioEngine:byte
extern CEntity__updateRwMatrix:near
extern CHud__HelpMessageShown:near
extern CPad__GetLastTouched:near
extern _ZNK10CPlaceable10GetHeadingEv:near
extern CPlaceable__SetPositionVector:near
extern CVector__Add:near
extern CVector__Scale_0:near
extern MI_PICKUP_BODYARMOUR:byte
extern MI_PICKUP_BRIBE:byte
extern MI_PICKUP_CAMERA:byte
extern MI_PICKUP_HEALTH:byte
extern MI_PICKUP_KILLFRENZY:byte
extern MI_PICKUP_PROPERTY:byte
extern MI_PICKUP_PROPERTY_FORSALE:byte
extern MI_PICKUP_SAVEGAME:byte
extern TheText:byte
extern _Z13FindPlayerPedi:near
extern _Z15FindPlayerCoorsi:near
extern _Z17FindPlayerVehicleib:near
extern _ZN10CExplosion12AddExplosionEP7CEntityS1_14eExplosionType7CVectorjhfh:near
extern _ZN10CGameLogic20f2PlayerStartHeadingE:byte
extern _ZN10CGameLogic23vec2PlayerStartLocationE:byte
extern _ZN10CPlayerPed16GetPadFromPlayerEv:near
extern _ZN10CPlayerPed21CanPlayerStartMissionEv:near
extern _ZN10CPlayerPed23DoesPlayerWantNewWeaponE11eWeaponTypeb:near
extern _ZN11CTheScripts18IsPlayerOnAMissionEv:near
extern _ZN11CWaterLevel13GetWaterLevelEfffPfbP7CVector:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN12CAudioEngine24ReportFrontendAudioEventEiff:near
extern _ZN13CLocalisation10KillFrenzyEv:near
extern _ZN4CHud14SetHelpMessageEPcbbb:near
extern _ZN4CHud19m_Wants_To_Draw_HudE:byte
extern _ZN4CPad10StartShakeEshj:near
extern _ZN4CPad6GetPadEi:near
extern _ZN4CPad9GetTargetEv:near
extern _ZN4CPed13GetWeaponSlotE11eWeaponType:near
extern _ZN4CPed17GiveDelayedWeaponE11eWeaponTypej:near
extern _ZN4CPed3SayEtjfhhh:near
extern _ZN5CText3GetEPKc:near
extern _ZN6CPools15ms_pVehiclePoolE:byte
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld13PlayerInFocusE:byte
extern _ZN6CWorld3AddEP7CEntity:near
extern _ZN7CDarkel13FrenzyOnGoingEv:near
extern _ZN7CEntity13UpdateRwFrameEv:near
extern _ZN7CPickup19GiveUsAPickUpObjectEPP7CObjecti:near
extern _ZN7CPickup21ExtractAmmoFromPickupEP10CPlayerPed:near
extern _ZN7CPickup22FindStringForTextIndexEi:near
extern _ZN7CPickup6RemoveEv:near
extern _ZN7CWeapon6ReloadEP4CPed:near
extern _ZN8CPickups14WeaponForModelEi:near
extern _ZN8CPickups18DisplayHelpMessageE:byte
extern _ZN8CPickups29GivePlayerGoodiesWithPickUpMIEti:near
extern _ZN9CMessages20InsertNumberInStringEPciiiiiiS0_:near
extern _ZNK16CPedIntelligence14GetTaskJetPackEv:near
extern _ZNK4CPed7IsAliveEv:near
extern __ftol2:near
extern _mi2player:byte
extern MI_PICKUP_2P_KILLFRENZY:byte
extern aProp_1:byte
extern aProp_2:byte
extern aPu_2pln:byte
extern aPu_cf1:byte
extern aPu_cf3:byte
extern aPu_cf4:byte
extern dummy_454920:near
extern fZero:byte
extern gGxtString:byte
extern sub_454b70:near
extern sub_454cf0:near
extern sub_4554c0:near
extern sub_6d84d0:near
extern unk_858628:byte
extern unk_85862c:byte
extern unk_858c48:byte
extern unk_858c54:byte
extern unk_858c58:byte
extern unk_858c80:byte
extern unk_858ca0:byte
extern unk_858cc4:byte
extern unk_858cc8:byte
extern unk_858fb0:byte
extern unk_859bb4:byte
extern unk_859bb8:byte
extern unk_8a5f50:byte
extern unk_8e4cd0:byte
extern unk_96a9b0:byte
extern unk_96a9b4:byte
extern unk_978618:byte
extern unk_97861c:byte
extern unk_978620:byte
extern unk_97d640:byte
extern unk_97d644:byte
extern unk_97d660:byte
extern unk_97d664:byte
extern unk_97d668:byte
extern unk_b7ce50:byte
extern unk_b7cee7:byte
extern unk_b7cee8:byte
public _ZN7CPickup6UpdateEP10CPlayerPedP8CVehiclei
public loc_45748a
public loc_45749b
public loc_457557
public loc_457561
public loc_457579
public loc_45759c
public loc_45759e
public loc_4575c8
public loc_457637
public loc_457644
public loc_457650
public loc_457667
public loc_45766a
public loc_45768e
public loc_45769b
public loc_4576a7
public loc_4576aa
public loc_4576c7
public loc_4576db
public loc_4576e8
public loc_4576ef
public loc_4576fb
public loc_4576fe
public loc_457704
public loc_457723
public loc_457733
public loc_457736
public loc_457744
public loc_457755
public loc_45775f
public loc_45776c
public loc_457775
public loc_457778
public loc_457784
public loc_457787
public loc_4577ae
public loc_4577c3
public loc_4577e4
public loc_4577f7
public loc_457821
public loc_457837
public loc_45783a
public loc_457857
public loc_45786b
public loc_457878
public loc_45787f
public loc_45788b
public loc_45788e
public loc_457894
public loc_4578b2
public loc_4578bd
public loc_4578c9
public loc_4578cc
public loc_4578dd
public loc_4578e8
public loc_4578f5
public loc_4578fe
public loc_457905
public loc_457912
public loc_45791b
public loc_457922
public loc_45792e
public loc_457931
public loc_457953
public loc_457964
public loc_457969
public loc_457985
public loc_4579b6
public loc_457a56
public loc_457acd
public loc_457afb
public loc_457b10
public loc_457b26
public loc_457b67
public loc_457b74
public loc_457b81
public loc_457b8c
public loc_457b9f
public loc_457baf
public loc_457bb3
public loc_457bc1
public loc_457bde
public loc_457c39
public loc_457c76
public loc_457c99
public loc_457cc3
public loc_457cd2
public loc_457cd4
public loc_457cdf
public loc_457d1e
public loc_457d44
public loc_457d63
public loc_457d75
public loc_457db3
public loc_457de3
public loc_457e49
public loc_457e5a
public loc_457e5c
public loc_457e77
public loc_457e8a
public loc_457e9d
public loc_457ea3
public loc_457eda
public loc_457f2e
public loc_457f31
public loc_457f5c
public loc_457f64
public loc_457f6a
public loc_457f6d
public loc_457f82
public loc_457fc0
public loc_457fd5
public loc_457fdd
public loc_457fde
public loc_45800e
public loc_458043
public loc_458054
public loc_45809e
public loc_4580d1
public loc_458105
public loc_458123
public loc_458181
public loc_4581a2
public loc_4581ba
public loc_4581fd
public loc_458204
public loc_458292
public loc_4582b8
public loc_4582ce
public loc_4582e7
public loc_4582f4
public loc_458300
public loc_458303
public loc_458338
public loc_458378
public loc_458388
public loc_45839d
public loc_4583bc
public loc_4583c4
public loc_4583f3
public loc_458400
public loc_45840c
public loc_45840f
public loc_45842d
public loc_458431
public loc_45844c
public loc_45844f
public loc_458489
public loc_4584c9
public loc_458500
public loc_45852a
public loc_458537
public loc_458543
public loc_458546
public loc_45856c
public loc_45857c
public loc_458594
public loc_4585b6
public loc_458647
public loc_458681
public loc_4586a9
public loc_4586b6
public loc_4586c2
public loc_4586c5
public loc_4586f3
public loc_4586fd
public loc_45871e
public loc_458740
public loc_458807
public loc_458809
public loc_458839
public loc_45883b
public loc_45884c
public loc_45885c
public loc_45887c
public loc_458894
.text segment byte public use32 'CODE'
_ZN7CPickup6UpdateEP10CPlayerPedP8CVehiclei:
sub esp, 050h
push ebx
push ebp
mov ebx, ecx
mov eax, dword ptr [ebx + 4]
test eax, eax
lea ebp, [ebx + 4]
push esi
push edi
mov dword ptr [esp + 014h], ebx
mov byte ptr [esp + 013h], 0
je short loc_45749b
movsx ecx, word ptr [ebx + 010h]
movsx edx, word ptr [ebx + 012h]
mov dword ptr [esp + 024h], ecx
movsx ecx, word ptr [ebx + 014h]
fild dword ptr [esp + 024h]
mov dword ptr [esp + 024h], edx
fmul dword ptr ds:[unk_858c48]
fild dword ptr [esp + 024h]
mov dword ptr [esp + 024h], ecx
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 034h]
fild dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 038h]
je short loc_45748a
fstp dword ptr [ecx + 030h]
mov edx, dword ptr [eax + 014h]
mov ecx, dword ptr [esp + 034h]
mov dword ptr [edx + 034h], ecx
mov edx, dword ptr [eax + 014h]
mov eax, dword ptr [esp + 038h]
mov dword ptr [edx + 038h], eax
jmp short loc_45749b
loc_45748a:
mov ecx, dword ptr [esp + 034h]
fstp dword ptr [eax + 4]
mov edx, dword ptr [esp + 038h]
mov dword ptr [eax + 8], ecx
mov dword ptr [eax + 0Ch], edx
loc_45749b:
cmp byte ptr [ebx + 01Ch], 010h
jne near ptr loc_45759e
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov ecx, dword ptr [ebx + 0Ch]
movsx edx, word ptr [ebx + 014h]
mov esi, eax
mov dword ptr [ebx + 0Ch], eax
movsx eax, word ptr [ebx + 010h]
mov dword ptr [esp + 024h], eax
sub esi, ecx
fild dword ptr [esp + 024h]
movsx ecx, word ptr [ebx + 012h]
fmul dword ptr ds:[unk_858c48]
mov dword ptr [esp + 024h], ecx
lea eax, [esp + 024h]
push -1
fstp dword ptr [esp + 034h]
push eax
fild dword ptr [esp + 02Ch]
mov dword ptr [esp + 02Ch], edx
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 03Ch]
fild dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_858c48]
fstp dword ptr [esp + 040h]
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [eax]
fsub dword ptr [esp + 038h]
add esp, 8
fld dword ptr [eax + 4]
fsub dword ptr [esp + 034h]
fld dword ptr [eax + 8]
fsub dword ptr [esp + 038h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fsqrt
fstp st(3)
fstp st(0)
fstp st(0)
fcomp dword ptr ds:[unk_85862c]
fnstsw ax
test ah, 041h
jne short loc_457561
movzx ecx, word ptr [ebx + 016h]
imul ecx, esi
test ecx, ecx
mov dword ptr [esp + 024h], ecx
fild dword ptr [esp + 024h]
jge short loc_457557
fadd dword ptr ds:[unk_858c54]
loc_457557:
fmul dword ptr ds:[unk_859bb8]
fadd dword ptr [ebx]
fstp dword ptr [ebx]
loc_457561:
fild dword ptr [ebx + 8]
fld dword ptr [ebx]
fst dword ptr [esp + 024h]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_457579
fstp st(0)
fld dword ptr [esp + 024h]
loc_457579:
mov esi, dword ptr [ebp]
fst dword ptr [ebx]
test esi, esi
je short loc_45759c
fcom dword ptr ds:[unk_85862c]
fnstsw ax
test ah, 5
jp near ptr loc_457650
mov word ptr [esi + 013Eh], 0
loc_45759c:
fstp st(0)
loc_45759e:
test byte ptr [ebx + 01Dh], 1
db 0Fh,085h,098h,011h,00h,00h ; jne 0x458740
cmp dword ptr [ebp], 0
jne short loc_4575c8
push -1
push ebp
mov ecx, ebx
call near ptr _ZN7CPickup19GiveUsAPickUpObjectEPP7CObjecti
mov eax, dword ptr [ebp]
test eax, eax
je short loc_4575c8
push eax
call near ptr _ZN6CWorld3AddEP7CEntity
add esp, 4
loc_4575c8:
mov edx, dword ptr [ebp]
test edx, edx
db 0Fh,084h,068h,012h,00h,00h ; je 0x45883b
mov al, byte ptr [ebx + 01Ch]
cmp al, 9
db 0Fh,084h,0DAh,0Ch,00h,00h ; je 0x4582b8
cmp al, 0Ah
db 0Fh,084h,0D2h,0Ch,00h,00h ; je 0x4582b8
cmp al, 0Bh
db 0Fh,084h,0CAh,0Ch,00h,00h ; je 0x4582b8
cmp al, 0Ch
db 0Fh,084h,0C2h,0Ch,00h,00h ; je 0x4582b8
cmp al, 0Dh
db 0Fh,084h,0BAh,0Ch,00h,00h ; je 0x4582b8
cmp al, 0Eh
db 0Fh,084h,0B2h,0Ch,00h,00h ; je 0x4582b8
movsx eax, word ptr [edx + 022h]
movzx ecx, word ptr ds:[MI_PICKUP_BRIBE]
cmp eax, ecx
mov edi, dword ptr [esp + 068h]
mov esi, dword ptr [esp + 064h]
mov byte ptr [esp + 012h], 0
jne near ptr loc_4577ae
test edi, edi
je short loc_45768e
mov eax, dword ptr [edx + 014h]
test eax, eax
lea esi, [eax + 030h]
jne short loc_457637
lea esi, [edx + 4]
loc_457637:
mov eax, dword ptr [edx + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_457644
lea ecx, [edx + 4]
loc_457644:
mov eax, dword ptr [edx + 014h]
test eax, eax
je short loc_457667
add eax, 030h
jmp short loc_45766a
loc_457650:
fmul dword ptr ds:[unk_858cc4]
call near ptr __ftol2
mov word ptr [esi + 013Eh], ax
jmp near ptr loc_45759e
loc_457667:
lea eax, [edx + 4]
loc_45766a:
mov edx, dword ptr [esi + 8]
mov ecx, dword ptr [ecx + 4]
push 040000000h
push edx
mov edx, dword ptr [eax]
push ecx
push edx
mov ecx, edi
call near ptr sub_6d84d0
test al, al
je near ptr loc_457969
jmp near ptr loc_457964
loc_45768e:
mov ebp, dword ptr [esi + 014h]
test ebp, ebp
lea ecx, [ebp + 030h]
jne short loc_45769b
lea ecx, [esi + 4]
loc_45769b:
mov eax, dword ptr [edx + 014h]
test eax, eax
je short loc_4576a7
add eax, 030h
jmp short loc_4576aa
loc_4576a7:
lea eax, [edx + 4]
loc_4576aa:
fld dword ptr [ecx + 8]
lea ecx, [ebp + 030h]
fsub dword ptr [eax + 8]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_4576e8
test ebp, ebp
jne short loc_4576c7
lea ecx, [esi + 4]
loc_4576c7:
mov eax, dword ptr [edx + 014h]
test eax, eax
je short loc_4576db
fld dword ptr [ecx + 8]
add eax, 030h
fsub dword ptr [eax + 8]
fchs
jmp short loc_457704
loc_4576db:
fld dword ptr [ecx + 8]
lea eax, [edx + 4]
fsub dword ptr [eax + 8]
fchs
jmp short loc_457704
loc_4576e8:
test ebp, ebp
jne short loc_4576ef
lea ecx, [esi + 4]
loc_4576ef:
mov eax, dword ptr [edx + 014h]
test eax, eax
je short loc_4576fb
add eax, 030h
jmp short loc_4576fe
loc_4576fb:
lea eax, [edx + 4]
loc_4576fe:
fld dword ptr [ecx + 8]
fsub dword ptr [eax + 8]
loc_457704:
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 5
jp near ptr loc_457969
test ebp, ebp
mov ecx, dword ptr [esp + 064h]
lea eax, [ebp + 030h]
jne short loc_457723
lea eax, [ecx + 4]
loc_457723:
mov dword ptr [esp + 01Ch], eax
mov eax, dword ptr [edx + 014h]
test eax, eax
je short loc_457733
add eax, 030h
jmp short loc_457736
loc_457733:
lea eax, [edx + 4]
loc_457736:
test ebp, ebp
mov dword ptr [esp + 020h], eax
lea eax, [ebp + 030h]
jne short loc_457744
lea eax, [ecx + 4]
loc_457744:
mov dword ptr [esp + 024h], eax
mov eax, dword ptr [edx + 014h]
test eax, eax
lea ebx, [eax + 030h]
jne short loc_457755
lea ebx, [edx + 4]
loc_457755:
test ebp, ebp
lea edi, [ebp + 030h]
jne short loc_45775f
lea edi, [ecx + 4]
loc_45775f:
mov eax, dword ptr [edx + 014h]
test eax, eax
lea esi, [eax + 030h]
jne short loc_45776c
lea esi, [edx + 4]
loc_45776c:
test ebp, ebp
je short loc_457775
lea ecx, [ebp + 030h]
jmp short loc_457778
loc_457775:
add ecx, 4
loc_457778:
mov eax, dword ptr [edx + 014h]
test eax, eax
je short loc_457784
add eax, 030h
jmp short loc_457787
loc_457784:
lea eax, [edx + 4]
loc_457787:
fld dword ptr [ecx + 4]
mov ecx, dword ptr [esp + 01Ch]
fsub dword ptr [eax + 4]
mov edx, dword ptr [esp + 020h]
fld dword ptr [edi + 4]
mov eax, dword ptr [esp + 024h]
fsub dword ptr [esi + 4]
fmulp st(1), st(0)
fld dword ptr [ecx]
fsub dword ptr [edx]
fld dword ptr [eax]
fsub dword ptr [ebx]
jmp near ptr loc_457953
loc_4577ae:
movzx ecx, word ptr ds:[MI_PICKUP_CAMERA]
cmp eax, ecx
jne short loc_4577c3
mov byte ptr [esp + 012h], 0
jmp near ptr loc_457969
loc_4577c3:
movzx edx, word ptr ds:[MI_PICKUP_SAVEGAME]
cmp eax, edx
je short loc_4577e4
movzx ecx, word ptr ds:[MI_PICKUP_2P_KILLFRENZY]
cmp eax, ecx
je short loc_4577e4
movzx edx, word ptr ds:[_mi2player]
cmp eax, edx
jne short loc_4577f7
loc_4577e4:
mov ecx, esi
call near ptr _ZN10CPlayerPed21CanPlayerStartMissionEv
test al, al
je near ptr loc_457969
mov edi, dword ptr [esp + 068h]
loc_4577f7:
test edi, edi
jne near ptr loc_457969
mov ecx, dword ptr [esp + 064h]
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je near ptr loc_457969
mov esi, dword ptr [esp + 064h]
mov ebp, dword ptr [esi + 014h]
test ebp, ebp
lea edx, [ebp + 030h]
jne short loc_457821
lea edx, [esi + 4]
loc_457821:
mov eax, dword ptr [esp + 014h]
mov ecx, dword ptr [eax + 4]
add eax, 4
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_457837
add eax, 030h
jmp short loc_45783a
loc_457837:
lea eax, [ecx + 4]
loc_45783a:
fld dword ptr [edx + 8]
lea edx, [ebp + 030h]
fsub dword ptr [eax + 8]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_457878
test ebp, ebp
jne short loc_457857
lea edx, [esi + 4]
loc_457857:
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_45786b
fld dword ptr [edx + 8]
add eax, 030h
fsub dword ptr [eax + 8]
fchs
jmp short loc_457894
loc_45786b:
fld dword ptr [edx + 8]
lea eax, [ecx + 4]
fsub dword ptr [eax + 8]
fchs
jmp short loc_457894
loc_457878:
test ebp, ebp
jne short loc_45787f
lea edx, [esi + 4]
loc_45787f:
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_45788b
add eax, 030h
jmp short loc_45788e
loc_45788b:
lea eax, [ecx + 4]
loc_45788e:
fld dword ptr [edx + 8]
fsub dword ptr [eax + 8]
loc_457894:
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 5
jp near ptr loc_457969
test ebp, ebp
je short loc_4578b2
lea eax, [ebp + 030h]
mov dword ptr [esp + 020h], eax
jmp short loc_4578bd
loc_4578b2:
mov edx, dword ptr [esp + 064h]
add edx, 4
mov dword ptr [esp + 020h], edx
loc_4578bd:
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_4578c9
add eax, 030h
jmp short loc_4578cc
loc_4578c9:
lea eax, [ecx + 4]
loc_4578cc:
test ebp, ebp
mov dword ptr [esp + 01Ch], eax
je short loc_4578dd
lea edx, [ebp + 030h]
mov dword ptr [esp + 024h], edx
jmp short loc_4578e8
loc_4578dd:
mov eax, dword ptr [esp + 064h]
add eax, 4
mov dword ptr [esp + 024h], eax
loc_4578e8:
mov eax, dword ptr [ecx + 014h]
test eax, eax
lea ebx, [eax + 030h]
jne short loc_4578f5
lea ebx, [ecx + 4]
loc_4578f5:
test ebp, ebp
je short loc_4578fe
lea edi, [ebp + 030h]
jmp short loc_457905
loc_4578fe:
mov edi, dword ptr [esp + 064h]
add edi, 4
loc_457905:
mov eax, dword ptr [ecx + 014h]
test eax, eax
lea esi, [eax + 030h]
jne short loc_457912
lea esi, [ecx + 4]
loc_457912:
test ebp, ebp
je short loc_45791b
lea edx, [ebp + 030h]
jmp short loc_457922
loc_45791b:
mov edx, dword ptr [esp + 064h]
add edx, 4
loc_457922:
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_45792e
add eax, 030h
jmp short loc_457931
loc_45792e:
lea eax, [ecx + 4]
loc_457931:
fld dword ptr [edx + 4]
mov ecx, dword ptr [esp + 024h]
fsub dword ptr [eax + 4]
mov edx, dword ptr [esp + 020h]
fld dword ptr [edi + 4]
mov eax, dword ptr [esp + 01Ch]
fsub dword ptr [esi + 4]
fmulp st(1), st(0)
fld dword ptr [ecx]
fsub dword ptr [ebx]
fld dword ptr [edx]
fsub dword ptr [eax]
loc_457953:
fmulp st(1), st(0)
faddp st(1), st(0)
fcomp dword ptr ds:[unk_859bb4]
fnstsw ax
test ah, 5
jp short loc_457969
loc_457964:
mov byte ptr [esp + 012h], 1
loc_457969:
mov edi, dword ptr [esp + 014h]
mov ecx, dword ptr [edi + 4]
mov eax, dword ptr [ecx + 0140h]
add edi, 4
test eax, 02000000h
je short loc_457985
mov byte ptr [esp + 012h], 0
loc_457985:
mov esi, dword ptr [esp + 064h]
mov ecx, esi
call near ptr _ZN10CPlayerPed16GetPadFromPlayerEv
test eax, eax
mov ebx, 0172h
je short loc_4579b6
mov ecx, esi
call near ptr _ZN10CPlayerPed16GetPadFromPlayerEv
cmp word ptr [eax + 010Eh], 0
je short loc_4579b6
mov edx, dword ptr [edi]
cmp word ptr [edx + 022h], bx
db 0Fh,084h,047h,0Dh,00h,00h ; je 0x4586fd
loc_4579b6:
mov al, byte ptr [esp + 012h]
test al, al
db 0Fh,084h,03Bh,0Dh,00h,00h ; je 0x4586fd
mov esi, dword ptr [esp + 014h]
mov al, byte ptr [esi + 01Ch]
cmp al, 6
db 0Fh,084h,0Dh,02h,00h,00h ; je 0x457bde
cmp al, 8
db 0Fh,084h,05h,02h,00h,00h ; je 0x457bde
cmp al, 9
db 0Fh,084h,0FDh,01h,00h,00h ; je 0x457bde
cmp al, 0Ah
db 0Fh,084h,0F5h,01h,00h,00h ; je 0x457bde
cmp al, 0Bh
db 0Fh,084h,0EDh,01h,00h,00h ; je 0x457bde
cmp al, 0Dh
db 0Fh,084h,0E5h,01h,00h,00h ; je 0x457bde
cmp al, 0Eh
db 0Fh,084h,0DDh,01h,00h,00h ; je 0x457bde
cmp al, 010h
db 0Fh,084h,0D5h,01h,00h,00h ; je 0x457bde
cmp al, 011h
db 0Fh,084h,0CDh,01h,00h,00h ; je 0x457bde
cmp al, 012h
db 0Fh,084h,0C5h,01h,00h,00h ; je 0x457bde
cmp al, 013h
db 0Fh,084h,0BDh,01h,00h,00h ; je 0x457bde
mov eax, dword ptr [esi + 4]
movsx ecx, word ptr [eax + 022h]
push ecx
call near ptr _ZN8CPickups14WeaponForModelEi
mov edi, eax
add esp, 4
test edi, edi
db 0Fh,08Ch,0A3h,01h,00h,00h ; jl 0x457bde
cmp edi, 02Fh
db 0Fh,08Dh,09Ah,01h,00h,00h ; jge 0x457bde
call near ptr _ZN7CDarkel13FrenzyOnGoingEv
test al, al
je short loc_457a56
and byte ptr [esi + 01Dh], 0FBh
db 0E9h,0A7h,0Ch,00h,00h ; jmp 0x4586fd
loc_457a56:
test edi, edi
db 0Fh,084h,080h,01h,00h,00h ; je 0x457bde
push 1
push edi
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov esi, dword ptr [eax + 014h]
mov eax, dword ptr [esp + 06Ch]
mov edx, esi
imul edx, edx, 01Ch
lea ecx, [edx + eax*1]
mov eax, dword ptr [ecx + 05A0h]
lea ebp, [ecx + 05A0h]
add esp, 8
cmp eax, edi
db 0Fh,084h,052h,01h,00h,00h ; je 0x457bde
mov edx, dword ptr [esp + 014h]
add edx, 4
mov edx, dword ptr [edx]
movsx edx, word ptr [edx + 022h]
lea edx, [edx + edx*4]
cmp byte ptr [edx*4 + unk_8e4cd0], 1
db 0Fh,085h,053h,0Ch,00h,00h ; jne 0x4586fd
test eax, eax
db 0Fh,084h,0E7h,01h,00h,00h ; je 0x457c99
mov eax, dword ptr [ecx + 05ACh]
test eax, eax
jne short loc_457acd
push esi
call near ptr dummy_454920
add esp, 4
test al, al
db 0Fh,084h,0CCh,01h,00h,00h ; je 0x457c99
loc_457acd:
push esi
mov dword ptr ds:[unk_97d640], 6
call near ptr dummy_454920
mov esi, dword ptr [esp + 018h]
add esp, 4
test al, al
je short loc_457b10
mov al, byte ptr [esi + 01Ch]
cmp al, 4
je short loc_457afb
cmp al, 3
je short loc_457afb
cmp al, 2
je short loc_457afb
cmp al, 016h
jne short loc_457b10
loc_457afb:
mov eax, dword ptr [esp + 064h]
push eax
mov ecx, esi
call near ptr _ZN7CPickup21ExtractAmmoFromPickupEP10CPlayerPed
push 0
mov ecx, ebp
call near ptr _ZN7CWeapon6ReloadEP4CPed
loc_457b10:
push edi
call near ptr sub_4554c0
add esp, 4
test al, al
jne short loc_457b26
mov byte ptr [esp + 012h], al
db 0E9h,08Dh,00h,00h,00h ; jmp 0x457bb3
loc_457b26:
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad9GetTargetEv
test al, al
db 075h,078h ; jne 0x457bb3
mov al, byte ptr ds:[_ZN8CPickups18DisplayHelpMessageE]
test al, al
db 074h,06Fh ; je 0x457bb3
test byte ptr [esi + 01Dh], 4
db 075h,069h ; jne 0x457bb3
push 0
call near ptr _ZN4CPad6GetPadEi
movzx eax, word ptr [eax + 010Ah]
add esp, 4
cmp eax, 3
db 077h,03Fh ; ja 0x457b9f
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x45884c]
dd offset loc_45884c
loc_457b67:
push 0
push 0
push 0
push offset aPu_cf1
jmp short loc_457b8c
loc_457b74:
push 0
push 0
push 0
push offset aPu_cf3
jmp short loc_457b8c
loc_457b81:
push 0
push 0
push 0
push offset aPu_cf4
loc_457b8c:
mov ecx, offset TheText
call near ptr _ZN5CText3GetEPKc
push eax
call near ptr _ZN4CHud14SetHelpMessageEPcbbb
add esp, 010h
loc_457b9f:
mov al, byte ptr ds:[_ZN8CPickups18DisplayHelpMessageE]
test al, al
jbe short loc_457baf
dec al
mov byte ptr ds:[_ZN8CPickups18DisplayHelpMessageE], al
loc_457baf:
or byte ptr [esi + 01Dh], 4
loc_457bb3:
mov eax, dword ptr ds:[unk_97d644]
test eax, eax
jne short loc_457bc1
mov byte ptr [esp + 012h], 0
loc_457bc1:
mov ecx, dword ptr [esp + 064h]
mov edx, dword ptr [ecx + 0480h]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
sub eax, dword ptr [edx + 06Ch]
cmp eax, 05DCh
db 0Fh,082h,01Fh,0Bh,00h,00h ; jb 0x4586fd
loc_457bde:
mov al, byte ptr [esp + 012h]
test al, al
db 0Fh,084h,013h,0Bh,00h,00h ; je 0x4586fd
mov eax, dword ptr [esp + 014h]
mov ecx, dword ptr [eax + 4]
movsx ecx, word ptr [ecx + 022h]
movzx edx, word ptr ds:[MI_PICKUP_BODYARMOUR]
mov edi, dword ptr [esp + 06Ch]
add eax, 4
cmp ecx, edx
jne short loc_457c39
mov eax, edi
imul eax, eax, 0190h
movzx edx, byte ptr [eax + unk_b7cee8]
mov eax, dword ptr [esp + 064h]
mov dword ptr [esp + 06Ch], edx
fild dword ptr [esp + 06Ch]
fsub dword ptr ds:[unk_858cc4]
fcomp dword ptr [eax + 0548h]
fnstsw ax
test ah, 5
db 0Fh,08Bh,0C4h,0Ah,00h,00h ; jnp 0x4586fd
loc_457c39:
movzx edx, word ptr ds:[MI_PICKUP_HEALTH]
cmp ecx, edx
jne short loc_457c76
mov eax, edi
imul eax, eax, 0190h
movzx edx, byte ptr [eax + unk_b7cee7]
mov eax, dword ptr [esp + 064h]
mov dword ptr [esp + 06Ch], edx
fild dword ptr [esp + 06Ch]
fsub dword ptr ds:[unk_858cc4]
fcomp dword ptr [eax + 0540h]
fnstsw ax
test ah, 5
db 0Fh,08Bh,087h,0Ah,00h,00h ; jnp 0x4586fd
loc_457c76:
movzx edx, word ptr ds:[MI_PICKUP_BRIBE]
cmp ecx, edx
jne short loc_457cdf
push 0
call near ptr _Z13FindPlayerPedi
mov eax, dword ptr [eax + 0480h]
add esp, 4
test eax, eax
je short loc_457cd2
mov eax, dword ptr [eax]
jmp short loc_457cd4
loc_457c99:
mov ecx, dword ptr [esp + 064h]
mov edx, dword ptr [ecx + 0480h]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
sub eax, dword ptr [edx + 06Ch]
cmp eax, 05DCh
jb short loc_457cc3
push edi
call near ptr sub_4554c0
add esp, 4
test al, al
jne near ptr loc_457bde
loc_457cc3:
mov dword ptr ds:[unk_97d640], 6
db 0E9h,02Bh,0Ah,00h,00h ; jmp 0x4586fd
loc_457cd2:
xor eax, eax
loc_457cd4:
mov ecx, dword ptr [eax + 02Ch]
test ecx, ecx
db 0Fh,084h,01Eh,0Ah,00h,00h ; je 0x4586fd
loc_457cdf:
mov eax, dword ptr [esp + 014h]
movzx edx, word ptr ds:[MI_PICKUP_KILLFRENZY]
add eax, 4
mov eax, dword ptr [eax]
movsx ecx, word ptr [eax + 022h]
cmp ecx, edx
jne short loc_457d1e
call near ptr _ZN11CTheScripts18IsPlayerOnAMissionEv
test al, al
db 0Fh,085h,0F9h,09h,00h,00h ; jne 0x4586fd
call near ptr _ZN7CDarkel13FrenzyOnGoingEv
test al, al
db 0Fh,085h,0ECh,09h,00h,00h ; jne 0x4586fd
call near ptr _ZN13CLocalisation10KillFrenzyEv
test al, al
db 0Fh,084h,0DFh,09h,00h,00h ; je 0x4586fd
loc_457d1e:
mov eax, dword ptr [esp + 014h]
add eax, 4
mov eax, dword ptr [eax]
cmp word ptr [eax + 022h], bx
jne short loc_457d44
mov ecx, dword ptr [esp + 064h]
mov ecx, dword ptr [ecx + 047Ch]
call near ptr _ZNK16CPedIntelligence14GetTaskJetPackEv
test eax, eax
db 0Fh,085h,0B9h,09h,00h,00h ; jne 0x4586fd
loc_457d44:
mov eax, dword ptr [esp + 014h]
mov cl, byte ptr [eax + 01Ch]
cmp cl, 010h
jne short loc_457d63
fld dword ptr [eax]
fcomp dword ptr ds:[unk_85862c]
fnstsw ax
test ah, 5
db 0Fh,08Bh,09Ah,09h,00h,00h ; jnp 0x4586fd
loc_457d63:
cmp cl, 015h
jne short loc_457d75
call near ptr _ZN11CTheScripts18IsPlayerOnAMissionEv
test al, al
db 0Fh,085h,088h,09h,00h,00h ; jne 0x4586fd
loc_457d75:
mov ebx, dword ptr [esp + 014h]
mov edx, dword ptr [ebx + 4]
movsx eax, word ptr [edx + 022h]
movzx ecx, word ptr ds:[MI_PICKUP_PROPERTY]
cmp eax, ecx
je short loc_457db3
movzx edx, word ptr ds:[MI_PICKUP_PROPERTY_FORSALE]
cmp eax, edx
je short loc_457db3
cmp byte ptr [ebx + 01Ch], 015h
je short loc_457db3
push 0
push 064h
push 078h
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad10StartShakeEshj
loc_457db3:
mov eax, dword ptr [ebx + 4]
movsx ecx, word ptr [eax + 022h]
push ecx
call near ptr _ZN8CPickups14WeaponForModelEi
mov esi, eax
movzx eax, byte ptr [ebx + 01Ch]
add eax, -2
add esp, 4
cmp eax, 014h
db 0Fh,087h,028h,09h,00h,00h ; ja 0x4586fd
db 0Fh,0B6h,090h ; movzx edx, byte ptr [eax + 0x45887c]
dd offset loc_45887c
db 0FFh,024h,095h ; jmp dword ptr [edx*4 + 0x45885c]
dd offset loc_45885c
loc_457de3:
mov ebx, dword ptr [esp + 014h]
mov eax, dword ptr [ebx + 4]
xor ecx, ecx
mov cx, word ptr [eax + 022h]
push edi
push ecx
call near ptr _ZN8CPickups29GivePlayerGoodiesWithPickUpMIEti
add esp, 8
test al, al
jne near ptr loc_457e9d
mov ecx, dword ptr [esp + 064h]
push 0
push esi
call near ptr _ZN10CPlayerPed23DoesPlayerWantNewWeaponE11eWeaponTypeb
test al, al
db 0Fh,084h,0E7h,08h,00h,00h ; je 0x4586fd
test esi, esi
je near ptr loc_457eda
mov eax, dword ptr [ebx + 8]
test eax, eax
mov ebp, dword ptr [esp + 064h]
mov ecx, ebp
je short loc_457e49
push eax
push esi
call near ptr _ZN4CPed17GiveDelayedWeaponE11eWeaponTypej
mov edi, dword ptr [ebp + 0480h]
push 0
mov ecx, ebp
call near ptr _ZN4CPed13GetWeaponSlotE11eWeaponType
movsx edx, byte ptr [edi + 020h]
cmp edx, eax
jmp short loc_457e77
loc_457e49:
test byte ptr [ebx + 01Dh], 2
jne short loc_457e5a
movzx eax, word ptr [esi*2 + unk_8a5f50]
push eax
jmp short loc_457e5c
loc_457e5a:
push 0
loc_457e5c:
push esi
call near ptr _ZN4CPed17GiveDelayedWeaponE11eWeaponTypej
mov edi, dword ptr [ebp + 0480h]
push 0
mov ecx, ebp
call near ptr _ZN4CPed13GetWeaponSlotE11eWeaponType
movsx ecx, byte ptr [edi + 020h]
cmp ecx, eax
loc_457e77:
jne short loc_457e8a
mov edi, dword ptr [ebp + 0480h]
mov ecx, ebp
push esi
call near ptr _ZN4CPed13GetWeaponSlotE11eWeaponType
mov byte ptr [edi + 020h], al
loc_457e8a:
push 03F800000h
push 0
push 6
mov ecx, offset AudioEngine
call near ptr _ZN12CAudioEngine24ReportFrontendAudioEventEiff
loc_457e9d:
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
loc_457ea3:
movzx eax, byte ptr [ebx + 01Ch]
sub eax, 2
je near ptr loc_457f64
sub eax, 0Dh
jne near ptr loc_457f6d
mov eax, dword ptr [ebx + 4]
movsx edx, word ptr [eax + 022h]
movzx eax, word ptr ds:[MI_PICKUP_BRIBE]
cmp edx, eax
jne near ptr loc_457f5c
add ecx, 0493E0h
jmp near ptr loc_457f6a
loc_457eda:
mov edx, dword ptr [ebx + 4]
movsx eax, word ptr [edx + 022h]
movzx ecx, word ptr ds:[MI_PICKUP_CAMERA]
cmp eax, ecx
jne short loc_457e9d
mov eax, dword ptr [esp + 068h]
test eax, eax
je short loc_457e9d
push 03F800000h
push 0
push 0Bh
mov ecx, offset AudioEngine
call near ptr _ZN12CAudioEngine24ReportFrontendAudioEventEiff
push 0
push -1
mov byte ptr ds:[unk_978620], 1
call near ptr _Z17FindPlayerVehicleib
mov dword ptr ds:[unk_97861c], eax
mov eax, dword ptr [ebx + 4]
mov ecx, dword ptr [eax + 014h]
add esp, 8
test ecx, ecx
je short loc_457f2e
lea eax, [ecx + 030h]
jmp short loc_457f31
loc_457f2e:
add eax, 4
loc_457f31:
mov edx, dword ptr [eax]
mov dword ptr ds:[unk_97d660], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr ds:[unk_97d664], ecx
mov edx, dword ptr [eax + 8]
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr ds:[unk_97d668], edx
mov dword ptr ds:[unk_978618], ecx
jmp near ptr loc_457ea3
loc_457f5c:
add ecx, 057E40h
jmp short loc_457f6a
loc_457f64:
add ecx, 07530h
loc_457f6a:
mov dword ptr [ebx + 0Ch], ecx
loc_457f6d:
mov ecx, ebx
mov byte ptr [esp + 013h], 1
call near ptr sub_454cf0
or byte ptr [ebx + 01Dh], 1
db 0E9h,07Bh,07h,00h,00h ; jmp 0x4586fd
loc_457f82:
mov ebx, dword ptr [esp + 014h]
mov ecx, dword ptr [ebx + 4]
xor edx, edx
mov dx, word ptr [ecx + 022h]
push edi
push edx
call near ptr _ZN8CPickups29GivePlayerGoodiesWithPickUpMIEti
add esp, 8
test al, al
jne near ptr loc_458043
mov ebp, dword ptr [esp + 064h]
push 0
push esi
mov ecx, ebp
call near ptr _ZN10CPlayerPed23DoesPlayerWantNewWeaponE11eWeaponTypeb
test al, al
jne short loc_457fc0
push ebp
mov ecx, ebx
call near ptr _ZN7CPickup21ExtractAmmoFromPickupEP10CPlayerPed
db 0E9h,03Dh,07h,00h,00h ; jmp 0x4586fd
loc_457fc0:
test esi, esi
je short loc_45800e
mov eax, dword ptr [ebx + 8]
test eax, eax
jne short loc_457fdd
test byte ptr [ebx + 01Dh], 2
je short loc_457fd5
push 0
jmp short loc_457fde
loc_457fd5:
movzx eax, word ptr [esi*2 + unk_8a5f50]
loc_457fdd:
push eax
loc_457fde:
mov ecx, ebp
push esi
call near ptr _ZN4CPed17GiveDelayedWeaponE11eWeaponTypej
mov edi, dword ptr [ebp + 0480h]
push 0
mov ecx, ebp
call near ptr _ZN4CPed13GetWeaponSlotE11eWeaponType
movsx ecx, byte ptr [edi + 020h]
cmp ecx, eax
jne short loc_45800e
mov edi, dword ptr [ebp + 0480h]
push esi
mov ecx, ebp
call near ptr _ZN4CPed13GetWeaponSlotE11eWeaponType
mov byte ptr [edi + 020h], al
loc_45800e:
mov edx, dword ptr [ebx + 4]
movsx eax, word ptr [edx + 022h]
movzx ecx, word ptr ds:[MI_PICKUP_SAVEGAME]
cmp eax, ecx
je short loc_458043
push 0
push 0
push 1
push 0
call near ptr _ZN4CHud14SetHelpMessageEPcbbb
add esp, 010h
push 03F800000h
push 0
push 6
mov ecx, offset AudioEngine
call near ptr _ZN12CAudioEngine24ReportFrontendAudioEventEiff
loc_458043:
mov ecx, ebx
mov byte ptr [esp + 013h], 1
call near ptr _ZN7CPickup6RemoveEv
db 0E9h,0A9h,06h,00h,00h ; jmp 0x4586fd
loc_458054:
mov ecx, dword ptr [esp + 014h]
mov edx, dword ptr [ecx + 8]
add dword ptr ds:[unk_b7ce50], edx
mov byte ptr [esp + 013h], 1
call near ptr _ZN7CPickup6RemoveEv
push 03F800000h
push 0
push 7
mov ecx, offset AudioEngine
call near ptr _ZN12CAudioEngine24ReportFrontendAudioEventEiff
mov ecx, dword ptr [esp + 064h]
push 0
push 0
push 0
push 03F800000h
push 0
push 0ACh
call near ptr _ZN4CPed3SayEtjfhhh
db 0E9h,05Fh,06h,00h,00h ; jmp 0x4586fd
loc_45809e:
imul edi, edi, 0190h
fild dword ptr [edi + unk_b7ce50]
lea esi, [edi + unk_b7ce50]
mov edi, dword ptr [esp + 014h]
fadd dword ptr [edi]
call near ptr __ftol2
push 03F800000h
push 0
mov dword ptr [esi], eax
mov dword ptr [edi], 0
push 7
db 0E9h,022h,06h,00h,00h ; jmp 0x4586f3
loc_4580d1:
mov eax, dword ptr [esp + 014h]
movzx eax, byte ptr [eax + 01Dh]
test al, 4
db 0Fh,085h,01Ch,06h,00h,00h ; jne 0x4586fd
mov ecx, dword ptr [esp + 014h]
or al, 4
push 0
mov byte ptr [ecx + 01Dh], al
push 0
push 0
shr eax, 4
and eax, 7
push eax
call near ptr _ZN7CPickup22FindStringForTextIndexEi
add esp, 4
push eax
jmp near ptr loc_4581a2
loc_458105:
mov esi, dword ptr [esp + 014h]
xor edx, edx
mov dl, byte ptr [esi + 01Dh]
shr edx, 4
and edx, 7
push edx
call near ptr _ZN7CPickup22FindStringForTextIndexEi
lea edx, [esp + 028h]
add esp, 4
sub edx, eax
loc_458123:
mov cl, byte ptr [eax]
mov byte ptr [edx + eax*1], cl
inc eax
test cl, cl
jne short loc_458123
lea eax, [esp + 024h]
push eax
call near ptr sub_454b70
mov ecx, dword ptr [esi + 8]
add esp, 4
push offset gGxtString
push 0
push 0
push 0
push 0
push 0
push ecx
lea edx, [esp + 040h]
push edx
mov ecx, offset TheText
call near ptr _ZN5CText3GetEPKc
push eax
call near ptr _ZN9CMessages20InsertNumberInStringEPciiiiiiS0_
add esp, 020h
call near ptr CHud__HelpMessageShown
test al, al
jne short loc_458181
push 0
push 0
push 0
push offset gGxtString
call near ptr _ZN4CHud14SetHelpMessageEPcbbb
add esp, 010h
loc_458181:
mov eax, dword ptr ds:[unk_97d644]
test eax, eax
db 0Fh,084h,06Fh,05h,00h,00h ; je 0x4586fd
call near ptr _ZN11CTheScripts18IsPlayerOnAMissionEv
test al, al
push 0
push 0
push 1
je short loc_4581ba
push offset aProp_2
loc_4581a2:
mov ecx, offset TheText
call near ptr _ZN5CText3GetEPKc
push eax
call near ptr _ZN4CHud14SetHelpMessageEPcbbb
add esp, 010h
db 0E9h,043h,05h,00h,00h ; jmp 0x4586fd
loc_4581ba:
movzx ecx, byte ptr ds:[_ZN6CWorld13PlayerInFocusE]
mov esi, dword ptr [esp + 020h]
imul ecx, ecx, 0190h
mov eax, dword ptr [ecx + unk_b7ce50]
mov edx, dword ptr [esi + 8]
cmp eax, edx
lea ecx, [ecx + unk_b7ce50]
jl short loc_4581fd
sub eax, edx
push 0
mov dword ptr [ecx], eax
call near ptr _ZN4CHud14SetHelpMessageEPcbbb
add esp, 010h
mov ecx, esi
mov byte ptr [esp + 013h], 1
call near ptr _ZN7CPickup6RemoveEv
db 0E9h,00h,05h,00h,00h ; jmp 0x4586fd
loc_4581fd:
push offset aProp_1
jmp short loc_4581a2
loc_458204:
push 1
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr CPad__GetLastTouched
cmp eax, 01F4h
jae short loc_458292
push 03F800000h
push 0
push 7
mov ecx, offset AudioEngine
mov byte ptr ds:[_ZN4CHud19m_Wants_To_Draw_HudE], 1
call near ptr _ZN12CAudioEngine24ReportFrontendAudioEventEiff
mov ecx, dword ptr [esp + 014h]
mov byte ptr [esp + 013h], 1
call near ptr _ZN7CPickup6RemoveEv
push 0
push 0
push 1
push 0
call near ptr _ZN4CHud14SetHelpMessageEPcbbb
lea eax, [esp + 040h]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
mov ecx, dword ptr [eax]
mov dword ptr ds:[_ZN10CGameLogic23vec2PlayerStartLocationE], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr ds:[unk_96a9b0], edx
mov eax, dword ptr [eax + 8]
push -1
mov dword ptr ds:[unk_96a9b4], eax
call near ptr _Z13FindPlayerPedi
add esp, 01Ch
mov ecx, eax
call near ptr _ZNK10CPlaceable10GetHeadingEv
fstp dword ptr ds:[_ZN10CGameLogic20f2PlayerStartHeadingE]
db 0E9h,06Bh,04h,00h,00h ; jmp 0x4586fd
loc_458292:
mov ecx, dword ptr [esp + 014h]
mov al, byte ptr [ecx + 01Dh]
test al, 4
db 0Fh,085h,05Ch,04h,00h,00h ; jne 0x4586fd
push 1
push 0
or al, 4
mov edx, ecx
push 1
mov byte ptr [edx + 01Dh], al
push offset aPu_2pln
jmp near ptr loc_4581a2
loc_4582b8:
movzx eax, al
add eax, -9
cmp eax, 5
db 0Fh,087h,036h,04h,00h,00h ; ja 0x4586fd
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x458894]
dd offset loc_458894
loc_4582ce:
mov ecx, dword ptr [esp + 068h]
test ecx, ecx
je near ptr loc_4586fd
mov eax, dword ptr [edx + 014h]
test eax, eax
lea edi, [eax + 030h]
jne short loc_4582e7
lea edi, [edx + 4]
loc_4582e7:
mov eax, dword ptr [edx + 014h]
test eax, eax
lea esi, [eax + 030h]
jne short loc_4582f4
lea esi, [edx + 4]
loc_4582f4:
mov eax, dword ptr [edx + 014h]
test eax, eax
je short loc_458300
add eax, 030h
jmp short loc_458303
loc_458300:
lea eax, [edx + 4]
loc_458303:
mov edx, dword ptr [edi + 8]
mov eax, dword ptr [eax]
push 040000000h
push edx
mov edx, dword ptr [esi + 4]
push edx
push eax
call near ptr sub_6d84d0
test al, al
jne near ptr loc_4586fd
mov byte ptr [ebx + 01Ch], 0Ah
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, 02710h
mov dword ptr [ebx + 0Ch], ecx
jmp near ptr loc_4586fd
loc_458338:
mov edx, dword ptr [edx + 014h]
fld dword ptr [edx + 038h]
push 0
fadd dword ptr ds:[unk_858c80]
push 1
lea eax, [esp + 020h]
push eax
push ecx
mov ecx, dword ptr [edx + 034h]
fstp dword ptr [esp]
mov edx, dword ptr [edx + 030h]
push ecx
push edx
call near ptr _ZN11CWaterLevel13GetWaterLevelEfffPfbP7CVector
add esp, 018h
test al, al
je short loc_458378
fld dword ptr [esp + 018h]
mov eax, dword ptr [ebp]
fadd dword ptr ds:[unk_858cc8]
mov ecx, dword ptr [eax + 014h]
fstp dword ptr [ecx + 038h]
loc_458378:
mov ecx, dword ptr [ebp]
call near ptr CEntity__updateRwMatrix
mov ecx, dword ptr [ebp]
call near ptr _ZN7CEntity13UpdateRwFrameEv
loc_458388:
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
cmp edx, dword ptr [ebx + 0Ch]
mov byte ptr [esp + 064h], 0
jbe short loc_45839d
mov byte ptr [esp + 064h], 1
loc_45839d:
mov ecx, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
mov ebp, dword ptr [ecx + 8]
test ebp, ebp
mov dword ptr [esp + 068h], ecx
je near ptr loc_458431
mov eax, ebp
imul eax, eax, 0A18h
jmp short loc_4583c4
loc_4583bc:
mov eax, dword ptr [esp + 06Ch]
mov ecx, dword ptr [esp + 068h]
loc_4583c4:
sub eax, 0A18h
dec ebp
mov dword ptr [esp + 06Ch], eax
mov eax, dword ptr [ecx + 4]
cmp byte ptr [eax + ebp*1], 0
js short loc_45842d
mov ecx, dword ptr [esp + 068h]
mov ecx, dword ptr [ecx]
add ecx, dword ptr [esp + 06Ch]
je short loc_45842d
mov eax, dword ptr [ebx + 4]
mov edx, dword ptr [eax + 014h]
test edx, edx
lea edi, [edx + 030h]
jne short loc_4583f3
lea edi, [eax + 4]
loc_4583f3:
mov edx, dword ptr [eax + 014h]
test edx, edx
lea esi, [edx + 030h]
jne short loc_458400
lea esi, [eax + 4]
loc_458400:
mov edx, dword ptr [eax + 014h]
test edx, edx
je short loc_45840c
lea eax, [edx + 030h]
jmp short loc_45840f
loc_45840c:
add eax, 4
loc_45840f:
mov edx, dword ptr [edi + 8]
mov eax, dword ptr [eax]
push 03FC00000h
push edx
mov edx, dword ptr [esi + 4]
push edx
push eax
call near ptr sub_6d84d0
test al, al
je short loc_45842d
mov byte ptr [esp + 064h], 1
loc_45842d:
test ebp, ebp
jne short loc_4583bc
loc_458431:
mov al, byte ptr [esp + 064h]
test al, al
je near ptr loc_4586fd
mov eax, dword ptr [ebx + 4]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_45844c
lea eax, [ecx + 030h]
jmp short loc_45844f
loc_45844c:
add eax, 4
loc_45844f:
mov edx, dword ptr [eax]
push 0
push 0BF800000h
push 1
push 0
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
push 8
mov dword ptr [ecx + 4], edx
push 0
push 0
mov dword ptr [ecx + 8], eax
call near ptr _ZN10CExplosion12AddExplosionEP7CEntityS1_14eExplosionType7CVectorjhfh
add esp, 028h
mov ecx, ebx
call near ptr _ZN7CPickup6RemoveEv
jmp near ptr loc_4586fd
loc_458489:
mov edx, dword ptr [edx + 014h]
fld dword ptr [edx + 038h]
mov eax, dword ptr [edx + 034h]
fadd dword ptr ds:[unk_858c80]
push 0
push 1
lea ecx, [esp + 020h]
push ecx
push ecx
mov ecx, dword ptr [edx + 030h]
fstp dword ptr [esp]
push eax
push ecx
call near ptr _ZN11CWaterLevel13GetWaterLevelEfffPfbP7CVector
add esp, 018h
test al, al
je short loc_4584c9
fld dword ptr [esp + 018h]
mov edx, dword ptr [ebp]
fadd dword ptr ds:[unk_858cc8]
mov eax, dword ptr [edx + 014h]
fstp dword ptr [eax + 038h]
loc_4584c9:
mov ecx, dword ptr [ebp]
call near ptr CEntity__updateRwMatrix
mov ecx, dword ptr [ebp]
call near ptr _ZN7CEntity13UpdateRwFrameEv
mov eax, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
mov ebp, dword ptr [eax + 8]
test ebp, ebp
mov dword ptr [esp + 068h], eax
mov byte ptr [esp + 064h], 0
je near ptr loc_45857c
mov edx, ebp
imul edx, edx, 0A18h
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_458500:
mov ecx, dword ptr [eax + 4]
dec ebp
sub edx, 0A18h
test byte ptr [ecx + ebp*1], 080h
mov dword ptr [esp + 06Ch], edx
jne short loc_45856c
mov ecx, dword ptr [eax]
add ecx, edx
je short loc_45856c
mov eax, dword ptr [ebx + 4]
mov edx, dword ptr [eax + 014h]
test edx, edx
lea edi, [edx + 030h]
jne short loc_45852a
lea edi, [eax + 4]
loc_45852a:
mov edx, dword ptr [eax + 014h]
test edx, edx
lea esi, [edx + 030h]
jne short loc_458537
lea esi, [eax + 4]
loc_458537:
mov edx, dword ptr [eax + 014h]
test edx, edx
je short loc_458543
lea eax, [edx + 030h]
jmp short loc_458546
loc_458543:
add eax, 4
loc_458546:
mov edx, dword ptr [edi + 8]
mov eax, dword ptr [eax]
push 040000000h
push edx
mov edx, dword ptr [esi + 4]
push edx
push eax
call near ptr sub_6d84d0
mov edx, dword ptr [esp + 06Ch]
test al, al
mov eax, dword ptr [esp + 068h]
je short loc_45856c
mov byte ptr [esp + 064h], 1
loc_45856c:
test ebp, ebp
jne short loc_458500
mov al, byte ptr [esp + 064h]
test al, al
jne near ptr loc_4586fd
loc_45857c:
mov byte ptr [ebx + 01Ch], 0Ch
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, 02710h
mov dword ptr [ebx + 0Ch], ecx
jmp near ptr loc_4586fd
loc_458594:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_858c58]
fsubr dword ptr [edx + 04Ch]
fstp dword ptr [edx + 04Ch]
mov esi, dword ptr [ebp]
mov eax, dword ptr [esi + 014h]
test eax, eax
lea edi, [eax + 030h]
jne short loc_4585b6
lea edi, [esi + 4]
loc_4585b6:
mov edx, dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
push edx
lea eax, [esi + 044h]
push eax
lea ecx, [esp + 038h]
push ecx
call near ptr CVector__Scale_0
push eax
lea edx, [esp + 034h]
push edi
push edx
call near ptr CVector__Add
add esp, 018h
push eax
mov ecx, esi
call near ptr CPlaceable__SetPositionVector
mov ecx, dword ptr [ebp]
call near ptr CEntity__updateRwMatrix
mov ecx, dword ptr [ebp]
call near ptr _ZN7CEntity13UpdateRwFrameEv
mov eax, dword ptr [ebp]
mov eax, dword ptr [eax + 014h]
fld dword ptr [eax + 038h]
mov edx, dword ptr [eax + 034h]
fadd dword ptr ds:[unk_858c80]
mov eax, dword ptr [eax + 030h]
push 0
push 1
lea ecx, [esp + 020h]
push ecx
push ecx
fstp dword ptr [esp]
push edx
push eax
call near ptr _ZN11CWaterLevel13GetWaterLevelEfffPfbP7CVector
add esp, 018h
test al, al
je near ptr loc_4586fd
mov ecx, dword ptr [ebp]
fld dword ptr [esp + 018h]
mov edx, dword ptr [ecx + 014h]
fcomp dword ptr [edx + 038h]
fnstsw ax
test ah, 1
jne near ptr loc_4586fd
mov byte ptr [ebx + 01Ch], 0Eh
jmp near ptr loc_4586fd
loc_458647:
mov edx, dword ptr [edx + 014h]
fld dword ptr [edx + 038h]
push 0
fadd dword ptr ds:[unk_858c80]
push 1
lea eax, [esp + 020h]
push eax
push ecx
mov ecx, dword ptr [edx + 034h]
fstp dword ptr [esp]
mov edx, dword ptr [edx + 030h]
push ecx
push edx
call near ptr _ZN11CWaterLevel13GetWaterLevelEfffPfbP7CVector
add esp, 018h
test al, al
je short loc_458681
mov eax, dword ptr [ebp]
mov ecx, dword ptr [eax + 014h]
mov edx, dword ptr [esp + 018h]
mov dword ptr [ecx + 038h], edx
loc_458681:
mov ecx, dword ptr [ebp]
call near ptr CEntity__updateRwMatrix
mov ecx, dword ptr [ebp]
call near ptr _ZN7CEntity13UpdateRwFrameEv
mov ecx, dword ptr [esp + 068h]
test ecx, ecx
je short loc_4586fd
mov eax, dword ptr [ebp]
mov edx, dword ptr [eax + 014h]
test edx, edx
lea edi, [edx + 030h]
jne short loc_4586a9
lea edi, [eax + 4]
loc_4586a9:
mov edx, dword ptr [eax + 014h]
test edx, edx
lea esi, [edx + 030h]
jne short loc_4586b6
lea esi, [eax + 4]
loc_4586b6:
mov edx, dword ptr [eax + 014h]
test edx, edx
je short loc_4586c2
lea eax, [edx + 030h]
jmp short loc_4586c5
loc_4586c2:
add eax, 4
loc_4586c5:
mov edx, dword ptr [edi + 8]
mov eax, dword ptr [eax]
push 040000000h
push edx
mov edx, dword ptr [esi + 4]
push edx
push eax
call near ptr sub_6d84d0
test al, al
je short loc_4586fd
mov ecx, ebx
call near ptr _ZN7CPickup6RemoveEv
push 03F800000h
push 0
mov byte ptr [esp + 01Bh], 1
push 0Ch
loc_4586f3:
mov ecx, offset AudioEngine
call near ptr _ZN12CAudioEngine24ReportFrontendAudioEventEiff
loc_4586fd:
mov ecx, dword ptr [esp + 014h]
test byte ptr [ecx + 01Dh], 1
jne near ptr loc_45883b
mov al, byte ptr [ecx + 01Ch]
cmp al, 4
je short loc_45871e
cmp al, 5
je short loc_45871e
cmp al, 8
jne near ptr loc_45883b
loc_45871e:
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
cmp edx, dword ptr [ecx + 0Ch]
jbe near ptr loc_45883b
call near ptr _ZN7CPickup6RemoveEv
mov al, byte ptr [esp + 013h]
pop edi
pop esi
pop ebp
pop ebx
add esp, 050h
ret 0Ch
loc_458740:
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
cmp eax, dword ptr [ebx + 0Ch]
jbe near ptr loc_45883b
movsx ecx, word ptr [ebx + 010h]
movsx edx, word ptr [ebx + 012h]
mov dword ptr [esp + 064h], ecx
lea eax, [esp + 030h]
push -1
fild dword ptr [esp + 068h]
mov dword ptr [esp + 068h], edx
push eax
fmul dword ptr ds:[unk_858c48]
fst dword ptr [esp + 02Ch]
fstp dword ptr [esp + 074h]
fild dword ptr [esp + 06Ch]
fmul dword ptr ds:[unk_858c48]
fst dword ptr [esp + 070h]
fstp dword ptr [esp + 06Ch]
call near ptr _Z15FindPlayerCoorsi
lea ecx, [esp + 044h]
push -1
push ecx
mov esi, eax
call near ptr _Z15FindPlayerCoorsi
lea edx, [esp + 058h]
push -1
push edx
mov edi, eax
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [eax + 4]
fsub dword ptr [esp + 07Ch]
lea eax, [esp + 06Ch]
push -1
push eax
fstp dword ptr [esp + 084h]
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [eax + 4]
fsub dword ptr [esp + 088h]
add esp, 020h
fmul dword ptr [esp + 064h]
fld dword ptr [edi]
fsub dword ptr [esp + 06Ch]
fld dword ptr [esi]
fsub dword ptr [esp + 024h]
fmulp st(1), st(0)
faddp st(1), st(0)
fcom dword ptr ds:[unk_858628]
fnstsw ax
test ah, 041h
je short loc_458807
cmp byte ptr [ebx + 01Ch], 1
jne short loc_458839
fcomp dword ptr ds:[unk_858fb0]
fnstsw ax
test ah, 041h
jne short loc_45883b
jmp short loc_458809
loc_458807:
fstp st(0)
loc_458809:
push -1
push ebp
mov ecx, ebx
call near ptr _ZN7CPickup19GiveUsAPickUpObjectEPP7CObjecti
mov eax, dword ptr [ebp]
test eax, eax
je short loc_45883b
push eax
call near ptr _ZN6CWorld3AddEP7CEntity
mov al, byte ptr [ebx + 01Dh]
add esp, 4
and al, 0FEh
mov byte ptr [ebx + 01Dh], al
mov al, byte ptr [esp + 013h]
pop edi
pop esi
pop ebp
pop ebx
add esp, 050h
ret 0Ch
loc_458839:
fstp st(0)
loc_45883b:
mov al, byte ptr [esp + 013h]
pop edi
pop esi
pop ebp
pop ebx
add esp, 050h
ret 0Ch
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_45884c:
dd offset loc_457b67
dd offset loc_457b67
dd offset loc_457b74
dd offset loc_457b81
loc_45885c:
dd offset loc_457de3
dd offset loc_457f82
dd offset loc_458054
dd offset loc_45809e
dd offset loc_4580d1
dd offset loc_458105
dd offset loc_458204
dd offset loc_4586fd
loc_45887c:
db 00h,01h,01h,01h,07h,07h,02h,07h,07h,07h,07h,07h,07h,00h,03h,04h
db 05h,02h,07h,06h,01h,08Dh,049h,00h
loc_458894:
dd offset loc_4582ce
dd offset loc_458388
dd offset loc_458489
dd offset loc_458338
dd offset loc_458594
dd offset loc_458647
db 090h,090h,090h,090h
.text ends
end
