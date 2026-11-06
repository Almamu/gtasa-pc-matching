.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__Add:near
extern CVector__Scale_0:near
extern CVector__Sub:near
extern _ZN15CProjectileInfo13AddProjectileEP7CEntity11eWeaponType7CVectorfPS3_S1_:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CTimer30m_snPreviousTimeInMillisecondsE:byte
extern _ZN7CVector9NormaliseEv:near
extern unk_858970:byte
extern unk_858c98:byte
extern unk_858ca4:byte
public sub_429600
public loc_429624
public loc_429630
public loc_429633
public loc_4296f5
public loc_429773
public loc_429775
.text segment byte public use32 'CODE'
sub_429600:
mov edx, dword ptr [esp + 8]
sub esp, 03Ch
test edx, edx
push ebx
push ebp
push esi
push edi
je near ptr loc_429775
mov ebp, dword ptr [esp + 050h]
mov eax, dword ptr [ebp + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_429624
lea ecx, [ebp + 4]
loc_429624:
mov eax, dword ptr [edx + 014h]
test eax, eax
je short loc_429630
add eax, 030h
jmp short loc_429633
loc_429630:
lea eax, [edx + 4]
loc_429633:
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
mov eax, 010624DD3h
fsub dword ptr [ecx]
mul dword ptr ds:[_ZN6CTimer30m_snPreviousTimeInMillisecondsE]
fstp dword ptr [esp + 010h]
fst dword ptr [esp + 014h]
fld st(1)
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 010h]
mov ecx, edx
fld st(1)
mov eax, 010624DD3h
fmul st(0), st(2)
mul dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
faddp st(1), st(0)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
shr ecx, 7
shr edx, 7
cmp edx, ecx
fstp st(2)
fstp st(0)
je near ptr loc_429773
fcom dword ptr ds:[unk_858970]
fnstsw ax
test ah, 5
jp near ptr loc_429773
fcomp dword ptr ds:[unk_858ca4]
fnstsw ax
test ah, 041h
jne near ptr loc_429775
lea ecx, [esp + 010h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 018h]
mov esi, dword ptr [ebp + 014h]
fmul dword ptr [esi + 018h]
lea edi, [esi + 010h]
fld dword ptr [esp + 014h]
fmul dword ptr [edi + 4]
faddp st(1), st(0)
fld dword ptr [esp + 010h]
fmul dword ptr [edi]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_858c98]
fnstsw ax
test ah, 041h
jne near ptr loc_429775
test esi, esi
lea ebx, [esi + 030h]
jne short loc_4296f5
lea ebx, [ebp + 4]
loc_4296f5:
push 040400000h
lea edx, [esi + 020h]
push edx
lea eax, [esp + 030h]
push eax
call near ptr CVector__Scale_0
add esp, 0Ch
push eax
push 040800000h
add esi, 010h
lea ecx, [esp + 03Ch]
push esi
push ecx
call near ptr CVector__Scale_0
push eax
lea edx, [esp + 054h]
push ebx
push edx
call near ptr CVector__Add
add esp, 018h
push eax
lea eax, [esp + 024h]
push eax
call near ptr CVector__Sub
mov ecx, dword ptr [esp + 060h]
mov eax, dword ptr [esp + 028h]
add esp, 0Ch
push ecx
mov ecx, dword ptr [esp + 024h]
push edi
push 03F800000h
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 03Ch]
mov dword ptr [edx + 4], ecx
push 014h
push ebp
mov dword ptr [edx + 8], eax
call near ptr _ZN15CProjectileInfo13AddProjectileEP7CEntity11eWeaponType7CVectorfPS3_S1_
add esp, 020h
pop edi
pop esi
pop ebp
pop ebx
add esp, 03Ch
ret
loc_429773:
fstp st(0)
loc_429775:
pop edi
pop esi
pop ebp
pop ebx
add esp, 03Ch
ret
db 090h,090h,090h
.text ends
end
