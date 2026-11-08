.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CTask_86E22C__constructor:near
extern CVector__MagnitudeSqr:near
extern CVector__Sub:near
extern _ZN23CEventCreatePartnerTaskC2EiP4CPedhf:near
extern _ZN23CEventCreatePartnerTaskD2Ev:near
extern _CEvent_86F878__constructor:near
extern _Z13FindPlayerPedi:near
extern _ZN10CPedGroups10GetGroupIdEP9CPedGroup:near
extern _ZN10CPedGroups12GetPedsGroupEPK4CPed:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN16CEventGroupEventC2EP4CPedP6CEvent:near
extern _ZN16CEventGroupEventD2Ev:near
extern _ZN19CEventScriptCommandC2EiP5CTaskb:near
extern _ZN19CEventScriptCommandD2Ev:near
extern _ZN21CPedGroupIntelligence8AddEventER6CEvent:near
extern _ZN5CTasknwEj:near
extern _ZN6CEventnwEj:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN9CPedGroup7ProcessEv:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern _ZNK19CPedGroupMembership27CountMembersExcludingLeaderEv:near
extern _ZNK19CPedGroupMembership8IsMemberEPK4CPed:near
extern _ZNK19CPedGroupMembership9GetMemberEi:near
extern __ftol2:near
extern _eh_handler_65e200:near
extern _rand:near
extern random:near
extern sub_5f8020:near
extern sub_669fb0:near
extern unk_858628:byte
extern unk_858b14:byte
extern unk_858c80:byte
extern unk_858fd8:byte
extern unk_8599d0:byte
extern unk_c09928:byte
public CTask_86F8FC__m2C
public loc_65e243
public loc_65e25f
public loc_65e2a0
public loc_65e2f7
public loc_65e304
public loc_65e344
public loc_65e347
public loc_65e351
public loc_65e3a0
public loc_65e3a2
public loc_65e3ed
public loc_65e404
public loc_65e421
public loc_65e4d5
public loc_65e4e8
public loc_65e537
public loc_65e539
public loc_65e58f
public loc_65e5a3
public loc_65e5c6
public loc_65e5d2
public loc_65e5d5
public loc_65e600
public loc_65e602
public loc_65e6c2
public loc_65e6da
public loc_65e6db
.text segment byte public use32 'CODE'
CTask_86F8FC__m2C:
push -1
push offset _eh_handler_65e200
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 05Ch
push ebx
mov ebx, ecx
mov al, byte ptr [ebx + 024h]
test al, al
push esi
push edi
mov dword ptr [esp + 014h], ebx
je short loc_65e25f
test al, al
je near ptr loc_65e6db
mov al, byte ptr [ebx + 025h]
test al, al
je short loc_65e243
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [ebx + 01Ch], eax
mov byte ptr [ebx + 025h], 0
loc_65e243:
mov ecx, dword ptr [ebx + 020h]
mov edi, dword ptr [ebx + 01Ch]
mov esi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, edi
cmp esi, ecx
sbb al, al
inc al
test al, al
je near ptr loc_65e6db
loc_65e25f:
push ebp
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_858628]
call near ptr __ftol2
cmp eax, 5
jge near ptr loc_65e404
mov ebp, dword ptr [esp + 07Ch]
mov edx, dword ptr [ebp + 047Ch]
xor eax, eax
mov dword ptr [esp + 010h], edx
mov dword ptr [esp + 07Ch], eax
loc_65e2a0:
mov ecx, dword ptr [esp + 010h]
mov esi, dword ptr [ecx + eax*4 + 0E0h]
test esi, esi
je near ptr loc_65e3ed
mov eax, dword ptr [esi + 0594h]
test eax, eax
jne near ptr loc_65e3ed
mov dl, byte ptr [esi + 036h]
and dl, 0F8h
cmp dl, 020h
jne near ptr loc_65e3ed
test byte ptr [esi + 042Eh], 1
jne near ptr loc_65e3ed
cmp byte ptr [esi + 04A4h], 2
je near ptr loc_65e3ed
mov edi, dword ptr [ebp + 014h]
test edi, edi
lea edx, [edi + 030h]
jne short loc_65e2f7
lea edx, [ebp + 4]
loc_65e2f7:
mov ecx, dword ptr [esi + 014h]
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_65e304
lea eax, [esi + 4]
loc_65e304:
fld dword ptr [eax + 8]
fsub dword ptr [edx + 8]
fld dword ptr [eax + 4]
fsub dword ptr [edx + 4]
fld dword ptr [eax]
fsub dword ptr [edx]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fcomp dword ptr ds:[unk_858fd8]
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 5
fstp st(0)
jp near ptr loc_65e3ed
test ecx, ecx
je short loc_65e344
add ecx, 030h
jmp short loc_65e347
loc_65e344:
lea ecx, [esi + 4]
loc_65e347:
test edi, edi
lea eax, [edi + 030h]
jne short loc_65e351
lea eax, [ebp + 4]
loc_65e351:
fld dword ptr [ecx + 8]
fsub dword ptr [eax + 8]
fabs
fcomp dword ptr ds:[unk_858c80]
fnstsw ax
test ah, 5
jp near ptr loc_65e3ed
push 061A8h
push 02710h
call near ptr random
push 014h
mov edi, eax
call near ptr _ZN6CEventnwEj
add esp, 0Ch
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 074h], 0
je short loc_65e3a0
push edi
push esi
mov ecx, eax
call near ptr _CEvent_86F878__constructor
jmp short loc_65e3a2
loc_65e3a0:
xor eax, eax
loc_65e3a2:
push eax
or esi, 0FFFFFFFFh
push ebp
lea ecx, [esp + 024h]
mov dword ptr [esp + 07Ch], esi
call near ptr _ZN16CEventGroupEventC2EP4CPedP6CEvent
mov ecx, dword ptr [ebx + 0Ch]
lea eax, [esp + 01Ch]
push eax
add ecx, 030h
mov dword ptr [esp + 078h], 1
call near ptr _ZN21CPedGroupIntelligence8AddEventER6CEvent
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [ebx + 01Ch], ecx
lea ecx, [esp + 01Ch]
mov dword ptr [ebx + 020h], 0EA60h
mov byte ptr [ebx + 024h], 1
mov dword ptr [esp + 074h], esi
call near ptr _ZN16CEventGroupEventD2Ev
loc_65e3ed:
mov eax, dword ptr [esp + 07Ch]
inc eax
cmp eax, 010h
mov dword ptr [esp + 07Ch], eax
jl near ptr loc_65e2a0
jmp near ptr loc_65e6da
loc_65e404:
cmp eax, 014h
jne near ptr loc_65e6da
mov edx, dword ptr [esp + 07Ch]
mov eax, dword ptr [edx + 047Ch]
xor edi, edi
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 010h], edi
loc_65e421:
mov ecx, dword ptr [esp + 014h]
mov esi, dword ptr [ecx + edi*4 + 0130h]
test esi, esi
je near ptr loc_65e4d5
cmp byte ptr [esi + 0484h], 1
jne near ptr loc_65e4d5
mov edx, dword ptr [esp + 07Ch]
mov eax, dword ptr [edx + 0598h]
cmp eax, dword ptr [esi + 0598h]
jne near ptr loc_65e4d5
push esi
call near ptr _ZN10CPedGroups12GetPedsGroupEPK4CPed
mov ebp, eax
mov eax, dword ptr [ebx + 0Ch]
add esp, 4
cmp ebp, eax
je short loc_65e4d5
mov eax, dword ptr [esi + 046Ch]
test ah, 1
jne short loc_65e4d5
push -1
call near ptr _Z13FindPlayerPedi
mov eax, dword ptr [eax + 0480h]
mov ecx, dword ptr [eax + 038h]
imul ecx, ecx, 02D4h
add esp, 4
push esi
add ecx, offset unk_c09928
call near ptr _ZNK19CPedGroupMembership8IsMemberEPK4CPed
test al, al
jne short loc_65e4d5
mov eax, dword ptr [esp + 07Ch]
mov eax, dword ptr [eax + 047Ch]
push 0390h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
mov edi, eax
test edi, edi
je short loc_65e4e8
mov edx, dword ptr [edi]
mov ecx, edi
call dword ptr [edx + 02Ch]
cmp eax, 4
jne short loc_65e4e8
mov ecx, edi
call near ptr sub_669fb0
test al, al
jne short loc_65e4e8
mov edi, dword ptr [esp + 010h]
loc_65e4d5:
inc edi
cmp edi, 010h
mov dword ptr [esp + 010h], edi
jl near ptr loc_65e421
jmp near ptr loc_65e6da
loc_65e4e8:
test ebp, ebp
jne near ptr loc_65e58f
mov eax, dword ptr [ebx + 0Ch]
push eax
call near ptr _ZN10CPedGroups10GetGroupIdEP9CPedGroup
mov ecx, dword ptr [ebx + 0Ch]
add esp, 4
add ecx, 8
mov edi, eax
call near ptr _ZNK19CPedGroupMembership27CountMembersExcludingLeaderEv
cmp eax, 7
jge near ptr loc_65e58f
push 028h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 07Ch], eax
test eax, eax
mov dword ptr [esp + 074h], 2
je short loc_65e537
push ebp
push edi
mov ecx, eax
call near ptr CTask_86E22C__constructor
jmp short loc_65e539
loc_65e537:
xor eax, eax
loc_65e539:
push 0
push eax
or edi, 0FFFFFFFFh
push 3
lea ecx, [esp + 028h]
mov dword ptr [esp + 080h], edi
call near ptr _ZN19CEventScriptCommandC2EiP5CTaskb
mov eax, dword ptr [esi + 047Ch]
push 0
lea ecx, [esp + 020h]
push ecx
lea ecx, [eax + 068h]
mov dword ptr [esp + 07Ch], 3
call near ptr _ZN11CEventGroup3AddER6CEventb
mov ecx, dword ptr [ebx + 0Ch]
push esi
add ecx, 8
call near ptr sub_5f8020
mov ecx, dword ptr [ebx + 0Ch]
call near ptr _ZN9CPedGroup7ProcessEv
lea ecx, [esp + 01Ch]
mov dword ptr [esp + 074h], edi
call near ptr _ZN19CEventScriptCommandD2Ev
loc_65e58f:
mov ebx, dword ptr [ebx + 0Ch]
xor ebp, ebp
mov dword ptr [esp + 07Ch], 04E6E6B28h
add ebx, 8
mov dword ptr [esp + 010h], ebp
loc_65e5a3:
mov edx, dword ptr [esp + 010h]
push edx
mov ecx, ebx
call near ptr _ZNK19CPedGroupMembership9GetMemberEi
mov edi, eax
test edi, edi
je short loc_65e602
cmp edi, esi
je short loc_65e602
mov eax, dword ptr [edi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_65e5c6
lea ecx, [edi + 4]
loc_65e5c6:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_65e5d2
add eax, 030h
jmp short loc_65e5d5
loc_65e5d2:
lea eax, [esi + 4]
loc_65e5d5:
push ecx
push eax
lea eax, [esp + 024h]
push eax
call near ptr CVector__Sub
add esp, 0Ch
lea ecx, [esp + 01Ch]
call near ptr CVector__MagnitudeSqr
fcom dword ptr [esp + 07Ch]
fnstsw ax
test ah, 5
jp short loc_65e600
fstp dword ptr [esp + 07Ch]
mov ebp, edi
jmp short loc_65e602
loc_65e600:
fstp st(0)
loc_65e602:
mov eax, dword ptr [esp + 010h]
inc eax
cmp eax, 8
mov dword ptr [esp + 010h], eax
jl short loc_65e5a3
fld dword ptr [esp + 07Ch]
fcomp dword ptr ds:[unk_858628]
fnstsw ax
test ah, 041h
jp near ptr loc_65e6c2
fld dword ptr [esp + 07Ch]
fcomp dword ptr ds:[unk_8599d0]
fnstsw ax
test ah, 1
jne near ptr loc_65e6c2
push 7
push 0
call near ptr random
add esp, 8
push 03F000000h
push 1
mov edi, eax
push ebp
push edi
lea ecx, [esp + 060h]
call near ptr _ZN23CEventCreatePartnerTaskC2EiP4CPedhf
mov eax, dword ptr [esi + 047Ch]
push 0
lea ecx, [esp + 054h]
push ecx
lea ecx, [eax + 068h]
mov dword ptr [esp + 07Ch], 4
call near ptr _ZN11CEventGroup3AddER6CEventb
push 03F000000h
push 0
push esi
push edi
lea ecx, [esp + 044h]
call near ptr _ZN23CEventCreatePartnerTaskC2EiP4CPedhf
mov eax, dword ptr [ebp + 047Ch]
push 0
lea edx, [esp + 038h]
push edx
lea ecx, [eax + 068h]
mov byte ptr [esp + 07Ch], 5
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 034h]
mov byte ptr [esp + 074h], 4
call near ptr _ZN23CEventCreatePartnerTaskD2Ev
lea ecx, [esp + 050h]
mov dword ptr [esp + 074h], 0FFFFFFFFh
call near ptr _ZN23CEventCreatePartnerTaskD2Ev
loc_65e6c2:
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov eax, dword ptr [esp + 018h]
mov dword ptr [eax + 01Ch], ecx
mov dword ptr [eax + 020h], 02710h
mov byte ptr [eax + 024h], 1
loc_65e6da:
pop ebp
loc_65e6db:
mov ecx, dword ptr [esp + 068h]
pop edi
pop esi
pop ebx
mov dword ptr fs:[0], ecx
add esp, 068h
ret 4
db 090h
.text ends
end
