.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN16IKChainManager_c9IsLookingEP4CPed:near
extern _ZNK4CPed7IsAliveEv:near
extern fZero:byte
extern g_ikChainMan:byte
extern sub_6181d0:near
extern unk_85ab08:byte
extern unk_85ab0c:byte
public CEventDeadPed__m14
public _ZNK13CEventDeadPed10AffectsPedEv
public loc_4b4840
public loc_4b487f
public loc_4b489b
public loc_4b48a7
public loc_4b48aa
public loc_4b490e
public loc_4b4915
public loc_4b491b
public loc_4b493c
.text segment byte public use32 'CODE'
CEventDeadPed__m14:
_ZNK13CEventDeadPed10AffectsPedEv:
push edi
mov edi, ecx
mov eax, dword ptr [edi + 014h]
test eax, eax
jne short loc_4b4840
xor al, al
pop edi
ret 4
loc_4b4840:
push esi
mov esi, dword ptr [esp + 0Ch]
cmp esi, eax
je near ptr loc_4b490e
mov ecx, esi
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je near ptr loc_4b490e
push esi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
je short loc_4b487f
push esi
mov ecx, offset g_ikChainMan
call near ptr sub_6181d0
cmp eax, dword ptr [edi + 014h]
je near ptr loc_4b490e
loc_4b487f:
mov edx, dword ptr [edi + 014h]
mov eax, dword ptr [edx + 040h]
test ah, 1
jne near ptr loc_4b490e
mov edi, dword ptr [esi + 014h]
test edi, edi
lea ecx, [edi + 030h]
jne short loc_4b489b
lea ecx, [esi + 4]
loc_4b489b:
mov eax, dword ptr [edx + 014h]
test eax, eax
je short loc_4b48a7
add eax, 030h
jmp short loc_4b48aa
loc_4b48a7:
lea eax, [edx + 4]
loc_4b48aa:
fld dword ptr [eax]
fsub dword ptr [ecx]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax + 8]
mov eax, dword ptr [edx + 0474h]
test ah, 1
fsub dword ptr [ecx + 8]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fstp dword ptr [esp + 0Ch]
je short loc_4b4915
fmul dword ptr [edi + 018h]
fxch st(1)
fmul dword ptr [edi + 014h]
faddp st(1), st(0)
fxch st(1)
fmul dword ptr [edi + 010h]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jnp short loc_4b490e
fld dword ptr ds:[unk_85ab0c]
fmul dword ptr ds:[unk_85ab0c]
fcomp dword ptr [esp + 0Ch]
fnstsw ax
test ah, 5
jp short loc_4b491b
loc_4b490e:
pop esi
xor al, al
pop edi
ret 4
loc_4b4915:
fstp st(0)
fstp st(0)
fstp st(0)
loc_4b491b:
fld dword ptr ds:[unk_85ab08]
fmul dword ptr ds:[unk_85ab08]
fcomp dword ptr [esp + 0Ch]
fnstsw ax
test ah, 041h
jne short loc_4b493c
pop esi
mov eax, 1
pop edi
ret 4
loc_4b493c:
pop esi
xor eax, eax
pop edi
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
