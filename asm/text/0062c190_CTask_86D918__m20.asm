.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN21CTaskSimpleGunControlC2EP7CEntityPK7CVectorS4_asi:near
extern CTaskComplexMoveSeekEntity__ctor:near
extern CVector__MagnitudeSqr:near
extern CVector__Scale_0:near
extern CVector__Sub:near
extern _ZN10CPedGroups12GetPedsGroupEPK4CPed:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN15CTaskSimpleDuckC2Ehts:near
extern _ZN16CPedIntelligence20SetTaskDuckSecondaryEt:near
extern _ZN16CPedIntelligence22ClearTaskDuckSecondaryEv:near
extern _ZN20CTaskSimpleGoToPointC2EiRK7CVectorfbb:near
extern _ZN4CPed14GetWeaponSkillEv:near
extern _ZN4CPed17ReleaseCoverPointEv:near
extern _ZN4CPed3SayEtjfhhh:near
extern _ZN5CTasknwEj:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb:near
extern _ZNK12CTaskManager16GetTaskSecondaryEi:near
extern _ZNK7CWeapon11IsTypeMeleeEv:near
extern _eh_handler_62c190:near
extern _rand:near
extern fOne:byte
extern g_blendDist_:byte
extern loc_600000:near
extern sub_621500:near
extern sub_626fc0:near
extern sub_698dd0:near
extern sub_6992b0:near
extern sub_699570:near
extern unk_85862c:byte
extern unk_858b3c:byte
extern unk_858b44:byte
extern unk_858b90:byte
extern unk_858c80:byte
extern unk_858c98:byte
extern unk_858cc8:byte
extern unk_858ccc:byte
extern unk_858f34:byte
extern unk_858f84:byte
extern unk_859e30:byte
extern unk_859e34:byte
public CTask_86D918__m20
public loc_62c224
public loc_62c233
public loc_62c236
public loc_62c2bf
public loc_62c2c4
public loc_62c2de
public loc_62c30b
public loc_62c322
public loc_62c324
public loc_62c339
public loc_62c368
public loc_62c377
public loc_62c37a
public loc_62c3bc
public loc_62c3c7
public loc_62c3cb
public loc_62c3d7
public loc_62c3df
public loc_62c40a
public loc_62c411
public loc_62c457
public loc_62c493
public loc_62c4b4
public loc_62c4c3
public loc_62c4db
public loc_62c4e5
public loc_62c4ef
public loc_62c542
public loc_62c551
public loc_62c5df
public loc_62c5e1
public loc_62c5f8
public loc_62c61d
public loc_62c620
public loc_62c655
public loc_62c658
public loc_62c682
public loc_62c685
public loc_62c761
public loc_62c772
public loc_62c7c3
public loc_62c7c5
public loc_62c81c
public loc_62c827
public loc_62c838
public loc_62c845
public loc_62c849
public loc_62c894
public loc_62c897
public loc_62c8c6
public loc_62c8c9
public loc_62c8f6
public loc_62c8f9
public loc_62c944
public loc_62c947
public loc_62c98e
public loc_62c9d1
public loc_62c9d3
public loc_62c9e5
public loc_62ca3a
public loc_62ca43
public loc_62cabe
public loc_62cac0
public loc_62caca
public loc_62cafd
public loc_62cb0a
public loc_62cb9d
public loc_62cbf3
public loc_62cc04
public loc_62cc42
public loc_62cc4f
public loc_62cc55
public loc_62cc6c
public loc_62ccae
public loc_62ccca
.text segment byte public use32 'CODE'
CTask_86D918__m20:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_62c190
push eax
mov dword ptr fs:[0], esp
sub esp, 048h
push ebx
push ebp
push esi
mov esi, ecx
mov eax, dword ptr [esi + 0Ch]
test eax, eax
push edi
je near ptr loc_62c324
movsx ecx, byte ptr [eax + 0718h]
imul ecx, ecx, 01Ch
lea ecx, [ecx + eax*1 + 05A0h]
mov dword ptr [esp + 010h], 0
call near ptr _ZNK7CWeapon11IsTypeMeleeEv
mov edi, dword ptr [esp + 068h]
movsx edx, byte ptr [edi + 0718h]
mov bl, al
neg bl
sbb bl, bl
imul edx, edx, 01Ch
mov ebp, dword ptr [edx + edi*1 + 05A0h]
lea eax, [edx + edi*1 + 05A0h]
mov ecx, edi
inc bl
call near ptr _ZN4CPed14GetWeaponSkillEv
push eax
push ebp
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov dword ptr [esp + 020h], eax
mov eax, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], eax
mov eax, dword ptr [edi + 014h]
add esp, 8
test eax, eax
lea ecx, [eax + 030h]
jne short loc_62c224
lea ecx, [edi + 4]
loc_62c224:
mov eax, dword ptr [esi + 0Ch]
mov edx, dword ptr [eax + 014h]
test edx, edx
je short loc_62c233
lea eax, [edx + 030h]
jmp short loc_62c236
loc_62c233:
add eax, 4
loc_62c236:
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
fsub dword ptr [ecx]
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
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
fstp dword ptr [esp + 068h]
call dword ptr [edx + 010h]
cmp eax, 0387h
jg near ptr loc_62c493
je near ptr loc_62c4b4
cmp eax, 0384h
jg near ptr loc_62c40a
je near ptr loc_62c3df
cmp eax, 0CAh
jl near ptr loc_62c3c7
cmp eax, 0CBh
jle short loc_62c2de
cmp eax, 019Fh
jne near ptr loc_62c3c7
push edi
mov ecx, esi
call near ptr sub_621500
test al, al
mov ecx, esi
push edi
je short loc_62c2bf
push 03FCh
jmp short loc_62c2c4
loc_62c2bf:
push 0CAh
loc_62c2c4:
call near ptr sub_626fc0
mov ebp, eax
and dword ptr [edi + 046Ch], 0FBFFFFFFh
mov dword ptr [esi + 058h], 0
jmp short loc_62c322
loc_62c2de:
test dword ptr [edi + 046Ch], offset loc_600000
mov ecx, edi
jne short loc_62c339
push 0
push 0
push 0
push 03F800000h
push 0
push 090h
call near ptr _ZN4CPed3SayEtjfhhh
push edi
push 038Bh
mov ecx, esi
loc_62c30b:
call near ptr sub_626fc0
mov ebp, eax
mov eax, dword ptr [esi + 058h]
test eax, eax
jne short loc_62c322
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 058h], ecx
loc_62c322:
mov eax, ebp
loc_62c324:
mov ecx, dword ptr [esp + 058h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 054h
ret 4
loc_62c339:
movsx eax, byte ptr [edi + 0718h]
imul eax, eax, 01Ch
mov ebp, dword ptr [eax + edi*1 + 05A0h]
call near ptr _ZN4CPed14GetWeaponSkillEv
push eax
push ebp
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov ebp, eax
mov eax, dword ptr [edi + 014h]
add esp, 8
test eax, eax
lea edx, [eax + 030h]
jne short loc_62c368
lea edx, [edi + 4]
loc_62c368:
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_62c377
lea eax, [ecx + 030h]
jmp short loc_62c37a
loc_62c377:
add eax, 4
loc_62c37a:
push edx
push eax
lea ecx, [esp + 03Ch]
push ecx
call near ptr CVector__Sub
fld dword ptr [ebp + 4]
fstp dword ptr [esp + 074h]
add esp, 0Ch
lea ecx, [esp + 034h]
call near ptr CVector__MagnitudeSqr
fld dword ptr [esp + 068h]
fmul dword ptr [esp + 068h]
fcompp
fnstsw ax
test ah, 041h
jne short loc_62c3d7
push edi
mov ecx, esi
call near ptr sub_621500
test al, al
je short loc_62c3d7
push edi
push 03FCh
loc_62c3bc:
mov ecx, esi
call near ptr sub_626fc0
mov dword ptr [esp + 010h], eax
loc_62c3c7:
mov ebp, dword ptr [esp + 010h]
loc_62c3cb:
mov dword ptr [esi + 058h], 0
jmp near ptr loc_62c322
loc_62c3d7:
push edi
push 0CAh
jmp short loc_62c3bc
loc_62c3df:
push edi
mov ecx, esi
call near ptr sub_621500
test al, al
mov ecx, esi
push edi
jne near ptr loc_62c4c3
push 0CAh
call near ptr sub_626fc0
mov ebp, eax
mov dword ptr [esi + 058h], 0
jmp near ptr loc_62c322
loc_62c40a:
cmp eax, 0385h
jne short loc_62c3c7
loc_62c411:
mov ecx, dword ptr [edi + 046Ch]
test ecx, 0200000h
jne near ptr loc_62cc55
fld dword ptr [esp + 068h]
fcomp dword ptr ds:[unk_858b3c]
fnstsw ax
test ah, 5
jnp near ptr loc_62cc42
fld dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858c98]
fcom dword ptr ds:[unk_858f84]
fnstsw ax
test ah, 5
jnp short loc_62c457
fstp st(0)
fld dword ptr ds:[unk_858f84]
loc_62c457:
fld dword ptr [esp + 068h]
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne near ptr loc_62c551
test ecx, 0400000h
jne near ptr loc_62cc55
fld dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858cc8]
fcom dword ptr ds:[g_blendDist_]
fnstsw ax
test ah, 5
jp short loc_62c4e5
fstp dword ptr [esp + 010h]
jmp short loc_62c4ef
loc_62c493:
cmp eax, 03FDh
jg near ptr loc_62ccca
cmp eax, 03FCh
jge near ptr loc_62c411
cmp eax, 038Bh
jne near ptr loc_62c3c7
loc_62c4b4:
push edi
mov ecx, esi
call near ptr sub_621500
test al, al
mov ecx, esi
push edi
je short loc_62c4db
loc_62c4c3:
push 03FCh
call near ptr sub_626fc0
mov ebp, eax
mov dword ptr [esi + 058h], 0
jmp near ptr loc_62c322
loc_62c4db:
push 0CAh
jmp near ptr loc_62c30b
loc_62c4e5:
fstp st(0)
mov dword ptr [esp + 010h], 041A00000h
loc_62c4ef:
push 04Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 068h], eax
test eax, eax
mov dword ptr [esp + 060h], 0
je short loc_62c542
mov edx, dword ptr ds:[unk_859e34]
mov ecx, dword ptr ds:[unk_859e30]
push 1
push 1
push edx
mov edx, dword ptr [esp + 01Ch]
push ecx
mov ecx, dword ptr [esi + 0Ch]
push edx
push 03E8h
push 0C350h
push ecx
mov ecx, eax
call near ptr CTaskComplexMoveSeekEntity__ctor
mov dword ptr [esp + 060h], 0FFFFFFFFh
jmp near ptr loc_62cc4f
loc_62c542:
xor eax, eax
mov dword ptr [esp + 060h], 0FFFFFFFFh
jmp near ptr loc_62cc4f
loc_62c551:
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 03FCh
jne near ptr loc_62c5f8
mov eax, dword ptr [esi + 8]
mov cl, byte ptr [eax + 039h]
test cl, cl
je near ptr loc_62c5f8
test dword ptr [edi + 046Ch], offset loc_600000
jne short loc_62c5f8
push 0
push 0
push 0
push 03F800000h
push 0
push 090h
mov ecx, edi
call near ptr _ZN4CPed3SayEtjfhhh
push 04Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 060h], 1
je short loc_62c5df
mov ecx, dword ptr ds:[unk_859e34]
mov edx, dword ptr ds:[unk_859e30]
push 1
push 1
push ecx
mov ecx, dword ptr [esi + 0Ch]
push edx
push 040000000h
push 03E8h
push 0C350h
push ecx
mov ecx, eax
call near ptr CTaskComplexMoveSeekEntity__ctor
jmp short loc_62c5e1
loc_62c5df:
xor eax, eax
loc_62c5e1:
test eax, eax
mov dword ptr [esp + 060h], 0FFFFFFFFh
mov ebp, eax
jne near ptr loc_62cc6c
jmp near ptr loc_62c849
loc_62c5f8:
test bl, bl
je near ptr loc_62c845
mov edx, dword ptr [edi + 0788h]
test edx, edx
je near ptr loc_62c845
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_62c61d
lea eax, [ecx + 030h]
jmp short loc_62c620
loc_62c61d:
add eax, 4
loc_62c620:
mov ebp, dword ptr [eax]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], ebp
mov ebp, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], ebp
push edx
mov dword ptr [ecx + 8], eax
call near ptr sub_698dd0
add esp, 010h
test al, al
je near ptr loc_62c845
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_62c655
lea eax, [ecx + 030h]
jmp short loc_62c658
loc_62c655:
add eax, 4
loc_62c658:
mov edx, dword ptr [edi + 0788h]
lea ecx, [esp + 034h]
push ecx
push eax
push edi
push edx
call near ptr sub_699570
add esp, 010h
test al, al
je near ptr loc_62c845
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_62c682
add eax, 030h
jmp short loc_62c685
loc_62c682:
lea eax, [edi + 4]
loc_62c685:
lea ecx, [esp + 034h]
push ecx
push eax
lea edx, [esp + 048h]
push edx
call near ptr CVector__Sub
fld dword ptr [eax + 4]
fld dword ptr [eax]
add esp, 0Ch
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fstp st(2)
fstp st(0)
fsqrt
fcomp dword ptr ds:[unk_858f34]
fnstsw ax
test ah, 5
jp near ptr loc_62c838
mov eax, dword ptr [edi + 0788h]
mov cl, byte ptr [eax + 1]
test cl, cl
jne near ptr loc_62c772
fld dword ptr [esp + 068h]
fcomp dword ptr ds:[unk_858ccc]
fnstsw ax
test ah, 5
jp near ptr loc_62c838
test byte ptr [edi + 046Fh], 1
jne near ptr loc_62c838
call near ptr _rand
test al, 3
jne near ptr loc_62c838
mov eax, dword ptr [edi + 047Ch]
push 1
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager16GetTaskSecondaryEi
test eax, eax
jne near ptr loc_62c838
push eax
push eax
push eax
push 03F800000h
push eax
push 055h
mov ecx, edi
call near ptr _ZN4CPed3SayEtjfhhh
push 028h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 060h], 2
je short loc_62c761
push -1
push 09C4h
push 0
mov ecx, eax
call near ptr _ZN15CTaskSimpleDuckC2Ehts
mov dword ptr [esp + 060h], 0FFFFFFFFh
mov ebp, eax
jmp near ptr loc_62c827
loc_62c761:
xor eax, eax
mov dword ptr [esp + 060h], 0FFFFFFFFh
mov ebp, eax
jmp near ptr loc_62c827
loc_62c772:
call near ptr _rand
test al, 1
jne near ptr loc_62c838
mov ecx, dword ptr [esp + 018h]
mov edx, dword ptr [ecx + 018h]
shr edx, 8
test dl, 1
jne near ptr loc_62c838
push 03Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 060h], 3
je short loc_62c7c3
mov ecx, dword ptr [esi + 0Ch]
push -1
push 5
push 3
push 0
push 0
push ecx
mov ecx, eax
call near ptr _ZN21CTaskSimpleGunControlC2EP7CEntityPK7CVectorS4_asi
jmp short loc_62c7c5
loc_62c7c3:
xor eax, eax
loc_62c7c5:
mov cl, byte ptr [esi + 035h]
test cl, cl
setne cl
mov byte ptr [eax + 03Ah], cl
mov byte ptr [esi + 035h], 0
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add edx, 01388h
mov dword ptr [esi + 010h], edx
mov ebp, eax
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 014h], eax
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, 09C4h
mov dword ptr [esi + 02Ch], ecx
mov byte ptr [esi + 031h], 1
mov byte ptr [esi + 032h], 1
mov edx, dword ptr [edi + 0788h]
cmp byte ptr [edx + 1], 1
mov dword ptr [esp + 060h], 0FFFFFFFFh
jne short loc_62c81c
mov byte ptr [esi + 031h], 0
loc_62c81c:
mov ecx, dword ptr [edi + 047Ch]
call near ptr _ZN16CPedIntelligence22ClearTaskDuckSecondaryEv
loc_62c827:
test ebp, ebp
jne near ptr loc_62cc6c
mov ecx, edi
call near ptr _ZN4CPed17ReleaseCoverPointEv
jmp short loc_62c849
loc_62c838:
mov ebp, dword ptr [esp + 010h]
mov ecx, edi
call near ptr _ZN4CPed17ReleaseCoverPointEv
jmp short loc_62c849
loc_62c845:
mov ebp, dword ptr [esp + 010h]
loc_62c849:
mov al, byte ptr [esi + 030h]
test al, al
jle near ptr loc_62c9e5
fld dword ptr [esp + 068h]
fcomp dword ptr ds:[unk_858b44]
fnstsw ax
test ah, 041h
jne near ptr loc_62c9e5
test bl, bl
je near ptr loc_62c9e5
call near ptr _rand
test al, 1
je near ptr loc_62c9e5
mov ecx, edi
call near ptr _ZN4CPed17ReleaseCoverPointEv
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_62c894
lea eax, [ecx + 030h]
jmp short loc_62c897
loc_62c894:
add eax, 4
loc_62c897:
cmp byte ptr [esi + 030h], 2
sete cl
push ecx
push eax
push edi
call near ptr sub_6992b0
add esp, 0Ch
test eax, eax
mov dword ptr [edi + 0788h], eax
je near ptr loc_62c9e5
mov ecx, dword ptr [esi + 0Ch]
mov edx, dword ptr [ecx + 014h]
test edx, edx
je short loc_62c8c6
lea ecx, [edx + 030h]
jmp short loc_62c8c9
loc_62c8c6:
add ecx, 4
loc_62c8c9:
lea edx, [esp + 028h]
push edx
push ecx
push edi
push eax
call near ptr sub_699570
fld dword ptr [esp + 040h]
fadd dword ptr ds:[fOne]
mov eax, dword ptr [esi + 0Ch]
add esp, 010h
fstp dword ptr [esp + 030h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_62c8f6
lea eax, [ecx + 030h]
jmp short loc_62c8f9
loc_62c8f6:
add eax, 4
loc_62c8f9:
push eax
lea eax, [esp + 02Ch]
push eax
lea ecx, [esp + 054h]
push ecx
call near ptr CVector__Sub
fld dword ptr [eax + 4]
fld dword ptr [eax]
add esp, 0Ch
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fstp st(2)
fstp st(0)
fsqrt
fld dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858f34]
fcompp
fnstsw ax
test ah, 041h
jne near ptr loc_62ca3a
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_62c944
add eax, 030h
jmp short loc_62c947
loc_62c944:
lea eax, [edi + 4]
loc_62c947:
push 0
push 0
push 0
push 0
push 0
push 1
push 1
push eax
lea edx, [esp + 048h]
push edx
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_62ca3a
push edi
call near ptr _ZN10CPedGroups12GetPedsGroupEPK4CPed
add esp, 4
test eax, eax
je short loc_62c98e
push 0
push 0
push 0
push 03F800000h
push 0
push 041h
mov ecx, edi
call near ptr _ZN4CPed3SayEtjfhhh
loc_62c98e:
mov ecx, dword ptr [edi + 047Ch]
push 01770h
call near ptr _ZN16CPedIntelligence20SetTaskDuckSecondaryEt
push 030h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 060h], 4
je short loc_62c9d1
push 0
push 1
push 03F000000h
lea ecx, [esp + 034h]
push ecx
push 6
mov ecx, eax
call near ptr _ZN20CTaskSimpleGoToPointC2EiRK7CVectorfbb
jmp short loc_62c9d3
loc_62c9d1:
xor eax, eax
loc_62c9d3:
test eax, eax
mov dword ptr [esp + 060h], 0FFFFFFFFh
mov ebp, eax
jne near ptr loc_62cc6c
loc_62c9e5:
fld dword ptr [esp + 068h]
fcomp dword ptr ds:[unk_85862c]
fnstsw ax
test ah, 041h
jne near ptr loc_62caca
call near ptr _rand
and eax, 3
sub eax, 0
je short loc_62ca43
dec eax
jne near ptr loc_62caca
test dword ptr [edi + 046Ch], 0400000h
jne near ptr loc_62caca
mov byte ptr [esi + 031h], 2
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add edx, 07D0h
mov dword ptr [esi + 02Ch], edx
mov byte ptr [esi + 032h], 0
jmp near ptr loc_62caca
loc_62ca3a:
mov ecx, edi
call near ptr _ZN4CPed17ReleaseCoverPointEv
jmp short loc_62c9e5
loc_62ca43:
test dword ptr [edi + 046Ch], 0400000h
jne short loc_62caca
fld dword ptr [esp + 068h]
push 0
fsub dword ptr ds:[unk_858b90]
push 0
push 0
push 03F800000h
push 0
fstp dword ptr [esp + 024h]
push 090h
mov ecx, edi
call near ptr _ZN4CPed3SayEtjfhhh
push 04Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 060h], 5
je short loc_62cabe
mov ecx, dword ptr ds:[unk_859e34]
mov edx, dword ptr ds:[unk_859e30]
push 1
push 1
push ecx
mov ecx, dword ptr [esp + 01Ch]
push edx
mov edx, dword ptr [esi + 0Ch]
push ecx
push 03E8h
push 0C350h
push edx
mov ecx, eax
call near ptr CTaskComplexMoveSeekEntity__ctor
jmp short loc_62cac0
loc_62cabe:
xor eax, eax
loc_62cac0:
mov dword ptr [esp + 060h], 0FFFFFFFFh
mov ebp, eax
loc_62caca:
fld dword ptr [esp + 068h]
fcomp dword ptr ds:[unk_858c80]
fnstsw ax
test ah, 041h
jne near ptr loc_62cc04
call near ptr _rand
test al, 3
jne near ptr loc_62cc04
mov byte ptr [esi + 031h], 0
call near ptr _rand
test al, 1
je short loc_62cafd
mov byte ptr [esi + 031h], 1
loc_62cafd:
mov ecx, dword ptr [edi + 014h]
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_62cb0a
lea eax, [edi + 4]
loc_62cb0a:
mov edx, dword ptr [eax]
mov dword ptr [esp + 028h], edx
mov edx, dword ptr [eax + 4]
push 040200000h
push ecx
mov dword ptr [esp + 034h], edx
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 024h]
push ecx
mov dword ptr [esp + 03Ch], eax
call near ptr CVector__Scale_0
mov al, byte ptr [esi + 031h]
add esp, 0Ch
cmp al, 1
push 0
push 0
push 0
push 1
push 0
push 1
push 1
jne short loc_62cb9d
fld dword ptr [esp + 038h]
fadd dword ptr [esp + 044h]
fstp dword ptr [esp + 050h]
mov edx, dword ptr [esp + 050h]
fld dword ptr [esp + 03Ch]
mov dword ptr [esp + 038h], edx
fadd dword ptr [esp + 048h]
lea edx, [esp + 038h]
push edx
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 044h]
mov eax, dword ptr [esp + 058h]
fadd dword ptr [esp + 050h]
mov dword ptr [esp + 040h], eax
lea eax, [esp + 048h]
push eax
fstp dword ptr [esp + 060h]
mov ecx, dword ptr [esp + 060h]
mov dword ptr [esp + 048h], ecx
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
jne short loc_62cbf3
mov byte ptr [esi + 031h], al
jmp short loc_62cbf3
loc_62cb9d:
fld dword ptr [esp + 044h]
fsub dword ptr [esp + 038h]
fstp dword ptr [esp + 050h]
mov ecx, dword ptr [esp + 050h]
fld dword ptr [esp + 048h]
mov dword ptr [esp + 038h], ecx
fsub dword ptr [esp + 03Ch]
lea ecx, [esp + 038h]
push ecx
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 050h]
mov edx, dword ptr [esp + 058h]
fsub dword ptr [esp + 044h]
mov dword ptr [esp + 040h], edx
lea edx, [esp + 048h]
push edx
fstp dword ptr [esp + 060h]
mov eax, dword ptr [esp + 060h]
mov dword ptr [esp + 048h], eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
jne short loc_62cbf3
mov byte ptr [esi + 031h], 1
loc_62cbf3:
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add eax, 07D0h
mov dword ptr [esi + 02Ch], eax
mov byte ptr [esi + 032h], 0
loc_62cc04:
test ebp, ebp
jne short loc_62cc6c
push edi
mov ecx, esi
call near ptr sub_621500
test al, al
jne short loc_62cc42
call near ptr _rand
test al, 3
jne short loc_62cc55
call near ptr _rand
cmp eax, 03FFFh
setl cl
mov byte ptr [esi + 031h], cl
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add edx, 07D0h
mov dword ptr [esi + 02Ch], edx
mov byte ptr [esi + 032h], 0
jmp short loc_62cc55
loc_62cc42:
push edi
push 03FCh
mov ecx, esi
call near ptr sub_626fc0
loc_62cc4f:
mov ebp, eax
test ebp, ebp
jne short loc_62cc6c
loc_62cc55:
push edi
push 0CAh
mov ecx, esi
call near ptr sub_626fc0
mov ebp, eax
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 014h], eax
loc_62cc6c:
call near ptr _rand
test al, 1
je near ptr loc_62c3cb
mov al, byte ptr [esi + 030h]
test al, al
jle near ptr loc_62c3cb
test byte ptr [edi + 046Fh], 1
jne near ptr loc_62c3cb
mov eax, dword ptr [edi + 0788h]
test eax, eax
je short loc_62ccae
mov al, byte ptr [eax + 1]
cmp al, 1
je near ptr loc_62c3cb
cmp al, 2
je near ptr loc_62c3cb
loc_62ccae:
mov ecx, dword ptr [edi + 047Ch]
push 01770h
call near ptr _ZN16CPedIntelligence20SetTaskDuckSecondaryEt
mov dword ptr [esi + 058h], 0
jmp near ptr loc_62c322
loc_62ccca:
cmp eax, 0516h
jne near ptr loc_62c3c7
xor ebp, ebp
mov dword ptr [esi + 058h], ebp
jmp near ptr loc_62c322
db 090h
.text ends
end
