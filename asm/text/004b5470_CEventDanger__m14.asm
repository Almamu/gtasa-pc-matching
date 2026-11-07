.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK4CPed7IsAliveEv:near
public CEventDanger__m14
public _ZNK12CEventDanger10AffectsPedEv
public loc_4b5492
public loc_4b5495
public loc_4b54a1
public loc_4b54a4
public loc_4b54ce
public loc_4b54d4
.text segment byte public use32 'CODE'
CEventDanger__m14:
_ZNK12CEventDanger10AffectsPedEv:
push esi
mov esi, ecx
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_4b54ce
mov ecx, dword ptr [esp + 8]
cmp eax, dword ptr [ecx + 058Ch]
je short loc_4b54ce
mov edx, dword ptr [eax + 014h]
test edx, edx
je short loc_4b5492
add edx, 030h
jmp short loc_4b5495
loc_4b5492:
lea edx, [eax + 4]
loc_4b5495:
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_4b54a1
add eax, 030h
jmp short loc_4b54a4
loc_4b54a1:
lea eax, [ecx + 4]
loc_4b54a4:
fld dword ptr [eax]
fsub dword ptr [edx]
fld dword ptr [eax + 4]
fsub dword ptr [edx + 4]
fld dword ptr [esi + 018h]
fld st(2)
fmul st(0), st(3)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(1)
fmul st(0), st(2)
fcompp
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 5
fstp st(0)
jp short loc_4b54d4
loc_4b54ce:
xor al, al
pop esi
ret 4
loc_4b54d4:
call near ptr _ZNK4CPed7IsAliveEv
pop esi
ret 4
db 090h,090h,090h
.text ends
end
