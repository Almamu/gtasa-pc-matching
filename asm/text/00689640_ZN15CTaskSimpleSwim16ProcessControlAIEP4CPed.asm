.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__Sub:near
extern _ZN10CPedGroups12GetPedsGroupEPK4CPed:near
extern _ZN6CTimer14m_FrameCounterE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZNK16CPedIntelligence11GetTaskSwimEv:near
extern _ZNK19CPedGroupMembership9GetLeaderEv:near
extern _ZNK4CPed8IsPlayerEv:near
extern _rand:near
extern fOne:byte
extern fZero:byte
extern sub_6803a0:near
extern unk_858b8c:byte
extern unk_858c80:byte
extern unk_858ca0:byte
extern unk_858ce8:byte
extern unk_870874:byte
extern unk_870878:byte
extern unk_8d2ff4:byte
public _ZN15CTaskSimpleSwim16ProcessControlAIEP4CPed
public loc_689668
public loc_68966b
public loc_689677
public loc_68967a
public loc_6896ce
public loc_6896f8
public loc_6896fb
public loc_689732
public loc_689770
public loc_68977d
public loc_68978c
public loc_68978f
public loc_6897bc
public loc_6897c0
public loc_6897cc
public loc_6897cf
public loc_689873
public loc_689876
public loc_6898ad
public loc_6898c9
public loc_6898cc
public loc_6898f9
public loc_689915
public loc_689931
public loc_689934
public loc_68995b
public loc_68998f
public loc_6899de
.text segment byte public use32 'CODE'
_ZN15CTaskSimpleSwim16ProcessControlAIEP4CPed:
sub esp, 028h
push esi
mov esi, ecx
mov eax, dword ptr [esi + 020h]
test eax, eax
push edi
mov edi, dword ptr [esp + 034h]
mov word ptr [esi + 0Ah], 0
je near ptr loc_689732
mov ecx, dword ptr [edi + 014h]
test ecx, ecx
je short loc_689668
add ecx, 030h
jmp short loc_68966b
loc_689668:
lea ecx, [edi + 4]
loc_68966b:
mov edx, dword ptr [eax + 014h]
test edx, edx
je short loc_689677
lea eax, [edx + 030h]
jmp short loc_68967a
loc_689677:
add eax, 4
loc_68967a:
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
fsub dword ptr [ecx]
lea ecx, [esp + 0Ch]
fstp dword ptr [esp + 0Ch]
fstp dword ptr [esp + 010h]
fstp dword ptr [esp + 014h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esi + 050h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_6896ce
call near ptr _rand
and eax, 3
mov dword ptr [esp + 034h], eax
fild dword ptr [esp + 034h]
fmul dword ptr ds:[unk_858b8c]
fadd dword ptr ds:[unk_858ce8]
fstp dword ptr [esi + 050h]
loc_6896ce:
fld dword ptr [esi + 050h]
mov eax, dword ptr [esi + 020h]
fld dword ptr [esp + 0Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
fmul st(0), st(1)
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 010h]
fmul st(0), st(1)
fstp dword ptr [esp + 028h]
fmul dword ptr [esp + 014h]
je short loc_6896f8
lea eax, [ecx + 030h]
jmp short loc_6896fb
loc_6896f8:
add eax, 4
loc_6896fb:
fld dword ptr [eax]
fsub dword ptr [esp + 024h]
fstp dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 018h]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 028h]
fstp dword ptr [esp + 01Ch]
fld dword ptr [eax + 8]
mov edx, dword ptr [esp + 01Ch]
fsub st(0), st(1)
lea eax, [esi + 014h]
mov dword ptr [eax], ecx
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 020h]
fstp st(0)
mov dword ptr [eax + 8], ecx
loc_689732:
fld dword ptr [esi + 014h]
push ebx
fcomp dword ptr ds:[fZero]
lea ebx, [esi + 014h]
push ebp
mov byte ptr [esp + 03Ch], 0
fnstsw ax
test ah, 044h
jp short loc_689770
fld dword ptr [esi + 018h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_689770
fld dword ptr [esi + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_6898f9
loc_689770:
mov eax, dword ptr [edi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_68977d
lea ecx, [edi + 4]
loc_68977d:
test eax, eax
fld dword ptr [esi + 018h]
fsub dword ptr [ecx + 4]
je short loc_68978c
add eax, 030h
jmp short loc_68978f
loc_68978c:
lea eax, [edi + 4]
loc_68978f:
fld dword ptr [ebx]
mov edx, dword ptr ds:[unk_870874]
fsub dword ptr [eax]
mov ecx, edi
mov dword ptr [esp + 010h], edx
fchs
fxch st(1)
fpatan
fstp dword ptr [edi + 055Ch]
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_6897bc
fld dword ptr ds:[unk_870878]
jmp short loc_6897c0
loc_6897bc:
fld dword ptr [esp + 010h]
loc_6897c0:
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_6897cc
add eax, 030h
jmp short loc_6897cf
loc_6897cc:
lea eax, [edi + 4]
loc_6897cf:
fld dword ptr [ebx]
fsub dword ptr [eax]
fld dword ptr [ebx + 4]
fsub dword ptr [eax + 4]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne near ptr loc_6898f9
mov eax, dword ptr [esi + 020h]
test eax, eax
mov word ptr [esi + 0Ah], 1
je near ptr loc_6898ad
push edi
call near ptr _ZN10CPedGroups12GetPedsGroupEPK4CPed
add esp, 4
test eax, eax
je near ptr loc_6898ad
push edi
call near ptr _ZN10CPedGroups12GetPedsGroupEPK4CPed
mov ebp, dword ptr [esi + 020h]
add esp, 4
lea ecx, [eax + 8]
call near ptr _ZNK19CPedGroupMembership9GetLeaderEv
cmp eax, ebp
jne short loc_6898ad
mov ecx, dword ptr [ebp + 047Ch]
mov byte ptr [esp + 03Ch], 1
call near ptr _ZNK16CPedIntelligence11GetTaskSwimEv
test eax, eax
je near ptr loc_6898f9
mov eax, dword ptr [esi + 020h]
mov ecx, dword ptr [eax + 047Ch]
call near ptr _ZNK16CPedIntelligence11GetTaskSwimEv
mov ebp, 2
cmp word ptr [eax + 0Ah], bp
jne near ptr loc_6898f9
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_689873
add eax, 030h
jmp short loc_689876
loc_689873:
lea eax, [edi + 4]
loc_689876:
push eax
lea ecx, [esp + 030h]
push ebx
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
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr ds:[unk_858c80]
fnstsw ax
test ah, 041h
jne short loc_6898f9
mov word ptr [esi + 0Ah], bp
jmp short loc_6898f9
loc_6898ad:
fld dword ptr [esi + 010h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_6898f9
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_6898c9
add eax, 030h
jmp short loc_6898cc
loc_6898c9:
lea eax, [edi + 4]
loc_6898cc:
fld dword ptr [ebx]
fsub dword ptr [eax]
fld dword ptr [ebx + 4]
fsub dword ptr [eax + 4]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 041h
jne short loc_6898f9
mov word ptr [esi + 0Ah], 2
loc_6898f9:
mov eax, dword ptr [esi + 020h]
xor ebp, ebp
cmp eax, ebp
mov ecx, 0100h
je short loc_689915
test byte ptr [eax + 046Ch], 1
je short loc_689915
test dword ptr [eax + 040h], ecx
je short loc_68995b
loc_689915:
mov edx, dword ptr [edi + 0478h]
test dh, 020h
je short loc_68998f
test dword ptr [eax + 040h], ecx
jne short loc_68998f
mov eax, dword ptr [edi + 014h]
cmp eax, ebp
je short loc_689931
add eax, 030h
jmp short loc_689934
loc_689931:
lea eax, [edi + 4]
loc_689934:
fld dword ptr [ebx]
fsub dword ptr [eax]
fld dword ptr [ebx + 4]
fsub dword ptr [eax + 4]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp short loc_68998f
loc_68995b:
mov eax, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
xor edx, edx
mov dl, byte ptr [edi + 020h]
lea ecx, [edx + eax*1 - 4]
test cl, 07Fh
jne short loc_68998f
push 1
lea edx, [esi + 04Ch]
push edx
lea eax, [esi + 048h]
push eax
lea ecx, [esi + 03Ch]
push ecx
push edi
call near ptr sub_6803a0
add esp, 014h
test eax, eax
je short loc_68998f
mov word ptr [esi + 0Ah], 5
loc_68998f:
mov al, byte ptr [esp + 03Ch]
test al, al
mov dword ptr [esi + 030h], ebp
mov dword ptr [esi + 02Ch], ebp
pop ebp
pop ebx
jne short loc_6899de
mov ecx, edi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne short loc_6899de
fld dword ptr [esi + 010h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_6899de
fld dword ptr ds:[unk_8d2ff4]
fmul dword ptr [edi + 04D8h]
fstp dword ptr [edi + 04D8h]
fld dword ptr ds:[unk_8d2ff4]
fmul dword ptr [edi + 04DCh]
fstp dword ptr [edi + 04DCh]
loc_6899de:
pop edi
pop esi
add esp, 028h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
