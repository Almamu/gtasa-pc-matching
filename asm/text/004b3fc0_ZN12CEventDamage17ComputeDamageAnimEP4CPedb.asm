.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN4CPed15GetBonePositionER5RwV3djb:near
extern _ZN6CStats23GetFatAndMuscleModifierE17eStatModAbilities:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN9CPhysical14ApplyMoveForceE7CVector:near
extern _ZNK12CTaskManager13GetActiveTaskEv:near
extern _ZNK12CTaskManager21GetSimplestActiveTaskEv:near
extern _ZNK16CPedIntelligence13GetTaskUseGunEv:near
extern _ZNK16CPedIntelligence15GetTaskFightingEv:near
extern _ZNK4CPed8IsPlayerEv:near
extern __ftol2:near
extern _rand:near
extern dummy_4B8CA0:near
extern fOne:byte
extern fZero:byte
extern g_blendDist_:byte
extern _ZN16CTaskSimpleFight12m_aComboDataE:byte
extern random:near
extern sub_44e480:near
extern sub_4abda0:near
extern sub_4abdc0:near
extern sub_4abdf0:near
extern sub_4d6a70:near
extern unk_858b14:byte
extern unk_858b8c:byte
extern unk_858c54:byte
extern unk_858c80:byte
extern unk_859024:byte
extern unk_85aaf4:byte
extern unk_85aaf8:byte
extern unk_85aafc:byte
extern unk_85ab00:byte
extern unk_85ab04:byte
public _ZN12CEventDamage17ComputeDamageAnimEP4CPedb
public loc_4b4007
public loc_4b400e
public loc_4b4012
public loc_4b4023
public loc_4b404e
public loc_4b4053
public loc_4b4061
public loc_4b40b6
public loc_4b40d3
public loc_4b4103
public loc_4b4147
public loc_4b414a
public loc_4b4183
public loc_4b41aa
public loc_4b41cd
public loc_4b41e0
public loc_4b41f9
public loc_4b4231
public loc_4b4262
public loc_4b427f
public loc_4b42a7
public loc_4b42ab
public loc_4b42d9
public loc_4b42e3
public loc_4b4338
public loc_4b4366
public loc_4b4392
public loc_4b43a1
public loc_4b43c1
public loc_4b441d
public loc_4b4430
public loc_4b4442
public loc_4b4455
public loc_4b4461
public loc_4b44a1
public loc_4b44af
public loc_4b44ee
public loc_4b4506
public loc_4b4513
public loc_4b451a
public loc_4b4523
public loc_4b455b
public loc_4b4570
public loc_4b457d
public loc_4b4584
public loc_4b4590
public loc_4b45ad
public loc_4b45c2
public loc_4b45cf
public loc_4b45d6
public loc_4b45e0
public loc_4b45fd
public loc_4b4612
public loc_4b461f
public loc_4b4626
public loc_4b4630
public loc_4b464d
public loc_4b4666
public loc_4b4676
public loc_4b4683
public loc_4b4690
public loc_4b469b
public loc_4b46a0
public loc_4b46ba
public loc_4b46e6
public loc_4b46f7
public loc_4b4748
public loc_4b478d
public loc_4b479a
public loc_4b47a7
public loc_4b47b1
public loc_4b481f
.text segment byte public use32 'CODE'
_ZN12CEventDamage17ComputeDamageAnimEP4CPedb:
sub esp, 034h
push ebx
mov ebx, dword ptr [esp + 03Ch]
mov eax, dword ptr [ebx + 046Ch]
test ah, 1
push ebp
push esi
push edi
mov esi, ecx
je short loc_4b4023
mov eax, dword ptr [ebx + 058Ch]
test eax, eax
je short loc_4b4023
mov eax, dword ptr [esi + 01Ch]
push 1
push eax
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov ecx, dword ptr [eax]
add esp, 8
test ecx, ecx
jne short loc_4b4007
mov ecx, dword ptr [esi + 01Ch]
test ecx, ecx
je short loc_4b4007
cmp ecx, 1
je short loc_4b4007
cmp ecx, 02Eh
jne short loc_4b400e
loc_4b4007:
cmp word ptr [eax + 022h], 032h
jle short loc_4b4012
loc_4b400e:
or byte ptr [esi + 025h], 2
loc_4b4012:
mov dword ptr [esi + 02Ch], 0BFh
pop edi
pop esi
pop ebp
pop ebx
add esp, 034h
ret 8
loc_4b4023:
mov eax, dword ptr [esi + 01Ch]
cmp eax, 01Bh
mov ecx, dword ptr [ebx + 0534h]
mov dword ptr [esp + 024h], ecx
je short loc_4b404e
cmp eax, 019h
je short loc_4b404e
cmp eax, 01Ah
je short loc_4b404e
cmp eax, 018h
je short loc_4b404e
cmp eax, 021h
mov byte ptr [esp + 012h], 0
jne short loc_4b4053
loc_4b404e:
mov byte ptr [esp + 012h], 1
loc_4b4053:
test byte ptr [ebx + 0478h], 4
je short loc_4b4061
mov byte ptr [esp + 012h], 0
loc_4b4061:
mov eax, dword ptr [esi + 014h]
mov edx, dword ptr ds:[unk_85aaf4]
xor ebp, ebp
test eax, eax
mov dword ptr [esp + 018h], 03F800000h
mov dword ptr [esp + 020h], edx
mov dword ptr [esp + 014h], 0
mov dword ptr [esp + 01Ch], ebp
je short loc_4b4103
mov cl, byte ptr [eax + 036h]
and cl, 7
cmp cl, 3
jne short loc_4b4103
mov ecx, dword ptr [eax + 047Ch]
call near ptr _ZNK16CPedIntelligence15GetTaskFightingEv
mov ebp, eax
test ebp, ebp
jne short loc_4b40b6
mov edx, dword ptr [esi + 014h]
mov ecx, dword ptr [edx + 047Ch]
call near ptr _ZNK16CPedIntelligence13GetTaskUseGunEv
mov dword ptr [esp + 01Ch], eax
loc_4b40b6:
mov eax, dword ptr [esi + 014h]
mov eax, dword ptr [eax + 0480h]
test eax, eax
je short loc_4b4103
test byte ptr [eax + 034h], 2
je short loc_4b40d3
mov dword ptr [esp + 018h], 040000000h
jmp short loc_4b4103
loc_4b40d3:
push 4
call near ptr _ZN6CStats23GetFatAndMuscleModifierE17eStatModAbilities
fadd dword ptr ds:[fOne]
add esp, 4
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 018h]
fld dword ptr ds:[unk_85aafc]
fmul dword ptr ds:[unk_858b8c]
fadd dword ptr ds:[unk_85aaf8]
fstp dword ptr [esp + 020h]
loc_4b4103:
push 0
push 5
lea ecx, [esp + 040h]
push ecx
mov ecx, ebx
mov dword ptr [esp + 044h], 0
mov dword ptr [esp + 048h], 0
mov dword ptr [esp + 04Ch], 0
call near ptr _ZN4CPed15GetBonePositionER5RwV3djb
mov eax, dword ptr [ebx + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager21GetSimplestActiveTaskEv
mov edi, eax
mov eax, dword ptr [ebx + 014h]
test eax, eax
je short loc_4b4147
add eax, 030h
jmp short loc_4b414a
loc_4b4147:
lea eax, [ebx + 4]
loc_4b414a:
fld dword ptr [esp + 040h]
fcomp dword ptr [eax + 8]
fnstsw ax
test ah, 5
jp short loc_4b41aa
mov ecx, ebx
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne short loc_4b41aa
test edi, edi
je short loc_4b41aa
mov edx, dword ptr [edi]
mov ecx, edi
call dword ptr [edx + 010h]
cmp eax, 0CFh
je short loc_4b4183
mov eax, dword ptr [edi]
mov ecx, edi
call dword ptr [eax + 010h]
cmp eax, 0CDh
jne short loc_4b41aa
loc_4b4183:
or byte ptr [esi + 025h], 2
mov ecx, dword ptr [ebx + 018h]
push 0800h
push ecx
call near ptr sub_4d6a70
add esp, 8
neg eax
sbb eax, eax
and eax, 3
add eax, 024h
mov dword ptr [esi + 02Ch], eax
jmp near ptr loc_4b42a7
loc_4b41aa:
cmp dword ptr [esi + 020h], 3
jne near ptr loc_4b42a7
mov eax, dword ptr [esp + 01Ch]
xor bl, bl
test eax, eax
je short loc_4b41e0
cmp byte ptr [eax + 010h], 5
jne short loc_4b41e0
mov al, byte ptr [esi + 024h]
test al, al
je short loc_4b41cd
mov bl, 1
loc_4b41cd:
mov edi, dword ptr [esp + 048h]
mov ecx, edi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_4b41f9
xor bl, bl
jmp short loc_4b41f9
loc_4b41e0:
mov al, byte ptr [esp + 012h]
test al, al
mov edi, dword ptr [esp + 048h]
je short loc_4b41f9
mov ecx, edi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne short loc_4b41f9
mov bl, 1
loc_4b41f9:
test byte ptr [edi + 0478h], 4
jne short loc_4b4231
test dword ptr [edi + 046Ch], 04000000h
jne short loc_4b4231
mov eax, dword ptr [edi + 0FCh]
test eax, eax
jne short loc_4b4231
test bl, bl
je short loc_4b4231
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_4b4231
or byte ptr [esi + 025h], 2
mov dword ptr [esp + 014h], 040A00000h
jmp short loc_4b42ab
loc_4b4231:
mov ecx, dword ptr [esi + 01Ch]
cmp ecx, 9
jge short loc_4b4262
fld dword ptr [edi + 0540h]
fcomp dword ptr [esp + 020h]
fnstsw ax
test ah, 5
jp short loc_4b4262
fld dword ptr [esp + 018h]
mov al, byte ptr [esi + 025h]
fmul dword ptr ds:[unk_858c80]
or al, 2
mov byte ptr [esi + 025h], al
fstp dword ptr [esp + 014h]
jmp short loc_4b42ab
loc_4b4262:
cmp ecx, 036h
jne short loc_4b427f
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_4b427f
mov dl, byte ptr [eax + 036h]
and dl, 7
cmp dl, 4
jne short loc_4b427f
or byte ptr [esi + 025h], 2
jmp short loc_4b42ab
loc_4b427f:
test ebp, ebp
je short loc_4b42a7
cmp byte ptr [ebp + 025h], 4
jne short loc_4b42a7
mov ecx, dword ptr [esp + 048h]
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne short loc_4b42a7
mov eax, dword ptr [esp + 048h]
cmp dword ptr [eax + 0534h], 4
jle short loc_4b42a7
or byte ptr [esi + 025h], 2
loc_4b42a7:
mov edi, dword ptr [esp + 048h]
loc_4b42ab:
mov bl, byte ptr [esi + 025h]
test bl, 2
mov byte ptr [esp + 013h], 0
je short loc_4b42e3
mov al, byte ptr [esi + 024h]
test al, al
jne short loc_4b42d9
test ebp, ebp
je short loc_4b42d9
mov ecx, ebp
call near ptr sub_4abdc0
test al, al
jne short loc_4b42e3
mov ecx, ebp
call near ptr sub_4abdf0
test al, al
jne short loc_4b42e3
loc_4b42d9:
mov byte ptr [esp + 013h], 1
jmp near ptr loc_4b46f7
loc_4b42e3:
mov al, byte ptr [esi + 024h]
and bl, 0FDh
test al, al
mov byte ptr [esi + 025h], bl
jne short loc_4b4366
test ebp, ebp
je short loc_4b4338
cmp byte ptr [ebp + 024h], 4
jl short loc_4b4338
cmp byte ptr [ebp + 025h], 2
jg short loc_4b4338
mov ecx, ebp
call near ptr sub_4abda0
mov dword ptr [esi + 028h], eax
movsx ecx, byte ptr [ebp + 025h]
add ecx, 0DBh
mov dword ptr [esi + 02Ch], ecx
mov ecx, ebp
mov dword ptr [esi + 030h], 041800000h
call near ptr sub_4abdc0
test al, al
je near ptr loc_4b46f7
or bl, 2
mov byte ptr [esi + 025h], bl
jmp near ptr loc_4b46f7
loc_4b4338:
test al, al
jne short loc_4b4366
mov eax, dword ptr [esp + 01Ch]
test eax, eax
je short loc_4b4366
cmp byte ptr [eax + 010h], 5
jne short loc_4b4366
mov edx, dword ptr ds:[_ZN16CTaskSimpleFight12m_aComboDataE]
mov dword ptr [esi + 028h], edx
mov dword ptr [esi + 02Ch], 0DCh
mov dword ptr [esi + 030h], 041800000h
jmp near ptr loc_4b46f7
loc_4b4366:
mov eax, dword ptr [esi + 01Ch]
cmp eax, 016h
jl near ptr loc_4b4461
cmp eax, 021h
jg near ptr loc_4b4461
mov bl, byte ptr [esp + 012h]
test bl, bl
je short loc_4b4392
mov ecx, edi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je near ptr loc_4b4461
loc_4b4392:
mov ecx, edi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_4b43a1
test bl, bl
je short loc_4b43c1
loc_4b43a1:
cmp dword ptr [esp + 024h], 1
jg short loc_4b43c1
test dword ptr [edi + 046Ch], 04000000h
jne short loc_4b43c1
test byte ptr [edi + 0478h], 4
je near ptr loc_4b4461
loc_4b43c1:
movzx eax, byte ptr [esi + 024h]
add eax, 01Ch
mov ecx, edi
mov dword ptr [esi + 028h], 0
mov dword ptr [esi + 030h], 041000000h
mov dword ptr [esi + 02Ch], eax
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je near ptr loc_4b46f7
mov ecx, dword ptr [esp + 048h]
mov edi, dword ptr [ecx + 0480h]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
cmp eax, dword ptr [edi + 028h]
jbe short loc_4b4455
cmp dword ptr [ecx + 0530h], 032h
je short loc_4b4455
cmp dword ptr [esi + 01Ch], 01Fh
jne short loc_4b4430
test eax, eax
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
jge short loc_4b441d
fadd dword ptr ds:[unk_858c54]
loc_4b441d:
fadd dword ptr ds:[unk_85ab04]
call near ptr __ftol2
mov dword ptr [edi + 028h], eax
jmp near ptr loc_4b46f7
loc_4b4430:
test eax, eax
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
jge short loc_4b4442
fadd dword ptr ds:[unk_858c54]
loc_4b4442:
fadd dword ptr ds:[unk_85ab00]
call near ptr __ftol2
mov dword ptr [edi + 028h], eax
jmp near ptr loc_4b46f7
loc_4b4455:
mov dword ptr [esi + 02Ch], 0BFh
jmp near ptr loc_4b46f7
loc_4b4461:
mov ecx, edi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_4b44af
cmp dword ptr [esi + 01Ch], 016h
jl short loc_4b44af
mov ecx, dword ptr [esp + 048h]
mov edi, dword ptr [ecx + 0480h]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
cmp eax, dword ptr [edi + 028h]
jbe short loc_4b4455
cmp dword ptr [ecx + 0530h], 032h
je short loc_4b4455
test eax, eax
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
jge short loc_4b44a1
fadd dword ptr ds:[unk_858c54]
loc_4b44a1:
fadd dword ptr ds:[unk_85ab04]
call near ptr __ftol2
mov dword ptr [edi + 028h], eax
loc_4b44af:
mov edx, dword ptr [esi + 01Ch]
cmp edx, 016h
jl near ptr loc_4b46ba
cmp edx, 02Fh
jg near ptr loc_4b46ba
mov ecx, dword ptr [esp + 048h]
mov eax, dword ptr [ecx + 047Ch]
lea ecx, [eax + 038h]
or edi, 0FFFFFFFFh
call near ptr dummy_4B8CA0
mov ebx, eax
test ebx, ebx
je short loc_4b44ee
mov edx, dword ptr [ebx]
mov ecx, ebx
call dword ptr [edx + 4]
cmp eax, 9
jne short loc_4b44ee
mov edi, dword ptr [ebx + 02Ch]
loc_4b44ee:
mov eax, dword ptr [esi + 020h]
cmp eax, 5
jne short loc_4b455b
mov al, byte ptr [esi + 024h]
cmp al, 2
jne short loc_4b4506
mov dword ptr [esi + 02Ch], 0ABh
jmp short loc_4b451a
loc_4b4506:
cmp al, 1
jne short loc_4b4513
mov dword ptr [esi + 02Ch], 0ADh
jmp short loc_4b451a
loc_4b4513:
mov dword ptr [esi + 02Ch], 0ACh
loc_4b451a:
cmp dword ptr [esi + 02Ch], edi
jne near ptr loc_4b46f7
loc_4b4523:
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_859024]
call near ptr __ftol2
mov ecx, 0ABh
sub ecx, eax
mov eax, ecx
cmp eax, edi
mov dword ptr [esi + 02Ch], ecx
je short loc_4b4523
jmp near ptr loc_4b46f7
loc_4b455b:
cmp eax, 6
jne short loc_4b45ad
mov al, byte ptr [esi + 024h]
cmp al, 2
jne short loc_4b4570
mov dword ptr [esi + 02Ch], 0AEh
jmp short loc_4b4584
loc_4b4570:
cmp al, 3
jne short loc_4b457d
mov dword ptr [esi + 02Ch], 0B0h
jmp short loc_4b4584
loc_4b457d:
mov dword ptr [esi + 02Ch], 0AFh
loc_4b4584:
cmp dword ptr [esi + 02Ch], edi
jne near ptr loc_4b46f7
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_4b4590:
push 3
push 0
call near ptr random
add eax, 0AEh
add esp, 8
cmp eax, edi
mov dword ptr [esi + 02Ch], eax
je short loc_4b4590
jmp near ptr loc_4b46f7
loc_4b45ad:
cmp eax, 7
jne short loc_4b45fd
mov al, byte ptr [esi + 024h]
cmp al, 2
jne short loc_4b45c2
mov dword ptr [esi + 02Ch], 0B1h
jmp short loc_4b45d6
loc_4b45c2:
cmp al, 1
jne short loc_4b45cf
mov dword ptr [esi + 02Ch], 0B3h
jmp short loc_4b45d6
loc_4b45cf:
mov dword ptr [esi + 02Ch], 0B2h
loc_4b45d6:
cmp dword ptr [esi + 02Ch], edi
jne near ptr loc_4b46f7
nop
loc_4b45e0:
push 3
push 0
call near ptr random
add eax, 0B1h
add esp, 8
cmp eax, edi
mov dword ptr [esi + 02Ch], eax
je short loc_4b45e0
jmp near ptr loc_4b46f7
loc_4b45fd:
cmp eax, 8
jne short loc_4b464d
mov al, byte ptr [esi + 024h]
cmp al, 2
jne short loc_4b4612
mov dword ptr [esi + 02Ch], 0B4h
jmp short loc_4b4626
loc_4b4612:
cmp al, 3
jne short loc_4b461f
mov dword ptr [esi + 02Ch], 0B6h
jmp short loc_4b4626
loc_4b461f:
mov dword ptr [esi + 02Ch], 0B5h
loc_4b4626:
cmp dword ptr [esi + 02Ch], edi
jne near ptr loc_4b46f7
nop
loc_4b4630:
push 3
push 0
call near ptr random
add eax, 0B4h
add esp, 8
cmp eax, edi
mov dword ptr [esi + 02Ch], eax
je short loc_4b4630
jmp near ptr loc_4b46f7
loc_4b464d:
cmp eax, 3
je short loc_4b4666
cmp eax, 4
je short loc_4b4666
movzx edx, byte ptr [esi + 024h]
add edx, 020h
mov dword ptr [esi + 02Ch], edx
jmp near ptr loc_4b46f7
loc_4b4666:
mov al, byte ptr [esi + 024h]
test al, al
jne short loc_4b4676
mov dword ptr [esi + 02Ch], 0B8h
jmp short loc_4b469b
loc_4b4676:
cmp al, 1
jne short loc_4b4683
mov dword ptr [esi + 02Ch], 0B9h
jmp short loc_4b469b
loc_4b4683:
cmp al, 2
jne short loc_4b4690
mov dword ptr [esi + 02Ch], 0B7h
jmp short loc_4b469b
loc_4b4690:
cmp al, 3
jne short loc_4b469b
mov dword ptr [esi + 02Ch], 0BAh
loc_4b469b:
cmp dword ptr [esi + 02Ch], edi
jne short loc_4b46f7
loc_4b46a0:
push 4
push 0
call near ptr random
add eax, 0B7h
add esp, 8
cmp eax, edi
mov dword ptr [esi + 02Ch], eax
je short loc_4b46a0
jmp short loc_4b46f7
loc_4b46ba:
mov cl, byte ptr [esi + 024h]
movzx eax, cl
add eax, 020h
test cl, cl
mov dword ptr [esi + 02Ch], eax
jne short loc_4b46e6
fld dword ptr [esi + 03Ch]
fadd dword ptr [esi + 038h]
fcomp dword ptr ds:[g_blendDist_]
fnstsw ax
test ah, 041h
jne short loc_4b46e6
mov dword ptr [esi + 02Ch], 025h
jmp short loc_4b46f7
loc_4b46e6:
cmp cl, 2
jne short loc_4b46f7
cmp edx, 0Fh
jg short loc_4b46f7
mov dword ptr [esi + 02Ch], 028h
loc_4b46f7:
mov al, byte ptr [esp + 04Ch]
test al, al
mov ebp, dword ptr [esp + 048h]
je short loc_4b4748
mov eax, dword ptr [ebp + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager13GetActiveTaskEv
test eax, eax
je short loc_4b4748
mov eax, dword ptr [ebp + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager13GetActiveTaskEv
mov edx, dword ptr [eax]
push esi
push 1
push ebp
mov ecx, eax
call dword ptr [edx + 018h]
test al, al
jne short loc_4b4748
mov al, byte ptr [esi + 025h]
and al, 0FDh
mov dword ptr [esi + 028h], 0
mov dword ptr [esi + 02Ch], 0C0h
mov byte ptr [esi + 025h], al
loc_4b4748:
test byte ptr [esi + 025h], 2
je near ptr loc_4b481f
mov al, byte ptr [esp + 013h]
test al, al
je near ptr loc_4b481f
movzx eax, byte ptr [esi + 024h]
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[fZero]
add eax, 018h
mov dword ptr [esi + 02Ch], eax
fnstsw ax
test ah, 041h
jne near ptr loc_4b481f
mov esi, dword ptr [esi + 014h]
mov eax, dword ptr [esi + 014h]
test eax, eax
lea ebx, [eax + 030h]
jne short loc_4b478d
lea ebx, [esi + 4]
loc_4b478d:
mov ecx, dword ptr [ebp + 014h]
test ecx, ecx
lea edi, [ecx + 030h]
jne short loc_4b479a
lea edi, [ebp + 4]
loc_4b479a:
mov eax, dword ptr [esi + 014h]
test eax, eax
lea edx, [eax + 030h]
jne short loc_4b47a7
lea edx, [esi + 4]
loc_4b47a7:
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_4b47b1
lea eax, [ebp + 4]
loc_4b47b1:
fld dword ptr [edx]
lea ecx, [esp + 024h]
fsub dword ptr [eax]
fstp dword ptr [esp + 024h]
fld dword ptr [ebx + 4]
fsub dword ptr [edi + 4]
fstp dword ptr [esp + 028h]
call near ptr sub_44e480
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 014h]
mov ecx, dword ptr [ebp + 046Ch]
and ecx, 0FFFFFFFCh
mov dword ptr [ebp + 046Ch], ecx
fchs
sub esp, 0Ch
fstp dword ptr [esp + 038h]
mov edx, dword ptr [esp + 038h]
fld dword ptr [esp + 034h]
mov ecx, esp
fmul dword ptr [esp + 020h]
mov dword ptr [ecx], edx
mov dword ptr [esp + 040h], 040A00000h
mov edx, dword ptr [esp + 040h]
fchs
fstp dword ptr [esp + 03Ch]
mov eax, dword ptr [esp + 03Ch]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov ecx, ebp
call near ptr _ZN9CPhysical14ApplyMoveForceE7CVector
loc_4b481f:
pop edi
pop esi
pop ebp
pop ebx
add esp, 034h
ret 8
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
