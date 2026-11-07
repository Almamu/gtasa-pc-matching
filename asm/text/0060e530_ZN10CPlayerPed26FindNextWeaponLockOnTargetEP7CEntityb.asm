.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CObject14CanBeTargettedEv:near
extern _ZN10CGameLogic17IsCoopGameGoingOnEv:near
extern _ZN10CGameLogic29bPlayersCannotTargetEachotherE:byte
extern _ZN10CPedGroups12GetPedsGroupEPK4CPed:near
extern _ZN10CPlayerPed26EvaluateNeighbouringTargetEP7CEntityPS1_Pfffb:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN16CEventGroupEventC2EP4CPedP6CEvent:near
extern _ZN16CEventGroupEventD2Ev:near
extern _ZN16CEventGunAimedAtC2EP4CPed:near
extern _ZN16CEventGunAimedAtD2Ev:near
extern _ZN21CPedGroupIntelligence8AddEventER6CEvent:near
extern _ZN4CPed14GetWeaponSkillEv:near
extern _ZN6CEventnwEj:near
extern _ZN6CPools11ms_pPedPoolE:byte
extern _ZN6CPools14ms_pObjectPoolE:byte
extern _ZN6CPools15ms_pVehiclePoolE:byte
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _ZN7CEntity19CleanUpOldReferenceEPPS_:near
extern _ZN7CWeapon27TargetWeaponRangeMultiplierEP7CEntityS1_:near
extern _ZN8CGeneral11GetATanOfXYEff:near
extern _eh_handler_60e530:near
extern sub_5f7f40:near
extern sub_609f80:near
extern sub_60b550:near
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b6f9ac:byte
extern unk_b6f9b0:byte
public _ZN10CPlayerPed26FindNextWeaponLockOnTargetEP7CEntityb
public loc_60e5ad
public loc_60e5b0
public loc_60e5c2
public loc_60e5cb
public loc_60e5d2
public loc_60e5de
public loc_60e5f4
public loc_60e602
public loc_60e627
public loc_60e644
public loc_60e6a7
public loc_60e6d8
public loc_60e6e1
public loc_60e6fb
public loc_60e6fe
public loc_60e75f
public loc_60e763
public loc_60e76d
public loc_60e771
public loc_60e790
public loc_60e7dc
public loc_60e7df
public loc_60e840
public loc_60e848
public loc_60e850
public loc_60e880
public loc_60e8c3
public loc_60e8c6
public loc_60e927
public loc_60e92f
public loc_60e937
public loc_60e9c1
public loc_60e9c3
public loc_60e9fd
public loc_60ea38
public loc_60ea4e
public loc_60ea6b
public loc_60ea6d
.text segment byte public use32 'CODE'
_ZN10CPlayerPed26FindNextWeaponLockOnTargetEP7CEntityb:
push -1
push offset _eh_handler_60e530
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 040h
push ebx
push ebp
push esi
mov esi, ecx
movsx eax, byte ptr [esi + 0718h]
imul eax, eax, 01Ch
lea eax, [eax + esi*1 + 05A0h]
push edi
mov edi, dword ptr [eax]
call near ptr _ZN4CPed14GetWeaponSkillEv
push eax
push edi
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [esi + 014h]
mov edx, dword ptr [eax + 014h]
mov eax, dword ptr [eax + 010h]
push edx
push eax
mov dword ptr [esp + 028h], ecx
mov dword ptr [esp + 020h], 0
mov dword ptr [esp + 02Ch], 0C61C4000h
call near ptr _ZN8CGeneral11GetATanOfXYEff
fstp st(0)
mov ebp, dword ptr [esp + 070h]
add esp, 010h
test ebp, ebp
je short loc_60e5f4
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_60e5ad
lea ebp, [eax + 030h]
jmp short loc_60e5b0
loc_60e5ad:
add ebp, 4
loc_60e5b0:
mov edx, dword ptr ds:[unk_b6f03c]
test edx, edx
lea edi, [edx + 030h]
jne short loc_60e5c2
mov edi, offset unk_b6f02c
loc_60e5c2:
test eax, eax
je short loc_60e5cb
lea ecx, [eax + 030h]
jmp short loc_60e5d2
loc_60e5cb:
mov ecx, dword ptr [esp + 060h]
add ecx, 4
loc_60e5d2:
test edx, edx
lea eax, [edx + 030h]
jne short loc_60e5de
mov eax, offset unk_b6f02c
loc_60e5de:
fld dword ptr [ebp + 4]
sub esp, 8
fsub dword ptr [edi + 4]
fstp dword ptr [esp + 4]
fld dword ptr [ecx]
fsub dword ptr [eax]
fstp dword ptr [esp]
jmp short loc_60e602
loc_60e5f4:
mov ecx, dword ptr ds:[unk_b6f9b0]
mov edx, dword ptr ds:[unk_b6f9ac]
push ecx
push edx
loc_60e602:
call near ptr _ZN8CGeneral11GetATanOfXYEff
fstp dword ptr [esp + 01Ch]
mov ebx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
mov edi, dword ptr [ebx + 8]
add esp, 8
test edi, edi
je near ptr loc_60e76d
mov ecx, edi
imul ecx, ecx, 07C4h
loc_60e627:
mov eax, dword ptr [ebx + 4]
mov dl, byte ptr [edi + eax*1 - 1]
dec edi
sub ecx, 07C4h
test dl, dl
mov dword ptr [esp + 020h], ecx
jns short loc_60e644
xor ebp, ebp
jmp near ptr loc_60e763
loc_60e644:
mov ebp, dword ptr [ebx]
add ebp, ecx
je near ptr loc_60e763
cmp ebp, esi
je near ptr loc_60e763
cmp ebp, dword ptr [esp + 060h]
je near ptr loc_60e763
mov eax, dword ptr [ebp + 0530h]
cmp eax, 036h
je near ptr loc_60e763
cmp eax, 037h
je near ptr loc_60e763
mov eax, dword ptr [ebp + 046Ch]
test ah, 1
je short loc_60e6a7
mov eax, dword ptr [ebp + 058Ch]
test eax, eax
je near ptr loc_60e763
cmp dword ptr [eax + 0590h], 9
je short loc_60e6a7
test byte ptr [eax + 042Dh], 4
je near ptr loc_60e763
loc_60e6a7:
test dword ptr [ebp + 0470h], 010000000h
jne near ptr loc_60e763
push esi
push ebp
call near ptr sub_5f7f40
add esp, 8
test al, al
jne near ptr loc_60e75f
mov eax, dword ptr [ebp + 0598h]
test eax, eax
je short loc_60e6d8
cmp eax, 1
jne short loc_60e6e1
loc_60e6d8:
mov al, byte ptr ds:[_ZN10CGameLogic29bPlayersCannotTargetEachotherE]
test al, al
jne short loc_60e75f
loc_60e6e1:
push ebp
push esi
call near ptr sub_60b550
add esp, 8
test al, al
jne short loc_60e75f
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_60e6fb
add eax, 030h
jmp short loc_60e6fe
loc_60e6fb:
lea eax, [ebp + 4]
loc_60e6fe:
movsx ecx, byte ptr [esi + 0718h]
imul ecx, ecx, 01Ch
lea edx, [ecx + esi*1 + 05A0h]
push 1
push edx
mov edx, dword ptr [eax]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
mov ecx, esi
call near ptr sub_609f80
test al, al
je short loc_60e75f
mov ecx, dword ptr [esp + 064h]
mov edx, dword ptr [esp + 014h]
push ecx
push edx
push esi
push ebp
call near ptr _ZN7CWeapon27TargetWeaponRangeMultiplierEP7CEntityS1_
fmul dword ptr [esp + 028h]
add esp, 4
lea eax, [esp + 028h]
fstp dword ptr [esp]
push eax
lea ecx, [esp + 020h]
push ecx
push ebp
mov ecx, esi
call near ptr _ZN10CPlayerPed26EvaluateNeighbouringTargetEP7CEntityPS1_Pfffb
loc_60e75f:
mov ecx, dword ptr [esp + 020h]
loc_60e763:
test edi, edi
jne near ptr loc_60e627
jmp short loc_60e771
loc_60e76d:
mov ebp, dword ptr [esp + 060h]
loc_60e771:
mov ecx, dword ptr ds:[_ZN6CPools14ms_pObjectPoolE]
mov ebx, dword ptr [ecx + 8]
test ebx, ebx
mov dword ptr [esp + 020h], ecx
je near ptr loc_60e850
mov eax, ebx
imul eax, eax, 019Ch
mov edi, edi
loc_60e790:
mov edx, dword ptr [ecx + 4]
dec ebx
sub eax, 019Ch
test byte ptr [ebx + edx*1], 080h
mov dword ptr [esp + 060h], eax
jne near ptr loc_60e848
mov edi, dword ptr [ecx]
add edi, eax
je near ptr loc_60e848
mov ecx, edi
call near ptr _ZN7CObject14CanBeTargettedEv
test al, al
je near ptr loc_60e840
test byte ptr [edi + 0140h], 040h
jne short loc_60e840
mov eax, dword ptr [edi + 018h]
test eax, eax
je short loc_60e840
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_60e7dc
add eax, 030h
jmp short loc_60e7df
loc_60e7dc:
lea eax, [edi + 4]
loc_60e7df:
movsx ecx, byte ptr [esi + 0718h]
imul ecx, ecx, 01Ch
lea edx, [ecx + esi*1 + 05A0h]
push 1
push edx
mov edx, dword ptr [eax]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
mov ecx, esi
call near ptr sub_609f80
test al, al
je short loc_60e840
mov ecx, dword ptr [esp + 064h]
mov edx, dword ptr [esp + 014h]
push ecx
push edx
push esi
push ebp
call near ptr _ZN7CWeapon27TargetWeaponRangeMultiplierEP7CEntityS1_
fmul dword ptr [esp + 028h]
add esp, 4
lea eax, [esp + 028h]
fstp dword ptr [esp]
push eax
lea ecx, [esp + 020h]
push ecx
push edi
mov ecx, esi
call near ptr _ZN10CPlayerPed26EvaluateNeighbouringTargetEP7CEntityPS1_Pfffb
loc_60e840:
mov eax, dword ptr [esp + 060h]
mov ecx, dword ptr [esp + 020h]
loc_60e848:
test ebx, ebx
jne near ptr loc_60e790
loc_60e850:
call near ptr _ZN10CGameLogic17IsCoopGameGoingOnEv
test al, al
je near ptr loc_60e937
mov ecx, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
mov ebx, dword ptr [ecx + 8]
test ebx, ebx
mov dword ptr [esp + 020h], ecx
je near ptr loc_60e937
mov eax, ebx
imul eax, eax, 0A18h
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_60e880:
mov edx, dword ptr [ecx + 4]
dec ebx
sub eax, 0A18h
test byte ptr [ebx + edx*1], 080h
mov dword ptr [esp + 060h], eax
jne near ptr loc_60e92f
mov edi, dword ptr [ecx]
add edi, eax
je near ptr loc_60e92f
test dword ptr [edi + 040h], 020000000h
jne near ptr loc_60e92f
cmp dword ptr [edi + 0594h], 0Ah
je short loc_60e92f
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_60e8c3
add eax, 030h
jmp short loc_60e8c6
loc_60e8c3:
lea eax, [edi + 4]
loc_60e8c6:
movsx ecx, byte ptr [esi + 0718h]
imul ecx, ecx, 01Ch
lea edx, [ecx + esi*1 + 05A0h]
push 1
push edx
mov edx, dword ptr [eax]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
mov ecx, esi
call near ptr sub_609f80
test al, al
je short loc_60e927
mov ecx, dword ptr [esp + 064h]
mov edx, dword ptr [esp + 014h]
push ecx
push edx
push esi
push ebp
call near ptr _ZN7CWeapon27TargetWeaponRangeMultiplierEP7CEntityS1_
fmul dword ptr [esp + 028h]
add esp, 4
lea eax, [esp + 028h]
fstp dword ptr [esp]
push eax
lea ecx, [esp + 020h]
push ecx
push edi
mov ecx, esi
call near ptr _ZN10CPlayerPed26EvaluateNeighbouringTargetEP7CEntityPS1_Pfffb
loc_60e927:
mov eax, dword ptr [esp + 060h]
mov ecx, dword ptr [esp + 020h]
loc_60e92f:
test ebx, ebx
jne near ptr loc_60e880
loc_60e937:
mov edi, dword ptr [esp + 010h]
test edi, edi
je near ptr loc_60ea6b
mov dl, byte ptr [edi + 036h]
and dl, 7
cmp dl, 3
jne near ptr loc_60ea38
movsx eax, byte ptr [esi + 0718h]
imul eax, eax, 01Ch
mov eax, dword ptr [eax + esi*1 + 05A0h]
push 1
push eax
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov ecx, dword ptr [eax]
add esp, 8
test ecx, ecx
je near ptr loc_60ea38
push edi
call near ptr _ZN10CPedGroups12GetPedsGroupEPK4CPed
add esp, 4
mov edi, eax
test edi, edi
push esi
je short loc_60e9fd
mov ecx, dword ptr [esp + 014h]
push ecx
call near ptr sub_5f7f40
add esp, 8
test al, al
jne near ptr loc_60ea38
push 018h
call near ptr _ZN6CEventnwEj
add esp, 4
mov dword ptr [esp + 060h], eax
test eax, eax
mov dword ptr [esp + 058h], 0
je short loc_60e9c1
push esi
mov ecx, eax
call near ptr _ZN16CEventGunAimedAtC2EP4CPed
jmp short loc_60e9c3
loc_60e9c1:
xor eax, eax
loc_60e9c3:
mov edx, dword ptr [esp + 010h]
push eax
or ebx, 0FFFFFFFFh
push edx
lea ecx, [esp + 02Ch]
mov dword ptr [esp + 060h], ebx
call near ptr _ZN16CEventGroupEventC2EP4CPedP6CEvent
lea eax, [esp + 024h]
push eax
lea ecx, [edi + 030h]
mov dword ptr [esp + 05Ch], 1
call near ptr _ZN21CPedGroupIntelligence8AddEventER6CEvent
lea ecx, [esp + 024h]
mov dword ptr [esp + 058h], ebx
call near ptr _ZN16CEventGroupEventD2Ev
jmp short loc_60ea38
loc_60e9fd:
lea ecx, [esp + 03Ch]
call near ptr _ZN16CEventGunAimedAtC2EP4CPed
mov ecx, dword ptr [esp + 010h]
mov eax, dword ptr [ecx + 047Ch]
push 0
lea edx, [esp + 03Ch]
push edx
lea ecx, [eax + 068h]
mov dword ptr [esp + 060h], 2
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 038h]
mov dword ptr [esp + 058h], 0FFFFFFFFh
call near ptr _ZN16CEventGunAimedAtD2Ev
loc_60ea38:
mov ecx, dword ptr [esi + 071Ch]
test ecx, ecx
lea edi, [esi + 071Ch]
je short loc_60ea4e
push edi
call near ptr _ZN7CEntity19CleanUpOldReferenceEPPS_
loc_60ea4e:
mov ecx, dword ptr [esp + 010h]
push edi
mov dword ptr [edi], ecx
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
mov eax, dword ptr [esi + 0480h]
mov byte ptr [eax + 085h], 1
mov al, 1
jmp short loc_60ea6d
loc_60ea6b:
xor al, al
loc_60ea6d:
mov ecx, dword ptr [esp + 050h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 04Ch
ret 8
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
