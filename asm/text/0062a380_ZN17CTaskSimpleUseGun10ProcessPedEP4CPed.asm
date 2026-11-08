.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CTaskSimpleUseGun__TurnPedHandAndHead:near
extern CVector__Add:near
extern CVector__Sub:near
extern TheCamera:byte
extern _Pi:byte
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN16CTaskSimpleFight11FightStrikeEP4CPedR7CVector:near
extern _ZN16CTaskSimpleFightC2EP7CEntityij:near
extern _ZN16CTaskSimpleFightD2Ev:near
extern _ZN16IKChainManager_c13IsArmPointingEiP4CPed:near
extern _ZN16IKChainManager_c9IsLookingEP4CPed:near
extern _ZN17CTaskSimpleUseGun7AbortIKEP4CPed:near
extern _ZN20CDefaultAnimCallback13DefaultAnimCBEP21CAnimBlendAssociationPv:near
extern _ZN21CAnimBlendAssociation14SetCurrentTimeEf:near
extern _ZN21CAnimBlendAssociation17SetDeleteCallbackEPFvPS_PvES1_:near
extern _ZN4CPed14GetWeaponSkillEv:near
extern _ZN4CPed15GetBonePositionER5RwV3djb:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN7CCamera28Find3rdPersonCamTargetVectorEf7CVectorRS0_S1_:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK4CPed8IsPlayerEv:near
extern _ZmlRK7CMatrixRK7CVector:near
extern __CIpow:near
extern _eh_handler_62a380:near
extern _minusPi:byte
extern _twoPi:byte
extern dummy_406D70:near
extern dummy_61C150:near
extern fZero:byte
extern g_ikChainMan:byte
extern _ZN16CTaskSimpleFight12m_aHitOffsetE:byte
extern sub_50e420:near
extern sub_608f00:near
extern sub_608f20:near
extern sub_61e3f0:near
extern sub_61e8e0:near
extern sub_624f30:near
extern unk_858b8c:byte
extern unk_858c20:byte
extern unk_858c9c:byte
extern unk_859ef8:byte
extern unk_862cd0:byte
extern unk_86d61c:byte
extern unk_86d620:byte
extern unk_86d624:byte
extern unk_8d2e64:byte
extern unk_b6f1a8:byte
extern unk_c17738:byte
extern unk_c17780:byte
public _ZN17CTaskSimpleUseGun10ProcessPedEP4CPed
public loc_62a3be
public loc_62a3da
public loc_62a3fc
public loc_62a441
public loc_62a44d
public loc_62a488
public loc_62a49e
public loc_62a4a8
public loc_62a4e4
public loc_62a50d
public loc_62a532
public loc_62a54d
public loc_62a565
public loc_62a56d
public loc_62a58d
public loc_62a595
public loc_62a5ab
public loc_62a5af
public loc_62a5b3
public loc_62a5b5
public loc_62a5d0
public loc_62a5f6
public loc_62a606
public loc_62a623
public loc_62a638
public loc_62a657
public loc_62a67c
public loc_62a771
public loc_62a789
public loc_62a795
public loc_62a798
public loc_62a7d2
public loc_62a855
public loc_62a89a
public loc_62a8d2
public loc_62a8d9
public loc_62a901
public loc_62a945
public loc_62a95f
public loc_62a976
public loc_62a98f
public loc_62a99a
public loc_62a9cd
public loc_62a9e5
public loc_62aa2b
public loc_62aa43
public loc_62aa48
public loc_62aa68
public loc_62aa8e
public loc_62aad3
public loc_62aae6
public loc_62ab05
public loc_62ab20
public loc_62ab35
public loc_62ab5e
public loc_62ab6f
public loc_62ab80
public loc_62abc6
public loc_62abe1
public loc_62ac08
public loc_62ac0c
public loc_62ac17
public loc_62ac1f
public loc_62ac32
public loc_62ac36
public loc_62ac65
public loc_62ac6e
public loc_62ac70
public loc_62ac82
public loc_62ac99
public loc_62acf8
public loc_62ad04
public loc_62ad07
public loc_62ad20
public loc_62ad59
public loc_62ad5c
public loc_62ad9f
public loc_62adb6
public loc_62addc
public loc_62ade8
public loc_62adeb
public loc_62ae25
public loc_62ae38
public loc_62ae75
public loc_62ae79
public loc_62ae7d
public loc_62aeb6
public loc_62aecf
public loc_62aefa
public loc_62af1a
public loc_62af27
public loc_62af3c
.text segment byte public use32 'CODE'
_ZN17CTaskSimpleUseGun10ProcessPedEP4CPed:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_62a380
push eax
mov dword ptr fs:[0], esp
sub esp, 074h
push ebx
push ebp
push esi
mov esi, ecx
mov al, byte ptr [esi + 03Ah]
test al, al
push edi
mov edi, dword ptr [esp + 094h]
je short loc_62a3be
push edi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
jne short loc_62a3be
mov byte ptr [esi + 03Ah], al
loc_62a3be:
mov al, byte ptr [esi + 039h]
xor ebx, ebx
test al, al
je short loc_62a3da
push edi
push ebx
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c13IsArmPointingEiP4CPed
test al, al
jne short loc_62a3da
mov byte ptr [esi + 039h], al
loc_62a3da:
cmp dword ptr [esi + 030h], ebx
mov byte ptr [esi + 0Dh], 0
jne short loc_62a44d
mov eax, dword ptr [edi + 0480h]
cmp eax, ebx
je short loc_62a3fc
mov al, byte ptr [eax + 020h]
cmp al, byte ptr [edi + 0718h]
jne near ptr loc_62a5b3
loc_62a3fc:
movsx ecx, byte ptr [edi + 0718h]
imul ecx, ecx, 01Ch
mov ebp, dword ptr [ecx + edi*1 + 05A0h]
lea eax, [ecx + edi*1 + 05A0h]
mov ecx, edi
call near ptr _ZN4CPed14GetWeaponSkillEv
push eax
push ebp
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov dword ptr [esi + 030h], eax
mov ecx, dword ptr [eax]
add esp, 8
cmp ecx, ebx
je short loc_62a441
mov edx, dword ptr [eax + 018h]
shr edx, 8
test dl, 1
jne short loc_62a441
mov dword ptr [esi + 014h], ebx
mov dword ptr [esi + 018h], ebx
jmp short loc_62a488
loc_62a441:
mov byte ptr [esi + 8], 1
mov dword ptr [esi + 030h], ebx
jmp near ptr loc_62af27
loc_62a44d:
movsx eax, byte ptr [edi + 0718h]
imul eax, eax, 01Ch
mov ebp, dword ptr [eax + edi*1 + 05A0h]
lea eax, [eax + edi*1 + 05A0h]
mov ecx, edi
call near ptr _ZN4CPed14GetWeaponSkillEv
push eax
push ebp
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov ecx, dword ptr [esi + 030h]
add esp, 8
cmp ecx, eax
je short loc_62a488
mov edx, dword ptr [esi]
push ebx
push 1
push edi
mov ecx, esi
call dword ptr [edx + 018h]
loc_62a488:
mov eax, dword ptr [esi + 030h]
mov ecx, dword ptr [eax + 018h]
shr ecx, 2
test cl, 1
je short loc_62a49e
cmp dword ptr [edi + 0480h], ebx
jne short loc_62a4a8
loc_62a49e:
or dword ptr [edi + 0474h], 08000h
loc_62a4a8:
mov al, byte ptr [esi + 8]
test al, al
jne near ptr loc_62af1a
mov ebp, dword ptr [edi + 0480h]
cmp ebp, ebx
je short loc_62a4e4
fld dword ptr [ebp + 02Ch]
fcomp qword ptr ds:[unk_859ef8]
fnstsw ax
test ah, 041h
jne short loc_62a4e4
fld dword ptr ds:[unk_8d2e64]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
call near ptr __CIpow
fmul dword ptr [ebp + 02Ch]
fstp dword ptr [ebp + 02Ch]
loc_62a4e4:
mov al, byte ptr [esi + 9]
test al, al
je near ptr loc_62aefa
mov byte ptr [esi + 038h], 0FFh
mov eax, dword ptr [edi + 046Ch]
shr eax, 01Ah
and eax, 1
je short loc_62a50d
test dword ptr [edi + 0474h], 040000h
jne short loc_62a532
loc_62a50d:
cmp eax, ebx
jne near ptr loc_62a5d0
test byte ptr [edi + 0476h], 1
je near ptr loc_62a5d0
mov edx, dword ptr [esi + 030h]
mov eax, dword ptr [edx + 018h]
shr eax, 1
test al, 1
jne near ptr loc_62a5d0
loc_62a532:
cmp byte ptr [esi + 010h], 5
je short loc_62a54d
mov cl, byte ptr [esi + 0Fh]
cmp cl, 5
jne near ptr loc_62a606
cmp dword ptr [esi + 02Ch], ebx
jne near ptr loc_62a606
loc_62a54d:
mov ebp, dword ptr [esi + 02Ch]
cmp ebp, ebx
jne near ptr loc_62a657
push edi
mov ecx, esi
call near ptr sub_624f30
cmp dword ptr [esi + 02Ch], ebx
jne short loc_62a56d
loc_62a565:
mov ecx, esi
push edi
call near ptr _ZN17CTaskSimpleUseGun7AbortIKEP4CPed
loc_62a56d:
mov ecx, dword ptr [esi + 030h]
mov edx, dword ptr [ecx + 018h]
shr edx, 1
test dl, 1
je short loc_62a58d
test dword ptr [edi + 046Ch], 04000000h
jne short loc_62a58d
mov al, byte ptr [esi + 0Ah]
test al, al
je short loc_62a595
loc_62a58d:
push edi
mov ecx, esi
call near ptr sub_61e3f0
loc_62a595:
mov al, byte ptr [esi + 0Fh]
cmp al, 6
jge short loc_62a5af
cmp al, 4
jne short loc_62a5ab
mov al, byte ptr [esi + 010h]
cmp al, 2
je short loc_62a5af
cmp al, 3
je short loc_62a5af
loc_62a5ab:
mov byte ptr [esi + 0Fh], 0
loc_62a5af:
mov byte ptr [esi + 9], 0
loc_62a5b3:
xor al, al
loc_62a5b5:
mov ecx, dword ptr [esp + 084h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 080h
ret 4
loc_62a5d0:
cmp byte ptr [esi + 0Fh], 5
jne near ptr loc_62a54d
cmp byte ptr [esi + 010h], 3
jg near ptr loc_62a54d
mov ecx, dword ptr [esi + 02Ch]
cmp ecx, ebx
je short loc_62a5f6
push ebx
push offset _ZN20CDefaultAnimCallback13DefaultAnimCBEP21CAnimBlendAssociationPv
call near ptr _ZN21CAnimBlendAssociation17SetDeleteCallbackEPFvPS_PvES1_
loc_62a5f6:
push edi
mov ecx, esi
mov dword ptr [esi + 02Ch], ebx
call near ptr _ZN17CTaskSimpleUseGun7AbortIKEP4CPed
jmp near ptr loc_62a54d
loc_62a606:
mov eax, dword ptr [esi + 02Ch]
cmp eax, ebx
jne short loc_62a623
cmp cl, 1
jl near ptr loc_62a54d
cmp cl, 3
jg near ptr loc_62a54d
cmp eax, ebx
je short loc_62a638
loc_62a623:
mov dword ptr [eax + 01Ch], 0C0800000h
mov eax, dword ptr [esi + 02Ch]
and byte ptr [eax + 02Eh], 0FEh
mov eax, dword ptr [esi + 02Ch]
or byte ptr [eax + 02Eh], 4
loc_62a638:
push edi
mov ecx, esi
call near ptr _ZN17CTaskSimpleUseGun7AbortIKEP4CPed
cmp byte ptr [esi + 010h], 3
mov byte ptr [esi + 0Ch], 1
jne near ptr loc_62a56d
mov byte ptr [esi + 010h], 1
jmp near ptr loc_62a56d
loc_62a657:
mov cl, byte ptr [esi + 010h]
cmp cl, 4
jne short loc_62a67c
mov ax, word ptr [ebp + 02Ch]
cmp ax, 0E2h
je near ptr loc_62ac99
cmp ax, 0E3h
je near ptr loc_62ac99
jmp near ptr loc_62ac82
loc_62a67c:
cmp cl, 5
jne near ptr loc_62a7d2
fld dword ptr [ebp + 018h]
mov ebx, dword ptr [edi + 046Ch]
fcomp dword ptr ds:[unk_858c20]
shr ebx, 01Ah
and ebx, 1
fnstsw ax
test ah, 041h
jne near ptr loc_62a771
fld dword ptr [ebp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 1
jne near ptr loc_62a771
fld dword ptr [ebp + 020h]
fcomp dword ptr [ebx*4 + unk_c17738]
fnstsw ax
test ah, 041h
jne near ptr loc_62a771
fld dword ptr [ebp + 028h]
fld dword ptr [ebp + 020h]
fsub st(0), st(1)
fcomp dword ptr [ebx*4 + unk_c17738]
fnstsw ax
fstp st(0)
db 084h,0E1h ; test cl, ah
jp near ptr loc_62a771
movzx eax, byte ptr [ebx + unk_c17780]
mov ecx, dword ptr [edi + 014h]
lea edx, [eax + eax*2]
lea eax, [edx*4 + _ZN16CTaskSimpleFight12m_aHitOffsetE]
push eax
push ecx
lea ecx, [esp + 034h]
push ecx
call near ptr _ZmlRK7CMatrixRK7CVector
mov edx, dword ptr [esi + 01Ch]
add esp, 0Ch
push 04E20h
push 0Bh
push edx
lea ecx, [esp + 068h]
call near ptr _ZN16CTaskSimpleFightC2EP7CEntityij
mov eax, dword ptr [esi + 02Ch]
lea ecx, [esp + 02Ch]
push ecx
xor ebp, ebp
push edi
lea ecx, [esp + 064h]
mov dword ptr [esp + 094h], ebp
mov byte ptr [esp + 088h], 010h
mov byte ptr [esp + 089h], bl
mov byte ptr [esp + 08Bh], 0Bh
mov dword ptr [esp + 080h], eax
call near ptr _ZN16CTaskSimpleFight11FightStrikeEP4CPedR7CVector
lea ecx, [esp + 05Ch]
mov dword ptr [esp + 078h], ebp
mov dword ptr [esp + 08Ch], 0FFFFFFFFh
call near ptr _ZN16CTaskSimpleFightD2Ev
loc_62a771:
mov ecx, dword ptr [esi + 01Ch]
test ecx, ecx
je near ptr loc_62ac99
mov eax, dword ptr [edi + 014h]
test eax, eax
lea edx, [eax + 030h]
jne short loc_62a789
lea edx, [edi + 4]
loc_62a789:
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_62a795
add eax, 030h
jmp short loc_62a798
loc_62a795:
lea eax, [ecx + 4]
loc_62a798:
push edx
push eax
lea edx, [esp + 034h]
push edx
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 02Ch], ecx
fld dword ptr [esp + 02Ch]
fchs
mov dword ptr [esp + 030h], edx
fld dword ptr [esp + 030h]
fpatan
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [esp + 028h], eax
fstp dword ptr [edi + 055Ch]
jmp near ptr loc_62ac99
loc_62a7d2:
test cl, cl
jle near ptr loc_62ac70
cmp cl, 4
jge near ptr loc_62ac6e
fld dword ptr [ebp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 1
jne near ptr loc_62ac6e
mov ecx, dword ptr [esp + 094h]
mov ebx, dword ptr [ecx + 046Ch]
mov edi, dword ptr [esi + 030h]
shr ebx, 01Ah
and ebx, 0FFFFFF01h
push ebx
mov ecx, edi
call near ptr sub_608f00
fstp dword ptr [esp + 010h]
push ebx
mov ecx, edi
call near ptr sub_608f20
fstp dword ptr [esp + 014h]
push ebx
mov ecx, edi
call near ptr dummy_61C150
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 014h]
mov al, byte ptr [esi + 010h]
cmp al, 2
fsub dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b8c]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 01Ch]
je short loc_62a855
cmp al, 3
jne short loc_62a8d2
loc_62a855:
fld dword ptr [ebp + 018h]
mov edi, dword ptr [esp + 094h]
fcomp dword ptr ds:[unk_862cd0]
fnstsw ax
test ah, 5
jnp short loc_62a89a
movsx edx, byte ptr [edi + 0718h]
imul edx, edx, 01Ch
cmp dword ptr [edx + edi*1 + 05A4h], 2
je short loc_62a89a
test byte ptr [ebp + 02Eh], 1
jne short loc_62a8d9
fld dword ptr [ebp + 020h]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 044h
jp short loc_62a8d9
or byte ptr [ebp + 02Eh], 1
jmp short loc_62a8d9
loc_62a89a:
test byte ptr [ebp + 02Eh], 1
je short loc_62a8d9
fld dword ptr [ebp + 020h]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 1
jne short loc_62a8d9
fld dword ptr [ebp + 028h]
fsubr dword ptr [ebp + 020h]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jp short loc_62a8d9
mov eax, dword ptr [esp + 010h]
and byte ptr [ebp + 02Eh], 0FEh
mov ecx, dword ptr [esi + 02Ch]
push eax
call near ptr _ZN21CAnimBlendAssociation14SetCurrentTimeEf
jmp short loc_62a8d9
loc_62a8d2:
mov edi, dword ptr [esp + 094h]
loc_62a8d9:
mov edx, dword ptr [esi + 030h]
mov ecx, dword ptr [edx + 018h]
shr ecx, 0Ah
test cl, 1
mov ebp, 0C0800000h
je near ptr loc_62a99a
mov dl, byte ptr [esi + 010h]
cmp dl, 2
je short loc_62a901
cmp dl, 3
jne near ptr loc_62aa48
loc_62a901:
mov ecx, dword ptr [esi + 02Ch]
fld dword ptr [ecx + 020h]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jne near ptr loc_62aa48
fld dword ptr [ecx + 020h]
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 5
jp near ptr loc_62aa48
test byte ptr [ecx + 02Eh], 1
je near ptr loc_62aa48
mov al, byte ptr [esi + 0Bh]
test al, al
je short loc_62a95f
cmp dl, 3
jne short loc_62a945
cmp word ptr [esi + 036h], 0
jg short loc_62a95f
loc_62a945:
mov al, byte ptr [esi + 0Fh]
cmp al, 2
je short loc_62a95f
cmp al, 3
je short loc_62a95f
and byte ptr [ecx + 02Eh], 0FEh
mov edx, dword ptr [esi + 02Ch]
mov dword ptr [edx + 01Ch], ebp
jmp near ptr loc_62aa48
loc_62a95f:
mov bl, byte ptr [esi + 0Dh]
mov al, byte ptr [esi + 0Fh]
or bl, 1
db 03Ah,0C2h ; cmp al, dl
mov byte ptr [esi + 0Dh], bl
mov byte ptr [esi + 0Bh], 1
jle short loc_62a976
mov byte ptr [esi + 010h], al
loc_62a976:
cmp byte ptr [esi + 010h], 3
mov byte ptr [esi + 0Fh], 0
jne short loc_62a98f
xor eax, eax
mov ax, word ptr [esi + 036h]
test ax, ax
jg near ptr loc_62aa43
loc_62a98f:
mov word ptr [esi + 036h], 0
jmp near ptr loc_62aa48
loc_62a99a:
mov ecx, dword ptr [esi + 02Ch]
test byte ptr [ecx + 02Eh], 1
je short loc_62a9e5
fld dword ptr [ecx + 020h]
fcomp dword ptr [esp + 018h]
fnstsw ax
test ah, 041h
jne short loc_62a9e5
fld dword ptr [ecx + 028h]
fsubr dword ptr [ecx + 020h]
fcomp dword ptr [esp + 018h]
fnstsw ax
test ah, 041h
jp short loc_62a9e5
mov al, byte ptr [esi + 010h]
cmp al, 2
je short loc_62a9cd
cmp al, 3
jne short loc_62a9e5
loc_62a9cd:
or byte ptr [esi + 0Dh], 1
xor eax, eax
mov ax, word ptr [esi + 036h]
test ax, ax
mov byte ptr [esi + 0Bh], 1
jle short loc_62a9e5
dec eax
mov word ptr [esi + 036h], ax
loc_62a9e5:
mov eax, dword ptr [edx + 018h]
shr eax, 0Bh
test al, 1
je short loc_62aa48
test dword ptr [edi + 0474h], 020000h
jne short loc_62aa48
test byte ptr [ecx + 02Eh], 1
je short loc_62aa48
fld dword ptr [ecx + 020h]
fcomp dword ptr [esp + 01Ch]
fnstsw ax
test ah, 041h
jne short loc_62aa48
fld dword ptr [ecx + 028h]
fsubr dword ptr [ecx + 020h]
fcomp dword ptr [esp + 01Ch]
fnstsw ax
test ah, 041h
jp short loc_62aa48
mov al, byte ptr [esi + 010h]
cmp al, 2
je short loc_62aa2b
cmp al, 3
jne short loc_62aa48
loc_62aa2b:
mov dl, byte ptr [esi + 0Dh]
xor eax, eax
mov ax, word ptr [esi + 036h]
or dl, 2
test ax, ax
mov byte ptr [esi + 0Dh], dl
mov byte ptr [esi + 0Bh], 1
jle short loc_62aa48
loc_62aa43:
dec eax
mov word ptr [esi + 036h], ax
loc_62aa48:
mov ecx, dword ptr [esi + 02Ch]
mov bl, byte ptr [ecx + 02Eh]
and bl, 1
jne near ptr loc_62ab35
mov dl, byte ptr [esi + 010h]
cmp dl, 1
jne short loc_62aa68
cmp byte ptr [esi + 0Fh], dl
jle near ptr loc_62ab35
loc_62aa68:
fld dword ptr [ecx + 020h]
mov eax, dword ptr [ecx + 014h]
fld dword ptr [eax + 010h]
fcompp
fnstsw ax
test ah, 041h
je short loc_62aa8e
fld dword ptr [ecx + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 1
jne near ptr loc_62ab35
loc_62aa8e:
cmp dl, 4
jg short loc_62aad3
cmp byte ptr [esi + 0Fh], 4
jg short loc_62aad3
fld dword ptr [ecx + 018h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_62ab05
fld dword ptr [ecx + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 1
jne short loc_62ab05
movsx edx, byte ptr [edi + 0718h]
imul edx, edx, 01Ch
cmp dword ptr [edx + edi*1 + 05A4h], 2
je short loc_62ab05
or byte ptr [ecx + 02Eh], 1
jmp short loc_62ab05
loc_62aad3:
mov eax, dword ptr [esi + 030h]
mov edx, dword ptr [eax + 018h]
shr edx, 012h
test dl, 1
jne short loc_62aae6
mov dword ptr [ecx + 01Ch], ebp
jmp short loc_62ab05
loc_62aae6:
or byte ptr [ecx + 02Eh], 1
mov ecx, dword ptr [esi + 02Ch]
fld dword ptr [ecx + 020h]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jp short loc_62ab05
mov eax, dword ptr [esp + 014h]
push eax
call near ptr _ZN21CAnimBlendAssociation14SetCurrentTimeEf
loc_62ab05:
mov al, byte ptr [esi + 0Fh]
cmp al, 2
je short loc_62ab20
cmp al, 3
je short loc_62ab20
cmp byte ptr [esi + 010h], 1
jne short loc_62ab80
cmp al, 1
je short loc_62ab80
mov byte ptr [esi + 010h], 0
jmp short loc_62ab80
loc_62ab20:
cmp al, 3
mov byte ptr [esi + 010h], al
mov byte ptr [esi + 0Fh], 0
jne short loc_62ab80
mov cx, word ptr [esi + 034h]
mov word ptr [esi + 036h], cx
jmp short loc_62ab80
loc_62ab35:
cmp byte ptr [esi + 010h], 1
jne short loc_62ab80
test bl, bl
je short loc_62ab80
fld dword ptr [ecx + 020h]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 1
jne short loc_62ab5e
fld dword ptr [ecx + 028h]
fsubr dword ptr [ecx + 020h]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jnp short loc_62ab6f
loc_62ab5e:
fld dword ptr [ecx + 028h]
fadd dword ptr [ecx + 020h]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 1
jne short loc_62ab80
loc_62ab6f:
mov edx, dword ptr [esp + 010h]
and byte ptr [ecx + 02Eh], 0FEh
mov ecx, dword ptr [esi + 02Ch]
push edx
call near ptr _ZN21CAnimBlendAssociation14SetCurrentTimeEf
loc_62ab80:
mov ecx, dword ptr [esi + 02Ch]
fld dword ptr [ecx + 020h]
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 041h
jne near ptr loc_62ac36
fld dword ptr [ecx + 028h]
fsubr dword ptr [ecx + 020h]
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 041h
jp near ptr loc_62ac36
mov al, byte ptr [esi + 0Fh]
cmp al, 2
je short loc_62abe1
cmp al, 3
je short loc_62abe1
cmp byte ptr [esi + 010h], 3
jne short loc_62abc6
cmp word ptr [esi + 036h], 0
jle short loc_62abc6
cmp al, 4
jne short loc_62abe1
loc_62abc6:
cmp al, 1
jne short loc_62ac36
mov eax, dword ptr [esp + 010h]
push eax
call near ptr _ZN21CAnimBlendAssociation14SetCurrentTimeEf
mov eax, dword ptr [esi + 02Ch]
and byte ptr [eax + 02Eh], 0FEh
mov byte ptr [esi + 010h], 1
jmp short loc_62ac32
loc_62abe1:
mov edx, dword ptr [esp + 010h]
push edx
call near ptr _ZN21CAnimBlendAssociation14SetCurrentTimeEf
movsx eax, byte ptr [edi + 0718h]
imul eax, eax, 01Ch
cmp dword ptr [eax + edi*1 + 05A4h], 2
mov eax, dword ptr [esi + 02Ch]
jne short loc_62ac08
and byte ptr [eax + 02Eh], 0FEh
jmp short loc_62ac0c
loc_62ac08:
or byte ptr [eax + 02Eh], 1
loc_62ac0c:
mov al, byte ptr [esi + 0Fh]
cmp al, 2
je short loc_62ac17
cmp al, 3
jne short loc_62ac36
loc_62ac17:
cmp al, byte ptr [esi + 010h]
jle short loc_62ac1f
mov byte ptr [esi + 010h], al
loc_62ac1f:
cmp al, 3
jne short loc_62ac32
cmp word ptr [esi + 036h], 0
jne short loc_62ac32
mov cx, word ptr [esi + 034h]
mov word ptr [esi + 036h], cx
loc_62ac32:
mov byte ptr [esi + 0Fh], 0
loc_62ac36:
mov ecx, dword ptr [esi + 02Ch]
fld dword ptr [ecx + 020h]
mov edx, dword ptr [esi + 030h]
fcomp dword ptr [edx + 058h]
fnstsw ax
test ah, 041h
jne short loc_62ac99
cmp byte ptr [esi + 0Fh], 7
jne short loc_62ac99
xor eax, eax
mov byte ptr [esi + 8], 1
mov ax, word ptr [ecx + 02Eh]
shr eax, 0Ah
test al, 1
jne short loc_62ac65
mov dword ptr [ecx + 01Ch], ebp
jmp short loc_62ac99
loc_62ac65:
mov dword ptr [ecx + 01Ch], 0BF800000h
jmp short loc_62ac99
loc_62ac6e:
test cl, cl
loc_62ac70:
jne short loc_62ac99
fld dword ptr [ebp + 018h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_62ac99
loc_62ac82:
fld dword ptr [ebp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 1
jne short loc_62ac99
mov dword ptr [ebp + 01Ch], 0C0800000h
loc_62ac99:
mov edi, dword ptr [esp + 094h]
xor bl, bl
mov byte ptr [esi + 0Eh], bl
mov ecx, dword ptr [edi + 0528h]
shr ecx, 2
test cl, 1
je near ptr loc_62aecf
mov ecx, dword ptr [esi + 01Ch]
test ecx, ecx
je short loc_62ad20
mov dl, byte ptr [ecx + 036h]
and dl, 7
cmp dl, 3
jne short loc_62acf8
push 0
push 3
lea eax, [esp + 028h]
push eax
call near ptr _ZN4CPed15GetBonePositionER5RwV3djb
mov ecx, dword ptr [esi + 01Ch]
fld dword ptr [ecx + 0540h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp near ptr loc_62adb6
mov bl, 1
jmp near ptr loc_62adb6
loc_62acf8:
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_62ad04
add eax, 030h
jmp short loc_62ad07
loc_62ad04:
lea eax, [ecx + 4]
loc_62ad07:
mov edx, dword ptr [eax]
mov dword ptr [esp + 020h], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 024h], ecx
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 028h], edx
jmp near ptr loc_62adb6
loc_62ad20:
mov ecx, edi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_62ad9f
cmp word ptr ds:[unk_b6f1a8], 035h
jne short loc_62ad9f
mov eax, dword ptr [edi + 014h]
test eax, eax
mov dword ptr [esp + 02Ch], 0
mov dword ptr [esp + 030h], 0
mov dword ptr [esp + 034h], 03F333333h
je short loc_62ad59
add eax, 030h
jmp short loc_62ad5c
loc_62ad59:
lea eax, [edi + 4]
loc_62ad5c:
lea ecx, [esp + 02Ch]
push ecx
push eax
lea edx, [esp + 040h]
push edx
call near ptr CVector__Add
add esp, 0Ch
lea ecx, [esp + 020h]
push ecx
lea edx, [esp + 048h]
push edx
mov edx, dword ptr [eax]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
push 041A00000h
mov ecx, offset TheCamera
call near ptr _ZN7CCamera28Find3rdPersonCamTargetVectorEf7CVectorRS0_S1_
jmp short loc_62adb6
loc_62ad9f:
lea ecx, [esi + 020h]
mov edx, dword ptr [ecx]
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 020h], edx
mov dword ptr [esp + 024h], eax
mov dword ptr [esp + 028h], ecx
loc_62adb6:
fld dword ptr [esp + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_62addc
fld dword ptr [esp + 024h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_62aeb6
loc_62addc:
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_62ade8
add eax, 030h
jmp short loc_62adeb
loc_62ade8:
lea eax, [edi + 4]
loc_62adeb:
push eax
lea ecx, [esp + 024h]
call near ptr dummy_406D70
lea ecx, [esp + 020h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 020h]
fchs
fld dword ptr [esp + 024h]
fpatan
fsub dword ptr [edi + 0558h]
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 041h
jne short loc_62ae25
fsub dword ptr ds:[_twoPi]
jmp short loc_62ae38
loc_62ae25:
fcom dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jp short loc_62ae38
fadd dword ptr ds:[_twoPi]
loc_62ae38:
movzx edx, bl
mov dword ptr [esp + 01Ch], edx
fild dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_86d624]
fld dword ptr ds:[unk_86d61c]
fsub st(0), st(1)
fld st(2)
fcompp
fnstsw ax
test ah, 041h
je short loc_62ae75
fld dword ptr ds:[unk_86d620]
fadd st(0), st(1)
fxch st(1)
fxch st(2)
fcompp
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_62ae7d
jmp short loc_62ae79
loc_62ae75:
fstp st(0)
fstp st(0)
loc_62ae79:
mov byte ptr [esi + 0Eh], 1
loc_62ae7d:
lea eax, [esp + 050h]
push eax
mov ecx, edi
call near ptr sub_50e420
test bl, bl
je short loc_62aeb6
fld dword ptr [esp + 024h]
fmul dword ptr [eax + 4]
fld dword ptr [esp + 028h]
fmul dword ptr [eax + 8]
faddp st(1), st(0)
fld dword ptr [esp + 020h]
fmul dword ptr [eax]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_858c9c]
fnstsw ax
test ah, 5
jp short loc_62aeb6
mov byte ptr [esi + 0Eh], 1
loc_62aeb6:
test dword ptr [edi + 046Ch], 04000000h
jne short loc_62aecf
test byte ptr [edi + 0476h], 1
je short loc_62aecf
mov byte ptr [esi + 0Eh], 1
loc_62aecf:
mov al, byte ptr [esi + 010h]
test al, al
je near ptr loc_62a565
cmp al, 4
jge near ptr loc_62a565
mov al, byte ptr [esi + 0Eh]
test al, al
jne near ptr loc_62a565
push edi
mov ecx, esi
call near ptr CTaskSimpleUseGun__TurnPedHandAndHead
jmp near ptr loc_62a56d
loc_62aefa:
mov byte ptr [esi + 0Bh], 0
mov dword ptr [esi + 014h], ebx
mov dword ptr [esi + 018h], ebx
mov al, byte ptr [esi + 038h]
mov cl, al
dec cl
test al, al
mov byte ptr [esi + 038h], cl
jne near ptr loc_62a5b3
mov byte ptr [esi + 8], 1
loc_62af1a:
push 0C0800000h
push edi
mov ecx, esi
call near ptr sub_61e8e0
loc_62af27:
push edi
mov ecx, esi
call near ptr _ZN17CTaskSimpleUseGun7AbortIKEP4CPed
mov edi, dword ptr [edi + 0480h]
cmp edi, ebx
je short loc_62af3c
mov dword ptr [edi + 02Ch], ebx
loc_62af3c:
mov al, 1
jmp near ptr loc_62a5b5
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
