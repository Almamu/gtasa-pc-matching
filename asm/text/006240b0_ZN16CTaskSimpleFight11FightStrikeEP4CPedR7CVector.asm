.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z13FindPlayerPedi:near
extern _Z19GetEventGlobalGroupv:near
extern _Z30RpAnimBlendClumpGetAssociationP7RpClumpj:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN16CEventSoundQuietC2EP7CEntityfiR7CVector:near
extern _ZN16CEventSoundQuietD2Ev:near
extern _ZN16CTaskSimpleFight11FightHitCarEP4CPedP8CVehicleR7CVectorS5_sh:near
extern _ZN16CTaskSimpleFight11FightHitObjEP4CPedP7CObjectR7CVectorS5_sh:near
extern _ZN16CTaskSimpleFight11FightHitPedEP4CPedS1_R7CVectorS3_s:near
extern _ZN6CWorld18FindObjectsInRangeERK7CVectorfbPssPP7CEntitybbbbb:near
extern _ZN7CEntity11GetColModelEv:near
extern _ZN7CMatrix16SetTranslateOnlyEfff:near
extern _ZN7CMatrixC2ERKS_:near
extern _ZN7CMatrixD2Ev:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _ZNK4CPed7IsAliveEv:near
extern _ZNK4CPed8IsPlayerEv:near
extern _ZNK7CEntity14GetBoundCentreEv:near
extern _eh_handler_6240b0:near
extern _ZN16CTaskSimpleFight12m_aComboDataE:byte
extern sub_4185c0:near
extern sub_4c7170:near
extern sub_61d5f0:near
extern sub_71cf50:near
extern unk_858b8c:byte
extern unk_858ce8:byte
extern unk_b9acd0:byte
extern unk_b9ace0:byte
extern unk_b9acf3:byte
extern unk_b9acf4:byte
extern unk_c17824:byte
public _ZN16CTaskSimpleFight11FightStrikeEP4CPedR7CVector
public loc_624176
public loc_6241be
public loc_624236
public loc_624240
public loc_624266
public loc_624277
public loc_62427d
public loc_6242c3
public loc_6242f2
public loc_624304
public loc_62431a
public loc_624342
public loc_624372
public loc_6243b6
public loc_6243d2
public loc_624443
public loc_6244cc
public loc_6244f2
public loc_6244fc
public loc_624516
public loc_62457e
public loc_6245b4
public loc_6245f6
public loc_624664
public loc_624694
public loc_6246ac
.text segment byte public use32 'CODE'
_ZN16CTaskSimpleFight11FightStrikeEP4CPedR7CVector:
push -1
push offset _eh_handler_6240b0
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 016Ch
push ebx
push ebp
push esi
push edi
mov edi, dword ptr [esp + 018Ch]
movsx eax, byte ptr [edi + 0718h]
imul eax, eax, 01Ch
mov eax, dword ptr [eax + edi*1 + 05A0h]
mov ebp, ecx
push 1
push eax
mov dword ptr [esp + 020h], ebp
mov byte ptr [esp + 01Bh], 1
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
movsx ebx, byte ptr [ebp + 024h]
sub ebx, 4
imul ebx, ebx, 088h
xor eax, eax
add ebx, offset _ZN16CTaskSimpleFight12m_aComboDataE
mov dword ptr [esp + 013Ch], eax
mov dword ptr [esp + 0140h], eax
push -1
mov dword ptr [esp + 0190h], eax
call near ptr _Z13FindPlayerPedi
mov esi, dword ptr [esp + 019Ch]
add esp, 0Ch
cmp edi, eax
jne short loc_624176
movsx ecx, byte ptr [edi + 0718h]
imul ecx, ecx, 01Ch
mov eax, dword ptr [ecx + edi*1 + 05A0h]
test eax, eax
je short loc_624176
movsx edx, byte ptr [ebp + 025h]
mov eax, dword ptr [ebx + edx*4 + 030h]
push eax
sub esp, 0Ch
mov ecx, esi
mov eax, dword ptr [ecx]
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [edx + 4], eax
mov dword ptr [edx + 8], ecx
call near ptr sub_71cf50
add esp, 010h
loc_624176:
mov edx, dword ptr [edi + 047Ch]
xor eax, eax
mov ecx, edi
mov dword ptr [esp + 03Ch], edx
mov dword ptr [esp + 02Ch], eax
mov dword ptr [esp + 034h], eax
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_6241be
push 0
push 1
push 0
push 0
push 0
lea eax, [esp + 0150h]
push eax
push 010h
lea ecx, [esp + 048h]
push ecx
push 1
push 040A00000h
push esi
call near ptr _ZN6CWorld18FindObjectsInRangeERK7CVectorfbPssPP7CEntitybbbbb
add esp, 02Ch
loc_6241be:
movsx edx, byte ptr [ebp + 025h]
mov eax, dword ptr [ebx + edx*4 + 030h]
push eax
mov ecx, ebp
call near ptr sub_61d5f0
mov eax, dword ptr [edi + 014h]
push eax
lea ecx, [esp + 0B0h]
call near ptr _ZN7CMatrixC2ERKS_
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [esi + 4]
mov eax, dword ptr [esi]
push ecx
push edx
push eax
lea ecx, [esp + 0B8h]
mov byte ptr [esp + 0190h], 1
call near ptr _ZN7CMatrix16SetTranslateOnlyEfff
movsx ecx, word ptr [esp + 02Ch]
xor eax, eax
add ecx, 020h
xor edx, edx
test ecx, ecx
mov dword ptr [esp + 038h], eax
jle near ptr loc_6245f6
mov edi, dword ptr [esp + 03Ch]
lea ecx, [esp + 013Ch]
sub ecx, 080h
add edi, 0A0h
mov dword ptr [esp + 030h], ecx
mov dword ptr [esp + 028h], edi
jmp short loc_624240
loc_624236:
xor edx, edx
jmp short loc_624240
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_624240:
xor ebp, ebp
cmp eax, 010h
mov dword ptr [esp + 024h], ebp
mov dword ptr [esp + 020h], edx
mov dword ptr [esp + 01Ch], edx
jge short loc_624266
mov edx, dword ptr [esp + 03Ch]
mov edi, dword ptr [edx + eax*4 + 0130h]
mov dword ptr [esp + 024h], edi
mov ebp, edi
jmp short loc_62427d
loc_624266:
cmp eax, 020h
jge short loc_624277
mov eax, dword ptr [esp + 028h]
mov edi, dword ptr [eax]
mov dword ptr [esp + 020h], edi
jmp short loc_62427d
loc_624277:
mov edi, dword ptr [ecx]
mov dword ptr [esp + 01Ch], edi
loc_62427d:
test edi, edi
je near ptr loc_6245b4
test ebp, ebp
movsx ecx, word ptr [edi + 022h]
mov eax, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [eax + 014h]
mov edx, dword ptr [esp + 018h]
fld dword ptr [eax + 024h]
movsx eax, byte ptr [edx + 025h]
fadd dword ptr [ebx + eax*4 + 030h]
fstp dword ptr [esp + 014h]
je short loc_6242f2
cmp byte ptr [eax + ebx*1 + 050h], 4
jb short loc_6242c3
fld dword ptr [ebx + eax*4 + 030h]
fmul dword ptr ds:[unk_858b8c]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
loc_6242c3:
test byte ptr [ebp + 01Ch], 1
jne short loc_62431a
mov ecx, ebp
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je short loc_62431a
mov eax, dword ptr [ebp + 046Ch]
test ah, 1
je short loc_6242f2
mov eax, dword ptr [ebp + 058Ch]
test eax, eax
je short loc_6242f2
cmp dword ptr [eax + 0590h], 9
je short loc_62431a
loc_6242f2:
mov eax, dword ptr [esp + 020h]
test eax, eax
je short loc_624304
mov ecx, dword ptr [eax + 0590h]
test ecx, ecx
je short loc_62431a
loc_624304:
mov eax, dword ptr [esp + 01Ch]
test eax, eax
je near ptr loc_6245b4
test byte ptr [eax + 01Ch], 1
je near ptr loc_6245b4
loc_62431a:
test ebp, ebp
je short loc_624342
lea eax, [esp + 068h]
push eax
mov ecx, edi
call near ptr _ZNK7CEntity14GetBoundCentreEv
fld dword ptr [eax + 4]
fsub dword ptr [esi + 4]
fld dword ptr [eax]
fsub dword ptr [esi]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fstp st(2)
jmp short loc_624372
loc_624342:
lea ecx, [esp + 074h]
push ecx
mov ecx, edi
call near ptr _ZNK7CEntity14GetBoundCentreEv
fld dword ptr [eax + 8]
fsub dword ptr [esi + 8]
fld dword ptr [eax + 4]
fsub dword ptr [esi + 4]
fld dword ptr [eax]
fsub dword ptr [esi]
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
loc_624372:
fstp st(0)
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
fxch st(1)
fcompp
fnstsw ax
test ah, 5
jp near ptr loc_6245b4
test ebp, ebp
je near ptr loc_6244fc
movsx edx, word ptr [ebp + 022h]
mov eax, dword ptr [ebp + 018h]
mov ecx, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
push eax
mov dword ptr [esp + 020h], 0
call near ptr sub_4c7170
mov eax, dword ptr [eax + 02Ch]
mov dword ptr [esp + 058h], eax
loc_6243b6:
movsx edi, word ptr [eax]
xor edx, edx
test edi, edi
jle near ptr loc_624443
mov ecx, dword ptr [esp + 018h]
movsx ecx, byte ptr [ecx + 025h]
lea ebp, [ebx + ecx*4 + 030h]
mov ecx, dword ptr [eax + 8]
loc_6243d2:
fld dword ptr [ecx + 8]
fsub dword ptr [esi + 8]
fld dword ptr [ecx + 4]
fsub dword ptr [esi + 4]
fld dword ptr [ecx]
fsub dword ptr [esi]
fstp dword ptr [esp + 04Ch]
mov eax, dword ptr [esp + 04Ch]
mov dword ptr [esp + 040h], eax
fst dword ptr [esp + 050h]
mov eax, dword ptr [esp + 050h]
fld st(1)
mov dword ptr [esp + 044h], eax
fstp dword ptr [esp + 054h]
mov eax, dword ptr [esp + 054h]
fld dword ptr [esp + 04Ch]
mov dword ptr [esp + 048h], eax
fmul dword ptr [esp + 04Ch]
fld st(1)
fmul st(0), st(2)
faddp st(1), st(0)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fstp st(2)
fstp st(0)
fld dword ptr [ecx + 0Ch]
fadd dword ptr [ebp]
fld st(0)
fmulp st(1), st(0)
fxch st(1)
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 5
jnp near ptr loc_6244cc
inc edx
add ecx, 014h
cmp edx, edi
jl short loc_6243d2
loc_624443:
mov ecx, dword ptr [esp + 018h]
movsx ecx, byte ptr [ecx + 025h]
cmp byte ptr [ecx + ebx*1 + 050h], 4
jb near ptr loc_6245b4
mov edx, dword ptr [esp + 018Ch]
mov eax, dword ptr [edx + 014h]
fld dword ptr [eax + 018h]
fmul dword ptr ds:[unk_858ce8]
fld dword ptr [eax + 014h]
fmul dword ptr ds:[unk_858ce8]
fld dword ptr [eax + 010h]
mov eax, dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858ce8]
inc eax
cmp eax, 2
mov dword ptr [esp + 01Ch], eax
fstp dword ptr [esp + 05Ch]
fld dword ptr [ebx + ecx*4 + 030h]
fstp dword ptr [esp + 014h]
fxch st(1)
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 020h]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 05Ch]
fmul dword ptr [esp + 014h]
fadd dword ptr [esi]
fstp dword ptr [esi]
fadd dword ptr [esi + 4]
fstp dword ptr [esi + 4]
fld dword ptr [esp + 020h]
fadd dword ptr [esi + 8]
fstp dword ptr [esi + 8]
jge near ptr loc_6245b4
mov eax, dword ptr [esp + 058h]
jmp near ptr loc_6243b6
loc_6244cc:
mov ecx, dword ptr [esp + 024h]
mov edx, dword ptr [esp + 018Ch]
push 3
lea eax, [esp + 044h]
push eax
push esi
push ecx
mov ecx, dword ptr [esp + 028h]
push edx
call near ptr _ZN16CTaskSimpleFight11FightHitPedEP4CPedS1_R7CVectorS3_s
test eax, eax
je short loc_6244f2
mov dword ptr [esp + 034h], eax
loc_6244f2:
mov byte ptr [esp + 013h], 0
jmp near ptr loc_6245b4
loc_6244fc:
mov eax, dword ptr [edi + 014h]
test eax, eax
jne short loc_624516
mov ecx, edi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [edi + 014h]
push eax
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_624516:
mov ebp, dword ptr [edi + 014h]
push 0
push 0
push 0
push offset unk_b9acd0
mov ecx, edi
call near ptr _ZN7CEntity11GetColModelEv
push eax
push ebp
lea ecx, [esp + 0C4h]
push offset unk_c17824
push ecx
call near ptr sub_4185c0
add esp, 020h
test eax, eax
jle short loc_6245b4
mov eax, dword ptr [esp + 020h]
test eax, eax
je short loc_62457e
movzx cx, byte ptr ds:[unk_b9acf4]
xor edx, edx
mov dl, byte ptr ds:[unk_b9acf3]
push edx
mov edx, dword ptr [esp + 0190h]
push ecx
mov ecx, dword ptr [esp + 020h]
push offset unk_b9ace0
push offset unk_b9acd0
push eax
push edx
call near ptr _ZN16CTaskSimpleFight11FightHitCarEP4CPedP8CVehicleR7CVectorS5_sh
jmp short loc_6245b4
loc_62457e:
mov eax, dword ptr [esp + 01Ch]
test eax, eax
je short loc_6245b4
movzx dx, byte ptr ds:[unk_b9acf4]
xor ecx, ecx
mov cl, byte ptr ds:[unk_b9acf3]
push ecx
mov ecx, dword ptr [esp + 01Ch]
push edx
push offset unk_b9ace0
push offset unk_b9acd0
push eax
mov eax, dword ptr [esp + 01A0h]
push eax
call near ptr _ZN16CTaskSimpleFight11FightHitObjEP4CPedP7CObjectR7CVectorS5_sh
loc_6245b4:
movsx edx, word ptr [esp + 02Ch]
mov eax, dword ptr [esp + 038h]
mov edi, dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 030h]
inc eax
add edi, 4
add ecx, 4
add edx, 020h
cmp eax, edx
mov dword ptr [esp + 038h], eax
mov dword ptr [esp + 028h], edi
mov dword ptr [esp + 030h], ecx
jl near ptr loc_624236
mov al, byte ptr [esp + 013h]
test al, al
mov edi, dword ptr [esp + 018Ch]
mov ebp, dword ptr [esp + 018h]
je short loc_624664
loc_6245f6:
mov ecx, edi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_624664
lea eax, [esp + 040h]
push eax
push -1
push 042200000h
push edi
lea ecx, [esp + 090h]
mov dword ptr [esp + 050h], 0
mov dword ptr [esp + 054h], 0
mov dword ptr [esp + 058h], 0
call near ptr _ZN16CEventSoundQuietC2EP7CEntityfiR7CVector
lea ecx, [esp + 080h]
push 0
push ecx
mov byte ptr [esp + 018Ch], 2
call near ptr _Z19GetEventGlobalGroupv
mov ecx, eax
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 080h]
mov byte ptr [esp + 0184h], 1
call near ptr _ZN16CEventSoundQuietD2Ev
loc_624664:
cmp byte ptr [ebp + 024h], 7
jne short loc_6246ac
cmp byte ptr [ebp + 025h], 1
jne short loc_6246ac
mov eax, dword ptr [ebp + 01Ch]
test eax, eax
je short loc_6246ac
mov eax, dword ptr [esp + 034h]
test eax, eax
je short loc_624694
mov edx, dword ptr [eax + 018h]
push 0DCh
push edx
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
add esp, 8
test eax, eax
jne short loc_6246ac
loc_624694:
mov eax, dword ptr [ebp + 01Ch]
mov dword ptr [eax + 01Ch], 0C0800000h
mov eax, dword ptr [ebp + 01Ch]
and byte ptr [eax + 02Eh], 0FEh
mov ebp, dword ptr [ebp + 01Ch]
or byte ptr [ebp + 02Eh], 4
loc_6246ac:
mov eax, dword ptr [esi]
add edi, 0720h
mov dword ptr [edi], eax
mov ecx, dword ptr [esi + 4]
mov dword ptr [edi + 4], ecx
mov edx, dword ptr [esi + 8]
lea ecx, [esp + 0ACh]
mov dword ptr [edi + 8], edx
mov byte ptr [esp + 0184h], 0
call near ptr _ZN7CMatrixD2Ev
lea ecx, [esp + 0F4h]
mov dword ptr [esp + 0184h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
mov ecx, dword ptr [esp + 017Ch]
pop edi
pop esi
pop ebp
xor al, al
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0178h
ret 8
db 090h,090h,090h,090h,090h,090h
.text ends
end
