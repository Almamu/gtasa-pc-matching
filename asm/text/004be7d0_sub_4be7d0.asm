.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskSimpleSay@@QAE@IH@Z:near
extern CTaskComplexEvasiveStep__ctor:near
extern _ZN28CTaskComplexFollowPointRouteC2EiRK11CPointRouteiffbbb:near
extern CVector__Magnitude:near
extern CVector__Sub:near
extern CheckTaskGoToPOINT:near
extern _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih:near
extern _ZN4CPed3SayEtjfhhh:near
extern _ZN5CTasknwEj:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK12CTaskManager13GetActiveTaskEv:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern _ZNK16CPedIntelligence14FindTaskByTypeEi:near
extern _ZNK4CPed8IsPlayerEv:near
extern _eh_handler_4be7d0:near
extern aComppedcollpla:byte
extern fZero:byte
extern g_ikChainMan:byte
extern randomf:near
extern sub_4bc470:near
extern sub_5f6110:near
extern sub_5f6a50:near
extern unk_858b1c:byte
extern unk_858c84:byte
extern unk_85ad74:byte
extern unk_85ba68:byte
extern unk_86f828:byte
extern unk_86fc98:byte
extern unk_86fc9c:byte
extern unk_c09928:byte
public sub_4be7d0
public loc_4be815
public loc_4be823
public loc_4be85a
public loc_4be85c
public loc_4be884
public loc_4be8a6
public loc_4be8ab
public loc_4be950
public loc_4be9b0
public loc_4be9c8
public loc_4bea6a
public loc_4bea95
public loc_4bea97
public loc_4beaa5
public loc_4beac3
public loc_4beb1c
public loc_4beb1e
public loc_4bebaa
public loc_4bebd6
public loc_4bebfe
public loc_4bec0c
public loc_4bec0f
public loc_4bec3d
public loc_4bec4e
public loc_4bec97
public loc_4becab
public loc_4bed2a
public loc_4bed2c
public loc_4bed40
public loc_4bed59
public loc_4bed71
public loc_4bed9b
public loc_4bed9d
public loc_4bee3e
public loc_4bee8b
public loc_4bee8d
public loc_4bef14
public loc_4bef2e
public loc_4bef5a
public loc_4bef82
public loc_4bef90
public loc_4bef93
public loc_4befc1
public loc_4befd2
public loc_4bf01b
public loc_4bf02f
public loc_4bf0ae
public loc_4bf0b0
public loc_4bf0c4
public loc_4bf0e2
public loc_4bf0e4
public loc_4bf122
public loc_4bf12e
public loc_4bf15a
public loc_4bf182
public loc_4bf190
public loc_4bf193
public loc_4bf1c1
public loc_4bf1d2
public loc_4bf212
public loc_4bf216
public loc_4bf219
public loc_4bf21a
public loc_4bf234
public loc_4bf244
public loc_4bf29b
.text segment byte public use32 'CODE'
sub_4be7d0:
push -1
push offset _eh_handler_4be7d0
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 0A0h
push ebx
push ebp
mov ebp, dword ptr [esp + 0B8h]
mov ebx, dword ptr [ebp + 014h]
test ebx, ebx
push edi
mov edi, ecx
mov dword ptr [esp + 018h], ebx
je near ptr loc_4bf21a
mov edx, dword ptr [edi]
mov eax, dword ptr [edx + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_4be815
lea ecx, [edx + 4]
loc_4be815:
push esi
mov esi, dword ptr [ebx + 014h]
test esi, esi
lea eax, [esi + 030h]
jne short loc_4be823
lea eax, [ebx + 4]
loc_4be823:
fld dword ptr [eax]
fsub dword ptr [ecx]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax + 8]
mov eax, dword ptr [edx + 014h]
fsub dword ptr [ecx + 8]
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
jne short loc_4be85a
mov bl, 1
jmp short loc_4be85c
loc_4be85a:
xor bl, bl
loc_4be85c:
fmul dword ptr [esi + 018h]
mov byte ptr [esp + 01Bh], 1
fxch st(1)
fmul dword ptr [esi + 014h]
faddp st(1), st(0)
fxch st(1)
fmul dword ptr [esi + 010h]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jnp short loc_4be884
mov byte ptr [esp + 01Bh], 0
loc_4be884:
mov eax, dword ptr [esp + 01Ch]
mov eax, dword ptr [eax + 0534h]
cmp eax, 4
movsx esi, word ptr [ebp + 030h]
je short loc_4be8a6
cmp eax, 6
je short loc_4be8a6
cmp eax, 7
mov byte ptr [esp + 012h], 0
jne short loc_4be8ab
loc_4be8a6:
mov byte ptr [esp + 012h], 1
loc_4be8ab:
mov ecx, dword ptr [edx + 047Ch]
push 04B7h
mov dword ptr [esp + 03Ch], 0
mov byte ptr [esp + 017h], 0
mov byte ptr [esp + 015h], 0
call near ptr _ZNK16CPedIntelligence14FindTaskByTypeEi
mov ecx, dword ptr [edi]
mov dword ptr [esp + 03Ch], eax
mov eax, dword ptr [ecx + 047Ch]
push 0395h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
mov edx, dword ptr [edi]
mov ecx, dword ptr [edx + 047Ch]
push 0384h
mov dword ptr [esp + 024h], eax
call near ptr _ZNK16CPedIntelligence14FindTaskByTypeEi
mov dword ptr [esp + 034h], eax
mov eax, dword ptr [edi]
mov ecx, dword ptr [eax + 047Ch]
push 038Bh
call near ptr _ZNK16CPedIntelligence14FindTaskByTypeEi
mov ecx, dword ptr [edi]
mov ecx, dword ptr [ecx + 047Ch]
push 0F3h
mov dword ptr [esp + 034h], eax
call near ptr _ZNK16CPedIntelligence14FindTaskByTypeEi
test eax, eax
je short loc_4be950
mov ecx, dword ptr [eax + 0Ch]
test ecx, ecx
jne short loc_4be950
mov ecx, offset unk_c09928
mov byte ptr [esp + 011h], 1
call near ptr sub_5f6a50
cmp eax, 2
jle near ptr loc_4bf219
mov byte ptr [esp + 013h], 1
loc_4be950:
mov ecx, dword ptr [edi]
push 0
push 0
push 0
push 03F800000h
push 0
push 01Ch
call near ptr _ZN4CPed3SayEtjfhhh
mov ebp, dword ptr [esp + 0C4h]
test ebp, ebp
je near ptr loc_4beac3
mov edx, dword ptr [ebp]
mov ecx, ebp
call dword ptr [edx + 010h]
cmp eax, 0391h
jne near ptr loc_4beac3
mov esi, dword ptr [esp + 01Ch]
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_4be9c8
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 0B8h], 0
loc_4be9b0:
test eax, eax
je near ptr loc_4bea95
push -1
push 01Ch
mov ecx, eax
call near ptr ??0CTaskSimpleSay@@QAE@IH@Z
jmp near ptr loc_4bea97
loc_4be9c8:
mov eax, dword ptr [esi + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager13GetActiveTaskEv
test eax, eax
je near ptr loc_4beaa5
mov eax, dword ptr [esi + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager13GetActiveTaskEv
mov edx, dword ptr [eax]
mov ecx, eax
call dword ptr [edx + 010h]
cmp eax, 0391h
jne near ptr loc_4beaa5
push 03F800000h
push 0
call near ptr randomf
fcomp dword ptr ds:[unk_858c84]
add esp, 8
fnstsw ax
test ah, 5
jp near ptr loc_4beaa5
push 03F800000h
push 0
call near ptr randomf
fcom dword ptr ds:[unk_85ad74]
add esp, 8
fnstsw ax
test ah, 5
jp short loc_4bea6a
mov eax, dword ptr [edi]
fstp st(0)
push 0
push 3
push 01F4h
push 03E800000h
push 1
push 0
push 5
push 07D0h
push esi
push eax
push offset aComppedcollpla
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
jmp short loc_4beaa5
loc_4bea6a:
fcomp qword ptr ds:[unk_85ba68]
fnstsw ax
test ah, 5
jp short loc_4beaa5
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 0B8h], 1
jmp near ptr loc_4be9b0
loc_4bea95:
xor eax, eax
loc_4bea97:
mov dword ptr [esp + 0B8h], 0FFFFFFFFh
mov dword ptr [edi + 02Ch], eax
loc_4beaa5:
mov al, byte ptr [esp + 01Bh]
test al, al
je near ptr loc_4bf122
mov ecx, dword ptr [esp + 01Ch]
cmp ecx, dword ptr [ebp + 010h]
je near ptr loc_4bf12e
jmp near ptr loc_4bf122
loc_4beac3:
mov al, byte ptr [esp + 01Bh]
test al, al
je near ptr loc_4bee3e
test bl, bl
je near ptr loc_4bed71
cmp esi, 4
je near ptr loc_4bebaa
cmp esi, 6
je near ptr loc_4bebaa
cmp esi, 7
je near ptr loc_4bebaa
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0B8h], 4
je short loc_4beb1c
push -1
push 01Ch
mov ecx, eax
call near ptr ??0CTaskSimpleSay@@QAE@IH@Z
jmp short loc_4beb1e
loc_4beb1c:
xor eax, eax
loc_4beb1e:
mov esi, dword ptr [esp + 01Ch]
mov edx, dword ptr [edi]
push 0
push 3
push 01F4h
push 03E800000h
push 1
push 0
push 5
push 07D0h
push esi
push edx
push offset aComppedcollpla
mov ecx, offset g_ikChainMan
mov dword ptr [esp + 0E4h], 0FFFFFFFFh
mov dword ptr [edi + 02Ch], eax
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
mov al, byte ptr [esp + 013h]
test al, al
jne near ptr loc_4bf12e
mov eax, dword ptr [esi + 014h]
fld dword ptr [eax + 010h]
lea ecx, [esp + 024h]
fld dword ptr [eax + 014h]
mov dword ptr [esp + 02Ch], 0
fchs
fstp dword ptr [esp + 024h]
fstp dword ptr [esp + 028h]
call near ptr _ZN7CVector9NormaliseEv
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 020h], eax
mov dword ptr [esp + 0B8h], 5
jmp near ptr loc_4bef14
loc_4bebaa:
mov ebp, dword ptr [esp + 03Ch]
test ebp, ebp
je near ptr loc_4becab
mov eax, dword ptr [esp + 030h]
test eax, eax
je near ptr loc_4bec97
mov esi, dword ptr [esp + 020h]
test esi, esi
mov ebx, dword ptr [esp + 034h]
jne short loc_4bebd6
test ebx, ebx
je near ptr loc_4bec97
loc_4bebd6:
mov al, byte ptr [esp + 011h]
test al, al
je near ptr loc_4becab
mov al, byte ptr [esp + 012h]
test al, al
jne near ptr loc_4bec97
mov eax, dword ptr [ebp + 010h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
lea edx, [ecx + 030h]
jne short loc_4bebfe
lea edx, [eax + 4]
loc_4bebfe:
mov eax, dword ptr [edi]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_4bec0c
lea eax, [ecx + 030h]
jmp short loc_4bec0f
loc_4bec0c:
add eax, 4
loc_4bec0f:
push edx
push eax
lea edx, [esp + 02Ch]
push edx
call near ptr CVector__Sub
add esp, 0Ch
lea ecx, [esp + 024h]
mov dword ptr [esp + 02Ch], 0
call near ptr CVector__Magnitude
fstp dword ptr [esp + 014h]
test esi, esi
je short loc_4bec3d
or byte ptr [esi + 05Ch], 2
jmp short loc_4bec4e
loc_4bec3d:
test ebx, ebx
je short loc_4bec4e
fld dword ptr [esp + 014h]
fadd dword ptr ds:[unk_858b1c]
fstp dword ptr [ebx + 018h]
loc_4bec4e:
fld dword ptr [esp + 014h]
push ecx
fadd dword ptr ds:[unk_858b1c]
mov ecx, dword ptr [esp + 034h]
fstp dword ptr [esp]
call near ptr sub_4bc470
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_86f828]
fnstsw ax
test ah, 5
jp near ptr loc_4bed40
mov eax, dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 028h]
mov edx, dword ptr [esp + 02Ch]
add ebp, 020h
mov dword ptr [ebp], eax
mov dword ptr [ebp + 4], ecx
mov dword ptr [ebp + 8], edx
jmp near ptr loc_4bed40
loc_4bec97:
mov al, byte ptr [esp + 011h]
test al, al
je short loc_4becab
mov al, byte ptr [esp + 012h]
test al, al
je near ptr loc_4bed40
loc_4becab:
mov esi, dword ptr [esp + 0C8h]
test esi, esi
je near ptr loc_4bed40
push esi
call near ptr CheckTaskGoToPOINT
add esp, 4
test al, al
je short loc_4bed40
mov edx, dword ptr [esp + 01Ch]
push 0
lea ecx, [esp + 050h]
push ecx
lea eax, [esi + 0Ch]
push eax
mov eax, dword ptr [edi]
push edx
push eax
mov dword ptr [esp + 060h], 0
call near ptr sub_5f6110
push 03Ch
call near ptr _ZN5CTasknwEj
add esp, 018h
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0B8h], 2
je short loc_4bed2a
mov ecx, dword ptr ds:[unk_86fc9c]
mov edx, dword ptr ds:[unk_86fc98]
push 1
push 1
push 0
push ecx
push edx
push 0
lea ecx, [esp + 064h]
push ecx
push 4
mov ecx, eax
call near ptr _ZN28CTaskComplexFollowPointRouteC2EiRK11CPointRouteiffbbb
jmp short loc_4bed2c
loc_4bed2a:
xor eax, eax
loc_4bed2c:
mov dword ptr [esp + 0B8h], 0FFFFFFFFh
mov dword ptr [esp + 038h], eax
mov byte ptr [esp + 013h], 0
loc_4bed40:
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 0B8h], 3
loc_4bed59:
test eax, eax
je near ptr loc_4bf0e2
push -1
push 01Ch
mov ecx, eax
call near ptr ??0CTaskSimpleSay@@QAE@IH@Z
jmp near ptr loc_4bf0e4
loc_4bed71:
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0B8h], 6
je short loc_4bed9b
push -1
push 01Ch
mov ecx, eax
call near ptr ??0CTaskSimpleSay@@QAE@IH@Z
jmp short loc_4bed9d
loc_4bed9b:
xor eax, eax
loc_4bed9d:
mov esi, dword ptr [esp + 01Ch]
mov ecx, dword ptr [edi]
push 0
push 3
push 01F4h
push 03E800000h
push 1
push 0
push 5
push 07D0h
push esi
push ecx
push offset aComppedcollpla
mov ecx, offset g_ikChainMan
mov dword ptr [esp + 0E4h], 0FFFFFFFFh
mov dword ptr [edi + 02Ch], eax
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
mov al, byte ptr [esp + 013h]
test al, al
jne near ptr loc_4bf12e
mov eax, dword ptr [esi + 014h]
fld dword ptr [eax + 010h]
lea ecx, [esp + 024h]
fld dword ptr [eax + 014h]
mov dword ptr [esp + 02Ch], 0
fchs
fstp dword ptr [esp + 024h]
fstp dword ptr [esp + 028h]
call near ptr _ZN7CVector9NormaliseEv
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 0B8h], 7
je near ptr loc_4bf29b
lea edx, [esp + 024h]
push edx
push esi
mov ecx, eax
call near ptr CTaskComplexEvasiveStep__ctor
jmp near ptr loc_4bf216
loc_4bee3e:
test bl, bl
je near ptr loc_4bf122
cmp esi, 4
je near ptr loc_4bef2e
cmp esi, 6
je near ptr loc_4bef2e
cmp esi, 7
je near ptr loc_4bef2e
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0B8h], 0Ah
je short loc_4bee8b
push -1
push 01Ch
mov ecx, eax
call near ptr ??0CTaskSimpleSay@@QAE@IH@Z
jmp short loc_4bee8d
loc_4bee8b:
xor eax, eax
loc_4bee8d:
mov esi, dword ptr [esp + 01Ch]
push 0
push 3
push 01F4h
push 03E800000h
push 1
push 0
push 5
push 07D0h
mov dword ptr [edi + 02Ch], eax
mov eax, dword ptr [edi]
push esi
push eax
push offset aComppedcollpla
mov ecx, offset g_ikChainMan
mov dword ptr [esp + 0E4h], 0FFFFFFFFh
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
mov al, byte ptr [esp + 013h]
test al, al
jne near ptr loc_4bf12e
mov eax, dword ptr [esi + 014h]
fld dword ptr [eax + 010h]
lea ecx, [esp + 024h]
fld dword ptr [eax + 014h]
mov dword ptr [esp + 02Ch], 0
fchs
fstp dword ptr [esp + 024h]
fstp dword ptr [esp + 028h]
call near ptr _ZN7CVector9NormaliseEv
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 020h], eax
mov dword ptr [esp + 0B8h], 0Bh
loc_4bef14:
test eax, eax
je near ptr loc_4bf29b
lea ecx, [esp + 024h]
push ecx
push esi
mov ecx, eax
call near ptr CTaskComplexEvasiveStep__ctor
jmp near ptr loc_4bf216
loc_4bef2e:
mov ebp, dword ptr [esp + 03Ch]
test ebp, ebp
je near ptr loc_4bf02f
mov eax, dword ptr [esp + 030h]
test eax, eax
je near ptr loc_4bf01b
mov esi, dword ptr [esp + 020h]
test esi, esi
mov ebx, dword ptr [esp + 034h]
jne short loc_4bef5a
test ebx, ebx
je near ptr loc_4bf01b
loc_4bef5a:
mov al, byte ptr [esp + 011h]
test al, al
je near ptr loc_4bf02f
mov al, byte ptr [esp + 012h]
test al, al
jne near ptr loc_4bf01b
mov eax, dword ptr [ebp + 010h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
lea edx, [ecx + 030h]
jne short loc_4bef82
lea edx, [eax + 4]
loc_4bef82:
mov eax, dword ptr [edi]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_4bef90
lea eax, [ecx + 030h]
jmp short loc_4bef93
loc_4bef90:
add eax, 4
loc_4bef93:
push edx
push eax
lea edx, [esp + 02Ch]
push edx
call near ptr CVector__Sub
add esp, 0Ch
lea ecx, [esp + 024h]
mov dword ptr [esp + 02Ch], 0
call near ptr CVector__Magnitude
fstp dword ptr [esp + 014h]
test esi, esi
je short loc_4befc1
or byte ptr [esi + 05Ch], 2
jmp short loc_4befd2
loc_4befc1:
test ebx, ebx
je short loc_4befd2
fld dword ptr [esp + 014h]
fadd dword ptr ds:[unk_858b1c]
fstp dword ptr [ebx + 018h]
loc_4befd2:
fld dword ptr [esp + 014h]
push ecx
fadd dword ptr ds:[unk_858b1c]
mov ecx, dword ptr [esp + 034h]
fstp dword ptr [esp]
call near ptr sub_4bc470
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_86f828]
fnstsw ax
test ah, 5
jp near ptr loc_4bf0c4
mov eax, dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 028h]
mov edx, dword ptr [esp + 02Ch]
add ebp, 020h
mov dword ptr [ebp], eax
mov dword ptr [ebp + 4], ecx
mov dword ptr [ebp + 8], edx
jmp near ptr loc_4bf0c4
loc_4bf01b:
mov al, byte ptr [esp + 011h]
test al, al
je short loc_4bf02f
mov al, byte ptr [esp + 012h]
test al, al
je near ptr loc_4bf0c4
loc_4bf02f:
mov esi, dword ptr [esp + 0C8h]
test esi, esi
je near ptr loc_4bf0c4
push esi
call near ptr CheckTaskGoToPOINT
add esp, 4
test al, al
je short loc_4bf0c4
mov edx, dword ptr [esp + 01Ch]
push 0
lea ecx, [esp + 050h]
push ecx
lea eax, [esi + 0Ch]
push eax
mov eax, dword ptr [edi]
push edx
push eax
mov dword ptr [esp + 060h], 0
call near ptr sub_5f6110
push 03Ch
call near ptr _ZN5CTasknwEj
add esp, 018h
mov dword ptr [esp + 014h], eax
test eax, eax
mov dword ptr [esp + 0B8h], 8
je short loc_4bf0ae
mov ecx, dword ptr ds:[unk_86fc9c]
mov edx, dword ptr ds:[unk_86fc98]
push 1
push 1
push 0
push ecx
push edx
push 0
lea ecx, [esp + 064h]
push ecx
push 4
mov ecx, eax
call near ptr _ZN28CTaskComplexFollowPointRouteC2EiRK11CPointRouteiffbbb
jmp short loc_4bf0b0
loc_4bf0ae:
xor eax, eax
loc_4bf0b0:
mov dword ptr [esp + 0B8h], 0FFFFFFFFh
mov dword ptr [esp + 038h], eax
mov byte ptr [esp + 013h], 0
loc_4bf0c4:
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 0B8h], 9
jmp near ptr loc_4bed59
loc_4bf0e2:
xor eax, eax
loc_4bf0e4:
mov edx, dword ptr [esp + 01Ch]
push 0
push 3
push 01F4h
push 03E800000h
push 1
push 0
push 5
push 07D0h
mov dword ptr [edi + 02Ch], eax
mov eax, dword ptr [edi]
push edx
push eax
mov ecx, offset g_ikChainMan
push offset aComppedcollpla
mov dword ptr [esp + 0E4h], 0FFFFFFFFh
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
loc_4bf122:
mov al, byte ptr [esp + 013h]
test al, al
je near ptr loc_4bf212
loc_4bf12e:
mov ebp, dword ptr [esp + 03Ch]
test ebp, ebp
je near ptr loc_4bf244
mov eax, dword ptr [esp + 030h]
test eax, eax
je near ptr loc_4bf234
mov esi, dword ptr [esp + 020h]
test esi, esi
mov ebx, dword ptr [esp + 034h]
jne short loc_4bf15a
test ebx, ebx
je near ptr loc_4bf234
loc_4bf15a:
mov al, byte ptr [esp + 011h]
test al, al
je near ptr loc_4bf244
mov al, byte ptr [esp + 012h]
test al, al
jne near ptr loc_4bf234
mov eax, dword ptr [ebp + 010h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
lea edx, [ecx + 030h]
jne short loc_4bf182
lea edx, [eax + 4]
loc_4bf182:
mov eax, dword ptr [edi]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_4bf190
lea eax, [ecx + 030h]
jmp short loc_4bf193
loc_4bf190:
add eax, 4
loc_4bf193:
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
test esi, esi
je short loc_4bf1c1
or byte ptr [esi + 05Ch], 2
jmp short loc_4bf1d2
loc_4bf1c1:
test ebx, ebx
je short loc_4bf1d2
fld dword ptr [esp + 020h]
fadd dword ptr ds:[unk_858b1c]
fstp dword ptr [ebx + 018h]
loc_4bf1d2:
fld dword ptr [esp + 020h]
push ecx
fadd dword ptr ds:[unk_858b1c]
mov ecx, dword ptr [esp + 034h]
fstp dword ptr [esp]
call near ptr sub_4bc470
fld dword ptr [esp + 020h]
fcomp dword ptr ds:[unk_86f828]
fnstsw ax
test ah, 5
jp short loc_4bf212
mov edx, dword ptr [esp + 024h]
mov eax, dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 02Ch]
add ebp, 020h
mov dword ptr [ebp], edx
mov dword ptr [ebp + 4], eax
mov dword ptr [ebp + 8], ecx
loc_4bf212:
mov eax, dword ptr [esp + 038h]
loc_4bf216:
mov dword ptr [edi + 024h], eax
loc_4bf219:
pop esi
loc_4bf21a:
mov ecx, dword ptr [esp + 0ACh]
pop edi
pop ebp
pop ebx
mov dword ptr fs:[0], ecx
add esp, 0ACh
ret 0Ch
loc_4bf234:
mov al, byte ptr [esp + 011h]
test al, al
je short loc_4bf244
mov al, byte ptr [esp + 012h]
test al, al
je short loc_4bf212
loc_4bf244:
mov esi, dword ptr [esp + 01Ch]
mov eax, dword ptr [esi + 014h]
fld dword ptr [eax + 010h]
lea ecx, [esp + 040h]
fld dword ptr [eax + 014h]
mov dword ptr [esp + 048h], 0
fchs
fstp dword ptr [esp + 040h]
fstp dword ptr [esp + 044h]
call near ptr _ZN7CVector9NormaliseEv
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 0B8h], 0Ch
je short loc_4bf29b
lea edx, [esp + 040h]
push edx
push esi
mov ecx, eax
call near ptr CTaskComplexEvasiveStep__ctor
jmp near ptr loc_4bf216
loc_4bf29b:
xor eax, eax
jmp near ptr loc_4bf216
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
