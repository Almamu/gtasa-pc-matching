.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskSimpleSay@@QAE@IH@Z:near
extern CTaskComplexEvasiveStep__ctor:near
extern CTaskComplexFallAndGetUp__ctor_0:near
extern CTaskComplexHitResponse__ctor:near
extern _ZN28CTaskComplexFollowPointRouteC2EiRK11CPointRouteiffbbb:near
extern CVector__Magnitude:near
extern CVector__Sub:near
extern CheckTaskGoToPOINT:near
extern _ZN10CPedGroups12GetPedsGroupEPK4CPed:near
extern _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih:near
extern _ZN5CTasknwEj:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern _ZNK12CTaskManager21GetSimplestActiveTaskEv:near
extern _ZNK16CPedIntelligence14FindTaskByTypeEi:near
extern _ZNK19CPedGroupMembership9GetLeaderEv:near
extern _ZNK4CPed8IsPlayerEv:near
extern _eh_handler_4bdb80:near
extern aComppedcollped:byte
extern fZero:byte
extern g_ikChainMan:byte
extern randomf:near
extern sub_421050:near
extern sub_4bc470:near
extern sub_5f3bc0:near
extern sub_5f6110:near
extern sub_601d70:near
extern unk_858b1c:byte
extern unk_858c84:byte
extern unk_85aae0:byte
extern unk_85ad74:byte
extern unk_85ba50:byte
extern unk_86f828:byte
extern unk_86fc98:byte
extern unk_86fc9c:byte
public sub_4bdb80
public loc_4bdbd3
public loc_4bdbe1
public loc_4bdc1e
public loc_4bdc46
public loc_4bdc9a
public loc_4bdca2
public loc_4bdcc7
public loc_4bdcd3
public loc_4bdcfe
public loc_4bdd18
public loc_4bdd97
public loc_4bdddc
public loc_4bddee
public loc_4bde1a
public loc_4bdea6
public loc_4bdeb3
public loc_4bdec1
public loc_4bdec4
public loc_4bdef0
public loc_4bdf01
public loc_4bdf49
public loc_4bdf55
public loc_4bdfd2
public loc_4bdfe0
public loc_4be05d
public loc_4be077
public loc_4be0fa
public loc_4be0fc
public loc_4be10b
public loc_4be129
public loc_4be13e
public loc_4be188
public loc_4be21c
public loc_4be21e
public loc_4be229
public loc_4be28b
public loc_4be29c
public loc_4be2ed
public loc_4be313
public loc_4be31d
public loc_4be32f
public loc_4be33c
public loc_4be34f
public loc_4be365
public loc_4be3a0
public loc_4be3cc
public loc_4be3dc
public loc_4be3fe
public loc_4be424
public loc_4be426
public loc_4be4a5
public loc_4be4b7
public loc_4be4c4
public loc_4be4d7
public loc_4be50f
public loc_4be511
public loc_4be57b
public loc_4be58d
public loc_4be5e0
public loc_4be60c
public loc_4be61c
public loc_4be643
public loc_4be659
public loc_4be65b
public loc_4be6b5
public loc_4be6d5
public loc_4be6ff
public loc_4be701
public loc_4be720
public loc_4be74e
public loc_4be750
public loc_4be76d
public loc_4be78a
public loc_4be7b2
.text segment byte public use32 'CODE'
sub_4bdb80:
push -1
push offset _eh_handler_4bdb80
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 0ECh
push ebx
mov ebx, dword ptr [esp + 0100h]
push ebp
mov ebp, dword ptr [ebx + 014h]
test ebp, ebp
push esi
mov esi, ecx
mov dword ptr [esp + 018h], ebp
je near ptr loc_4be7b2
mov eax, dword ptr [ebp + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager21GetSimplestActiveTaskEv
mov ecx, dword ptr [esi]
mov eax, dword ptr [ecx + 014h]
test eax, eax
lea edx, [eax + 030h]
jne short loc_4bdbd3
lea edx, [ecx + 4]
loc_4bdbd3:
push edi
mov edi, dword ptr [ebp + 014h]
test edi, edi
lea eax, [edi + 030h]
jne short loc_4bdbe1
lea eax, [ebp + 4]
loc_4bdbe1:
fld dword ptr [eax]
mov byte ptr [esp + 012h], 1
fsub dword ptr [edx]
fld dword ptr [eax + 4]
fsub dword ptr [edx + 4]
fld dword ptr [eax + 8]
mov eax, dword ptr [ecx + 014h]
fsub dword ptr [edx + 8]
fld st(0)
fmul dword ptr [eax + 018h]
fld st(2)
fmul dword ptr [eax + 014h]
faddp st(1), st(0)
fld st(3)
fmul dword ptr [eax + 010h]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 1
je short loc_4bdc1e
mov byte ptr [esp + 012h], 0
loc_4bdc1e:
fmul dword ptr [edi + 018h]
mov byte ptr [esp + 013h], 1
fxch st(1)
fmul dword ptr [edi + 014h]
faddp st(1), st(0)
fxch st(1)
fmul dword ptr [edi + 010h]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jnp short loc_4bdc46
mov byte ptr [esp + 013h], 0
loc_4bdc46:
movsx eax, word ptr [ebx + 030h]
movsx ebx, word ptr [ebx + 032h]
push ecx
mov dword ptr [esp + 034h], eax
mov dword ptr [esp + 01Ch], 0
call near ptr _ZN10CPedGroups12GetPedsGroupEPK4CPed
mov edi, eax
add esp, 4
test edi, edi
je near ptr loc_4be05d
lea ecx, [edi + 8]
call near ptr _ZNK19CPedGroupMembership9GetLeaderEv
mov ecx, dword ptr [esp + 01Ch]
push ecx
mov dword ptr [esp + 024h], eax
call near ptr _ZN10CPedGroups12GetPedsGroupEPK4CPed
mov ebp, eax
add esp, 4
test ebp, ebp
je short loc_4bdc9a
lea ecx, [ebp + 8]
call near ptr _ZNK19CPedGroupMembership9GetLeaderEv
mov dword ptr [esp + 014h], eax
jmp short loc_4bdca2
loc_4bdc9a:
mov dword ptr [esp + 014h], 0
loc_4bdca2:
cmp edi, ebp
mov byte ptr [esp + 012h], 0
jne short loc_4bdcd3
mov eax, dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 020h]
cmp eax, ecx
mov byte ptr [esp + 012h], 1
mov edx, 080000000h
jne short loc_4bdcc7
or dword ptr [eax + 0474h], edx
loc_4bdcc7:
mov eax, dword ptr [esi]
cmp eax, ecx
jne short loc_4bdcd3
or dword ptr [eax + 0474h], edx
loc_4bdcd3:
mov ecx, dword ptr [esp + 01Ch]
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_4bdcfe
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 0104h], 0
jmp near ptr loc_4be2ed
loc_4bdcfe:
test ebp, ebp
mov eax, dword ptr [esp + 030h]
je near ptr loc_4bdfd2
cmp eax, 1
je short loc_4bdd18
cmp ebx, 1
jne near ptr loc_4be78a
loc_4bdd18:
mov al, byte ptr [esp + 012h]
test al, al
jne near ptr loc_4bddee
push 03F800000h
push 0
call near ptr randomf
fcomp dword ptr ds:[unk_858c84]
add esp, 8
fnstsw ax
test ah, 5
jp near ptr loc_4bde1a
push 03F800000h
push 0
call near ptr randomf
fcom dword ptr ds:[unk_85ad74]
add esp, 8
fnstsw ax
test ah, 5
jp short loc_4bdd97
mov edx, dword ptr [esp + 01Ch]
fstp st(0)
mov eax, dword ptr [esi]
push 0
push 3
push 01F4h
push 03E800000h
push 1
push 0
push 5
push 07D0h
push edx
push eax
push offset aComppedcollped
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
jmp near ptr loc_4bde1a
loc_4bdd97:
fcomp dword ptr ds:[unk_85ba50]
fnstsw ax
test ah, 5
jp short loc_4bde1a
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0104h], 1
je short loc_4bdddc
push -1
push 01Ch
mov ecx, eax
call near ptr ??0CTaskSimpleSay@@QAE@IH@Z
mov dword ptr [esp + 0104h], 0FFFFFFFFh
mov dword ptr [esi + 02Ch], eax
jmp short loc_4bde1a
loc_4bdddc:
xor eax, eax
mov dword ptr [esp + 0104h], 0FFFFFFFFh
mov dword ptr [esi + 02Ch], eax
jmp short loc_4bde1a
loc_4bddee:
mov ecx, dword ptr [esp + 01Ch]
cmp ecx, dword ptr [esp + 014h]
je short loc_4bde1a
mov eax, dword ptr [esp + 020h]
test eax, eax
je near ptr loc_4be78a
mov edx, eax
mov ecx, dword ptr [edx + 047Ch]
call near ptr sub_601d70
cmp eax, 1
jne near ptr loc_4be78a
loc_4bde1a:
mov eax, dword ptr [esi]
mov ecx, dword ptr [eax + 047Ch]
push 04B7h
call near ptr _ZNK16CPedIntelligence14FindTaskByTypeEi
mov ecx, dword ptr [esi]
mov ebx, eax
mov eax, dword ptr [ecx + 047Ch]
push 0395h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
mov edx, dword ptr [esi]
mov ecx, dword ptr [edx + 047Ch]
push 0384h
mov edi, eax
call near ptr _ZNK16CPedIntelligence14FindTaskByTypeEi
mov ebp, eax
mov eax, dword ptr [esi]
mov ecx, dword ptr [eax + 047Ch]
push 038Bh
call near ptr _ZNK16CPedIntelligence14FindTaskByTypeEi
mov dword ptr [esp + 014h], eax
mov al, byte ptr [esp + 012h]
test al, al
je near ptr loc_4bdf49
test ebx, ebx
je near ptr loc_4bdf55
mov ecx, dword ptr [ebx + 010h]
test ecx, ecx
je near ptr loc_4bdf49
mov edx, dword ptr [esp + 014h]
test edx, edx
je near ptr loc_4bdf49
test edi, edi
jne short loc_4bdea6
test ebp, ebp
je near ptr loc_4bdf49
loc_4bdea6:
mov eax, dword ptr [ecx + 014h]
test eax, eax
lea edx, [eax + 030h]
jne short loc_4bdeb3
lea edx, [ecx + 4]
loc_4bdeb3:
mov eax, dword ptr [esi]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_4bdec1
lea eax, [ecx + 030h]
jmp short loc_4bdec4
loc_4bdec1:
add eax, 4
loc_4bdec4:
push edx
push eax
lea ecx, [esp + 02Ch]
push ecx
call near ptr CVector__Sub
add esp, 0Ch
lea ecx, [esp + 024h]
mov dword ptr [esp + 02Ch], 0
call near ptr CVector__Magnitude
fstp dword ptr [esp + 020h]
test edi, edi
je short loc_4bdef0
or byte ptr [edi + 05Ch], 2
loc_4bdef0:
test ebp, ebp
je short loc_4bdf01
fld dword ptr [esp + 020h]
fadd dword ptr ds:[unk_858b1c]
fstp dword ptr [ebp + 018h]
loc_4bdf01:
fld dword ptr [esp + 020h]
push ecx
fadd dword ptr ds:[unk_858b1c]
mov ecx, dword ptr [esp + 018h]
fstp dword ptr [esp]
call near ptr sub_4bc470
fld dword ptr [esp + 020h]
fcomp dword ptr ds:[unk_86f828]
fnstsw ax
test ah, 5
jp near ptr loc_4be78a
mov edx, dword ptr [esp + 024h]
mov eax, dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 02Ch]
add ebx, 020h
mov dword ptr [ebx], edx
mov dword ptr [ebx + 4], eax
mov dword ptr [ebx + 8], ecx
jmp near ptr loc_4be78a
loc_4bdf49:
test ebx, ebx
je short loc_4bdf55
test al, al
jne near ptr loc_4be78a
loc_4bdf55:
mov edx, dword ptr [esi]
mov eax, dword ptr [edx + 014h]
add eax, 010h
mov ecx, dword ptr [eax]
mov dword ptr [esp + 024h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 028h], edx
fld dword ptr [esp + 028h]
mov eax, dword ptr [eax + 8]
fchs
mov dword ptr [esp + 02Ch], eax
fstp dword ptr [esp + 028h]
lea ecx, [esp + 024h]
mov dword ptr [esp + 02Ch], 0
call near ptr _ZN7CVector9NormaliseEv
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0104h], 2
je near ptr loc_4be643
mov edx, dword ptr [esp + 01Ch]
lea ecx, [esp + 024h]
push ecx
push edx
mov ecx, eax
call near ptr CTaskComplexEvasiveStep__ctor
mov dword ptr [esp + 0104h], 0FFFFFFFFh
mov dword ptr [esp + 018h], eax
jmp near ptr loc_4be78a
loc_4bdfd2:
cmp eax, 1
je short loc_4bdfe0
cmp ebx, 1
jne near ptr loc_4be78a
loc_4bdfe0:
mov eax, dword ptr [esi]
mov eax, dword ptr [eax + 014h]
add eax, 010h
mov ecx, dword ptr [eax]
mov dword ptr [esp + 024h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 028h], edx
fld dword ptr [esp + 028h]
mov eax, dword ptr [eax + 8]
fchs
mov dword ptr [esp + 02Ch], eax
fstp dword ptr [esp + 028h]
lea ecx, [esp + 024h]
mov dword ptr [esp + 02Ch], 0
call near ptr _ZN7CVector9NormaliseEv
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0104h], 3
je near ptr loc_4be643
mov edx, dword ptr [esp + 01Ch]
lea ecx, [esp + 024h]
push ecx
push edx
mov ecx, eax
call near ptr CTaskComplexEvasiveStep__ctor
mov dword ptr [esp + 0104h], 0FFFFFFFFh
mov dword ptr [esp + 018h], eax
jmp near ptr loc_4be78a
loc_4be05d:
mov eax, dword ptr [esp + 030h]
cmp eax, 4
jne near ptr loc_4be313
cmp ebx, 1
je short loc_4be077
test ebx, ebx
jne near ptr loc_4be188
loc_4be077:
mov al, byte ptr [esp + 012h]
test al, al
je near ptr loc_4be13e
mov edi, dword ptr [esp + 0114h]
test edi, edi
je short loc_4be10b
push edi
call near ptr CheckTaskGoToPOINT
add esp, 4
test al, al
je short loc_4be10b
mov edx, dword ptr [esi]
push 0
lea ecx, [esp + 038h]
push ecx
lea eax, [edi + 0Ch]
push eax
push ebp
push edx
mov dword ptr [esp + 048h], 0
call near ptr sub_5f6110
push 03Ch
call near ptr _ZN5CTasknwEj
add esp, 018h
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0104h], 4
je short loc_4be0fa
mov ecx, dword ptr ds:[unk_86fc9c]
mov edx, dword ptr ds:[unk_86fc98]
push 1
push 1
push 0
push ecx
push edx
push 0
lea ecx, [esp + 04Ch]
push ecx
push 4
mov ecx, eax
call near ptr _ZN28CTaskComplexFollowPointRouteC2EiRK11CPointRouteiffbbb
jmp short loc_4be0fc
loc_4be0fa:
xor eax, eax
loc_4be0fc:
mov dword ptr [esp + 0104h], 0FFFFFFFFh
mov dword ptr [esp + 018h], eax
loc_4be10b:
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 0104h], 5
jmp near ptr loc_4be2ed
loc_4be129:
xor eax, eax
mov dword ptr [esp + 0104h], 0FFFFFFFFh
mov dword ptr [esi + 02Ch], eax
jmp near ptr loc_4be78a
loc_4be13e:
mov edx, dword ptr [esi]
push 0
push 3
push 01F4h
push 03E800000h
push 1
push 0
push 5
push 07D0h
push ebp
push edx
push offset aComppedcollped
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 0104h], 6
jmp near ptr loc_4be2ed
loc_4be188:
cmp ebx, 4
jne near ptr loc_4be4b7
mov al, byte ptr [esp + 012h]
test al, al
je near ptr loc_4be29c
mov edi, dword ptr [esp + 0114h]
push edi
call near ptr CheckTaskGoToPOINT
add esp, 4
or ebx, 0FFFFFFFFh
test al, al
je short loc_4be229
mov edx, dword ptr [esi]
push 0
lea ecx, [esp + 09Ch]
push ecx
lea eax, [edi + 0Ch]
push eax
push ebp
push edx
mov dword ptr [esp + 0ACh], 0
call near ptr sub_5f6110
push 03Ch
call near ptr _ZN5CTasknwEj
add esp, 018h
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0104h], 7
je short loc_4be21c
mov ecx, dword ptr ds:[unk_86fc9c]
mov edx, dword ptr ds:[unk_86fc98]
push 1
push 1
push 0
push ecx
push edx
push 0
lea ecx, [esp + 0B0h]
push ecx
push 4
mov ecx, eax
call near ptr _ZN28CTaskComplexFollowPointRouteC2EiRK11CPointRouteiffbbb
jmp short loc_4be21e
loc_4be21c:
xor eax, eax
loc_4be21e:
mov dword ptr [esp + 0104h], ebx
mov dword ptr [esp + 018h], eax
loc_4be229:
mov edx, dword ptr [esi]
push 0
push 3
push 01F4h
push 03E800000h
push 1
push 0
push 5
push 07D0h
push ebp
push edx
push offset aComppedcollped
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0104h], 8
je short loc_4be28b
push ebx
push 01Ch
mov ecx, eax
call near ptr ??0CTaskSimpleSay@@QAE@IH@Z
mov dword ptr [esp + 0104h], ebx
mov dword ptr [esi + 02Ch], eax
jmp near ptr loc_4be78a
loc_4be28b:
xor eax, eax
mov dword ptr [esp + 0104h], ebx
mov dword ptr [esi + 02Ch], eax
jmp near ptr loc_4be78a
loc_4be29c:
mov al, byte ptr [esp + 013h]
test al, al
je near ptr loc_4be78a
mov eax, dword ptr [esi]
push 0
push 3
push 01F4h
push 03E800000h
push 1
push 0
push 5
push 07D0h
push ebp
push eax
push offset aComppedcollped
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 0104h], 9
loc_4be2ed:
test eax, eax
je near ptr loc_4be129
push -1
push 01Ch
mov ecx, eax
call near ptr ??0CTaskSimpleSay@@QAE@IH@Z
mov dword ptr [esp + 0104h], 0FFFFFFFFh
mov dword ptr [esi + 02Ch], eax
jmp near ptr loc_4be78a
loc_4be313:
cmp eax, 6
je short loc_4be31d
cmp eax, 7
jne short loc_4be32f
loc_4be31d:
cmp ebx, 6
je near ptr loc_4be58d
cmp ebx, 7
je near ptr loc_4be58d
loc_4be32f:
cmp eax, 1
je short loc_4be33c
test eax, eax
jne near ptr loc_4be4b7
loc_4be33c:
cmp ebx, 4
je short loc_4be34f
cmp ebx, 6
je short loc_4be34f
cmp ebx, 7
jne near ptr loc_4be4b7
loc_4be34f:
mov cl, byte ptr [esp + 013h]
test cl, cl
je near ptr loc_4be4b7
cmp ebx, 6
je short loc_4be365
cmp ebx, 7
jne short loc_4be3a0
loc_4be365:
mov ecx, dword ptr [esi]
mov edx, dword ptr [ecx + 059Ch]
fld dword ptr [edx + 02Ch]
fcomp dword ptr ds:[unk_85aae0]
fnstsw ax
test ah, 041h
jne short loc_4be3cc
mov edi, dword ptr [ebp + 059Ch]
fld dword ptr [edi + 02Ch]
fcomp dword ptr ds:[unk_85aae0]
fnstsw ax
test ah, 041h
jne short loc_4be3cc
fld dword ptr [edx + 02Ch]
fcomp dword ptr [edi + 02Ch]
fnstsw ax
test ah, 041h
je short loc_4be3dc
loc_4be3a0:
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
or edi, 0FFFFFFFFh
test eax, eax
mov dword ptr [esp + 0104h], 010h
je short loc_4be424
push edi
push 01Ch
mov ecx, eax
call near ptr ??0CTaskSimpleSay@@QAE@IH@Z
jmp short loc_4be426
loc_4be3cc:
fld dword ptr [edx + 02Ch]
fcomp dword ptr ds:[unk_85aae0]
fnstsw ax
test ah, 041h
jne short loc_4be3a0
loc_4be3dc:
push ecx
push ebp
call near ptr sub_5f3bc0
push 018h
mov edi, eax
call near ptr _ZN5CTasknwEj
add esp, 0Ch
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 0104h], 0Fh
loc_4be3fe:
test eax, eax
je near ptr loc_4be643
push 0
push edi
mov ecx, eax
call near ptr CTaskComplexFallAndGetUp__ctor_0
mov dword ptr [esp + 0104h], 0FFFFFFFFh
mov dword ptr [esp + 018h], eax
jmp near ptr loc_4be78a
loc_4be424:
xor eax, eax
loc_4be426:
mov ecx, dword ptr [esi]
push 0
push 3
push 01F4h
push 03E800000h
push 1
push 0
push 5
push 07D0h
push ebp
push ecx
push offset aComppedcollped
mov ecx, offset g_ikChainMan
mov dword ptr [esp + 0130h], edi
mov dword ptr [esi + 02Ch], eax
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
cmp ebx, 4
je near ptr loc_4be78a
mov edx, dword ptr [esi]
push edx
push ebp
call near ptr sub_5f3bc0
push 010h
mov ebx, eax
call near ptr _ZN5CTasknwEj
add esp, 0Ch
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0104h], 011h
je short loc_4be4a5
push ebx
mov ecx, eax
call near ptr CTaskComplexHitResponse__ctor
mov dword ptr [esp + 0104h], edi
mov dword ptr [esp + 018h], eax
jmp near ptr loc_4be78a
loc_4be4a5:
xor eax, eax
mov dword ptr [esp + 0104h], edi
mov dword ptr [esp + 018h], eax
jmp near ptr loc_4be78a
loc_4be4b7:
cmp ebx, 1
je short loc_4be4c4
test ebx, ebx
jne near ptr loc_4be78a
loc_4be4c4:
cmp eax, 4
je short loc_4be4d7
cmp eax, 6
je short loc_4be4d7
cmp eax, 7
jne near ptr loc_4be78a
loc_4be4d7:
mov al, byte ptr [esp + 013h]
test al, al
je near ptr loc_4be78a
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
or ebx, 0FFFFFFFFh
test eax, eax
mov dword ptr [esp + 0104h], 012h
je short loc_4be50f
push ebx
push 01Ch
mov ecx, eax
call near ptr ??0CTaskSimpleSay@@QAE@IH@Z
jmp short loc_4be511
loc_4be50f:
xor eax, eax
loc_4be511:
push 0
push 3
push 01F4h
push 03E800000h
push 1
push 0
push 5
push 07D0h
mov dword ptr [esi + 02Ch], eax
mov eax, dword ptr [esi]
push ebp
push eax
push offset aComppedcollped
mov ecx, offset g_ikChainMan
mov dword ptr [esp + 0130h], ebx
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
cmp dword ptr [esp + 030h], 4
je near ptr loc_4be78a
mov ecx, dword ptr [esi]
push ecx
push ebp
call near ptr sub_5f3bc0
push 010h
mov edi, eax
call near ptr _ZN5CTasknwEj
add esp, 0Ch
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 0104h], 013h
jmp near ptr loc_4be6b5
loc_4be57b:
xor eax, eax
mov dword ptr [esp + 0104h], ebx
mov dword ptr [esp + 018h], eax
jmp near ptr loc_4be78a
loc_4be58d:
mov al, byte ptr [esp + 012h]
test al, al
mov al, byte ptr [esp + 013h]
je near ptr loc_4be720
test al, al
je near ptr loc_4be6d5
mov ecx, dword ptr [esi]
mov edx, dword ptr [ecx + 059Ch]
fld dword ptr [edx + 02Ch]
fcomp dword ptr ds:[unk_85aae0]
fnstsw ax
test ah, 041h
jne short loc_4be60c
mov edi, dword ptr [ebp + 059Ch]
fld dword ptr [edi + 02Ch]
fcomp dword ptr ds:[unk_85aae0]
fnstsw ax
test ah, 041h
jne short loc_4be60c
fld dword ptr [edx + 02Ch]
fcomp dword ptr [edi + 02Ch]
fnstsw ax
test ah, 041h
je short loc_4be61c
loc_4be5e0:
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
or ebx, 0FFFFFFFFh
test eax, eax
mov dword ptr [esp + 0104h], 0Bh
je short loc_4be659
push ebx
push 01Ch
mov ecx, eax
call near ptr ??0CTaskSimpleSay@@QAE@IH@Z
jmp short loc_4be65b
loc_4be60c:
fld dword ptr [edx + 02Ch]
fcomp dword ptr ds:[unk_85aae0]
fnstsw ax
test ah, 041h
jne short loc_4be5e0
loc_4be61c:
push ecx
push ebp
call near ptr sub_5f3bc0
push 018h
mov edi, eax
call near ptr _ZN5CTasknwEj
add esp, 0Ch
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 0104h], 0Ah
jmp near ptr loc_4be3fe
loc_4be643:
xor eax, eax
mov dword ptr [esp + 0104h], 0FFFFFFFFh
mov dword ptr [esp + 018h], eax
jmp near ptr loc_4be78a
loc_4be659:
xor eax, eax
loc_4be65b:
mov edx, dword ptr [esi]
push 0
push 3
push 01F4h
push 03E800000h
push 1
push 0
push 5
push 07D0h
push ebp
push edx
push offset aComppedcollped
mov ecx, offset g_ikChainMan
mov dword ptr [esp + 0130h], ebx
mov dword ptr [esi + 02Ch], eax
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
mov eax, dword ptr [esi]
push eax
push ebp
call near ptr sub_5f3bc0
push 010h
mov edi, eax
call near ptr _ZN5CTasknwEj
add esp, 0Ch
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 0104h], 0Ch
loc_4be6b5:
test eax, eax
je near ptr loc_4be57b
push edi
mov ecx, eax
call near ptr CTaskComplexHitResponse__ctor
mov dword ptr [esp + 0104h], ebx
mov dword ptr [esp + 018h], eax
jmp near ptr loc_4be78a
loc_4be6d5:
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0104h], 0Dh
je short loc_4be6ff
push -1
push 01Ch
mov ecx, eax
call near ptr ??0CTaskSimpleSay@@QAE@IH@Z
jmp short loc_4be701
loc_4be6ff:
xor eax, eax
loc_4be701:
mov ecx, dword ptr [esi]
push 0
push 3
push 01F4h
push 03E800000h
push 1
push 0
push 5
push 07D0h
push ebp
push ecx
jmp short loc_4be76d
loc_4be720:
test al, al
je short loc_4be78a
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0104h], 0Eh
je short loc_4be74e
push -1
push 01Ch
mov ecx, eax
call near ptr ??0CTaskSimpleSay@@QAE@IH@Z
jmp short loc_4be750
loc_4be74e:
xor eax, eax
loc_4be750:
mov edx, dword ptr [esi]
push 0
push 3
push 01F4h
push 03E800000h
push 1
push 0
push 5
push 07D0h
push ebp
push edx
loc_4be76d:
mov ecx, offset g_ikChainMan
push offset aComppedcollped
mov dword ptr [esi + 02Ch], eax
mov dword ptr [esp + 0130h], 0FFFFFFFFh
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
loc_4be78a:
mov eax, dword ptr [esp + 018h]
test eax, eax
mov dword ptr [esi + 024h], eax
pop edi
je short loc_4be7b2
mov ecx, dword ptr [esp + 018h]
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_4be7b2
mov eax, dword ptr [esi]
mov ecx, dword ptr [eax + 047Ch]
push 1
call near ptr sub_421050
loc_4be7b2:
mov ecx, dword ptr [esp + 0F8h]
pop esi
pop ebp
pop ebx
mov dword ptr fs:[0], ecx
add esp, 0F8h
ret 0Ch
db 090h,090h,090h,090h
.text ends
end
